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
 *  Purpose: test program for class DcmSpecificCharacterSet
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dcerror.h"
#include "dcmtk/dcmdata/dctypes.h"


OFTEST(dcmdata_selectCharacterSet)
{
    DcmSpecificCharacterSet converter;
    if (converter.isConversionAvailable())
    {
        // try to select all DICOM character sets without code extensions
        OFCHECK(converter.selectCharacterSet("").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 6  ").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 100").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 101").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 109").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 110").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 144").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 127").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 126").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 138").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 148").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 203").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 13 ").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 166").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 192").good());
        OFCHECK(converter.selectCharacterSet("  GB18030 ").good());
        OFCHECK(converter.selectCharacterSet("    GBK   ").good());
        // try to select all DICOM character sets with code extensions
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 6  ").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 100").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 101").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 109").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 110").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 144").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 127").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 126").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 138").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 148").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 203").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 13 ").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 166").good());
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
        // (only the [OF]ICONV library supports these character sets)
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 87 ").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 159").good());
#endif
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 149").good());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 58 ").good());
        // the following should fail
        OFCHECK(converter.selectCharacterSet("DCMTK").bad());
        OFCHECK(converter.selectCharacterSet(" \\ ").bad());
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 999").bad());
        OFCHECK(converter.selectCharacterSet("\\ISO_IR 100").bad());
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 87\\ISO 2022 IR 100").bad());
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 159\\ISO 2022 IR 100").bad());
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 149\\ISO 2022 IR 100").bad());
        // the following should work
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 6\\ISO 2022 IR 100").good());
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 126").good());
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 144\\ISO 2022 IR 138").good());
        // use a different destination character set than the default (UTF-8)
        OFCHECK(converter.selectCharacterSet("", "ISO_IR 100").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 6", "ISO_IR 100").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 192", " ISO_IR 100 ").good());
        OFCHECK(converter.selectCharacterSet("ISO_IR 192", "ISO 2022 IR 100\\ISO 2022 IR 126").bad());
    } else {
        // in case there is no conversion library, report a warning but do not fail
        OFTEST_LOG_SKIPPED("character set conversion");
    }
}

OFTEST(dcmdata_convertStringToUTF8)
{
    DcmSpecificCharacterSet converter;
    if (converter.isConversionAvailable())
    {
        OFString resultStr;
        // check whether string conversion from Latin-1 to UTF-8 works
        OFCHECK(converter.selectCharacterSet("ISO_IR 100").good());
        OFCHECK(converter.convertString("J\366rg", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\303\266rg");
        OFCHECK(converter.convertString("J\351r\364me", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\303\251r\303\264me");
        // check whether string conversion from UTF-8 to UTF-8 works :-)
        OFCHECK(converter.selectCharacterSet("ISO_IR 192").good());
        OFCHECK(converter.convertString("J\303\266rg", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\303\266rg");
        OFCHECK(converter.convertString("J\303\251r\303\264me", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\303\251r\303\264me");
        // the following should fail
        converter.clear();
        OFCHECK(converter.convertString("Some Text", resultStr).bad());
    } else {
        // in case there is no conversion library, report a warning but do not fail
        OFTEST_LOG_SKIPPED("character set conversion");
    }
}


OFTEST(dcmdata_convertMultiByteStringToUTF8)
{
    DcmSpecificCharacterSet converter;
    if (converter.isConversionAvailable())
    {
        OFString resultStr;
        // we need the PN delimiters for a standard conformant conversion
        const OFString delimiters("\\^=");
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
        // check whether string conversion from Japanese language to UTF-8 works
        // (only the [OF]ICONV library supports these character sets).
        // example taken from DICOM PS 3.5 Annex H.3.1
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 87").good());
        OFCHECK(converter.convertString("Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B=\033$B$d$^$@\033(B^\033$B$?$m$&\033(B", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Yamada^Tarou=\345\261\261\347\224\260^\345\244\252\351\203\216=\343\202\204\343\201\276\343\201\240^\343\201\237\343\202\215\343\201\206");
        // another example with a backslash-like byte in a multi-byte character
        OFCHECK(converter.convertString("Japanese=\x1b$BK\\\x1b(B", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Japanese=\xe6\x9c\xac");
        // example taken from DICOM PS 3.5 Annex H.3.2
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 13\\ISO 2022 IR 87").good());
        OFCHECK(converter.convertString("\324\317\300\336^\300\333\263=\033$B;3ED\033(J^\033$BB@O:\033(J=\033$B$d$^$@\033(J^\033$B$?$m$&\033(J", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "\357\276\224\357\276\217\357\276\200\357\276\236^\357\276\200\357\276\233\357\275\263=\345\261\261\347\224\260^\345\244\252\351\203\216=\343\202\204\343\201\276\343\201\240^\343\201\237\343\202\215\343\201\206");
#endif
        // check whether string conversion from Korean language to UTF-8 works.
        // example taken from DICOM PS 3.5 Annex I.2
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 149").good());
        OFCHECK(converter.convertString("Hong^Gildong=\033$)C\373\363^\033$)C\321\316\324\327=\033$)C\310\253^\033$)C\261\346\265\277", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Hong^Gildong=\346\264\252^\345\220\211\346\264\236=\355\231\215^\352\270\270\353\217\231");
        // modified example: check for 8-bit mode (using ASCII characters)
        OFCHECK(converter.convertString("Hong^Gildong=\033$)C\373\363^\033$)C\321\316ASCII\324\327=\033$)C\310\253^\033$)C\261\346\265\277", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Hong^Gildong=\346\264\252^\345\220\211ASCII\346\264\236=\355\231\215^\352\270\270\353\217\231");
        // check whether string conversion from Chinese language to UTF-8 works
        // example taken from DICOM PS 3.5 Annex J.3
        OFCHECK(converter.selectCharacterSet("GB18030").good());
        OFCHECK(converter.convertString("Wang^XiaoDong=\315\365^\320\241\266\253=", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Wang^XiaoDong=\347\216\213^\345\260\217\344\270\234=");
        // check whether a byte looking like a delimiter inside a multi-byte character is not handled as delimiter.
        // 0x5c is the byte for a backslash in single-byte encodings, but here part of two Kanji characters.
        OFCHECK(converter.convertString("Noriwa=\x81\x5c\x82\x5c", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Noriwa=\xe4\xb9\x97\xe4\xbf\x93");
        // check whether an error is reported if the last character is incomplete (1 byte is missing)
        OFCHECK(converter.convertString("Noriwa=\x81\x5c\x82", resultStr, delimiters).bad());
        // check whether string conversion from Chinese language to UTF-8 works.
        // example taken from DICOM PS 3.5 Annex K.2
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 58").good());
        OFCHECK(converter.convertString("Zhang^XiaoDong=\033\044\051\101\325\305\136\033\044\051\101\320\241\266\253=", resultStr, delimiters).good());
        OFCHECK_EQUAL(resultStr, "Zhang^XiaoDong=\345\274\240\136\345\260\217\344\270\234=");
        // check whether CR and LF are detected correctly
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 13").good());
        OFCHECK(converter.convertString("Japanese\r\033(J\324\317\300\336\nText", resultStr).good());
        OFCHECK_EQUAL(resultStr, "Japanese\015\357\276\224\357\276\217\357\276\200\357\276\236\012Text");
        // same with '\' (backslash), which is used for separating multiple values
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 13").good());
        OFCHECK(converter.convertString("Japanese\\\033(J\324\317\300\336\\Text", resultStr, "\\").good());
        OFCHECK_EQUAL(resultStr, "Japanese\\\357\276\224\357\276\217\357\276\200\357\276\236\\Text");
        // the following should fail (wrong character set)
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 166").good());
        OFCHECK(converter.convertString("Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B=\033$B$d$^$@\033(B^\033$B$?$m$&\033(B", resultStr, delimiters).bad());
    } else {
        // in case there is no conversion library, report a warning but do not fail
        OFTEST_LOG_SKIPPED("character set conversion");
    }
}


OFTEST(dcmdata_convertStringToLatin1AndASCII)
{
    DcmSpecificCharacterSet converter;
    if (converter.isConversionAvailable())
    {
        OFString resultStr;
        // check whether string conversion from UTF-8 to Latin-1 works
        OFCHECK(converter.selectCharacterSet("ISO_IR 192", "ISO_IR 100").good());
        OFCHECK(converter.convertString("J\303\266rg", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\366rg");
        OFCHECK(converter.convertString("J\303\251r\303\264me", resultStr).good());
        OFCHECK_EQUAL(resultStr, "J\351r\364me");
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_ICONV || DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
        // (only the [OF]ICONV library supports this character set)
        // the following should fail (cannot convert all characters)
        OFCHECK(converter.selectCharacterSet("\\ISO 2022 IR 87", "ISO_IR 100").good());
        OFCHECK(converter.convertString("Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B=\033$B$d$^$@\033(B^\033$B$?$m$&\033(B", resultStr).bad());
#endif
        OFCHECK(converter.selectCharacterSet("ISO_IR 100", "").good());
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence))
        {
            OFCHECK(converter.setConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence).good());
            OFCHECK(converter.convertString("J\366rg", resultStr).bad());
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::DiscardIllegalSequences))
        {
            OFCHECK(converter.setConversionFlags(OFCharacterEncoding::DiscardIllegalSequences).good());
            OFCHECK(converter.convertString("J\366rg", resultStr).good());
            OFCHECK_EQUAL(resultStr, "Jrg"); // discard mode removes characters that cannot be "translated"
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences))
        {
            OFCHECK(converter.setConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences).good());
            OFCHECK(converter.convertString("J\366rg", resultStr).good());
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
            OFCHECK_EQUAL(resultStr, "J?rg");
#else
            OFCHECK_EQUAL(resultStr, "J\"org");
#endif
        }
    } else {
        // in case there is no conversion library, report a warning but do not fail
        OFTEST_LOG_SKIPPED("character set conversion");
    }
}


OFTEST(dcmdata_containsNonASCIICharacters)
{
    // check for non-ASCII characters (does not require a conversion library)
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("", ""));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("Joerg", ""));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("Joerg", "ISO_IR 192"));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("Joerg", "ISO_IR 13"));
    // Latin-1 and UTF-8
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("J\366rg", ""));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("J\366rg", "ISO_IR 100"));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("J\303\266rg", "ISO_IR 192"));
    // Japanese characters encoded with 7-bit codes, i.e. there is only an escape character
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("\033$B;3ED\033(B", ""));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("\033$B;3ED\033(B", "\\ISO 2022 IR 87"));
    // backslash and tilde are different in JIS X 0201
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("C:\\temp", ""));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("~5", "ISO_IR 100"));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("~5", "\\ISO 2022 IR 87"));
    OFCHECK(!DcmSpecificCharacterSet::containsNonASCIICharacters("~5", "\\ISO 2022 IR 13"));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("C:\\temp", "ISO_IR 13"));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("~5", "ISO_IR 13 "));
    OFCHECK(DcmSpecificCharacterSet::containsNonASCIICharacters("~5", "ISO 2022 IR 13\\ISO 2022 IR 87"));
}


/* check whether the given character set is supported */
static void checkSupportOfCharacterSet(const OFString &charset)
{
    // the result should be the same as if the character set is really selected
    DcmSpecificCharacterSet converter;
    if (DcmSpecificCharacterSet::isSupportedCharacterSet(charset) != converter.selectCharacterSet(charset).good())
        OFCHECK_FAIL("Wrong result on whether character set '" << charset << "' is supported");
}


/* check the result of both methods for a given character set */
static void checkCharacterSet(const OFString &charset,
                              const OFBool isValid)
{
    if (DcmSpecificCharacterSet::isValidCharacterSet(charset) != isValid)
        OFCHECK_FAIL("Character set '" << charset << "' should be " << (isValid ? "valid" : "invalid"));
    checkSupportOfCharacterSet(charset);
}


OFTEST(dcmdata_isValidCharacterSet)
{
    // valid character sets without code extensions
    checkCharacterSet("", OFTrue);
    checkCharacterSet("ISO_IR 100", OFTrue);
    checkCharacterSet("ISO_IR 101", OFTrue);
    checkCharacterSet("ISO_IR 109", OFTrue);
    checkCharacterSet("ISO_IR 110", OFTrue);
    checkCharacterSet("ISO_IR 144", OFTrue);
    checkCharacterSet("ISO_IR 127", OFTrue);
    checkCharacterSet("ISO_IR 126", OFTrue);
    checkCharacterSet("ISO_IR 138", OFTrue);
    checkCharacterSet("ISO_IR 148", OFTrue);
    checkCharacterSet("ISO_IR 203", OFTrue);
    checkCharacterSet(" ISO_IR 13 ", OFTrue);
    checkCharacterSet("ISO_IR 166", OFTrue);
    checkCharacterSet("ISO_IR 192", OFTrue);
    checkCharacterSet("GB18030", OFTrue);
    checkCharacterSet("GBK", OFTrue);
    // valid character sets with code extensions
    checkCharacterSet("\\ISO 2022 IR 100", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 101", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 109", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 110", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 144", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 127", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 126", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 138", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 148", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 203", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 13", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 166", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 87", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 149", OFTrue);
    checkCharacterSet("\\ISO 2022 IR 58", OFTrue);
    checkCharacterSet("ISO 2022 IR 6\\ISO 2022 IR 149", OFTrue);
    checkCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 144", OFTrue);
    checkCharacterSet("ISO 2022 IR 13 \\ ISO 2022 IR 87\\ISO 2022 IR 159", OFTrue);
    // unknown defined terms
    checkCharacterSet("ISO_IR 6", OFFalse);
    checkCharacterSet("ISO_IR 999", OFFalse);
    checkCharacterSet("iso_ir 100", OFFalse);
    checkCharacterSet("ISO-8859-1", OFFalse);
    checkCharacterSet("\\ISO 2022 IR 999", OFFalse);
    // invalid combination of defined terms
    checkCharacterSet("ISO 2022 IR 100", OFFalse);
    checkCharacterSet("\\ISO_IR 100", OFFalse);
    checkCharacterSet("ISO_IR 100\\ISO 2022 IR 144", OFFalse);
    checkCharacterSet("ISO_IR 192\\ISO 2022 IR 87", OFFalse);
    checkCharacterSet("ISO 2022 IR 87\\ISO 2022 IR 6", OFFalse);
    checkCharacterSet("ISO 2022 IR 100\\", OFFalse);
    checkCharacterSet("\\\\ISO 2022 IR 87", OFFalse);
    // the same defined term is used more than once
    checkCharacterSet("\\ISO 2022 IR 6", OFFalse);
    checkCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 100", OFFalse);
}


OFTEST(dcmdata_isSupportedCharacterSet)
{
    const char *const terms[] =
    {
        // empty value, used for ASCII by some implementations, unknown value
        "", "ISO_IR 6", "ISO_IR 999",
        // defined terms without code extensions
        "ISO_IR 100", "ISO_IR 101", "ISO_IR 109", "ISO_IR 110", "ISO_IR 144",
        "ISO_IR 127", "ISO_IR 126", "ISO_IR 138", "ISO_IR 148", "ISO_IR 203",
        "ISO_IR 13",  "ISO_IR 166", "ISO_IR 192", "GB18030",    "GBK",
        // defined terms with code extensions
        "ISO 2022 IR 6",   "ISO 2022 IR 100", "ISO 2022 IR 101", "ISO 2022 IR 109",
        "ISO 2022 IR 110", "ISO 2022 IR 144", "ISO 2022 IR 127", "ISO 2022 IR 126",
        "ISO 2022 IR 138", "ISO 2022 IR 148", "ISO 2022 IR 203", "ISO 2022 IR 13",
        "ISO 2022 IR 166", "ISO 2022 IR 87",  "ISO 2022 IR 159", "ISO 2022 IR 149",
        "ISO 2022 IR 58"
    };
    const size_t numTerms = sizeof(terms) / sizeof(terms[0]);
    for (size_t i = 0; i < numTerms; ++i)
    {
        // check each term separately ...
        checkSupportOfCharacterSet(terms[i]);
        // ... and in combination with each other
        for (size_t j = 0; j < numTerms; ++j)
            checkSupportOfCharacterSet(OFString(terms[i]) + "\\" + terms[j]);
    }
}


// check both directions, since the order of the parameters should not make a difference
static void compareCharacterSets(const OFString &charset1,
                                 const OFString &charset2,
                                 const OFBool expected)
{
    if ((DcmSpecificCharacterSet::isSameCharacterSet(charset1, charset2) != expected) ||
        (DcmSpecificCharacterSet::isSameCharacterSet(charset2, charset1) != expected))
    {
        OFCHECK_FAIL("Character sets '" << charset1 << "' and '" << charset2 << "' should be " << (expected ? "the same" : "different"));
    }
}


OFTEST(dcmdata_isSameCharacterSet)
{
    // identical values
    compareCharacterSets("", "", OFTrue);
    compareCharacterSets("ISO_IR 100", "ISO_IR 100", OFTrue);
    compareCharacterSets("\\ISO 2022 IR 87", "\\ISO 2022 IR 87", OFTrue);
    compareCharacterSets("ISO_IR 999", "ISO_IR 999", OFTrue);
    // different notation but same meaning
    compareCharacterSets("", "ISO_IR 6", OFTrue);
    compareCharacterSets("", " ", OFTrue);
    compareCharacterSets("ISO_IR 13", " ISO_IR 13 ", OFTrue);
    compareCharacterSets("\\ISO 2022 IR 87", "ISO 2022 IR 6\\ISO 2022 IR 87", OFTrue);
    compareCharacterSets(" \\ISO 2022 IR 87 ", "ISO 2022 IR 6 \\ ISO 2022 IR 87", OFTrue);
    compareCharacterSets("\\ISO 2022 IR 87\\ISO 2022 IR 159", "ISO 2022 IR 6\\ISO 2022 IR 87\\ISO 2022 IR 159", OFTrue);
    // different meaning
    compareCharacterSets("", "ISO_IR 100", OFFalse);
    compareCharacterSets("", "ISO 2022 IR 6", OFFalse);
    compareCharacterSets("", "\\ISO 2022 IR 87", OFFalse);
    compareCharacterSets("ISO_IR 100", "ISO_IR 192", OFFalse);
    compareCharacterSets("ISO_IR 100", "iso_ir 100", OFFalse);
    compareCharacterSets("ISO_IR 100", "ISO 2022 IR 100", OFFalse);
    compareCharacterSets("\\ISO 2022 IR 87", "\\ISO 2022 IR 159", OFFalse);
    compareCharacterSets("\\ISO 2022 IR 87", "ISO 2022 IR 13\\ISO 2022 IR 87", OFFalse);
    compareCharacterSets("\\ISO 2022 IR 87", "\\ISO 2022 IR 87\\ISO 2022 IR 159", OFFalse);
    compareCharacterSets("\\ISO 2022 IR 87\\ISO 2022 IR 159", "\\ISO 2022 IR 159\\ISO 2022 IR 87", OFFalse);
}


// check both directions, since the order of the parameters should not make a difference
static void compareStrings(const OFString &string1,
                           const OFString &charset1,
                           const OFString &string2,
                           const OFString &charset2,
                           const OFBool canCompare,
                           const OFBool expected,
                           const OFString &delimiters = "")
{
    OFBool sameText1 = !expected;
    OFBool sameText2 = !expected;
    const OFCondition status1 = DcmSpecificCharacterSet::compareStrings(string1, charset1, string2, charset2, sameText1, delimiters);
    const OFCondition status2 = DcmSpecificCharacterSet::compareStrings(string2, charset2, string1, charset1, sameText2, delimiters);
    if ((status1.good() != canCompare) || (status2.good() != canCompare))
    {
        OFCHECK_FAIL("Strings '" << string1 << "' (" << charset1 << ") and '" << string2 << "' (" << charset2 << ") should "
            << (canCompare ? "" : "not ") << "be comparable: " << status1.text() << " / " << status2.text());
    }
    if ((sameText1 != expected) || (sameText2 != expected))
    {
        OFCHECK_FAIL("Strings '" << string1 << "' (" << charset1 << ") and '" << string2 << "' (" << charset2 << ") should "
            << (expected ? "" : "not ") << "be reported as the same text");
    }
}


OFTEST(dcmdata_compareStrings)
{
    const OFString kanji = "\033$B;3ED\033(B";
    const OFString kanji2 = "\033$B;3\033(B\033$BED\033(B";
    // ASCII characters only (the character set does not matter)
    compareStrings("", "", "", "ISO_IR 100", OFTrue, OFTrue);
    compareStrings("", "", "ABC", "", OFTrue, OFFalse);
    compareStrings("ABC", "", "ABC", "ISO_IR 192", OFTrue, OFTrue);
    compareStrings("ABC", "ISO_IR 100", "ABC", "\\ISO 2022 IR 87", OFTrue, OFTrue);
    compareStrings("ABC", "ISO_IR 999", "ABC", "ISO_IR 13", OFTrue, OFTrue);
    compareStrings("ABC", "ISO_IR 6", "abc", "ISO_IR 100", OFTrue, OFFalse);
    // same character set
    compareStrings("M\374ller", "ISO_IR 100", "M\374ller", "ISO_IR 100", OFTrue, OFTrue);
    compareStrings("M\374ller", "ISO_IR 100", "M\366ller", " ISO_IR 100 ", OFTrue, OFFalse);
    compareStrings("M\374ller", "ISO_IR 100", "Muller", "ISO_IR 100", OFTrue, OFFalse);
    compareStrings("M\303\274ller", "ISO_IR 192", "M\303\274ller", "ISO_IR 192", OFTrue, OFTrue);
    compareStrings(kanji, "\\ISO 2022 IR 87", kanji, "ISO 2022 IR 6\\ISO 2022 IR 87", OFTrue, OFTrue);
    // missing or invalid character set
    compareStrings("M\374ller", "", "M\374ller", "ISO_IR 100", OFTrue, OFTrue);
    compareStrings("M\374ller", "ISO_IR 6", "M\374ller", "ISO_IR 999", OFTrue, OFTrue);
    compareStrings("M\374ller", "", "M\366ller", "", OFFalse, OFFalse);
    compareStrings("M\374ller", "", "M\366ller", "ISO_IR 100", OFFalse, OFFalse);
    compareStrings("M\374ller", "ISO_IR 999", "M\303\274ller", "ISO_IR 192", OFFalse, OFFalse);
    compareStrings("M\374ller", "", "ABC", "", OFFalse, OFFalse);
    compareStrings(kanji, "", kanji, "\\ISO 2022 IR 87", OFTrue, OFTrue);
    compareStrings(kanji, "", kanji2, "\\ISO 2022 IR 87", OFFalse, OFFalse);
    // different character sets
    OFBool canConvert = DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100") && DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 101");
    compareStrings("M\374ller", "ISO_IR 100", "M\303\274ller", "ISO_IR 192", canConvert, canConvert);
    compareStrings("M\374ller", "ISO_IR 100", "M\303\266ller", "ISO_IR 192", canConvert, OFFalse);
    compareStrings("M\374ller", "ISO_IR 100", "M\374ller", "ISO_IR 101", canConvert, canConvert);
    compareStrings("M\343", "ISO_IR 100", "M\343", "ISO_IR 101", canConvert, OFFalse);
    compareStrings("ABC", "", "M\374ller", "ISO_IR 100", canConvert, OFFalse);
    // in "ISO_IR 13", the tilde is replaced by an overline
    canConvert = DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 13");
    compareStrings("A~B", "", "A~B", "ISO_IR 100", OFTrue, OFTrue);
    compareStrings("A~B", "ISO_IR 13", "A~B", "ISO_IR 13", OFTrue, OFTrue);
    compareStrings("A~B", "", "A~B", "ISO_IR 13", canConvert, OFFalse);
    // delimiters cause a switch back to the default character set (e.g. in person names)
    canConvert = DcmSpecificCharacterSet::isSupportedCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 149");
    compareStrings("\033$)C\310\253^\374\344", "ISO 2022 IR 100\\ISO 2022 IR 149", "\355\231\215^\303\274\303\244", "ISO_IR 192", canConvert, canConvert, "\\^=");
    compareStrings("\033$)C\310\253^\374\344", "ISO 2022 IR 100\\ISO 2022 IR 149", "\355\231\215^\303\274\303\244", "ISO_IR 192", canConvert, OFFalse);
    // with code extensions, the same text can be encoded differently
    canConvert = DcmSpecificCharacterSet::isSupportedCharacterSet("\\ISO 2022 IR 87");
    compareStrings(kanji, "\\ISO 2022 IR 87", kanji2, "\\ISO 2022 IR 87", canConvert, canConvert);
    compareStrings(kanji, "\\ISO 2022 IR 87", "\345\261\261\347\224\260", "ISO_IR 192", canConvert, canConvert);
}


static void countCharacters(const OFString &value,
                            const OFString &charset,
                            const OFCondition &expectedStatus,
                            const size_t expectedCount,
                            const OFString &delimiters = "")
{
    size_t count = 999;
    const OFCondition status = DcmSpecificCharacterSet::countCharactersInString(value, charset, count, delimiters);
    if ((status != expectedStatus) || (count != expectedCount))
    {
        OFCHECK_FAIL("Number of characters in '" << value << "' (" << charset << ") should be " << expectedCount << " (" << expectedStatus.text()
            << ") but is " << count << " (" << status.text() << ")");
    }
}


OFTEST(dcmdata_countCharactersInString)
{
    // ASCII characters only (the character set does not matter)
    countCharacters("", "", EC_Normal, 0);
    countCharacters("ABC", "", EC_Normal, 3);
    countCharacters("ABC", "ISO_IR 6", EC_Normal, 3);
    countCharacters("ABC", "ISO_IR 999", EC_Normal, 3);
    countCharacters("ABC\\DEF\r\n", "\\ISO 2022 IR 87", EC_Normal, 9);
    // single-byte character sets
    countCharacters("M\374ller", " ISO_IR 100 ", EC_Normal, 6);
    countCharacters("\324\317\300\336^\300\333\263", "ISO_IR 13", EC_Normal, 8);
    countCharacters("M\033-A\374ller", "ISO_IR 100", EC_InvalidCharacterEncoding, 0);
    // UTF-8 with 1 to 4 bytes per character
    countCharacters("M\303\274ller", "ISO_IR 192", EC_Normal, 6);
    countCharacters("A\303\274\345\261\261\360\240\200\213", "ISO_IR 192", EC_Normal, 4);
    countCharacters("M\374ller", "ISO_IR 192", EC_InvalidCharacterEncoding, 0);
    // Chinese with 1, 2 and 4 bytes per character (the second byte might look like ASCII)
    countCharacters("Wang^XiaoDong=\315\365^\320\241\266\253=", "GB18030", EC_Normal, 19);
    countCharacters("Wang^XiaoDong=\315\365^\320\241\266\253=", "GBK", EC_Normal, 19);
    countCharacters("\201\134A", "GBK", EC_Normal, 2);
    countCharacters("A\201\060\201\060B", "GB18030", EC_Normal, 3);
    countCharacters("A\201\060\201\060B", "GBK", EC_InvalidCharacterEncoding, 0);
    countCharacters("A\201\060\201", "GB18030", EC_InvalidCharacterEncoding, 0);
    countCharacters("A\315", "GB18030", EC_InvalidCharacterEncoding, 0);
    // Japanese with code extensions (examples from DICOM PS 3.5 Annex H)
    countCharacters("Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B=\033$B$d$^$@\033(B^\033$B$?$m$&\033(B", "\\ISO 2022 IR 87", EC_Normal, 26);
    countCharacters("\324\317\300\336^\300\333\263=\033$B;3ED\033(J^\033$BB@O:\033(J=\033$B$d$^$@\033(J^\033$B$?$m$&\033(J", "ISO 2022 IR 13\\ISO 2022 IR 87", EC_Normal, 22);
    countCharacters("\033$(D\"0\033(B\033$B;3\033(B", "\\ISO 2022 IR 87\\ISO 2022 IR 159", EC_Normal, 2);
    // Korean with code extensions (example from DICOM PS 3.5 Annex I)
    countCharacters("Hong^Gildong=\033$)C\373\363^\033$)C\321\316\324\327=\033$)C\310\253^\033$)C\261\346\265\277", "\\ISO 2022 IR 149", EC_Normal, 22);
    countCharacters("\033$)C\310\253 A\r\n\033$)C\261\346", "\\ISO 2022 IR 149", EC_Normal, 6);
    countCharacters("\033$)C\310\253 A\r\n\261\346", "\\ISO 2022 IR 149", EC_InvalidCharacterEncoding, 0);
    // other character sets with code extensions
    countCharacters("\033$)A\265\332A\322\273", "\\ISO 2022 IR 58", EC_Normal, 3);
    countCharacters("M\374ller \033-F\304\351\357", "ISO 2022 IR 100\\ISO 2022 IR 126", EC_Normal, 10);
    // delimiters cause a switch back to the default character set
    countCharacters("\033$)C\310\253^\374\344", "ISO 2022 IR 100\\ISO 2022 IR 149", EC_Normal, 4, "\\^=");
    countCharacters("\033$)C\310\253^\261\346", "\\ISO 2022 IR 149", EC_InvalidCharacterEncoding, 0, "\\^=");
    countCharacters("\033$B;^\033(B^A", "\\ISO 2022 IR 87", EC_Normal, 3, "\\^=");
    // invalid use of code extensions
    countCharacters("M\374ller", "\\ISO 2022 IR 100", EC_InvalidCharacterEncoding, 0);
    countCharacters("\033$B;3E", "\\ISO 2022 IR 87", EC_InvalidCharacterEncoding, 0);
    countCharacters("\033$B;\304", "\\ISO 2022 IR 87", EC_InvalidCharacterEncoding, 0);
    countCharacters("ABC\033$", "\\ISO 2022 IR 87", EC_InvalidCharacterEncoding, 0);
    countCharacters("ABC\033", "\\ISO 2022 IR 87", EC_InvalidCharacterEncoding, 0);
    countCharacters("ABC\033XY", "\\ISO 2022 IR 87", EC_InvalidCharacterEncoding, 0);
    // missing or unknown character set
    countCharacters("M\374ller", "", EC_InvalidCharacter, 0);
    size_t count = 999;
    OFCHECK(DcmSpecificCharacterSet::countCharactersInString("M\374ller", "ISO_IR 999", count).bad());
    OFCHECK(DcmSpecificCharacterSet::countCharactersInString("M\374ller", "ISO_IR 100\\ISO 2022 IR 87", count).bad());
    OFCHECK_EQUAL(count, 0);
}


OFTEST(dcmdata_convertStringWithCodeExtensions)
{
    DcmSpecificCharacterSet converter;
    if (converter.isConversionAvailable())
    {
        OFString resultStr;
        // odd number of ASCII characters after switching to a Chinese character set
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 58").good());
        OFCHECK(converter.convertString("\033$)A\315\365A\033-A\374", resultStr).good());
        OFCHECK_EQUAL(resultStr, "\347\216\213A\303\274");
        OFCHECK(converter.convertString("\033$)A\315\365A\\\374\344", resultStr, "\\").good());
        OFCHECK_EQUAL(resultStr, "\347\216\213A\\\303\274\303\244");
        // same with a Korean character set
        OFCHECK(converter.selectCharacterSet("ISO 2022 IR 100\\ISO 2022 IR 149").good());
        OFCHECK(converter.convertString("\033$)C\310\253A\033-A\374", resultStr).good());
        OFCHECK_EQUAL(resultStr, "\355\231\215A\303\274");
        // single-byte character between a delimiter and the next escape sequence
        OFCHECK(converter.convertString("\033$)C\310\253\r\374\033$)C\310\253", resultStr).good());
        OFCHECK_EQUAL(resultStr, "\355\231\215\r\303\274\355\231\215");
        // incomplete escape sequence at the end of the string
        OFCHECK(converter.convertString("ABC\033", resultStr).bad());
        OFCHECK(converter.convertString("ABC\033$", resultStr).bad());
        OFCHECK(converter.convertString("ABC\033$)", resultStr).bad());
    } else {
        // in case there is no conversion library, report a warning but do not fail
        OFTEST_LOG_SKIPPED("character set conversion");
    }
}
