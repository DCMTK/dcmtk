/*
 *
 *  Copyright (C) 2002-2026, OFFIS e.V.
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
 *  Purpose: test program for classes DcmDate, DcmTime and DcmDateTime
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofdiag.h"
#include "dcmtk/dcmdata/dcvrda.h"
#include "dcmtk/dcmdata/dcvrtm.h"
#include "dcmtk/dcmdata/dcvrdt.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */

#define CHECK_EQUAL(string) do { \
    strstream << OFStringStream_ends; \
    OFSTRINGSTREAM_GETOFSTRING(strstream, res); \
    OFCHECK_EQUAL(res, string); \
    strstream.clear(); \
    strstream.str(""); \
} while (0)
#define CHECK_STREAM_EQUAL(val, string) do { \
    strstream << val; \
    CHECK_EQUAL(string); \
    strstream.clear(); \
    strstream.str(""); \
} while(0)

OFTEST(dcmdata_dateTime)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    double timeZone;
    OFDate dateVal;
    OFTime timeVal;
    OFDateTime dateTime;
    OFString string;
    DcmDate dcmDate(DCM_StudyDate);
    DcmTime dcmTime(DCM_StudyTime);
    DcmDateTime dcmDateTime(DCM_DateTime);
    OFOStringStream strstream;

    OFDate curDateVal(2011, 5, 9);
    OFTime curTimeVal(10, 35, 20);
    OFDateTime curDateTimeVal(curDateVal, curTimeVal);

    dcmDate.setOFDate(curDateVal);
    dcmDate.print(strstream);
    CHECK_EQUAL("(0008,0020) DA [20110509]                               #   8, 1 StudyDate\n");
    OFCHECK(dcmDate.getOFDate(dateVal).good());
    OFCHECK_EQUAL(dateVal, curDateVal);

    dcmTime.setOFTime(curTimeVal);
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [103520]                                 #   6, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    OFCHECK_EQUAL(timeVal, curTimeVal);

    dcmDateTime.setOFDateTime(curDateTimeVal);
    dcmDateTime.print(strstream);
    CHECK_EQUAL("(0040,a120) DT [20110509103520]                         #  14, 1 DateTime\n");
    OFCHECK(dcmDateTime.getOFDateTime(dateTime).good());
    OFCHECK_EQUAL(dateTime, curDateTimeVal);
    OFCHECK(dateTime.getISOFormattedDateTime(string, IFF_showSeconds | IFF_showFraction | IFF_basicFormat | IFF_omitDateTimeSeparator));
    OFCHECK_EQUAL(string, "20110509103520");

    dcmTime.putString("12");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [12]                                     #   2, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    CHECK_STREAM_EQUAL(timeVal, "12:00");

    dcmTime.putString("1203");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [1203]                                   #   4, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    CHECK_STREAM_EQUAL(timeVal, "12:03");
    OFCHECK(timeVal.getISOFormattedTime(string, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_createMissingPart));
    OFCHECK_EQUAL(string, "12:03:00.000000");

    dcmTime.putString("120315");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [120315]                                 #   6, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    CHECK_STREAM_EQUAL(timeVal, "12:03:15");
    dcmTime.putString("120301.99");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [120301.99]                              #  10, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    OFCHECK(timeVal.getISOFormattedTime(string, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(string, "12:03:01.990000");

    dcmTime.putString("12:03");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [12:03]                                  #   6, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    CHECK_STREAM_EQUAL(timeVal, "12:03");
    dcmTime.putString("12:03:00");
    dcmTime.print(strstream);
    CHECK_EQUAL("(0008,0030) TM [12:03:00]                               #   8, 1 StudyTime\n");
    OFCHECK(dcmTime.getOFTime(timeVal).good());
    CHECK_STREAM_EQUAL(timeVal, "12:03:00");

    OFCHECK(DcmTime::getTimeZoneFromString("+0030", timeZone).good());
    OFCHECK_EQUAL(timeZone, 0.5);
    OFCHECK(DcmTime::getTimeZoneFromString("+1130", timeZone).good());
    OFCHECK_EQUAL(timeZone, 11.5);
    OFCHECK(DcmTime::getTimeZoneFromString("-0100", timeZone).good());
    OFCHECK_EQUAL(timeZone, -1);
    OFCHECK(DcmTime::getTimeZoneFromString("-0530", timeZone).good());
    OFCHECK_EQUAL(timeZone, -5.5);
    OFCHECK(DcmTime::getTimeZoneFromString("01130", timeZone).bad());
    OFCHECK(DcmTime::getTimeZoneFromString("+100", timeZone).bad());
    OFCHECK(DcmTime::getTimeZoneFromString("UTC+1", timeZone).bad());

    dcmDateTime.putString("20020410120315+0500");
    dcmDateTime.print(strstream);
    CHECK_EQUAL("(0040,a120) DT [20020410120315+0500]                    #  20, 1 DateTime\n");
    OFCHECK(dcmDateTime.getOFDateTime(dateTime).good());
    CHECK_STREAM_EQUAL(dateTime, "2002-04-10 12:03:15 +05:00");

    dcmDateTime.putString("20020410");
    dcmDateTime.print(strstream);
    CHECK_EQUAL("(0040,a120) DT [20020410]                               #   8, 1 DateTime\n");
    OFCHECK(dcmDateTime.getOFDateTime(dateTime).good());
    OFCHECK(dateTime.getISOFormattedDateTime(string, IFF_showSeconds | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(string, "2002-04-10 00:00");
}


OFTEST(dcmdata_dateTimeWithFlags)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    DcmTime dcmTime(DCM_StudyTime);
    DcmDateTime dcmDateTime(DCM_DateTime);
    OFString string;

    /* check ISO formatted time (extended and basic format) */
    OFCHECK(dcmTime.putString("120301.99").good());
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_showSeconds).good());
    OFCHECK_EQUAL(string, "12:03:01");
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_showSeconds | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "12:03:01.990000");
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_showSeconds | IFF_showFraction | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "120301.990000");
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_none).good());
    OFCHECK_EQUAL(string, "12:03");
    /* flags for the time zone and the separators are ignored */
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_default | IFF_useUTCDesignator).good());
    OFCHECK_EQUAL(string, "12:03:01");
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_default | IFF_useSpaceSeparator).good());
    OFCHECK_EQUAL(string, "12:03:01");
    /* but contradictory flags are rejected (result variable is cleared) */
    OFCHECK(dcmTime.getISOFormattedTime(string, IFF_default | IFF_useUTCDesignator | IFF_useSpaceSeparator) == EC_InvalidFlags);
    OFCHECK(string.empty());
    OFCHECK(DcmTime::getISOFormattedTimeFromString("1203", string, IFF_showSeconds | IFF_useSpaceSeparator | IFF_basicFormat) == EC_InvalidFlags);
    OFCHECK(string.empty());
    /* check creation of missing parts */
    OFCHECK(DcmTime::getISOFormattedTimeFromString("1203", string, IFF_showSeconds | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "12:03");
    OFCHECK(DcmTime::getISOFormattedTimeFromString("1203", string, IFF_showSeconds | IFF_showFraction | IFF_createMissingPart).good());
    OFCHECK_EQUAL(string, "12:03:00.000000");
    OFCHECK(DcmTime::getISOFormattedTimeFromString("1203", string, IFF_showSeconds | IFF_createMissingPart | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "120300");
    /* check old (prior V3.0) time format */
    OFCHECK(DcmTime::getISOFormattedTimeFromString("12:03:01", string, IFF_showSeconds | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "120301");
    OFCHECK(DcmTime::getISOFormattedTimeFromString("12:03:01", string, IFF_showSeconds, OFFalse /*supportOldFormat*/).bad());
    OFCHECK(string.empty());
    /* a numeric or boolean value selects the (deprecated) method with boolean parameters */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(dcmTime.getISOFormattedTime(string, 0 /*pos*/).good());
    OFCHECK_EQUAL(string, "12:03:01");
#include DCMTK_DIAGNOSTIC_POP

    /* check ISO formatted date/time (extended and basic format) */
    OFCHECK(dcmDateTime.putString("20020410120315.5+0500").good());
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default).good());
    OFCHECK_EQUAL(string, "2002-04-10T12:03:15+05:00");
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "20020410T120315+0500");
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_showFraction | IFF_omitDateTimeSeparator | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "20020410120315.500000+0500");
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_useSpaceSeparator).good());
    OFCHECK_EQUAL(string, "2002-04-10 12:03:15 +05:00");
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_none).good());
    OFCHECK_EQUAL(string, "2002-04-10T12:03");
    /* the same as with the (deprecated) method with boolean parameters (and default values) */
    OFString string2;
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_useSpaceSeparator).good());
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string2).good());
#include DCMTK_DIAGNOSTIC_POP
    OFCHECK_EQUAL(string, string2);
    /* check UTC designator (only used for a time zone offset of zero) */
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_useUTCDesignator).good());
    OFCHECK_EQUAL(string, "2002-04-10T12:03:15+05:00");
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410120315+0000", string, IFF_default | IFF_useUTCDesignator).good());
    OFCHECK_EQUAL(string, "2002-04-10T12:03:15Z");
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410120315-0000", string, IFF_default | IFF_useUTCDesignator | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "20020410T120315Z");
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410120315+0000", string, IFF_default).good());
    OFCHECK_EQUAL(string, "2002-04-10T12:03:15+00:00");
    /* the time and the time zone are only added if specified */
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410", string, IFF_default | IFF_createMissingPart).good());
    OFCHECK_EQUAL(string, "2002-04-10");
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("200204101203", string, IFF_default | IFF_basicFormat).good());
    OFCHECK_EQUAL(string, "20020410T1203");
    /* contradictory flags are rejected (result variable is cleared) */
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default | IFF_useSpaceSeparator | IFF_basicFormat) == EC_InvalidFlags);
    OFCHECK(string.empty());
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default).good());
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410120315+0000", string, IFF_default | IFF_useUTCDesignator | IFF_useSpaceSeparator) == EC_InvalidFlags);
    OFCHECK(string.empty());
    OFCHECK(dcmDateTime.getISOFormattedDateTime(string, IFF_default).good());
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("20020410120315+0000", string, IFF_default | IFF_omitDateTimeSeparator) == EC_InvalidFlags);
    OFCHECK(string.empty());
    /* check invalid and empty value */
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("200204", string, IFF_default).bad());
    OFCHECK(string.empty());
    OFCHECK(DcmDateTime::getISOFormattedDateTimeFromString("", string, IFF_default).good());
    OFCHECK(string.empty());

    /* check DICOM formatted time (only the flags for the optional parts are evaluated) */
    const OFTime timeVal(12, 3, 1.5, 1.0);
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal, string).good());
    OFCHECK_EQUAL(string, "120301");
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal, string, IFF_showSeconds | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "120301.500000");
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal, string, IFF_none).good());
    OFCHECK_EQUAL(string, "1203");
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal, string, IFF_default | IFF_useSpaceSeparator | IFF_useUTCDesignator).good());
    OFCHECK_EQUAL(string, "120301");
    /* a boolean value selects the (deprecated) method with boolean parameters */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal, string, OFFalse /*seconds*/).good());
    OFCHECK_EQUAL(string, "1203");
#include DCMTK_DIAGNOSTIC_POP
    /* check creation of missing parts */
    const OFTime timeVal2(12, 3, OFTime::unspecifiedSecond);
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal2, string, IFF_showSeconds | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "1203");
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal2, string, IFF_showSeconds | IFF_createMissingPart).good());
    OFCHECK_EQUAL(string, "120300");
    OFCHECK(DcmTime::getDicomTimeFromOFTime(timeVal2, string, IFF_showSeconds | IFF_showFraction | IFF_createMissingPart).good());
    OFCHECK_EQUAL(string, "120300.000000");
    /* check invalid time (result variable is cleared) */
    OFCHECK(DcmTime::getDicomTimeFromOFTime(OFTime(24, 0, 0), string).bad());
    OFCHECK(string.empty());
    /* check current time (only the length of the value can be checked) */
    OFCHECK(DcmTime::getCurrentTime(string).good());
    OFCHECK_EQUAL(string.length(), 6);
    OFCHECK(DcmTime::getCurrentTime(string, IFF_showSeconds | IFF_showFraction).good());
    OFCHECK_EQUAL(string.length(), 13);
    OFCHECK(dcmTime.setCurrentTime(IFF_none).good());
    OFCHECK(dcmTime.getOFString(string, 0).good());
    OFCHECK_EQUAL(string.length(), 4);

    /* check DICOM formatted date/time (only the flags for the optional parts are evaluated) */
    const OFDateTime dateTimeVal(2002, 4, 10, 12, 3, 15.5, 5.0);
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal, string).good());
    OFCHECK_EQUAL(string, "20020410120315");
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal, string, IFF_default).good());
    OFCHECK_EQUAL(string, "20020410120315+0500");
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal, string, IFF_default | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "20020410120315.500000+0500");
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal, string, IFF_none).good());
    OFCHECK_EQUAL(string, "200204101203");
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(OFDateTime(2002, 4, 10, 12, 3, 15, 0.0), string, IFF_default | IFF_useSpaceSeparator | IFF_useUTCDesignator).good());
    OFCHECK_EQUAL(string, "20020410120315+0000");
    /* a boolean value selects the (deprecated) method with boolean parameters */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal, string, OFFalse /*seconds*/).good());
    OFCHECK_EQUAL(string, "200204101203");
#include DCMTK_DIAGNOSTIC_POP
    /* check creation of missing parts (but a missing time zone is never created) */
    const OFDateTime dateTimeVal2(OFDate(2002, 4, 10), OFTime(12, 3, OFTime::unspecifiedSecond));
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal2, string, IFF_default | IFF_showFraction).good());
    OFCHECK_EQUAL(string, "200204101203");
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(dateTimeVal2, string, IFF_default | IFF_showFraction | IFF_createMissingPart).good());
    OFCHECK_EQUAL(string, "20020410120300.000000");
    /* check invalid date/time (result variable is cleared) */
    OFCHECK(DcmDateTime::getDicomDateTimeFromOFDateTime(OFDateTime(2002, 4, 31, 12, 3), string).bad());
    OFCHECK(string.empty());
    /* check current date/time (only the length of the value can be checked) */
    OFCHECK(DcmDateTime::getCurrentDateTime(string).good());
    OFCHECK_EQUAL(string.length(), 14);
    OFCHECK(DcmDateTime::getCurrentDateTime(string, IFF_default).good());
    OFCHECK_EQUAL(string.length(), 19);
    OFCHECK(dcmDateTime.setCurrentDateTime(IFF_none).good());
    OFCHECK(dcmDateTime.getOFString(string, 0).good());
    OFCHECK_EQUAL(string.length(), 12);
}
