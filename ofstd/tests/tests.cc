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
 *  Author:  Uli Schlachter
 *
 *  Purpose: main test program
 *
 */

#include "dcmtk/config/osconfig.h"

#define OFTEST_OFSTD_ONLY

#ifdef _WIN32
#define OFTEST_INCLUDE_IPC_OPTION
#endif

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofxml.h"

OFTEST_REGISTER(ofstd_OFCharacterEncoding_selectEncoding);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_convertString);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_convertLongString);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_conversionFlags);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_conversionFlagsReverseOrder);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_countCharactersInUTF8String);
OFTEST_REGISTER_IF(WINDOWS, ofstd_OFCharacterEncoding_wideCharStringUTF8);
OFTEST_REGISTER_IF(WINDOWS, ofstd_OFCharacterEncoding_wideCharStringLatin1);
OFTEST_REGISTER(ofstd_OFCharacterEncoding_isValidUTF8String);
OFTEST_REGISTER(ofstd_OFDate);
OFTEST_REGISTER(ofstd_OFDate_getDayOfWeek);
OFTEST_REGISTER(ofstd_OFDate_getDayOfYear);
OFTEST_REGISTER(ofstd_OFDate_getDaysInMonth);
OFTEST_REGISTER(ofstd_OFDate_getISOFormattedDateWithFlags);
OFTEST_REGISTER(ofstd_OFDate_isDateValid);
OFTEST_REGISTER(ofstd_OFDate_isLeapYear);
OFTEST_REGISTER(ofstd_OFDate_setISOFormattedDate);
OFTEST_REGISTER(ofstd_OFDateTime);
OFTEST_REGISTER(ofstd_OFDateTime_comparisonOperators);
OFTEST_REGISTER(ofstd_OFDateTime_getDateTimeInTimeZone);
OFTEST_REGISTER(ofstd_OFDateTime_getISOFormattedDateTime);
OFTEST_REGISTER(ofstd_OFDateTime_getISOFormattedDateTimeWithFlags);
OFTEST_REGISTER(ofstd_OFDateTime_getSecondsSinceUnixEpoch);
OFTEST_REGISTER(ofstd_OFDateTime_isDateTimeValid);
OFTEST_REGISTER(ofstd_OFDateTime_setSecondsSinceUnixEpoch);
OFTEST_REGISTER(ofstd_OFDateTime_setISOFormattedDateTime);
OFTEST_REGISTER(ofstd_OFList_insertAndRemove);
OFTEST_REGISTER(ofstd_OFList_iterate);
OFTEST_REGISTER(ofstd_OFList_splice);
OFTEST_REGISTER(ofstd_OFMap);
OFTEST_REGISTER(ofstd_OFOrderedSet);
OFTEST_REGISTER(ofstd_OFStack);
OFTEST_REGISTER(ofstd_OFStandard_isReadWriteable);
OFTEST_REGISTER(ofstd_OFStandard_dirExists);
OFTEST_REGISTER(ofstd_OFStandard_searchDirectoryRecursively);
OFTEST_REGISTER(ofstd_OFStandard_getFileSize);
OFTEST_REGISTER(ofstd_OFStandard_createDirectory);
OFTEST_REGISTER(ofstd_OFStandard_deleteDirectory);
OFTEST_REGISTER(ofstd_OFStandard_appendFilenameExtension);
OFTEST_REGISTER(ofstd_OFStandard_removeRootDirFromPathname);
OFTEST_REGISTER(ofstd_OFStandard_sanitizeAETitle);
OFTEST_REGISTER(ofstd_OFStandard_sanitizeFilename);
OFTEST_REGISTER(ofstd_OFStandard_stringToNumber);
OFTEST_REGISTER(ofstd_OFFile);
OFTEST_REGISTER(ofstd_OFFilename);
OFTEST_REGISTER(ofstd_OFString_compare);
OFTEST_REGISTER(ofstd_OFString_concatenate);
OFTEST_REGISTER(ofstd_OFString_constructor);
OFTEST_REGISTER(ofstd_OFString_conversion);
OFTEST_REGISTER(ofstd_OFString_copy);
OFTEST_REGISTER(ofstd_OFString_identity_sameString);
OFTEST_REGISTER(ofstd_OFString_identity_differentStrings);
OFTEST_REGISTER(ofstd_OFString_identity_concatenatedStrings);
OFTEST_REGISTER(ofstd_OFString_reserve);
OFTEST_REGISTER(ofstd_OFString_substr);
OFTEST_REGISTER(ofstd_OFTime);
OFTEST_REGISTER(ofstd_OFTime_getCoordinatedUniversalTime);
OFTEST_REGISTER(ofstd_OFTime_getISOFormattedTime);
OFTEST_REGISTER(ofstd_OFTime_getISOFormattedTimeWithFlags);
OFTEST_REGISTER(ofstd_OFTime_getISOFormattedTimeZone);
OFTEST_REGISTER(ofstd_OFTime_getTimeInTimeZone);
OFTEST_REGISTER(ofstd_OFTime_getTimeZone);
OFTEST_REGISTER(ofstd_OFTime_isLeapSecond);
OFTEST_REGISTER(ofstd_OFTime_isTimeZoneUnusual);
OFTEST_REGISTER(ofstd_OFTime_isTimeZoneValid);
OFTEST_REGISTER(ofstd_OFTime_setISOFormattedTime);
OFTEST_REGISTER(ofstd_OFTime_setISOFormattedTimeZone);
OFTEST_REGISTER(ofstd_OFTime_setSecond);
OFTEST_REGISTER(ofstd_OFTime_setTimeZone);
OFTEST_REGISTER(ofstd_OFTime_setTimeInSeconds);
OFTEST_REGISTER(ofstd_OFTimer);
OFTEST_REGISTER(ofstd_OFUUID_equalities);
OFTEST_REGISTER(ofstd_OFUUID_inequalities);
OFTEST_REGISTER(ofstd_OFUUID_notation_integer);
OFTEST_REGISTER(ofstd_OFUUID_notation_canonical);
OFTEST_REGISTER(ofstd_OFUUID_notation_oid);
OFTEST_REGISTER(ofstd_OFUUID_notation_urn);
OFTEST_REGISTER(ofstd_OFUUID_variant);
OFTEST_REGISTER(ofstd_OFUUID_version);
OFTEST_REGISTER(ofstd_OFUUID_monotonicity);
OFTEST_REGISTER(ofstd_OFUUID_timestamp);
OFTEST_REGISTER(ofstd_OFUUID_threads);
OFTEST_REGISTER(ofstd_OFUnorderedSet);
OFTEST_REGISTER(ofstd_OFVector);
OFTEST_REGISTER(ofstd_atof);
OFTEST_REGISTER(ofstd_base64_shortData);
OFTEST_REGISTER(ofstd_base64_withLineBreaks);
OFTEST_REGISTER(ofstd_base64_decodeInvalidCharacters);
OFTEST_REGISTER(ofstd_ftoa);
OFTEST_REGISTER(ofstd_markup_XML_LFandCR);
OFTEST_REGISTER(ofstd_markup_XML_CRLF);
OFTEST_REGISTER(ofstd_markup_HTML_LFCR);
OFTEST_REGISTER(ofstd_markup_XHTML_CRLF);
OFTEST_REGISTER(ofstd_markup_HTML32_nullByte);
OFTEST_REGISTER(ofstd_markup_XML_nullByte);
OFTEST_REGISTER(ofstd_testPaths_normalizeAndCombine);
OFTEST_REGISTER(ofstd_testPaths_getDirNameAndFilename);
OFTEST_REGISTER(ofstd_testPaths_sameObject);
OFTEST_REGISTER_IF(WINDOWS, ofstd_testPaths_wideChars);
OFTEST_REGISTER(ofstd_thread);
#ifndef _XMLWIDECHAR
OFTEST_REGISTER(ofstd_xmlParser);
OFTEST_REGISTER(ofstd_xmlWriter);
#endif
OFTEST_REGISTER(ofstd_memory);
OFTEST_REGISTER(ofstd_optional);
OFTEST_REGISTER(ofstd_tuple);
OFTEST_REGISTER(ofstd_limits);
OFTEST_REGISTER(ofstd_OFCommandLine_integerRange);
OFTEST_REGISTER(ofstd_safeSubtractAddMult);
OFTEST_REGISTER(ofstd_variant);
OFTEST_REGISTER(ofstd_error);
OFTEST_REGISTER(ofstd_filesystem);
OFTEST_REGISTER(ofstd_snprintf);
OFTEST_REGISTER(ofstd_OFStringUtil_replace_all);
OFTEST_REGISTER(ofstd_gethostnamebyaddress);
OFTEST_REGISTER(ofstd_ipc);
OFTEST_REGISTER(ofstd_std_algorithm);
OFTEST_REGISTER(ofstd_std_limits);
OFTEST_REGISTER(ofstd_std_list);
OFTEST_REGISTER(ofstd_std_map);
OFTEST_REGISTER(ofstd_std_memory);
OFTEST_REGISTER(ofstd_std_stack);
OFTEST_REGISTER(ofstd_std_string);
OFTEST_REGISTER(ofstd_std_system_error);
OFTEST_REGISTER(ofstd_std_tuple);
OFTEST_REGISTER(ofstd_std_vector);

OFTEST_MAIN("ofstd")
