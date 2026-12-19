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
 *  Module:  ofstd
 *
 *  Author:  Joerg Riesmeier, Harald Roesen
 *
 *  Purpose: test program for class OFTime
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftime.h"
#include "dcmtk/ofstd/ofdiag.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFTime)
{
    OFTime time1, time2;

    /* general tests of class OFTime (specific methods are tested separately below) */
    OFCHECK(time1.isValid());
    OFCHECK(!time1.setTime(24, 0, 0));
    OFCHECK(time1.setTime(12, 15, 30));
    OFCHECK(!time1.hasTimeZone());
    OFCHECK_EQUAL(time1.getHour(), 12);
    OFCHECK_EQUAL(time1.getMinute(), 15);
    OFCHECK_EQUAL(time1.getSecond(), 30);
    OFCHECK_EQUAL(time1, OFTime(12, 15, 30));
    time2 = time1;
    OFCHECK_EQUAL(time1, time2);
    OFCHECK(!(time1 != time2));
    time2.clear();
    OFCHECK(time2.isValid());
    OFCHECK(!time2.hasTimeZone());
    OFCHECK(time1.setTime(12, 15, 30, -1));
    OFCHECK(time1 > OFTime(10, 0, 0, -1));
    OFCHECK(time1.setTimeZone(2));
    OFCHECK(time1.hasTimeZone());
    OFCHECK(!time1.setTimeZone(-20));
    OFCHECK(time1.hasTimeZone());
    time1.clearTimeZone();
    OFCHECK(!time1.hasTimeZone());
    OFCHECK(time1 > OFTime(10, 0, 0, -1));
    OFCHECK(time1.setTimeZone(2));
    OFCHECK(time1 < OFTime(10, 0, 0, -1));
    OFCHECK_EQUAL(time1, OFTime(9, 15, 30, -1));
    OFCHECK_EQUAL(time1.getTimeZone(), 2);
    OFCHECK(time2.setTime(12, 15, 00));
    OFCHECK_EQUAL(time2.getTimeInHours(), 12.25);
    OFCHECK(time2.setSecond(30.1234));
    OFCHECK_EQUAL(time2.getSecond(), OFstatic_cast(double, 30.1234));
    OFCHECK_EQUAL(time2.getIntSecond(), 30);
    OFCHECK(time2.setSecond(30.25));
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.25);
    OFCHECK(time2.setSecond(60));
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.0);
    time2.clearSecond();
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.0);
    /* invalid time values are also normalized when being compared */
    OFCHECK(OFTime(25, 0) == OFTime(1, 0));
    OFCHECK(OFTime(0, 75) == OFTime(1, 15));
}


OFTEST(ofstd_OFTime_getCoordinatedUniversalTime)
{
    OFTime time1, time2;

    /* check UTC conversion (also across midnight) */
    OFCHECK(time1.setTime(12, 15, 30, 2));
    OFCHECK_EQUAL(time1.getCoordinatedUniversalTime(), OFTime(10, 15, 30));
    OFCHECK(time1.setTime(1, 0, 0, +2.0));
    OFCHECK_EQUAL(time1.getCoordinatedUniversalTime(), OFTime(23, 0, 0, 0));

    /* check UTC and local time roundtrip (independent of local system time zone) */
    OFCHECK(time1.setTime(1, 0, 0));
    if (time1.setLocalTimeZone())
    {
        OFCHECK_EQUAL(time1.getCoordinatedUniversalTime().getLocalTime(), time1);
        OFCHECK_EQUAL(time1.getLocalTime(), time1);
    }
    /* a leap second is also preserved when converting to local time and back to UTC */
    time1 = OFTime(23, 59, 60, 0).getLocalTime();
    OFCHECK(time1.hasLeapSecond());
    time2 = time1.getCoordinatedUniversalTime();
    OFCHECK_EQUAL(time2.getHour(), 23);
    OFCHECK_EQUAL(time2.getMinute(), 59);
    OFCHECK(time2.hasLeapSecond());
}


OFTEST(ofstd_OFTime_getISOFormattedTime)
{
    OFTime time1;
    OFString tmpString;

    /* check getting ISO formatted time/time zone */
    OFCHECK(time1.setISOFormattedTime("12:15:30"));
    OFCHECK(time1.setTimeZone(+1.0));
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(time1.getISOFormattedTime(tmpString, OFTrue /*showSeconds*/, OFFalse /*showFraction*/, OFTrue /*showTimeZone*/, OFTrue /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "12:15:30 +01:00");
    OFCHECK(time1.getISOFormattedTimeZone(tmpString, OFFalse /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "+0100");
    /* do the same tests, but without a time zone */
    time1.clearTimeZone();
    OFCHECK(time1.getISOFormattedTime(tmpString, OFTrue /*showSeconds*/, OFFalse /*showFraction*/, OFTrue /*showTimeZone*/, OFTrue /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "12:15:30");
    OFCHECK(time1.getISOFormattedTimeZone(tmpString, OFFalse /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "");
    /* do the same tests, but also without a second value */
    time1.clearSecond();
    OFCHECK(time1.getISOFormattedTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/, OFTrue /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "12:15");
#include DCMTK_DIAGNOSTIC_POP
}


OFTEST(ofstd_OFTime_getISOFormattedTimeWithFlags)
{
    OFTime time1(12, 15, 30.5, 1.0);
    OFString tmpString;

    /* check default flags (extended format with seconds and time zone) */
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default));
    OFCHECK_EQUAL(tmpString, "12:15:30+01:00");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "121530+0100");
    OFISOFormatFlags flags = IFF_showSeconds;
    flags |= IFF_basicFormat;
    OFCHECK(time1.getISOFormattedTime(tmpString, flags));
    OFCHECK_EQUAL(tmpString, "121530");
    /* a numeric or boolean value selects the (deprecated) method with boolean parameters */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(time1.getISOFormattedTime(tmpString, 0 /*showSeconds*/));
    OFCHECK_EQUAL(tmpString, "12:15");
    OFCHECK(time1.getISOFormattedTime(tmpString, OFTrue /*showSeconds*/));
    OFCHECK_EQUAL(tmpString, "12:15:30");
#include DCMTK_DIAGNOSTIC_POP
    /* check space separator (not ISO 8601 compliant, only in extended format) */
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "12:15:30 +01:00");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useSpaceSeparator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "121530+0100");
    /* check optional components */
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_none));
    OFCHECK_EQUAL(tmpString, "12:15");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "1215");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction));
    OFCHECK_EQUAL(tmpString, "12:15:30.500000");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_showFraction));
    OFCHECK_EQUAL(tmpString, "12:15");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_showTimeZone));
    OFCHECK_EQUAL(tmpString, "12:15+01:00");
    /* check creation of missing parts */
    const OFTime time2(12, 15, OFTime::unspecifiedSecond);
    OFCHECK(time2.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction));
    OFCHECK_EQUAL(tmpString, "12:15");
    OFCHECK(time2.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_createMissingPart));
    OFCHECK_EQUAL(tmpString, "12:15:00.000000");
    /* only the requested parts are created */
    OFCHECK(time2.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_createMissingPart));
    OFCHECK_EQUAL(tmpString, "12:15:00");
    OFCHECK(time2.getISOFormattedTime(tmpString, IFF_showFraction | IFF_createMissingPart));
    OFCHECK_EQUAL(tmpString, "12:15");
    /* check UTC designator (only used for a time zone offset of zero) */
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useUTCDesignator));
    OFCHECK_EQUAL(tmpString, "12:15:30+01:00");
    OFCHECK(time1.setTimeZone(0.0));
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default));
    OFCHECK_EQUAL(tmpString, "12:15:30+00:00");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useUTCDesignator));
    OFCHECK_EQUAL(tmpString, "12:15:30Z");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useUTCDesignator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "121530Z");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useUTCDesignator | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "12:15:30Z");
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_useUTCDesignator));
    OFCHECK_EQUAL(tmpString, "12:15:30");
    /* the output can be parsed again (also with "Z") */
    OFTime time3;
    OFCHECK(time3.setISOFormattedTime(tmpString, IFC_strict));
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_showFraction | IFF_useUTCDesignator));
    OFCHECK(time3.setISOFormattedTime(tmpString, IFC_strict));
    OFCHECK_EQUAL(time1, time3);
    /* an unspecified time zone is not added */
    time1.clearTimeZone();
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_default | IFF_useUTCDesignator));
    OFCHECK_EQUAL(tmpString, "12:15:30");
    /* check invalid time (result variable is cleared) */
    OFCHECK(!OFTime(24, 0, 0).getISOFormattedTime(tmpString, IFF_default));
    OFCHECK(tmpString.empty());
}


OFTEST(ofstd_OFTime_getISOFormattedTimeZone)
{
    OFTime time1;
    OFString tmpString;

    /* check basic and extended format */
    OFCHECK(time1.setTimeZone(-2.5));
    OFCHECK(time1.getISOFormattedTimeZone(tmpString));
    OFCHECK_EQUAL(tmpString, "-02:30");
    OFCHECK(time1.getISOFormattedTimeZone(tmpString, OFFalse /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "-0230");
    /* an unspecified time zone results in an empty string, an invalid one in an error */
    time1.clearTimeZone();
    OFCHECK(time1.getISOFormattedTimeZone(tmpString));
    OFCHECK_EQUAL(tmpString, "");
    OFCHECK(!OFTime(12, 0, 0, 15).getISOFormattedTimeZone(tmpString));
    /* check time zones with hours and minutes (the minutes must not be truncated) */
    OFCHECK(time1.setTimeZone(-11, 59));
    OFCHECK(time1.getISOFormattedTimeZone(tmpString, OFFalse /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "-1159");
    const char *timeZones[] = {"-12:00", "-11:59", "-09:02", "-00:30", "+01:01", "+01:20", "+05:45", "+14:00"};
    for (size_t i = 0; i < sizeof(timeZones) / sizeof(timeZones[0]); ++i)
    {
        OFCHECK(time1.setISOFormattedTimeZone(timeZones[i]));
        OFCHECK(time1.getISOFormattedTimeZone(tmpString));
        OFCHECK_EQUAL(tmpString, timeZones[i]);
    }
}


OFTEST(ofstd_OFTime_getTimeInTimeZone)
{
    OFTime time1, time2;

    /* check conversion to other time zones (also across midnight) */
    time1 = OFTime(12, 15, 30, 2).getTimeInTimeZone(1);
    OFCHECK_EQUAL(time1.getHour(), 11);
    OFCHECK_EQUAL(time1.getMinute(), 15);
    OFCHECK_EQUAL(time1.getSecond(), 30);
    OFCHECK_EQUAL(time1.getTimeZone(), 1);
    time1 = OFTime(1, 0, 0, 2).getTimeInTimeZone(-5);
    OFCHECK_EQUAL(time1.getHour(), 18);
    OFCHECK_EQUAL(time1.getTimeZone(), -5);
    time1 = OFTime(12, 15, 30.25, 0).getTimeInTimeZone(-2.5);
    OFCHECK_EQUAL(time1.getHour(), 9);
    OFCHECK_EQUAL(time1.getMinute(), 45);
    OFCHECK_EQUAL(time1.getSecond(), 30.25);
    OFCHECK_EQUAL(time1.getTimeZone(), -2.5);
    /* the time is assumed to be UTC if no time zone is specified */
    time1 = OFTime(12, 0, 0).getTimeInTimeZone(14);
    OFCHECK_EQUAL(time1.getHour(), 2);
    OFCHECK_EQUAL(time1.getTimeZone(), 14);
    /* the absence of seconds is preserved */
    time1 = OFTime(12, 15).getTimeInTimeZone(1);
    OFCHECK_EQUAL(time1.getHour(), 13);
    OFCHECK(!time1.hasSecond());
    /* a leap second is preserved (also when converting to UTC) */
    time1 = OFTime(23, 59, 60, 0).getTimeInTimeZone(1);
    OFCHECK_EQUAL(time1.getHour(), 0);
    OFCHECK_EQUAL(time1.getMinute(), 59);
    OFCHECK(time1.hasLeapSecond());
    time2 = time1.getCoordinatedUniversalTime();
    OFCHECK_EQUAL(time2.getHour(), 23);
    OFCHECK_EQUAL(time2.getMinute(), 59);
    OFCHECK(time2.hasLeapSecond());
    OFCHECK_EQUAL(time2.getTimeZone(), 0);
    /* an invalid time or time zone results in a default time object */
    time1 = OFTime(12, 15, 30, 2).getTimeInTimeZone(15);
    OFCHECK_EQUAL(time1.getHour(), 0);
    OFCHECK(!time1.hasTimeZone());
    time1 = OFTime(25, 0, 0, 0).getTimeInTimeZone(1);
    OFCHECK_EQUAL(time1.getHour(), 0);
    OFCHECK(!time1.hasTimeZone());
}


OFTEST(ofstd_OFTime_getTimeZone)
{
    OFTime time1;
    signed int hour = 0;
    unsigned int minute = 0;

    /* check time zones with hours and minutes (also the limits of the valid range) */
    OFCHECK(time1.setTimeZone(5, 45));
    OFCHECK(time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, 5);
    OFCHECK_EQUAL(minute, 45);
    OFCHECK(time1.setTimeZone(-9.5));
    OFCHECK(time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, -9);
    OFCHECK_EQUAL(minute, 30);
    OFCHECK(time1.setISOFormattedTimeZone("-12:00"));
    OFCHECK(time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, -12);
    OFCHECK_EQUAL(minute, 0);
    OFCHECK(time1.setISOFormattedTimeZone("+14:00"));
    OFCHECK(time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, 14);
    OFCHECK_EQUAL(minute, 0);
    OFCHECK(time1.setISOFormattedTimeZone("+00:30"));
    OFCHECK(time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, 0);
    OFCHECK_EQUAL(minute, 30);
    /* a negative time zone with zero hours cannot be returned (the output parameters are not changed) */
    OFCHECK(time1.setISOFormattedTimeZone("-00:30"));
    OFCHECK(!time1.getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, 0);
    OFCHECK_EQUAL(minute, 30);
    OFCHECK_EQUAL(time1.getTimeZone(), -0.5);
    /* an unspecified or invalid time zone results in an error */
    time1.clearTimeZone();
    OFCHECK(!time1.getTimeZone(hour, minute));
    OFCHECK(!OFTime(12, 0, 0, 15).getTimeZone(hour, minute));
    OFCHECK_EQUAL(hour, 0);
    OFCHECK_EQUAL(minute, 30);
    /* all valid time zones are returned unchanged (except for the ones that cannot be represented) */
    for (signed int h = -12; h <= 14; ++h)
    {
        for (unsigned int m = 0; m < 60; ++m)
        {
            if (time1.setTimeZone(h, m))
            {
                OFCHECK(time1.getTimeZone(hour, minute));
                OFCHECK_EQUAL(hour, h);
                OFCHECK_EQUAL(minute, m);
            }
        }
    }
}


OFTEST(ofstd_OFTime_isLeapSecond)
{
    OFTime time1;

    /* check support for leap second (valid time values) */
    OFCHECK(time1.setTime(23, 59, 59));
    OFCHECK(time1.hasSecond());
    OFCHECK(time1.setTime(23, 59, 60));
    OFCHECK(time1.hasSecond());
    OFCHECK(!time1.setTime(23, 59, 61));
    /* a leap second is normalized to the first second of the next day when being compared */
    OFCHECK(OFTime(23, 59, 60) == OFTime(0, 0, 0));
    OFCHECK(OFTime(23, 59, 60) < OFTime(23, 59, 59));
    /* check leap second values */
    OFCHECK( OFTime::isLeapSecond(60));
    OFCHECK( OFTime::isLeapSecond(60.0000004));
    OFCHECK(!OFTime::isLeapSecond(60.000001));
    OFCHECK(!OFTime::isLeapSecond(60.5));
    OFCHECK(!OFTime::isLeapSecond(59.999999));
    OFCHECK(!OFTime::isLeapSecond(59.9999996));
    OFCHECK(!OFTime::isLeapSecond(61));
    OFCHECK(!OFTime::isLeapSecond(0));
    OFCHECK(!OFTime::isLeapSecond(OFTime::unspecifiedSecond));
    /* check the second of the currently stored time (if valid) */
    OFCHECK( OFTime(23, 59, 60).hasLeapSecond());
    OFCHECK( OFTime(0, 59, 60, +1).hasLeapSecond());
    OFCHECK(!OFTime(23, 59, 59).hasLeapSecond());
    OFCHECK(!OFTime(23, 59).hasLeapSecond());
    OFCHECK(!OFTime(23, 59, 60.5).hasLeapSecond());
    OFCHECK(!OFTime(24, 59, 60).hasLeapSecond());
}


OFTEST(ofstd_OFTime_isTimeZoneUnusual)
{
    /* all time zones that are currently used are a multiple of 15 minutes */
    OFCHECK(!OFTime::isTimeZoneUnusual(+1.0));
    OFCHECK(!OFTime::isTimeZoneUnusual(-3.5));
    OFCHECK(!OFTime::isTimeZoneUnusual(5.0 + 45.0 / 60));
    OFCHECK(!OFTime::isTimeZoneUnusual(14));
    /* other valid time zones are regarded as unusual */
    OFCHECK( OFTime::isTimeZoneUnusual(1.0 + 10.0 / 60));
    OFCHECK( OFTime::isTimeZoneUnusual(-(11.0 + 59.0 / 60)));
    /* the time zone can also be given as hour and minute values */
    OFCHECK(!OFTime::isTimeZoneUnusual(5, 45));
    OFCHECK(!OFTime::isTimeZoneUnusual(-9, 30));
    OFCHECK( OFTime::isTimeZoneUnusual(1, 10));
    OFCHECK( OFTime::isTimeZoneUnusual(-11, 59));
    OFCHECK(!OFTime::isTimeZoneUnusual(1, 60));
    OFCHECK(!OFTime::isTimeZoneUnusual(14, 1));
    /* invalid or unspecified time zones are not regarded as unusual */
    OFCHECK(!OFTime::isTimeZoneUnusual(14.0 + 1.0 / 60));
    OFCHECK(!OFTime::isTimeZoneUnusual(OFTime::unspecifiedTimeZone));
    /* check the currently stored time zone */
    OFCHECK(!OFTime(12, 15, 30, 5.0 + 45.0 / 60).hasUnusualTimeZone());
    OFCHECK( OFTime(12, 15, 30, 1.0 + 10.0 / 60).hasUnusualTimeZone());
    OFCHECK(!OFTime(12, 15, 30).hasUnusualTimeZone());
    OFCHECK(!OFTime(12, 15, 30, 14.0 + 1.0 / 60).hasUnusualTimeZone());
}


OFTEST(ofstd_OFTime_isTimeZoneValid)
{
    /* the valid range is [-12.0,+14.0] */
    OFCHECK( OFTime::isTimeZoneValid(-12.0));
    OFCHECK( OFTime::isTimeZoneValid(0.0));
    OFCHECK( OFTime::isTimeZoneValid(5.0 + 45.0 / 60));
    OFCHECK( OFTime::isTimeZoneValid(14.0));
    OFCHECK(!OFTime::isTimeZoneValid(-12.0 - 1.0 / 60));
    OFCHECK(!OFTime::isTimeZoneValid(14.0 + 1.0 / 60));
    /* an unspecified time zone is only accepted on request */
    OFCHECK(!OFTime::isTimeZoneValid(OFTime::unspecifiedTimeZone));
    OFCHECK( OFTime::isTimeZoneValid(OFTime::unspecifiedTimeZone, OFTrue /*acceptUnspecified*/));
    OFCHECK(!OFTime::isTimeZoneValid(14.5, OFTrue /*acceptUnspecified*/));
    /* the time zone can also be given as hour and minute values */
    OFCHECK( OFTime::isTimeZoneValid(-12, 0));
    OFCHECK( OFTime::isTimeZoneValid(0, 0));
    OFCHECK( OFTime::isTimeZoneValid(5, 45));
    OFCHECK( OFTime::isTimeZoneValid(-9, 30));
    OFCHECK( OFTime::isTimeZoneValid(14, 0));
    OFCHECK(!OFTime::isTimeZoneValid(-12, 1));
    OFCHECK(!OFTime::isTimeZoneValid(14, 1));
    OFCHECK(!OFTime::isTimeZoneValid(-13, 0));
    OFCHECK(!OFTime::isTimeZoneValid(15, 0));
    /* the minute value is checked separately */
    OFCHECK(!OFTime::isTimeZoneValid(1, 60));
    OFCHECK(!OFTime::isTimeZoneValid(-1, 75));
    /* very large values must not cause an integer overflow */
    OFCHECK(!OFTime::isTimeZoneValid(2000000000, 0));
    OFCHECK(!OFTime::isTimeZoneValid(-2000000000, 59));
    /* the result is the same as for setting the time zone */
    OFTime time;
    OFCHECK_EQUAL(OFTime::isTimeZoneValid(5, 45), time.setTimeZone(5, 45));
    OFCHECK_EQUAL(OFTime::isTimeZoneValid(14, 1), time.setTimeZone(14, 1));
    OFCHECK_EQUAL(time.getTimeZone(), 5.0 + 45.0 / 60);
}


OFTEST(ofstd_OFTime_setISOFormattedTime)
{
    OFTime time1, time2;

    /* check basic and extended format with optional components */
    OFCHECK( time1.setISOFormattedTime("1215"));
    OFCHECK(!time1.setISOFormattedTime("1215."));
    OFCHECK(!time1.setISOFormattedTime("1215.1"));
    OFCHECK(!time1.setISOFormattedTime("1215.123456"));
    OFCHECK(!time1.setISOFormattedTime("1215.1234567"));

    OFCHECK( time1.setISOFormattedTime("12:15"));
    OFCHECK(!time1.setISOFormattedTime("12:15."));
    OFCHECK(!time1.setISOFormattedTime("12:15.1"));
    OFCHECK(!time1.setISOFormattedTime("12:15.123456"));
    OFCHECK(!time1.setISOFormattedTime("12:15.1234567"));

    OFCHECK( time1.setISOFormattedTime("121530"));
    OFCHECK(!time1.setISOFormattedTime("121530."));
    OFCHECK( time1.setISOFormattedTime("121530.1"));
    OFCHECK( time1.setISOFormattedTime("121530.123456"));
    OFCHECK( time1.setISOFormattedTime("121530.1234567"));

    OFCHECK( time1.setISOFormattedTime("12:15:30"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30."));
    OFCHECK( time1.setISOFormattedTime("12:15:30.1"));
    OFCHECK( time1.setISOFormattedTime("12:15:30.123456"));
    OFCHECK( time1.setISOFormattedTime("12:15:30.1234567"));

    OFCHECK( time1.setISOFormattedTime("121530+0100"));
    OFCHECK(!time1.setISOFormattedTime("121530.+0100"));
    OFCHECK( time1.setISOFormattedTime("121530.1+0100"));
    OFCHECK( time1.setISOFormattedTime("121530.123456+0100"));
    OFCHECK( time1.setISOFormattedTime("121530.1234567+0100"));

    /* the decimal sign has to be "." (ISO 8601 also permits ",") */
    OFCHECK(!time1.setISOFormattedTime("121530,1"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30,1"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30,123456+01:00"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30,1", IFC_strict));

    /* more than six digits of the fractional part are rounded to full microseconds */
    OFCHECK(time1.setISOFormattedTime("12:15:30.1234567"));
    OFCHECK_EQUAL(time1.getMicroSecond(), 123457);
    OFCHECK(time1.setISOFormattedTime("12:15:30.123456789012"));
    OFCHECK_EQUAL(time1.getMicroSecond(), 123457);
    OFCHECK(time1.setISOFormattedTime("12:15:59.9999999", IFC_strict));
    OFCHECK_EQUAL(time1.getIntSecond(), 59);
    OFCHECK_EQUAL(time1.getMicroSecond(), 999999);
    /* the integral part must not be changed by the rounding, even for many digits */
    OFCHECK(time1.setISOFormattedTime("12:15:30.99999999999999999999"));
    OFCHECK_EQUAL(time1.getIntSecond(), 30);
    OFCHECK_EQUAL(time1.getMicroSecond(), 999999);
    OFCHECK(time1.setISOFormattedTime("23:59:59.999999999999999999999999999999999999999"));
    OFCHECK_EQUAL(time1.getIntSecond(), 59);
    OFCHECK_EQUAL(time1.getMicroSecond(), 999999);

    OFCHECK(time1.setISOFormattedTime("121530+0100"));
    OFCHECK_EQUAL(time1.getTimeZone(), 1.0);
    OFCHECK(time1.setISOFormattedTime("12:15:30 -02:30"));
    OFCHECK_EQUAL(time1.getTimeZone(), -2.5);
    OFCHECK(time1.setISOFormattedTime("12:15:30 -09:45"));
    OFCHECK_EQUAL(time1.getTimeZone(), -9.75);
    OFCHECK(time1.setISOFormattedTime("12:15:30 +09:15"));
    OFCHECK_EQUAL(time1.getTimeZone(), +9.25);
    /* check negative time zones with zero hours (the sign must not get lost) */
    OFCHECK(time2.setISOFormattedTime("121530-0030"));
    OFCHECK_EQUAL(time2.getTimeZone(), -0.5);
    OFCHECK(time2.setISOFormattedTime("12:15:30 -00:30"));
    OFCHECK_EQUAL(time2.getTimeZone(), -0.5);
    /* the "seconds" part is optional, also if time zone is present */
    OFCHECK(time2.setISOFormattedTime("10:15 -02:30"));
    OFCHECK(time2.setISOFormattedTime("1015+0100"));
    OFCHECK(!time2.hasSecond());
    /* check UTC designator "Z" (permitted in basic and extended format) */
    OFCHECK(time1.setISOFormattedTime("121530+0100"));
    OFCHECK(time1.setISOFormattedTime("121530Z"));
    OFCHECK_EQUAL(time1.getTimeZone(), 0.0);
    OFCHECK( time1.setISOFormattedTime("12:15:30.123Z"));
    OFCHECK_EQUAL(time1.getMicroSecond(), 123000);
    OFCHECK( time1.setISOFormattedTime("1215Z"));
    OFCHECK( time1.setISOFormattedTime("12:15:30 Z"));
    OFCHECK( time1.setISOFormattedTime("121530Z", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30Z", IFC_strict));
    OFCHECK(!time1.setISOFormattedTime("12:15:30 Z", IFC_strict));
    OFCHECK(!time1.setISOFormattedTime("121530 Z", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("121530Z", IFC_basicOnly));
    OFCHECK( time1.setISOFormattedTime("12:15:30Z", IFC_extendedOnly));
    OFCHECK(!time1.setISOFormattedTime("121530z"));
    OFCHECK(!time1.setISOFormattedTime("121530ZZ"));
    OFCHECK(!time1.setISOFormattedTime("121530Z "));
    OFCHECK(!time1.setISOFormattedTime("121530+Z"));
    /* check delimiters and separators in ISO formatted time (lenient and strict mode) */
    OFCHECK( time1.setISOFormattedTime("12-15-30"));
    OFCHECK(!time1.setISOFormattedTime("12-15-30", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30  +01:00"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30  +01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30\t+01:00"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30\t+01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12-15-30 +01-00"));
    OFCHECK( time1.setISOFormattedTime("12-15-30 +01:00"));
    OFCHECK(!time1.setISOFormattedTime("12-15-30 +01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30 +01:00"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30 +01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30+01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("121530+0100", IFC_strict));
    /* time and time zone formats can only be combined freely in lenient mode */
    OFCHECK( time1.setISOFormattedTime("121530 +0100"));
    OFCHECK(!time1.setISOFormattedTime("121530 +0100", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("121530+01:00"));
    OFCHECK(!time1.setISOFormattedTime("121530+01:00", IFC_strict));
    OFCHECK( time1.setISOFormattedTime("12:15:30 -0230"));
    OFCHECK_EQUAL(time1.getTimeZone(), -2.5);
    OFCHECK(!time1.setISOFormattedTime("12:15:30 -0230", IFC_strict));
    /* check basic and extended format only */
    OFCHECK( time1.setISOFormattedTime("121530+0100", IFC_basicOnly));
    OFCHECK( time1.setISOFormattedTime("1215", IFC_basicOnly));
    OFCHECK(!time1.setISOFormattedTime("12:15:30+01:00", IFC_basicOnly));
    OFCHECK( time1.setISOFormattedTime("12:15:30+01:00", IFC_extendedOnly));
    OFCHECK(!time1.setISOFormattedTime("12:15:30 +01:00", IFC_extendedOnly));
    OFCHECK( time1.setISOFormattedTime("12:15", IFC_extendedOnly));
    OFCHECK(!time1.setISOFormattedTime("1215", IFC_extendedOnly));
    OFCHECK(!time1.setISOFormattedTime("12:15:30+0100", IFC_extendedOnly));
    /* check malformed ISO formatted times (never accepted) */
    OFCHECK(!time1.setISOFormattedTime(" 1:30"));
    OFCHECK(!time1.setISOFormattedTime("12: 5"));
    OFCHECK(!time1.setISOFormattedTime("12:+5"));
    OFCHECK(!time1.setISOFormattedTime("12:15: 5"));
    OFCHECK(!time1.setISOFormattedTime("12:15-30"));
    OFCHECK(!time1.setISOFormattedTime("121530+130"));
    OFCHECK(!time1.setISOFormattedTime("121530+1 00"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30 +01:+0"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30 +01-00"));
    OFCHECK(!time1.setISOFormattedTime("2000-10-31"));
}


OFTEST(ofstd_OFTime_setISOFormattedTimeZone)
{
    OFTime time1, time2;

    /* check basic and extended format */
    OFCHECK(time1.setISOFormattedTimeZone("-0230"));
    OFCHECK_EQUAL(time1.getTimeZone(), -2.5);
    OFCHECK(time2.setISOFormattedTimeZone("+02:30"));
    OFCHECK_EQUAL(time2.getTimeZone(), +2.5);
    OFCHECK(!time2.setISOFormattedTimeZone("02:30"));
    OFCHECK(!time2.setISOFormattedTimeZone("+000"));
    OFCHECK(!time2.setISOFormattedTimeZone("+1:00"));
    OFCHECK(time2.setISOFormattedTimeZone("+1234"));
    OFCHECK(time2.setISOFormattedTimeZone(""));
    OFCHECK(!time2.hasTimeZone());
    /* check negative time zones with zero hours (the sign must not get lost) */
    OFCHECK(time2.setISOFormattedTimeZone("-0030"));
    OFCHECK_EQUAL(time2.getTimeZone(), -0.5);
    OFCHECK(time2.setISOFormattedTimeZone("-00:45"));
    OFCHECK_EQUAL(time2.getTimeZone(), -0.75);
    OFCHECK(time2.setISOFormattedTimeZone("+0030"));
    OFCHECK_EQUAL(time2.getTimeZone(), +0.5);
    OFCHECK(time2.setISOFormattedTimeZone("-0000"));
    OFCHECK_EQUAL(time2.getTimeZone(), 0.0);
    /* check UTC designator "Z" (accepted in all modes) */
    OFCHECK(time2.setISOFormattedTimeZone("+0100"));
    OFCHECK(time2.setISOFormattedTimeZone("Z"));
    OFCHECK_EQUAL(time2.getTimeZone(), 0.0);
    OFCHECK( time2.setISOFormattedTimeZone("Z", IFC_strict));
    OFCHECK( time2.setISOFormattedTimeZone("Z", IFC_basicOnly));
    OFCHECK( time2.setISOFormattedTimeZone("Z", IFC_extendedOnly));
    OFCHECK(!time2.setISOFormattedTimeZone("z"));
    OFCHECK(!time2.setISOFormattedTimeZone(" Z"));
    OFCHECK(!time2.setISOFormattedTimeZone("Z0100"));
    /* check delimiters in ISO formatted time zone (lenient and strict mode) */
    OFCHECK( time2.setISOFormattedTimeZone("+01-00"));
    OFCHECK(!time2.setISOFormattedTimeZone("+01-00", IFC_strict));
    OFCHECK( time2.setISOFormattedTimeZone("+01:00", IFC_strict));
    OFCHECK( time2.setISOFormattedTimeZone("-0100", IFC_strict));
    OFCHECK( time2.setISOFormattedTimeZone("", IFC_strict));
    OFCHECK( time2.setISOFormattedTimeZone("-0100", IFC_basicOnly));
    OFCHECK(!time2.setISOFormattedTimeZone("-01:00", IFC_basicOnly));
    OFCHECK( time2.setISOFormattedTimeZone("", IFC_basicOnly));
    OFCHECK( time2.setISOFormattedTimeZone("-01:00", IFC_extendedOnly));
    OFCHECK(!time2.setISOFormattedTimeZone("-0100", IFC_extendedOnly));
    OFCHECK( time2.setISOFormattedTimeZone("", IFC_extendedOnly));
    /* check malformed ISO formatted time zones (never accepted) */
    OFCHECK(!time2.setISOFormattedTimeZone("+0:100"));
    OFCHECK(!time2.setISOFormattedTimeZone("+01:+0"));
    OFCHECK(!time2.setISOFormattedTimeZone("+1 00"));
    OFCHECK(!time2.setISOFormattedTimeZone("+0100:"));
    OFCHECK(!time2.setISOFormattedTimeZone("+01000"));
    OFCHECK(!time2.setISOFormattedTimeZone("+-0100"));
}


OFTEST(ofstd_OFTime_setSecond)
{
    OFTime time1;
    OFString tmpString;

    /* the fractional part of a second is stored with a precision of one microsecond */
    OFCHECK(time1.setTime(12, 15, 12.001));
    OFCHECK_EQUAL(time1.getMilliSecond(), 1);
    OFCHECK_EQUAL(time1.getMicroSecond(), 1000);
    OFCHECK(time1.setSecond(30.1234567));
    OFCHECK_EQUAL(time1.getMicroSecond(), 123457);
    OFCHECK_EQUAL(time1.getSecond(), OFstatic_cast(double, 30.123457));
    OFCHECK(time1.setSecond(0.0000004));
    OFCHECK(!time1.hasFractionOfSecond());
    /* the rounding never changes the integral part of the second value */
    OFCHECK(time1.setSecond(59.9999996));
    OFCHECK_EQUAL(time1.getIntSecond(), 59);
    OFCHECK_EQUAL(time1.getMicroSecond(), 999999);
    OFCHECK(!time1.hasLeapSecond());
    OFCHECK(time1.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction));
    OFCHECK_EQUAL(tmpString, "12:15:59.999999");
    OFCHECK(time1.setTimeInSeconds(86399.9999996, 0, OFFalse /*normalize*/));
    OFCHECK_EQUAL(time1.getHour(), 23);
    OFCHECK_EQUAL(time1.getMinute(), 59);
    OFCHECK_EQUAL(time1.getIntSecond(), 59);
    OFCHECK_EQUAL(time1.getMicroSecond(), 999999);
    /* the second value is checked after the fractional part has been rounded */
    OFCHECK(time1.setSecond(60.0000004));
    OFCHECK(time1.hasLeapSecond());
    OFCHECK(!time1.setSecond(60.000001));
    OFCHECK(!time1.setSecond(-0.0000004));
}


OFTEST(ofstd_OFTime_setTimeZone)
{
    OFTime time1, time2;
    OFString tmpString;

    /* the time zone is stored with a precision of one minute */
    OFCHECK(time1.setTimeZone(1.0125));
    OFCHECK_EQUAL(time1.getTimeZone(), OFstatic_cast(double, 1.0 + 1.0 / 60));
    OFCHECK(time1.getISOFormattedTimeZone(tmpString));
    OFCHECK_EQUAL(tmpString, "+01:01");
    /* the same value is returned as for a parsed time zone */
    OFCHECK(time2.setISOFormattedTimeZone("+01:01"));
    OFCHECK_EQUAL(time1.getTimeZone(), time2.getTimeZone());
    OFCHECK(time2.setTimeZone(-11, 59));
    OFCHECK_EQUAL(time2.getTimeZone(), OFstatic_cast(double, -(11.0 + 59.0 / 60)));
    /* the minute value is checked separately (the current value is not changed) */
    OFCHECK(!time2.setTimeZone(1, 60));
    OFCHECK(!time2.setTimeZone(-1, 75));
    OFCHECK_EQUAL(time2.getTimeZone(), OFstatic_cast(double, -(11.0 + 59.0 / 60)));
    /* the time zone is checked after it has been rounded */
    OFCHECK(time1.setTimeZone(14.004));
    OFCHECK_EQUAL(time1.getTimeZone(), 14);
    OFCHECK(!time1.setTimeZone(14.01));
    OFCHECK(OFTime::isTimeZoneValid(-12.004));
    OFCHECK(!OFTime::isTimeZoneValid(-12.01));
    /* the time in seconds is computed exactly (based on the time zone in minutes) */
    OFCHECK_EQUAL(OFTime(12, 15, 0, 14.01).getTimeInSeconds(OFTrue /*useTimeZone*/, OFFalse /*normalize*/), -6360);
    /* time values with different time zones are compared exactly */
    OFCHECK_EQUAL(OFTime(0, 0, 59.999999, -(11.0 + 59.0 / 60)), OFTime(23, 59, 59.999999, -12));
    /* the conversion to another time zone is exact */
    OFCHECK(time1.setTime(12, 0, 0, 1.0001));
    OFCHECK(time1.getCoordinatedUniversalTime().getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "11:00:00 +00:00");
}


OFTEST(ofstd_OFTime_setTimeInSeconds)
{
    OFTime time1;

    /* check setting normalized time values */
    OFCHECK(time1.setTimeInSeconds(99999, 0, OFTrue /*normalized*/));
    OFCHECK_EQUAL(time1.getTimeInSeconds(OFTrue /*useTimeZone*/, OFFalse /*normalize*/), 13599);
    OFCHECK(time1.setTimeInHours(99, 0, OFTrue /*normalized*/));
    OFCHECK_EQUAL(time1.getTimeInHours(OFTrue /*useTimeZone*/, OFFalse /*normalize*/), 3);
    /* check setting normalized time values across midnight and invalid values */
    OFCHECK(time1.setTimeInSeconds(-3600, 0, OFTrue /*normalize*/));
    OFCHECK_EQUAL(time1, OFTime(23, 0, 0, 0));
    OFCHECK(!time1.setTimeInSeconds(-3600, 0, OFFalse /*normalize*/));
    OFCHECK(time1.setTimeInHours(-1.5, 0, OFTrue /*normalize*/));
    OFCHECK_EQUAL(time1, OFTime(22, 30, 0, 0));
    OFCHECK(!time1.setTimeInHours(-1.5, 0, OFFalse /*normalize*/));
    OFCHECK(!time1.setTimeInSeconds(OFTime::unspecifiedSecond, 0, OFTrue /*normalize*/));
}
