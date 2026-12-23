/*
 *
 *  Copyright (C) 2011-2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Class for supporting the Specific Character Set attribute
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcbytstr.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/ofstd.h"

#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
#include "dcmtk/oficonv/iconv.h"

BEGIN_EXTERN_C

/* logger function that forwards oficonv log output to the dcmdata logger */
static void oficonv_logger_callback(int level, const char *text1, const char *text2, const char *text3)
{
    switch(level)
    {
        case 0:
            DCMDATA_TRACE(text1 << text2 << text3);
            break;
        case 1:
            DCMDATA_DEBUG(text1 << text2 << text3);
            break;
        case 2:
            DCMDATA_INFO(text1 << text2 << text3);
            break;
        case 3:
            DCMDATA_WARN(text1 << text2 << text3);
            break;
        case 4:
            DCMDATA_ERROR(text1 << text2 << text3);
            break;
        default:
            DCMDATA_FATAL(text1 << text2 << text3);
            break;
    }
}
END_EXTERN_C

#endif


#define MAX_OUTPUT_STRING_LENGTH 60


// DICOM defined terms for character sets without code extensions
static const char *const CharacterSetTerms[] =
{
    "ISO_IR 100", "ISO_IR 101", "ISO_IR 109", "ISO_IR 110", "ISO_IR 144",
    "ISO_IR 127", "ISO_IR 126", "ISO_IR 138", "ISO_IR 148", "ISO_IR 203",
    "ISO_IR 13",  "ISO_IR 166", "ISO_IR 192", "GB18030",    "GBK"
};

// DICOM defined terms for character sets with code extensions
static const char *const CodeExtensionTerms[] =
{
    // single-byte character sets
    "ISO 2022 IR 6",   "ISO 2022 IR 100", "ISO 2022 IR 101", "ISO 2022 IR 109",
    "ISO 2022 IR 110", "ISO 2022 IR 144", "ISO 2022 IR 127", "ISO 2022 IR 126",
    "ISO 2022 IR 138", "ISO 2022 IR 148", "ISO 2022 IR 203", "ISO 2022 IR 13",
    "ISO 2022 IR 166",
    // multi-byte character sets (not allowed as the first value)
    "ISO 2022 IR 87",  "ISO 2022 IR 159", "ISO 2022 IR 149", "ISO 2022 IR 58"
};

static const size_t NumberOfCharacterSetTerms = sizeof(CharacterSetTerms) / sizeof(CharacterSetTerms[0]);
static const size_t NumberOfCodeExtensionTerms = sizeof(CodeExtensionTerms) / sizeof(CodeExtensionTerms[0]);
static const size_t NumberOfSingleByteTerms = 13;


// normalize the given character set, so that different notations with the same meaning can be compared
static OFString normalizeCharacterSet(const OFString &charset)
{
    // original VR is "CS" with VM "1-n"
    OFString result(charset);
    normalizeString(result, MULTIPART, DELETE_LEADING, DELETE_TRAILING);
    // the following is not a defined term in DICOM, but it is used by some implementations (for ASCII)
    if (result == "ISO_IR 6")
        result.clear();
    // an empty first value has a special meaning, but only if there are further values
    else if (!result.empty() && (result.at(0) == '\\'))
        result.insert(0, "ISO 2022 IR 6");
    return result;
}


// convert the given string to UTF-8 (not needed if there are only ASCII characters)
static OFCondition convertStringToUTF8(const OFString &fromString,
                                       const OFString &charset,
                                       const OFString &delimiters,
                                       OFString &utf8String)
{
    OFCondition status = EC_Normal;
    if (!DcmSpecificCharacterSet::containsNonASCIICharacters(fromString, charset))
        utf8String = fromString;
    else if (normalizeCharacterSet(charset).empty())
    {
        // this has to be checked first, since escape sequences would be accepted when converting from ASCII
        status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotConvertCharacterSet, OF_error,
            "Cannot convert character set: Non-ASCII characters used but no SpecificCharacterSet (0008,0005) defined");
    } else {
        DcmSpecificCharacterSet converter;
        status = converter.selectCharacterSet(charset);
        if (status.good())
            status = converter.convertString(fromString, utf8String, delimiters);
    }
    return status;
}


// check whether the character set of the given string is known (not needed if there are only ASCII characters)
static OFBool isCharacterSetKnown(const OFString &value,
                                  const OFString &charset)
{
    return !DcmSpecificCharacterSet::containsNonASCIICharacters(value, charset) ||
        (!normalizeCharacterSet(charset).empty() && DcmSpecificCharacterSet::isValidCharacterSet(charset));
}


// search for a defined term in the given list, returns the number of terms if not found
static size_t findDefinedTerm(const OFString &definedTerm,
                              const char *const *terms,
                              const size_t numTerms)
{
    size_t i = 0;
    while ((i < numTerms) && (definedTerm != terms[i]))
        ++i;
    return i;
}


// check whether the given character set only consists of defined terms (in a valid combination)
static OFBool checkDefinedTerms(const OFString &charset,
                                const OFBool allowDuplicates)
{
    OFBool result = OFTrue;
    // normalize the given string (original VR is "CS" with VM "1-n")
    OFString normCharset(charset);
    normalizeString(normCharset, MULTIPART, DELETE_LEADING, DELETE_TRAILING);
    const unsigned long vm = DcmElement::determineVM(normCharset.c_str(), normCharset.length());
    if (vm == 1)
    {
        // a single character set specified (no code extensions)
        result = (findDefinedTerm(normCharset, CharacterSetTerms, NumberOfCharacterSetTerms) < NumberOfCharacterSetTerms);
    }
    else if (vm > 1)
    {
        // multiple character sets specified (code extensions used)
        size_t pos = 0;
        OFString definedTerm;
        // remember which defined terms have already been found (in order to detect duplicates)
        OFBool alreadyFound[NumberOfCodeExtensionTerms] = { OFFalse };
        for (unsigned long i = 0; (i < vm) && result; ++i)
        {
            // extract single value from string (separated by a backslash)
            pos = DcmElement::getValueFromString(normCharset.c_str(), pos, normCharset.length(), definedTerm);
            if (definedTerm.empty() && (i == 0))            // assuming ASCII (according to DICOM PS 3.3)
                definedTerm = "ISO 2022 IR 6";
            // multi-byte character sets are not allowed as the first value
            const size_t numTerms = (i == 0) ? NumberOfSingleByteTerms : NumberOfCodeExtensionTerms;
            const size_t idx = findDefinedTerm(definedTerm, CodeExtensionTerms, numTerms);
            result = (idx < numTerms) && (allowDuplicates || !alreadyFound[idx]);
            if (result)
                alreadyFound[idx] = OFTrue;
        }
    }
    return result;
}


// count characters in the given string that uses "GB18030" or "GBK", fails if the encoding is invalid
static OFBool countCharactersInChineseString(const OFString &value,
                                             const OFBool isGB18030,
                                             size_t &count)
{
    OFBool result = OFTrue;
    const size_t length = value.length();
    size_t i = 0;
    while ((i < length) && result)
    {
        size_t numBytes = 1;
        const unsigned char c0 = OFstatic_cast(unsigned char, value.at(i));
        if (c0 > 127)
        {
            // the second byte determines whether 2 or 4 bytes are used
            const unsigned char c1 = (i + 1 < length) ? OFstatic_cast(unsigned char, value.at(i + 1)) : 0;
            result = (c0 != 0x80) && (c0 != 0xff);
            if (isGB18030 && (c1 >= 0x30) && (c1 <= 0x39))
            {
                numBytes = 4;
                const unsigned char c2 = (i + 2 < length) ? OFstatic_cast(unsigned char, value.at(i + 2)) : 0;
                const unsigned char c3 = (i + 3 < length) ? OFstatic_cast(unsigned char, value.at(i + 3)) : 0;
                result = result && (c2 > 0x80) && (c2 != 0xff) && (c3 >= 0x30) && (c3 <= 0x39);
            } else {
                numBytes = 2;
                result = result && (c1 >= 0x40) && (c1 != 0x7f) && (c1 != 0xff);
            }
        }
        i += numBytes;
        ++count;
    }
    return result;
}


// determine the length of the given escape sequence and the number of bytes per character for the code
// area that is affected (G0 or G1), returns 0 if the escape sequence is invalid or incomplete
static size_t checkEscapeSequence(const OFString &value,
                                  const size_t pos,
                                  size_t &bytesG0,
                                  size_t &bytesG1)
{
    size_t result = 0;
    // the escape character is not checked
    const OFString sequence = value.substr(pos + 1, 3);
    const OFString prefix = sequence.substr(0, 2);
    if ((prefix == "(B") || (prefix == "(J"))             // ASCII and JIS X0201 (Romaji)
    {
        bytesG0 = 1;
        result = 3;
    }
    else if (prefix == "$B")                              // JIS X0208 (Kanji)
    {
        bytesG0 = 2;
        result = 3;
    }
    else if (sequence == "$(D")                           // JIS X0212 (Supplementary Kanji set)
    {
        bytesG0 = 2;
        result = 4;
    }
    else if ((sequence == "$)C") || (sequence == "$)A"))  // KS X1001 (Korean) and GB 2312 (Chinese)
    {
        bytesG1 = 2;
        result = 4;
    }
    else if ((prefix == ")I") ||                          // JIS X0201 (Katakana) and other single-byte sets
        ((prefix.length() == 2) && (prefix.at(0) == '-') && (OFString("ABCDFGHLMTb").find(prefix.at(1)) != OFString_npos)))
    {
        bytesG1 = 1;
        result = 3;
    }
    return result;
}


// count characters in the given string that uses code extensions, fails if the encoding is invalid
static OFBool countCharactersWithCodeExtensions(const OFString &value,
                                                const OFBool isDefaultASCII,
                                                const OFString &delimiters,
                                                size_t &count)
{
    OFBool result = OFTrue;
    // number of bytes per character for the two code areas (0 = not used)
    const size_t defaultG1 = isDefaultASCII ? 0 : 1;
    size_t bytesG0 = 1;
    size_t bytesG1 = defaultG1;
    const size_t length = value.length();
    size_t i = 0;
    while ((i < length) && result)
    {
        const unsigned char c0 = OFstatic_cast(unsigned char, value.at(i));
        if (c0 == '\033')
        {
            // escape sequences are not counted
            const size_t escLength = checkEscapeSequence(value, i, bytesG0, bytesG1);
            result = (escLength > 0);
            i += escLength;
        } else {
            size_t numBytes = 1;
            if (c0 > 127)
                numBytes = bytesG1;
            else if ((c0 > 32) && (c0 < 127))
                numBytes = bytesG0;
            // these characters cause a switch back to the default (see DICOM PS 3.5)
            if ((c0 == '\t') || (c0 == '\n') || (c0 == '\f') || (c0 == '\r') ||
                ((numBytes == 1) && (delimiters.find(value.at(i)) != OFString_npos)))
            {
                bytesG1 = defaultG1;
            }
            if (numBytes == 2)
            {
                // both bytes have to be from the same code area
                const unsigned char c1 = (i + 1 < length) ? OFstatic_cast(unsigned char, value.at(i + 1)) : 0;
                result = ((c0 & 0x80) == (c1 & 0x80)) && ((c0 & 0x7f) > 32) && ((c0 & 0x7f) < 127) && ((c1 & 0x7f) > 32) && ((c1 & 0x7f) < 127);
            }
            else if (numBytes == 0)
                result = OFFalse;
            i += numBytes;
            ++count;
        }
    }
    return result;
}



/*------------------*
 *  implementation  *
 *------------------*/

DcmSpecificCharacterSet::DcmSpecificCharacterSet()
  : SourceCharacterSet(),
    DestinationCharacterSet(),
    DestinationEncoding(),
    DefaultEncodingConverter(),
    EncodingConverters()
{
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
    // set the callback function for oficonv so that logger output goes to the dcmdata logger
    if (get_oficonv_logger_callback() == NULL)
    {
        set_oficonv_logger_callback(oficonv_logger_callback);
    }
#endif
}


DcmSpecificCharacterSet::~DcmSpecificCharacterSet()
{
    clear();
}


void DcmSpecificCharacterSet::clear()
{
    DefaultEncodingConverter.clear();
    EncodingConverters.clear();
    SourceCharacterSet.clear();
    DestinationCharacterSet.clear();
    DestinationEncoding.clear();
}


DcmSpecificCharacterSet::operator OFBool() const
{
    return OFstatic_cast(OFBool, DefaultEncodingConverter);
}


OFBool DcmSpecificCharacterSet::operator!() const
{
    return !DefaultEncodingConverter;
}


const OFString &DcmSpecificCharacterSet::getSourceCharacterSet() const
{
    return SourceCharacterSet;
}


const OFString &DcmSpecificCharacterSet::getDestinationCharacterSet() const
{
    return DestinationCharacterSet;
}


const OFString &DcmSpecificCharacterSet::getDestinationEncoding() const
{
    return DestinationEncoding;
}


unsigned DcmSpecificCharacterSet::getConversionFlags() const
{
    return DefaultEncodingConverter.getConversionFlags();
}


OFCondition DcmSpecificCharacterSet::setConversionFlags(const unsigned flags)
{
    if (!EncodingConverters.empty())
    {
        /* pass conversion flags to all "encoding converters" */
        for (T_EncodingConvertersMap::iterator it = EncodingConverters.begin();
            it != EncodingConverters.end(); ++it)
        {
            OFCondition status = it->second.setConversionFlags(flags);
            if (status.bad())
                return status;
        }
        return EC_Normal;
    } else return DefaultEncodingConverter.setConversionFlags(flags);
}


OFCondition DcmSpecificCharacterSet::selectCharacterSet(const OFString &fromCharset,
                                                        const OFString &toCharset)
{
    // first, make sure that all converters are cleared
    clear();
    // determine the destination encoding (and check whether it is supported at all)
    OFCondition status = determineDestinationEncoding(toCharset);
    if (status.good())
    {
        // normalize the given string (original VR is "CS" with VM "1-n")
        SourceCharacterSet = fromCharset;
        normalizeString(SourceCharacterSet, MULTIPART, DELETE_LEADING, DELETE_TRAILING);
        // check whether it is multi-valued
        const unsigned long sourceVM = DcmElement::determineVM(SourceCharacterSet.c_str(), SourceCharacterSet.length());
        if (sourceVM == 0)
        {
            // no character set specified, use ASCII
            status = DefaultEncodingConverter.selectEncoding("ASCII", getDestinationEncoding());
            // output some useful debug information
            if (status.good())
            {
                DCMDATA_DEBUG("DcmSpecificCharacterSet: Selected character set '' (ASCII) "
                    << "for the conversion to " << getDestinationEncoding());
            }
        }
        else if (sourceVM == 1)
        {
            // a single character set specified (no code extensions)
            status = selectCharacterSetWithoutCodeExtensions();
        } else {
            // multiple character sets specified (code extensions used)
            status = selectCharacterSetWithCodeExtensions(sourceVM);
        }
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::selectCharacterSet(DcmItem &dataset,
                                                        const OFString &toCharset)
{
    OFString fromCharset;
    // check whether Specific Character Set (0008,0005) is present in the given item/dataset
    dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, fromCharset, OFFalse /*searchIntoSub*/);
    // if missing or empty, the default character set (ASCII) will be used
    return selectCharacterSet(fromCharset, toCharset);
}


OFCondition DcmSpecificCharacterSet::determineDestinationEncoding(const OFString &toCharset)
{
    OFCondition status = EC_Normal;
    // normalize the given string (original VR is "CS" with VM "1-n", but we only support VM "1")
    DestinationCharacterSet = toCharset;
    normalizeString(DestinationCharacterSet, !MULTIPART, DELETE_LEADING, DELETE_TRAILING);
    // there should only be a single character set specified (no code extensions)
    if (DestinationCharacterSet.empty())                // ASCII (no value)
        DestinationEncoding = "ASCII";
    else if (DestinationCharacterSet == "ISO_IR 6")     // ASCII
    {
        DCMDATA_WARN("DcmSpecificCharacterSet: 'ISO_IR 6' is not a defined term in DICOM, "
            << "will be treated as an empty value (ASCII)");
        DestinationCharacterSet.clear();
        DestinationEncoding = "ASCII";
    }
    else if (DestinationCharacterSet == "ISO_IR 100")   // Latin alphabet No. 1
        DestinationEncoding = "ISO-8859-1";
    else if (DestinationCharacterSet == "ISO_IR 101")   // Latin alphabet No. 2
        DestinationEncoding = "ISO-8859-2";
    else if (DestinationCharacterSet == "ISO_IR 109")   // Latin alphabet No. 3
        DestinationEncoding = "ISO-8859-3";
    else if (DestinationCharacterSet == "ISO_IR 110")   // Latin alphabet No. 4
        DestinationEncoding = "ISO-8859-4";
    else if (DestinationCharacterSet == "ISO_IR 144")   // Cyrillic
        DestinationEncoding = "ISO-8859-5";
    else if (DestinationCharacterSet == "ISO_IR 127")   // Arabic
        DestinationEncoding = "ISO-8859-6";
    else if (DestinationCharacterSet == "ISO_IR 126")   // Greek
        DestinationEncoding = "ISO-8859-7";
    else if (DestinationCharacterSet == "ISO_IR 138")   // Hebrew
        DestinationEncoding = "ISO-8859-8";
    else if (DestinationCharacterSet == "ISO_IR 148")   // Latin alphabet No. 5
        DestinationEncoding = "ISO-8859-9";
    else if (DestinationCharacterSet == "ISO_IR 203")   // Latin alphabet No. 9
        DestinationEncoding = "ISO-8859-15";
    else if (DestinationCharacterSet == "ISO_IR 13")    // Japanese
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
        DestinationEncoding = "JIS_X0201";              // - the name "ISO-IR-13" is not supported by libiconv
#else
        DestinationEncoding = "Shift_JIS";              // - stdlibc iconv only knows "Shift_JIS", which is a superset of JIS X0201
#endif
    else if (DestinationCharacterSet == "ISO_IR 166")   // Thai
        DestinationEncoding = "ISO-IR-166";
    else if (DestinationCharacterSet == "ISO_IR 192")   // Unicode in UTF-8 (multi-byte)
        DestinationEncoding = "UTF-8";
    else if (DestinationCharacterSet == "GB18030")      // Chinese (multi-byte)
        DestinationEncoding = "GB18030";
    else if (DestinationCharacterSet == "GBK")          // Chinese (multi-byte, subset of "GB 18030")
        DestinationEncoding = "GBK";
    else {
        DestinationEncoding.clear();
        // create an appropriate error code
        OFOStringStream stream;
        stream << "Cannot select destination character set: SpecificCharacterSet (0008,0005) value '"
            << DestinationCharacterSet << "' not supported" << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(stream, message)
        status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotSelectCharacterSet, OF_error, message.c_str());
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::selectCharacterSetWithoutCodeExtensions()
{
    OFCondition status = EC_Normal;
    // a single character set specified (no code extensions)
    OFString fromEncoding;
    if (SourceCharacterSet == "ISO_IR 6")           // ASCII
    {
        DCMDATA_WARN("DcmSpecificCharacterSet: 'ISO_IR 6' is not a defined term in DICOM, "
            << "will be treated as an empty value (ASCII)");
        SourceCharacterSet.clear();
        fromEncoding = "ASCII";
    }
    else if (SourceCharacterSet == "ISO_IR 100")    // Latin alphabet No. 1
        fromEncoding = "ISO-8859-1";
    else if (SourceCharacterSet == "ISO_IR 101")    // Latin alphabet No. 2
        fromEncoding = "ISO-8859-2";
    else if (SourceCharacterSet == "ISO_IR 109")    // Latin alphabet No. 3
        fromEncoding = "ISO-8859-3";
    else if (SourceCharacterSet == "ISO_IR 110")    // Latin alphabet No. 4
        fromEncoding = "ISO-8859-4";
    else if (SourceCharacterSet == "ISO_IR 144")    // Cyrillic
        fromEncoding = "ISO-8859-5";
    else if (SourceCharacterSet == "ISO_IR 127")    // Arabic
        fromEncoding = "ISO-8859-6";
    else if (SourceCharacterSet == "ISO_IR 126")    // Greek
        fromEncoding = "ISO-8859-7";
    else if (SourceCharacterSet == "ISO_IR 138")    // Hebrew
        fromEncoding = "ISO-8859-8";
    else if (SourceCharacterSet == "ISO_IR 148")    // Latin alphabet No. 5
        fromEncoding = "ISO-8859-9";
    else if (SourceCharacterSet == "ISO_IR 203")    // Latin alphabet No. 9
        fromEncoding = "ISO-8859-15";
    else if (SourceCharacterSet == "ISO_IR 13")     // Japanese
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
        fromEncoding = "JIS_X0201";                 // - the name "ISO-IR-13" is not supported by libiconv
#else
        fromEncoding = "Shift_JIS";                 // - stdlibc iconv only knows "Shift_JIS", which is a superset of JIS X0201
#endif
    else if (SourceCharacterSet == "ISO_IR 166")    // Thai
        fromEncoding = "ISO-IR-166";
    else if (SourceCharacterSet == "ISO_IR 192")    // Unicode in UTF-8 (multi-byte)
        fromEncoding = "UTF-8";
    else if (SourceCharacterSet == "GB18030")       // Chinese (multi-byte)
        fromEncoding = "GB18030";
    else if (SourceCharacterSet == "GBK")           // Chinese (multi-byte, subset of "GB 18030")
        fromEncoding = "GBK";
    else {
        // create an appropriate error code
        OFOStringStream stream;
        stream << "Cannot select source character set: SpecificCharacterSet (0008,0005) value '"
            << SourceCharacterSet << "' not supported" << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(stream, message)
        status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotSelectCharacterSet, OF_error, message.c_str());
    }
    // check whether an appropriate character encoding has been found
    if (!fromEncoding.empty())
    {
        status = DefaultEncodingConverter.selectEncoding(fromEncoding, getDestinationEncoding());
        // output some useful debug information
        if (status.good())
        {
            DCMDATA_DEBUG("DcmSpecificCharacterSet: Selected character set '" << SourceCharacterSet
                << "' (" << fromEncoding << ") for the conversion to " << getDestinationEncoding());
        }
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::selectCharacterSetWithCodeExtensions(const unsigned long sourceVM)
{
    // first, check whether multiple character sets are specified (i.e. code extensions used)
    if (sourceVM <= 1)
        return EC_IllegalCall;
    // then proceed with the real work
    OFCondition status = EC_Normal;
    size_t pos = 0;
    OFBool needsASCII = OFFalse;
    OFBool notFirstValue = OFFalse;
    OFString definedTerm;
    unsigned long i = 0;
    while ((i < sourceVM) && status.good())
    {
        // extract single value from string (separated by a backslash)
        pos = DcmElement::getValueFromString(SourceCharacterSet.c_str(), pos, SourceCharacterSet.length(), definedTerm);
        if (definedTerm.empty() && (i == 0))            // assuming ASCII (according to DICOM PS 3.5)
            definedTerm = "ISO 2022 IR 6";
        // determine character encoding from DICOM defined term
        OFString encodingName;
        if (definedTerm == "ISO 2022 IR 6")             // ASCII
            encodingName = "ASCII";
        else if (definedTerm == "ISO 2022 IR 100")      // Latin alphabet No. 1
        {
            encodingName = "ISO-8859-1";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 101")      // Latin alphabet No. 2
        {
            encodingName = "ISO-8859-2";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 109")      // Latin alphabet No. 3
        {
            encodingName = "ISO-8859-3";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 110")      // Latin alphabet No. 4
        {
            encodingName = "ISO-8859-4";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 144")      // Cyrillic
        {
            encodingName = "ISO-8859-5";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 127")      // Arabic
        {
            encodingName = "ISO-8859-6";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 126")      // Greek
        {
            encodingName = "ISO-8859-7";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 138")      // Hebrew
        {
            encodingName = "ISO-8859-8";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 148")      // Latin alphabet No. 5
        {
            encodingName = "ISO-8859-9";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 203")      // Latin alphabet No. 9
        {
            encodingName = "ISO-8859-15";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 13")       // Japanese
        {
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
            encodingName = "JIS_X0201";                 // - the name "ISO-IR-13" is not supported by libiconv
#else
            encodingName = "Shift_JIS";                 // - stdlibc iconv only knows "Shift_JIS", which is a superset of JIS X0201
#endif
        }
        else if (definedTerm == "ISO 2022 IR 166")      // Thai
        {
            encodingName = "ISO-IR-166";
            needsASCII = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 87")       // Japanese (multi-byte), JIS X0208
        {
            encodingName = "ISO-IR-87";                 // - this might generate an error since "ISO-IR-87" is not supported by stdlibc iconv
            notFirstValue = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 159")      // Japanese (multi-byte), JIS X0212
        {
            encodingName = "ISO-IR-159";                // - this might generate an error since "ISO-IR-159" is not supported by stdlibc iconv
            notFirstValue = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 149")      // Korean (multi-byte)
        {
            encodingName = "EUC-KR";
            notFirstValue = OFTrue;
        }
        else if (definedTerm == "ISO 2022 IR 58")       // Simplified Chinese (multi-byte)
        {
            encodingName = "GB2312";
            notFirstValue = OFTrue;
        }
        else {
            // create an appropriate error code
            OFOStringStream stream;
            stream << "Cannot select source character set: SpecificCharacterSet (0008,0005) value " << (i + 1)
                << " of " << sourceVM << " '" << definedTerm << "' not supported" << OFStringStream_ends;
            OFSTRINGSTREAM_GETOFSTRING(stream, message)
            status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotSelectCharacterSet, OF_error, message.c_str());
        }
        // check whether character set is allowed as the default (first value)
        if ((i == 0) && notFirstValue)
        {
            OFOStringStream stream;
            stream << "Cannot select source character set: '" << definedTerm << "' is not a allowed "
                << "as the first value in SpecificCharacterSet (0008,0005)" << OFStringStream_ends;
            OFSTRINGSTREAM_GETOFSTRING(stream, message)
            status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotSelectCharacterSet, OF_error, message.c_str());
        }
        // add descriptor to the map using the defined term as a key
        if (status.good() && !encodingName.empty())
        {
            OFPair<T_EncodingConvertersMap::iterator,OFBool> conv = EncodingConverters.insert(
                OFMake_pair(definedTerm, OFCharacterEncoding()));
            // but first check whether this encoding has already been added before
            if (conv.second)
            {
                status = conv.first->second.selectEncoding(encodingName, getDestinationEncoding());
                if (status.good())
                {
                    // output some useful debug information
                    DCMDATA_DEBUG("DcmSpecificCharacterSet: Added character set '" << definedTerm
                        << "' (" << encodingName << ") for the conversion to " << getDestinationEncoding());
                    // also remember the default descriptor, which refers to the first character set
                    if (i == 0)
                    {
                        DefaultEncodingConverter = conv.first->second;
                        DCMDATA_TRACE("DcmSpecificCharacterSet: Also selected this character set "
                            << "(i.e. '" << definedTerm << "') as the default one");
                    }
                } else {
                    DCMDATA_ERROR("DcmSpecificCharacterSet: '" << definedTerm <<
                        "' is not supported by the utilized character set conversion library '"
                        << OFCharacterEncoding::getLibraryVersionString() << '\'');
                    EncodingConverters.erase(conv.first);
                }
            } else {
                DCMDATA_WARN("DcmSpecificCharacterSet: '" << definedTerm << "' is defined more than once "
                    << "in SpecificCharacterSet (0008,0005), ignoring the duplicate definition");
            }
        }
        ++i;
    }
    // add ASCII to the map if needed but not already there
    if (status.good() && needsASCII)
    {
        OFPair<T_EncodingConvertersMap::iterator,OFBool> conv = EncodingConverters.insert(
            OFMake_pair(OFString("ISO 2022 IR 6"), OFCharacterEncoding()));
        if (conv.second)
        {
            status = conv.first->second.selectEncoding("ASCII", getDestinationEncoding());
            if (status.good())
            {
                // output some useful debug information
                DCMDATA_DEBUG("DcmSpecificCharacterSet: Added character set 'ISO 2022 IR 6' (ASCII) "
                    << "for the conversion to " << getDestinationEncoding()
                    << " (because it is needed for one or more of the previously added character sets)");
            } else {
                DCMDATA_ERROR("DcmSpecificCharacterSet: 'ISO 2022 IR 6' is not supported by"
                    << " the utilized character set conversion library '"
                    << OFCharacterEncoding::getLibraryVersionString() << '\'');
                EncodingConverters.erase(conv.first);
            }
        }
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::convertString(const OFString &fromString,
                                                   OFString &toString,
                                                   const OFString &delimiters)
{
    // call the real method converting the given string
    return convertString(fromString.c_str(), fromString.length(), toString, delimiters);
}


OFCondition DcmSpecificCharacterSet::convertString(const char *fromString,
                                                   const size_t fromLength,
                                                   OFString &toString,
                                                   const OFString &delimiters)
{
    OFCondition status = EC_Normal;
    // check whether there are or could be any code extensions
    const OFBool hasEscapeChar = checkForEscapeCharacter(fromString, fromLength);
    if (EncodingConverters.empty() || (!hasEscapeChar && delimiters.empty()))
    {
        // convert string without code extensions according to ISO 2022
        status = convertStringWithoutCodeExtensions(fromString, fromLength, toString, delimiters);
    } else {
        // convert string with code extensions according to ISO 2022
        status = convertStringWithCodeExtensions(fromString, fromLength, toString, delimiters, hasEscapeChar);
    }
    if (status.good() && DCM_dcmdataLogger.isEnabledFor(OFLogger::TRACE_LOG_LEVEL))
    {
        // finally, output some debug information
        size_t count = 0;
        if ((getDestinationEncoding() == "UTF-8") && OFCharacterEncoding::countCharactersInUTF8String(toString, count).good())
        {
            // output code points only in case of (valid) UTF-8 output
            DCMDATA_TRACE("Converted result in " << getDestinationEncoding() << " is '"
                << convertToLengthLimitedOctalString(toString.c_str(), toString.length()) << "' ("
                << count << " code points)");
        } else {
            DCMDATA_TRACE("Converted result in " << getDestinationEncoding() << " is '"
                << convertToLengthLimitedOctalString(toString.c_str(), toString.length()) << "'");
        }
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::convertStringWithoutCodeExtensions(const char *fromString,
                                                                        const size_t fromLength,
                                                                        OFString &toString,
                                                                        const OFString &delimiters)
{
    OFCondition status = EC_Normal;
    // any delimiters defined?
    if (delimiters.empty())
    {
        // case 1: no code extensions used and no delimiters defined - this is the simple case
        DCMDATA_DEBUG("DcmSpecificCharacterSet: Converting '"
            << convertToLengthLimitedOctalString(fromString, fromLength) << "'");
        status = DefaultEncodingConverter.convertString(fromString, fromLength, toString, OFTrue /*clearMode*/);
    } else {
        // case 2: no code extensions used, but delimiters defined
        DCMDATA_DEBUG("DcmSpecificCharacterSet: Converting '"
            << convertToLengthLimitedOctalString(fromString, fromLength)
            << "' (with delimiters '" << delimiters << "')");

        toString.clear();
        size_t pos = 0;
        const char *firstChar = fromString;
        const char *currentChar = fromString;
        const OFBool checkMultiByteChars = usesASCIIBytesInMultiByteCharacters(getSourceCharacterSet());

        // iterate over all characters of the string (as long as there is no error)
        while ((pos < fromLength) && status.good())
        {
            const char c0 = *currentChar++;
            // check for 2-byte character or the first or second part of a 4-byte character
            if (checkMultiByteChars && ((c0 & 0x80) != 0))
            {
                // make sure that there is another byte in the input string
                if (pos + 1 < fromLength)
                {
                    // skip the next byte of the current character
                    ++currentChar;
                    ++pos;
                } else {
                    // report an error
                    status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotConvertCharacterSet, OF_error,
                        "Cannot convert character set: Incomplete byte sequence at the end of the string to be converted");
                }
            } else {
                // check for characters HT, LF, FF, CR or any other specified delimiter
                const OFBool isDelimiter =  ((c0 == '\011') || (c0 == '\012') || (c0 == '\014') || (c0 == '\015') ||
                    (delimiters.find(c0) != OFString_npos));
                if (isDelimiter)
                {
                    // convert the sub-string (before the delimiter) with the current character set
                    const size_t convertLength = currentChar - firstChar - 1;
                    if (convertLength > 0)
                    {
                        // output some debug information
                        DCMDATA_TRACE("    Converting sub-string '"
                            << convertToLengthLimitedOctalString(firstChar, convertLength) << "'");
                        status = DefaultEncodingConverter.convertString(firstChar, convertLength, toString, OFFalse /*clearMode*/);
                        if (status.bad())
                            DCMDATA_TRACE("    -> ERROR: " << status.text());
                    }
                    // output some debug information
                    DCMDATA_TRACE("    Appending delimiter '"
                        << convertToLengthLimitedOctalString(currentChar - 1 /* identical to c0 */, 1)
                        << "' to the output");
                    // don't forget to append the delimiter
                    toString += c0;
                    // start new sub-string after delimiter
                    firstChar = currentChar;
                }
            }
            ++pos;
        }
        if (status.good())
        {
            // convert any remaining characters from the input string
            const size_t convertLength = currentChar - firstChar;
            if (convertLength > 0)
            {
                // output some debug information
                DCMDATA_TRACE("    Converting remaining sub-string '"
                    << convertToLengthLimitedOctalString(firstChar, convertLength) << "'");
                status = DefaultEncodingConverter.convertString(firstChar, convertLength, toString, OFFalse /*clearMode*/);
                if (status.bad())
                    DCMDATA_TRACE("    -> ERROR: " << status.text());
            }
        }
    }
    return status;
}


OFCondition DcmSpecificCharacterSet::convertStringWithCodeExtensions(const char *fromString,
                                                                     const size_t fromLength,
                                                                     OFString &toString,
                                                                     const OFString &delimiters,
                                                                     const OFBool hasEscapeChar)
{
    OFCondition status = EC_Normal;
    // any delimiters defined?
    if (delimiters.empty())
    {
        // case 3: code extensions used, but no delimiters defined
        DCMDATA_DEBUG("DcmSpecificCharacterSet: Converting '"
            << convertToLengthLimitedOctalString(fromString, fromLength)
            << "' (with code extensions)");
    } else {
        // case 4: code extensions used and delimiters defined
        DCMDATA_DEBUG("DcmSpecificCharacterSet: Converting '"
            << convertToLengthLimitedOctalString(fromString, fromLength)
            << "' (with " << (hasEscapeChar ? "code extensions and " : "")
            << "delimiters '" << delimiters << "')");
    }
    // code extensions according to ISO 2022 (possibly) used, so we need to check
    // for particular escape sequences in order to switch between character sets
    toString.clear();
    size_t pos = 0;
    // some (extended) character sets use more than 1 byte per character
    // (however, the default character set always uses a single byte)
    unsigned char bytesPerChar = 1;
    // check whether '=' is a delimiter, as it is used in PN values
    OFBool isFirstGroup = (delimiters.find('=') != OFString_npos);
    // by default, we expect that delimiters can be checked by their corresponding ASCII codes
    // (this implies that the default character set is not "ISO 2022 IR 87" or "ISO 2022 IR 159")
    OFBool checkDelimiters = OFTrue;
    const char *firstChar = fromString;
    const char *currentChar = fromString;
    // initially, use the default descriptor
    OFCharacterEncoding converter = DefaultEncodingConverter;
    DCMDATA_TRACE("  Starting with the default character set");
    // iterate over all characters of the string (as long as there is no error)
    while ((pos < fromLength) && status.good())
    {
        const char c0 = *currentChar++;
        // check for characters ESC, HT, LF, FF, CR or any other specified delimiter
        const OFBool isEscape = (c0 == '\033');
        const OFBool isDelimiter = checkDelimiters &&
            ((c0 == '\011') || (c0 == '\012') || (c0 == '\014') || (c0 == '\015') || (delimiters.find(c0) != OFString_npos));
        if (isEscape || isDelimiter)
        {
            // convert the sub-string (before the delimiter) with the current character set
            const size_t convertLength = currentChar - firstChar - 1;
            if (convertLength > 0)
            {
                // output some debug information
                DCMDATA_TRACE("    Converting sub-string '"
                    << convertToLengthLimitedOctalString(firstChar, convertLength) << "'");
                status = converter.convertString(firstChar, convertLength, toString, OFFalse /*clearMode*/);
                if (status.bad())
                    DCMDATA_TRACE("    -> ERROR: " << status.text());
            }
            // check whether this was the first component group of a PN value
            if (isDelimiter && (c0 == '='))
                isFirstGroup = OFFalse;
        }
        // the ESC character is used to explicitly switch between character sets
        if (isEscape)
        {
            // report a warning as this is a violation of DICOM PS 3.5 Section 6.2.1
            if (isFirstGroup)
            {
                DCMDATA_WARN("DcmSpecificCharacterSet: Escape sequences shall not be used "
                    << "in the first component group of a Person Name (PN), using them anyway");
            }
            // we need at least two more characters to determine the new character set
            size_t escLength = 2;
            if (pos + escLength < fromLength)
            {
                OFString key;
                const char c1 = *currentChar++;
                const char c2 = *currentChar++;
                char c3 = '\0';
                if ((c1 == 0x28) && (c2 == 0x42))       // ASCII
                    key = "ISO 2022 IR 6";
                else if ((c1 == 0x2d) && (c2 == 0x41))  // Latin alphabet No. 1
                    key = "ISO 2022 IR 100";
                else if ((c1 == 0x2d) && (c2 == 0x42))  // Latin alphabet No. 2
                    key = "ISO 2022 IR 101";
                else if ((c1 == 0x2d) && (c2 == 0x43))  // Latin alphabet No. 3
                    key = "ISO 2022 IR 109";
                else if ((c1 == 0x2d) && (c2 == 0x44))  // Latin alphabet No. 4
                    key = "ISO 2022 IR 110";
                else if ((c1 == 0x2d) && (c2 == 0x4c))  // Cyrillic
                    key = "ISO 2022 IR 144";
                else if ((c1 == 0x2d) && (c2 == 0x47))  // Arabic
                    key = "ISO 2022 IR 127";
                else if ((c1 == 0x2d) && (c2 == 0x46))  // Greek
                    key = "ISO 2022 IR 126";
                else if ((c1 == 0x2d) && (c2 == 0x48))  // Hebrew
                    key = "ISO 2022 IR 138";
                else if ((c1 == 0x2d) && (c2 == 0x4d))  // Latin alphabet No. 5
                    key = "ISO 2022 IR 148";
                else if ((c1 == 0x2d) && (c2 == 0x62))  // Latin alphabet No. 9
                    key = "ISO 2022 IR 203";
                else if ((c1 == 0x29) && (c2 == 0x49))  // Japanese, JIS X0201, G1 set (Katakana)
                    key = "ISO 2022 IR 13";
                else if ((c1 == 0x28) && (c2 == 0x4a))  // Japanese, JIS X0201, G0 set (Romaji, i.e. ASCII)
                    key = "ISO 2022 IR 13";
                else if ((c1 == 0x2d) && (c2 == 0x54))  // Thai
                    key = "ISO 2022 IR 166";
                else if ((c1 == 0x24) && (c2 == 0x42))  // Japanese (multi-byte), JIS X0208 (Kanji)
                    key = "ISO 2022 IR 87";
                else if ((c1 == 0x24) && (c2 == 0x28))  // Japanese (multi-byte), JIS X0212 (Supplementary Kanji set)
                {
                    escLength = 3;
                    // do we still have another character in the string?
                    if (pos + escLength < fromLength)
                    {
                        c3 = *currentChar++;
                        if (c3 == 0x44)
                            key = "ISO 2022 IR 159";
                    }
                }
                else if ((c1 == 0x24) && (c2 == 0x29)) // might be Korean or Chinese
                {
                    escLength = 3;
                    // do we still have another character in the string?
                    if (pos + escLength < fromLength)
                    {
                        c3 = *currentChar++;
                        if (c3 == 0x43)                // Korean (single- and multi-byte)
                            key = "ISO 2022 IR 149";
                        else if (c3 == 0x41)           // Simplified Chinese (multi-byte)
                            key = "ISO 2022 IR 58";
                    }
                }
                // check whether a valid escape sequence has been found
                if (key.empty())
                {
                    OFOStringStream stream;
                    stream << "Cannot convert character set: Illegal escape sequence 'ESC "
                        << STD_NAMESPACE dec << STD_NAMESPACE setfill('0')
                        << STD_NAMESPACE setw(2) << OFstatic_cast(int, c1 >> 4) << "/"
                        << STD_NAMESPACE setw(2) << OFstatic_cast(int, c1 & 0x0f) << " "
                        << STD_NAMESPACE setw(2) << OFstatic_cast(int, c2 >> 4) << "/"
                        << STD_NAMESPACE setw(2) << OFstatic_cast(int, c2 & 0x0f);
                    if (escLength == 3)
                    {
                        stream << " " << STD_NAMESPACE setw(2) << OFstatic_cast(int, c3 >> 4) << "/"
                            << STD_NAMESPACE setw(2) << OFstatic_cast(int, c3 & 0x0f);
                    }
                    stream  << "' found" << OFStringStream_ends;
                    OFSTRINGSTREAM_GETOFSTRING(stream, message)
                    status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotConvertCharacterSet, OF_error, message.c_str());
                }
                if (status.good())
                {
                    DCMDATA_TRACE("  Switching to character set '" << key << "'");
                    T_EncodingConvertersMap::const_iterator it = EncodingConverters.find(key);
                    // check whether the descriptor was found in the map, i.e. properly declared in (0008,0005)
                    if (it != EncodingConverters.end())
                    {
                        converter = it->second;
                        // special case: these Japanese character sets replace the ASCII part (G0 code area),
                        // so according to DICOM PS 3.5 Section 6.2.1.2 an explicit switch to the default is required
                        checkDelimiters = (key != "ISO 2022 IR 87") && (key != "ISO 2022 IR 159");
                        // determine number of bytes per character (used by the selected character set)
                        if ((key == "ISO 2022 IR 87") || (key == "ISO 2022 IR 159"))
                        {
                            DCMDATA_TRACE("    Now using 2 bytes per character");
                            bytesPerChar = 2;
                        }
                        else if ((key == "ISO 2022 IR 149") || (key == "ISO 2022 IR 58"))
                        {
                            DCMDATA_TRACE("    Now using 1 or 2 bytes per character");
                            bytesPerChar = 0;      // special handling for single- and multi-byte
                        } else {
                            DCMDATA_TRACE("    Now using 1 byte per character");
                            bytesPerChar = 1;
                        }
                    } else {
                        OFOStringStream stream;
                        stream << "Cannot convert character set: Escape sequence refers to character set '" << key << "' that "
                            "was not declared in SpecificCharacterSet (0008,0005)" << OFStringStream_ends;
                        OFSTRINGSTREAM_GETOFSTRING(stream, message)
                        status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotConvertCharacterSet, OF_error, message.c_str());
                    }
                }
            }
            pos += escLength;
            // check whether the escape sequence was complete
            if (status.good() && (pos >= fromLength))
            {
                OFOStringStream stream;
                stream << "Cannot convert character set: Incomplete escape sequence (" << (escLength + 1)
                    << " bytes expected) at the end of the string to be converted" << OFStringStream_ends;
                OFSTRINGSTREAM_GETOFSTRING(stream, message)
                status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotConvertCharacterSet, OF_error, message.c_str());
            }
            // do not copy the escape sequence to the output
            firstChar = currentChar;
        }
        // the HT, LF, FF, CR character or other delimiters (depending on the VR) also cause a switch
        else if (isDelimiter)
        {
            // output some debug information
            DCMDATA_TRACE("    Appending delimiter '"
                << convertToLengthLimitedOctalString(currentChar - 1 /* identical to c0 */, 1)
                << "' to the output");
            // don't forget to append the delimiter
            toString += c0;
            // use the default descriptor again (see DICOM PS 3.5)
            if (converter != DefaultEncodingConverter)
            {
                DCMDATA_TRACE("  Switching back to the default character set (because a delimiter was found)");
                converter = DefaultEncodingConverter;
                checkDelimiters = OFTrue;
                bytesPerChar = 1;
            }
            // start new sub-string after delimiter
            firstChar = currentChar;
        }
        // skip remaining bytes of current character (if any)
        else if (bytesPerChar != 1)
        {
            const size_t skipBytes = (bytesPerChar > 0) ? (bytesPerChar - 1) : ((c0 & 0x80) ? 1 : 0);
            if (pos + skipBytes < fromLength)
                currentChar += skipBytes;
            pos += skipBytes;
        }
        ++pos;
    }
    if (status.good())
    {
        // convert any remaining characters from the input string
        const size_t convertLength = currentChar - firstChar;
        if (convertLength > 0)
        {
            // output some debug information
            DCMDATA_TRACE("    Converting remaining sub-string '"
                << convertToLengthLimitedOctalString(firstChar, convertLength) << "'");
            status = converter.convertString(firstChar, convertLength, toString, OFFalse /*clearMode*/);
            if (status.bad())
                DCMDATA_TRACE("    -> ERROR: " << status.text());
        }
    }
    return status;
}




OFBool DcmSpecificCharacterSet::checkForEscapeCharacter(const char *strValue,
                                                        const size_t strLength) const
{
    OFBool result = OFFalse;
    // iterate over the string of characters
    for (size_t pos = 0; pos < strLength; ++pos)
    {
        // and search for the first ESC character
        if (*strValue++ == '\033')
        {
            // then return with "true"
            result = OFTrue;
            break;
        }
    }
    return result;
}


OFString DcmSpecificCharacterSet::convertToLengthLimitedOctalString(const char *strValue,
                                                                    const size_t strLength) const
{
    OFString octalString;
    // convert given string to octal representation, allow one character more than the maximum ...
    OFStandard::convertToOctalString(OFString(strValue, strLength), octalString, MAX_OUTPUT_STRING_LENGTH + 1);
    // ... in order to determine whether trailing dots should be added, i.e. the string was cropped
    if (octalString.length() > MAX_OUTPUT_STRING_LENGTH)
    {
        octalString.erase(MAX_OUTPUT_STRING_LENGTH);
        octalString.append("...");
    }
    // return string by-value (in order to avoid another parameter)
    return octalString;
}


// static helper functions

OFBool DcmSpecificCharacterSet::isConversionAvailable()
{
    // just call the appropriate function from the underlying class
    return OFCharacterEncoding::isLibraryAvailable();
}


OFBool DcmSpecificCharacterSet::isValidCharacterSet(const OFString &charset)
{
    // just check the defined terms and their combination (duplicates are not allowed)
    return checkDefinedTerms(charset, OFFalse /*allowDuplicates*/);
}


OFBool DcmSpecificCharacterSet::isSupportedCharacterSet(const OFString &charset)
{
    // without an underlying library, no character set is supported
    OFBool result = isConversionAvailable();
    if (result)
    {
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_STDLIBC_ICONV
        // the supported character sets depend on the platform, so just try to select it
        DcmSpecificCharacterSet converter;
        result = converter.selectCharacterSet(charset).good();
#else
        // normalize the given string (original VR is "CS" with VM "1-n")
        OFString normCharset(charset);
        normalizeString(normCharset, MULTIPART, DELETE_LEADING, DELETE_TRAILING);
        // the following is not a defined term in DICOM, but it is also accepted (as ASCII)
        if (normCharset != "ISO_IR 6")
            result = checkDefinedTerms(normCharset, OFTrue /*allowDuplicates*/);
#endif
    }
    return result;
}


OFBool DcmSpecificCharacterSet::isSameCharacterSet(const OFString &charset1,
                                                   const OFString &charset2)
{
    // just compare the normalized values
    return normalizeCharacterSet(charset1) == normalizeCharacterSet(charset2);
}


OFBool DcmSpecificCharacterSet::containsNonASCIICharacters(const OFString &value,
                                                           const OFString &charset)
{
    OFBool result = OFFalse;
    // only the first value determines the initial state (without escape sequences)
    OFString firstCharset = charset.substr(0, charset.find('\\'));
    normalizeString(firstCharset, !MULTIPART, DELETE_LEADING, DELETE_TRAILING);
    // with JIS X 0201, there is a yen sign and overline instead of backslash and tilde
    const OFBool isJISX0201 = (firstCharset == "ISO_IR 13") || (firstCharset == "ISO 2022 IR 13");
    const size_t length = value.length();
    // iterate over the string of characters and search for the first non-ASCII character
    for (size_t i = 0; (i < length) && !result; ++i)
    {
        const unsigned char c = OFstatic_cast(unsigned char, value.at(i));
        result = (c > 127) || (c == '\033') || (isJISX0201 && ((c == '\\') || (c == '~')));
    }
    return result;
}


OFBool DcmSpecificCharacterSet::usesASCIIBytesInMultiByteCharacters(const OFString &charset)
{
    // currently, only Chinese character sets are affected
    return (charset == "GBK") || (charset == "GB18030");
}


OFBool DcmSpecificCharacterSet::isNonASCIIConformMultiByteSingleValueCharacterSet(const OFString &charset)
{
    // just call the new method
    return usesASCIIBytesInMultiByteCharacters(charset);
}


OFCondition DcmSpecificCharacterSet::countCharactersInString(const OFString &value,
                                                             const OFString &charset,
                                                             size_t &count,
                                                             const OFString &delimiters)
{
    OFCondition status = EC_Normal;
    OFBool isValid = OFTrue;
    const OFString normCharset = normalizeCharacterSet(charset);
    const OFBool hasCodeExtensions = (normCharset.find('\\') != OFString_npos);
    count = 0;
    if (!containsNonASCIICharacters(value, normCharset))
        count = value.length();
    else if (normCharset.empty())
    {
        // non-ASCII characters used, but no character set specified
        status = EC_InvalidCharacter;
    }
    else if (!hasCodeExtensions && (value.find('\033') != OFString_npos))
    {
        // escape sequences are only allowed with code extensions
        isValid = OFFalse;
    }
    else if (normCharset == "ISO_IR 192")
        status = OFCharacterEncoding::countCharactersInUTF8String(value, count);
    else if (usesASCIIBytesInMultiByteCharacters(normCharset))
        isValid = countCharactersInChineseString(value, normCharset == "GB18030", count);
    else if (!hasCodeExtensions && (findDefinedTerm(normCharset, CharacterSetTerms, NumberOfCharacterSetTerms) < NumberOfCharacterSetTerms))
    {
        // all other character sets use a single byte per character
        count = value.length();
    }
    else if (hasCodeExtensions && checkDefinedTerms(normCharset, OFTrue /*allowDuplicates*/))
        isValid = countCharactersWithCodeExtensions(value, normCharset.compare(0, 14, "ISO 2022 IR 6\\") == 0, delimiters, count);
    else
    {
        OFOStringStream stream;
        stream << "Cannot count characters: SpecificCharacterSet (0008,0005) value '"
            << normCharset << "' not supported" << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(stream, message)
        status = makeOFCondition(OFM_dcmdata, EC_CODE_CannotSelectCharacterSet, OF_error, message.c_str());
    }
    if (!isValid)
        status = EC_InvalidCharacterEncoding;
    if (status.bad())
        count = 0;
    return status;
}


size_t DcmSpecificCharacterSet::countCharactersInUTF8String(const OFString &utf8String)
{
    // just call the appropriate function from the underlying class
    size_t count = 0;
    OFCharacterEncoding::countCharactersInUTF8String(utf8String, count);
    return count;
}


OFCondition DcmSpecificCharacterSet::compareStrings(const OFString &string1,
                                                    const OFString &charset1,
                                                    const OFString &string2,
                                                    const OFString &charset2,
                                                    OFBool &sameText,
                                                    const OFString &delimiters)
{
    sameText = OFFalse;
    OFString utf8String1, utf8String2;
    OFCondition status = convertStringToUTF8(string1, charset1, delimiters, utf8String1);
    if (status.good())
        status = convertStringToUTF8(string2, charset2, delimiters, utf8String2);
    if (status.good())
        sameText = (utf8String1 == utf8String2);
    else
    {
        // if the conversion failed, check whether comparing the given strings is also reliable
        const OFBool sameString = (string1 == string2);
        OFBool isReliable = OFFalse;
        if (!isCharacterSetKnown(string1, charset1) || !isCharacterSetKnown(string2, charset2))
            isReliable = sameString;
        else if (isSameCharacterSet(charset1, charset2))
            isReliable = sameString || (charset1.find('\\') == OFString_npos /* no code extensions */);
        if (isReliable)
        {
            sameText = sameString;
            status = EC_Normal;
        }
    }
    return status;
}
