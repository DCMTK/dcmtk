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
 *  Module:  ofstd
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for OFCharacterEncoding
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofchrenc.h"


#define checkConversionFlags(flags)\
    if (OFCharacterEncoding::supportsConversionFlags(flags))\
    {\
        OFCHECK(charEnc.setConversionFlags(flags).good());\
        OFCHECK_EQUAL(charEnc.getConversionFlags(), flags);\
    }


OFTEST(ofstd_OFCharacterEncoding_selectEncoding)
{
    // the returned string should never be empty
    OFCHECK(!OFCharacterEncoding::getLibraryVersionString().empty());
    // check whether character set conversion support is available
    if (OFCharacterEncoding::isLibraryAvailable())
    {
        OFCharacterEncoding charEnc;
        OFString resultStr;
        // first, do some basic validity checks
        OFCHECK(charEnc.selectEncoding("ASCII", "UTF-8").good());
        OFCHECK(charEnc.convertString("Simple Text", resultStr).good());
        OFCHECK_EQUAL(resultStr, "Simple Text");
        OFCHECK(charEnc.convertString("", resultStr, OFFalse /*clear*/).good());
        OFCHECK_EQUAL(resultStr, "Simple Text");
        OFCHECK(charEnc.convertString(NULL, 1, resultStr).good());
        OFCHECK(resultStr.empty());
        OFCHECK(charEnc.convertString("", 0, resultStr).good());
        OFCHECK(resultStr.empty());
        OFCHECK(charEnc.convertString(" ", 0, resultStr).good());
        OFCHECK(resultStr.empty());
        // check string with embedded NULL byte
        OFCHECK(charEnc.convertString(" \0 ", 3, resultStr).good());
        OFCHECK_EQUAL(resultStr, OFString(" \0 ", 3));
        OFCHECK(charEnc.selectEncoding("ASCII", "DCMTK").bad());
        OFCHECK(charEnc.selectEncoding("DCMTK", "ASCII").bad());
#if DCMTK_ENABLE_CHARSET_CONVERSION != DCMTK_CHARSET_CONVERSION_OFICONV
        // some implementations of iconv_open() in the C standard library do
        // not understand the "" argument
        if (OFCharacterEncoding::hasDefaultEncoding())
        {
            OFCHECK(charEnc.selectEncoding("", "ASCII").good());
            OFCHECK(charEnc.selectEncoding("ASCII", "").good());
            OFCHECK(charEnc.selectEncoding("ASCII", charEnc.getLocaleEncoding()).good());
        }
        else
#endif
        {
            OFCHECK(charEnc.selectEncoding("ASCII", "UTF-8").good());
        }
        checkConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence);
#if DCMTK_ENABLE_CHARSET_CONVERSION != DCMTK_CHARSET_CONVERSION_OFICONV
        // in oficonv, OFCharacterEncoding::DiscardIllegalSequences and
        // OFCharacterEncoding::TransliterateIllegalSequences | OFCharacterEncoding::DiscardIllegalSequences
        // is the same and cannot be distinguished in the getConversionFlags() result.
        checkConversionFlags(OFCharacterEncoding::DiscardIllegalSequences);
#endif
        checkConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences);
        checkConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences
                             | OFCharacterEncoding::DiscardIllegalSequences);
        charEnc.clear();
        OFCHECK(charEnc.convertString("Simple Text", resultStr).bad());
    } else
        OFTEST_LOG_PARTIALLY_SKIPPED("character set conversion");
}


OFTEST(ofstd_OFCharacterEncoding_convertString)
{
    if (OFCharacterEncoding::isLibraryAvailable())
    {
        OFCharacterEncoding charEnc;
        OFString resultStr1, resultStr2;
        // then do some real conversions
        OFCHECK(charEnc.selectEncoding("ISO-8859-1", "UTF-8").good());
        OFCHECK(charEnc.convertString("J\366rg", resultStr1).good());
        OFCHECK_EQUAL(resultStr1, "J\303\266rg");
        OFCHECK_EQUAL(resultStr1.length(), 5);
        OFCHECK(charEnc.convertString("J\351r\364me", resultStr2).good());
        OFCHECK_EQUAL(resultStr2, "J\303\251r\303\264me");
        OFCHECK_EQUAL(resultStr2.length(), 8);
        // and convert back to the original encoding
        OFString resultStr3, resultStr4;
        OFCHECK(charEnc.selectEncoding("UTF-8", "ISO-8859-1").good());
        OFCHECK(charEnc.convertString(resultStr1, resultStr3).good());
        OFCHECK_EQUAL(resultStr3, "J\366rg");
        OFCHECK(charEnc.convertString(resultStr2, resultStr4).good());
        OFCHECK_EQUAL(resultStr4, "J\351r\364me");
    } else
        OFTEST_LOG_SKIPPED("character set conversion");
}


OFTEST(ofstd_OFCharacterEncoding_convertLongString)
{
    if (OFCharacterEncoding::isLibraryAvailable())
    {
        // create a huge string with valid ISO 8859-1 characters (code #32 to #255)
        char hugeStr[4096];
        for (size_t i = 0; i < sizeof(hugeStr); i++)
            hugeStr[i] = OFstatic_cast(char, 32 + (i % 224));
        // then convert it to UTF-8 (and check whether the internal buffering works)
        OFCharacterEncoding charEnc;
        OFString resultStr;
        OFCHECK(charEnc.selectEncoding("ISO-8859-1", "UTF-8").good());
        OFCHECK(charEnc.convertString(OFString(hugeStr, sizeof(hugeStr)), resultStr).good());
        OFCHECK_EQUAL(resultStr.length(), 6400);
    } else
        OFTEST_LOG_SKIPPED("character set conversion");
}


OFTEST(ofstd_OFCharacterEncoding_conversionFlags)
{
    if (OFCharacterEncoding::isLibraryAvailable())
    {
        OFCharacterEncoding charEnc;
        OFCHECK(charEnc.selectEncoding("ISO-8859-1", "ASCII").good());
        OFString resultStr;
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).bad());
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::DiscardIllegalSequences))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::DiscardIllegalSequences).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).good());
            OFCHECK_EQUAL(resultStr, "Jrg");
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).good());

#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
            OFCHECK_EQUAL(resultStr, "J?rg");
#else
            OFCHECK_EQUAL(resultStr, "J\"org");
#endif
        }
    } else
        OFTEST_LOG_SKIPPED("character set conversion");
}


OFTEST(ofstd_OFCharacterEncoding_conversionFlagsReverseOrder)
{
    if (OFCharacterEncoding::isLibraryAvailable())
    {
        OFCharacterEncoding charEnc;
        OFCHECK(charEnc.selectEncoding("ISO-8859-1", "ASCII").good());
        OFString resultStr;
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::TransliterateIllegalSequences).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).good());
#if DCMTK_ENABLE_CHARSET_CONVERSION == DCMTK_CHARSET_CONVERSION_OFICONV
            OFCHECK_EQUAL(resultStr, "J?rg");
#else
            OFCHECK_EQUAL(resultStr, "J\"org");
#endif
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::DiscardIllegalSequences))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::DiscardIllegalSequences).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).good());
            OFCHECK_EQUAL(resultStr, "Jrg");
        }
        if (OFCharacterEncoding::supportsConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence))
        {
            OFCHECK(charEnc.setConversionFlags(OFCharacterEncoding::AbortTranscodingOnIllegalSequence).good());
            OFCHECK(charEnc.convertString("J\366rg", resultStr).bad());
        }
    } else
        OFTEST_LOG_SKIPPED("character set conversion");
}


OFTEST(ofstd_OFCharacterEncoding_countCharactersInUTF8String)
{
    // counting characters does not require an underlying library
    size_t count = 999;
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("", count).good());
    OFCHECK_EQUAL(count, 0);
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("Joerg", count).good());
    OFCHECK_EQUAL(count, 5);
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("J\303\266rg", count).good());
    OFCHECK_EQUAL(count, 4);
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("J\303\251r\303\264me", count).good());
    OFCHECK_EQUAL(count, 6);
    // characters with 1 to 4 bytes
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("A\303\274\345\261\261\360\240\200\213", count).good());
    OFCHECK_EQUAL(count, 4);
    // incomplete character and other encoding (ISO 8859-1)
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("A\345\261", count) == EC_InvalidCharacterEncoding);
    OFCHECK_EQUAL(count, 0);
    OFCHECK(OFCharacterEncoding::countCharactersInUTF8String("J\366rg", count) == EC_InvalidCharacterEncoding);
    OFCHECK_EQUAL(count, 0);
}


OFTEST(ofstd_OFCharacterEncoding_wideCharStringUTF8)
{
#ifdef _WIN32
    OFString resultStr;
    wchar_t *resultPtr;
    size_t resultLen;
    /* check Windows-specific conversion from UTF-8 */
    OFCHECK(OFCharacterEncoding::convertToWideCharString(NULL, 1, resultPtr, resultLen).good());
    OFCHECK_EQUAL(resultLen, 0);
    delete[] resultPtr;
    OFCHECK(OFCharacterEncoding::convertToWideCharString("", 0, resultPtr, resultLen).good());
    OFCHECK_EQUAL(resultLen, 0);
    delete[] resultPtr;
    OFCHECK(OFCharacterEncoding::convertToWideCharString(OFString(""), resultPtr, resultLen).good());
    OFCHECK_EQUAL(resultLen, 0);
    delete[] resultPtr;
    OFCHECK(OFCharacterEncoding::convertToWideCharString(OFString("J\303\266rg"), resultPtr, resultLen).good());
    OFCHECK_EQUAL(resultLen, 4);
    if (resultPtr != NULL)
        OFCHECK(wcscmp(resultPtr, L"J\x00f6rg") == 0);
    delete[] resultPtr;
    // check string with embedded NULL byte
    OFCHECK(OFCharacterEncoding::convertToWideCharString(OFString("Te\0st", 5), resultPtr, resultLen).good());
    OFCHECK_EQUAL(resultLen, 5);
    /* check Windows-specific conversion to UTF-8 */
    OFCHECK(OFCharacterEncoding::convertFromWideCharString(NULL, 1, resultStr).good());
    OFCHECK(OFCharacterEncoding::convertFromWideCharString(L"", 0, resultStr).good());
    OFCHECK(OFCharacterEncoding::convertFromWideCharString(L"J\x00f6rg", 4, resultStr).good());
    OFCHECK_EQUAL(resultStr, "J\303\266rg");
    // check string with embedded NULL character
    OFCHECK(OFCharacterEncoding::convertFromWideCharString(L"Te\0st", 5, resultStr).good());
    OFCHECK_EQUAL(resultStr, OFString("Te\0st", 5));
#endif
}


OFTEST(ofstd_OFCharacterEncoding_wideCharStringLatin1)
{
#ifdef _WIN32
    OFString resultStr;
    wchar_t *resultPtr;
    size_t resultLen;
    /* check Windows-specific conversion from Latin-1 */
    OFCHECK(OFCharacterEncoding::convertToWideCharString(OFString("J\366rg"), resultPtr, resultLen,
        OFCharacterEncoding::CPC_Latin1).good());
    OFCHECK_EQUAL(resultLen, 4);
    if (resultPtr != NULL)
        OFCHECK(wcscmp(resultPtr, L"J\x00f6rg") == 0);
    delete[] resultPtr;
    /* check Windows-specific conversion to Latin-1 */
    OFCHECK(OFCharacterEncoding::convertFromWideCharString(L"J\x00f6rg", 4, resultStr,
        OFCharacterEncoding::CPC_Latin1).good());
    OFCHECK_EQUAL(resultStr, "J\366rg");
#endif
}


OFTEST(ofstd_OFCharacterEncoding_isValidUTF8String)
{
    // valid UTF-8 strings, including the limits for each number of bytes
    OFCHECK(OFCharacterEncoding::isValidUTF8String(""));
    OFCHECK(OFCharacterEncoding::isValidUTF8String("Simple Text"));
    OFCHECK(OFCharacterEncoding::isValidUTF8String(OFString(" \0 ", 3)));
    OFCHECK(OFCharacterEncoding::isValidUTF8String("J\303\266rg"));
    OFCHECK(OFCharacterEncoding::isValidUTF8String("\302\200\337\277"));
    OFCHECK(OFCharacterEncoding::isValidUTF8String("\340\240\200\355\237\277\356\200\200\357\277\277"));
    OFCHECK(OFCharacterEncoding::isValidUTF8String("\360\220\200\200\364\217\277\277"));
    // other encoding (ISO 8859-1)
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("J\366rg"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("Andr\351"));
    // unexpected or missing continuation bytes
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\200"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\303"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\342\202"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\342\202 "));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\360\237\230"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\303\266\266"));
    // overlong encodings
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\300\200"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\301\277"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\340\237\277"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\360\217\277\277"));
    // surrogates (U+D800 to U+DFFF)
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\355\240\200"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\355\277\277"));
    // code points above U+10FFFF and invalid bytes
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\364\220\200\200"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\365\200\200\200"));
    OFCHECK(!OFCharacterEncoding::isValidUTF8String("\377"));
}
