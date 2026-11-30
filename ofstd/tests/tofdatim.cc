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
 *  Purpose: test program for classes OFDate, OFTime and OFDateTime
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofdate.h"
#include "dcmtk/ofstd/oftime.h"
#include "dcmtk/ofstd/ofdatime.h"

#include <cmath>                      /* for fabs() */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFDate)
{
    OFDate date1, date2;

    /* test OFDate */
    OFCHECK(!date1.isValid());
    OFCHECK(!date1.setDate(2000, 13, 1));
    OFCHECK(date1.setDate(2000, 12, 31));
    OFCHECK_EQUAL(date1.getYear(), 2000);
    OFCHECK_EQUAL(date1.getMonth(), 12);
    OFCHECK_EQUAL(date1.getDay(), 31);
    OFCHECK_EQUAL(date1, OFDate(2000, 12, 31));
    date2 = date1;
    OFCHECK_EQUAL(date1, date2);
    OFCHECK(!(date1 != date2));
    date2.clear();
    OFCHECK(!date2.isValid());
    OFCHECK(date1 < OFDate(2001, 1, 1));
}


OFTEST(ofstd_OFDate_isLeapYear)
{
    /* check leap years according to the Gregorian calendar */
    OFCHECK( OFDate::isLeapYear(2000));
    OFCHECK( OFDate::isLeapYear(2004));
    OFCHECK( OFDate::isLeapYear(2400));
    OFCHECK(!OFDate::isLeapYear(1900));
    OFCHECK(!OFDate::isLeapYear(2001));
    OFCHECK(!OFDate::isLeapYear(2100));
    /* check the year of the currently stored date (if valid) */
    OFCHECK( OFDate(2000, 12, 31).hasLeapYear());
    OFCHECK(!OFDate(2001, 1, 1).hasLeapYear());
    OFCHECK(!OFDate(2000, 2, 30).hasLeapYear());
    OFCHECK(!OFDate().hasLeapYear());
}


OFTEST(ofstd_OFDate_isDateValid)
{
    OFDate date;

    /* check the number of days per month (incl. leap years) */
    OFCHECK( date.setDate(2000, 1, 31));
    OFCHECK(!date.setDate(2000, 4, 31));
    OFCHECK( date.setDate(2000, 4, 30));
    OFCHECK(!date.setDate(2000, 2, 30));
    OFCHECK( date.setDate(2000, 2, 29));
    OFCHECK(!date.setDate(2001, 2, 29));
    OFCHECK( date.setDate(2001, 2, 28));
    OFCHECK( date.setDate(2004, 2, 29));
    OFCHECK(!date.setDate(1900, 2, 29));
    OFCHECK(!date.setDate(2100, 2, 29));
    OFCHECK(!date.setDate(2000, 1, 0));
    OFCHECK(!date.setDate(2000, 0, 1));
    OFCHECK(!OFDate(2000, 6, 31).isValid());
    OFCHECK( OFDate(2000, 12, 31).isValid());
    /* the individual setters also check the resulting date */
    OFCHECK( date.setDate(2000, 1, 31));
    OFCHECK(!date.setMonth(2));
    OFCHECK( date.setDate(2000, 2, 29));
    OFCHECK(!date.setYear(2001));
    OFCHECK_EQUAL(date, OFDate(2000, 2, 29));
}


OFTEST(ofstd_OFDate_setISOFormattedDate)
{
    const OFDate date1(2000, 12, 31);
    OFDate date2;

    /* check basic and extended format */
    OFCHECK(date2.setISOFormattedDate("20001231"));
    OFCHECK_EQUAL(date1, date2);
    OFCHECK(date2.setISOFormattedDate("2000-12-31"));
    OFCHECK_EQUAL(date1, date2);
    OFCHECK(date2.setISOFormattedDate("2000.12.31"));
    /* check delimiters in ISO formatted date (lenient and strict mode) */
    OFCHECK( date2.setISOFormattedDate("2000/12/31"));
    OFCHECK_EQUAL(date1, date2);
    OFCHECK(!date2.setISOFormattedDate("2000/12/31", IFC_strict));
    OFCHECK( date2.setISOFormattedDate("2000-12-31", IFC_strict));
    OFCHECK(!date2.setISOFormattedDate("2000.12.31", IFC_strict));
    OFCHECK( date2.setISOFormattedDate("20001231", IFC_strict));
    OFCHECK_EQUAL(date1, date2);
    /* check basic and extended format only */
    OFCHECK( date2.setISOFormattedDate("20001231", IFC_basicOnly));
    OFCHECK(!date2.setISOFormattedDate("2000-12-31", IFC_basicOnly));
    OFCHECK( date2.setISOFormattedDate("2000-12-31", IFC_extendedOnly));
    OFCHECK(!date2.setISOFormattedDate("20001231", IFC_extendedOnly));
    OFCHECK(!date2.setISOFormattedDate("2000.12.31", IFC_extendedOnly));
    /* check malformed ISO formatted dates (never accepted) */
    OFCHECK(!date2.setISOFormattedDate("2000-12.31"));
    OFCHECK(!date2.setISOFormattedDate("2000112131"));
    OFCHECK(!date2.setISOFormattedDate("2000-1-031"));
    OFCHECK(!date2.setISOFormattedDate("2000- 1-31"));
    OFCHECK(!date2.setISOFormattedDate("2000-+1-31"));
    OFCHECK(!date2.setISOFormattedDate("2000+131"));
    OFCHECK(!date2.setISOFormattedDate("2000 1 1"));
    /* check dates that do not exist (never accepted) */
    OFCHECK(!date2.setISOFormattedDate("2001-02-29"));
    OFCHECK(!date2.setISOFormattedDate("20000431"));
    OFCHECK( date2.setISOFormattedDate("2000-02-29"));
}


OFTEST(ofstd_OFTime)
{
    OFTime time1, time2;

    /* test OFTime */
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
    OFCHECK_EQUAL(time2.getSecond(), 30.1234);
    OFCHECK_EQUAL(time2.getIntSecond(), 30);
    OFCHECK(time2.setSecond(30.25));
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.25);
    OFCHECK(time2.setSecond(60));
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.0);
    time2.clearSecond();
    OFCHECK_EQUAL(time2.getFractionOfSecond(), 0.0);
}


OFTEST(ofstd_OFTime_getCoordinatedUniversalTime)
{
    OFTime time1;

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
}


OFTEST(ofstd_OFTime_getISOFormattedTime)
{
    OFTime time1;
    OFString tmpString;

    /* check getting ISO formatted time/time zone */
    OFCHECK(time1.setISOFormattedTime("12:15:30"));
    OFCHECK(time1.setTimeZone(+1.0));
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
}


OFTEST(ofstd_OFTime_getTimeInTimeZone)
{
    OFTime time1;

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
    time1 = time1.getCoordinatedUniversalTime();
    OFCHECK_EQUAL(time1.getHour(), 23);
    OFCHECK_EQUAL(time1.getMinute(), 59);
    OFCHECK(time1.hasLeapSecond());
    OFCHECK_EQUAL(time1.getTimeZone(), 0);
    /* an invalid time or time zone results in a default time object */
    time1 = OFTime(12, 15, 30, 2).getTimeInTimeZone(15);
    OFCHECK_EQUAL(time1.getHour(), 0);
    OFCHECK(!time1.hasTimeZone());
    time1 = OFTime(25, 0, 0, 0).getTimeInTimeZone(1);
    OFCHECK_EQUAL(time1.getHour(), 0);
    OFCHECK(!time1.hasTimeZone());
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
    OFCHECK( OFTime::isLeapSecond(60.5));
    OFCHECK(!OFTime::isLeapSecond(59.999999));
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
    OFCHECK(!time1.setISOFormattedTime("121530.1234567"));

    OFCHECK( time1.setISOFormattedTime("12:15:30"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30."));
    OFCHECK( time1.setISOFormattedTime("12:15:30.1"));
    OFCHECK( time1.setISOFormattedTime("12:15:30.123456"));
    OFCHECK(!time1.setISOFormattedTime("12:15:30.1234567"));

    OFCHECK( time1.setISOFormattedTime("121530+0100"));
    OFCHECK(!time1.setISOFormattedTime("121530.+0100"));
    OFCHECK( time1.setISOFormattedTime("121530.1+0100"));
    OFCHECK( time1.setISOFormattedTime("121530.123456+0100"));
    OFCHECK(!time1.setISOFormattedTime("121530.1234567+0100"));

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
    OFCHECK( time1.setISOFormattedTime("12:15:30 +01:00", IFC_strict));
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
    OFCHECK( time1.setISOFormattedTime("12:15:30 +01:00", IFC_extendedOnly));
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


OFTEST(ofstd_OFDateTime)
{
    const OFDate date1(2000, 12, 31);
    const OFDate date2;
    const OFTime time1(12, 15, 30, 2);
    const OFTime time2(12, 15, 30.1234);
    OFDateTime dateTime1, dateTime2;

    /* test OFDateTime */
    OFCHECK(!dateTime1.isValid());
    OFCHECK(dateTime1.setDateTime(date1, time1));
    OFCHECK(dateTime1.isValid());
    OFCHECK(!dateTime1.setDateTime(2000, 13, 1, 24, 0, 0));
    OFCHECK(!dateTime1.setDateTime(date2, time2));
    OFCHECK(dateTime1.setDateTime(date1, time1));
    OFCHECK_EQUAL(dateTime1.getDate(), date1);
    OFCHECK(!(dateTime1.getTime() != time1));
    dateTime2 = dateTime1;
    OFCHECK_EQUAL(dateTime1, dateTime2);
}


OFTEST(ofstd_OFDateTime_comparisonOperators)
{
    /* 2000-12-31 12:15:30 +02:00 is 2000-12-31 10:15:30 in UTC */
    const OFDateTime dateTime1(2000, 12, 31, 12, 15, 30, 2);

    /* compare with itself */
    OFCHECK(dateTime1 == dateTime1);
    OFCHECK(!(dateTime1 != dateTime1));
    OFCHECK(!(dateTime1 < dateTime1));
    OFCHECK(dateTime1 <= dateTime1);
    OFCHECK(dateTime1 >= dateTime1);
    OFCHECK(!(dateTime1 > dateTime1));
    /* compare with the same point in time in other time zones (also on another day) */
    OFCHECK(dateTime1 == OFDateTime(2000, 12, 31, 10, 15, 30, 0));
    OFCHECK(dateTime1 == OFDateTime(2001, 1, 1, 0, 15, 30, 14));
    OFCHECK(dateTime1 == OFDateTime(2000, 12, 30, 22, 15, 30, -12));
    OFCHECK(!(dateTime1 != OFDateTime(2001, 1, 1, 0, 15, 30, 14)));
    OFCHECK(dateTime1 <= OFDateTime(2001, 1, 1, 0, 15, 30, 14));
    OFCHECK(dateTime1 >= OFDateTime(2000, 12, 30, 22, 15, 30, -12));
    OFCHECK(dateTime1 == dateTime1.getCoordinatedUniversalDateTime());
    OFCHECK(dateTime1 == dateTime1.getDateTimeInTimeZone(-12));
    /* compare with earlier and later points in time (also on another day) */
    OFCHECK(dateTime1 != OFDateTime(2001, 1, 1, 0, 15, 30, 12));
    OFCHECK(dateTime1 < OFDateTime(2001, 1, 1, 0, 15, 30, 2));
    OFCHECK(dateTime1 <= OFDateTime(2001, 1, 1, 0, 15, 30, 12));
    OFCHECK(dateTime1 > OFDateTime(2001, 1, 1, 0, 15, 0, 14));
    OFCHECK(dateTime1 >= OFDateTime(2001, 1, 1, 0, 15, 0, 14));
    OFCHECK(dateTime1 < OFDateTime(2000, 12, 30, 22, 16, 0, -12));
    OFCHECK(OFDateTime(2000, 12, 31, 12, 15, 30, -.5) > dateTime1);
    OFCHECK(OFDateTime(2000, 12, 31, 12, 15, 30, -.5) >= dateTime1);
    /* the time zone can also change the month and year (incl. leap day) */
    OFCHECK(OFDateTime(2000, 3, 1, 0, 30, 0, 1) == OFDateTime(2000, 2, 29, 23, 30, 0, 0));
    OFCHECK(OFDateTime(2001, 3, 1, 0, 30, 0, 1) == OFDateTime(2001, 2, 28, 23, 30, 0, 0));
    OFCHECK(OFDateTime(2001, 1, 1, 0, 30, 0, 1) < OFDateTime(2000, 12, 31, 23, 45, 0, 0));
    /* compare the fractional part of a second (also for a large number of seconds) */
    OFCHECK(OFDateTime(2000, 12, 31, 12, 15, 30.5, 2) == OFDateTime(2001, 1, 1, 0, 15, 30.5, 14));
    OFCHECK(OFDateTime(2000, 12, 31, 12, 15, 30.5, 2) < OFDateTime(2001, 1, 1, 0, 15, 30.500001, 14));
    OFCHECK(OFDateTime(9999, 12, 31, 23, 59, 59.999998, 0) < OFDateTime(9999, 12, 31, 23, 59, 59.999999, 0));
    /* values without time zone are assumed to be UTC, without seconds to have 0 seconds */
    OFCHECK(OFDateTime(2000, 12, 31, 10, 15, 30) == dateTime1);
    OFCHECK(OFDateTime(2000, 12, 31, 10, 15) == OFDateTime(2000, 12, 31, 10, 15, 0, 0));
    /* the leap second is between the last second of a day and the first second of the next day */
    OFCHECK(OFDateTime(2016, 12, 31, 23, 59, 60, 0) > OFDateTime(2016, 12, 31, 23, 59, 59, 0));
    OFCHECK(OFDateTime(2016, 12, 31, 23, 59, 60, 0) < OFDateTime(2017, 1, 1, 0, 0, 0, 0));
    OFCHECK(OFDateTime(2016, 12, 31, 23, 59, 60, 0) != OFDateTime(2017, 1, 1, 0, 0, 0, 0));
    OFCHECK(OFDateTime(2016, 12, 31, 23, 59, 60, 0) == OFDateTime(2017, 1, 1, 0, 59, 60, 1));
    /* invalid values are less than valid ones, and identical invalid values are equal */
    OFCHECK(OFDateTime() == OFDateTime());
    OFCHECK(OFDateTime() < dateTime1);
    OFCHECK(OFDateTime(2000, 13, 1, 0, 0, 0, 0) < dateTime1);
    OFCHECK(dateTime1 > OFDateTime(2000, 13, 1, 0, 0, 0, 0));
    OFCHECK(OFDateTime(2000, 12, 31, 25, 0, 0, 0) < OFDateTime(2000, 12, 31, 1, 0, 0, 0));
    OFCHECK(OFDateTime(2000, 2, 30, 10, 0, 0, 0) < OFDateTime(2000, 3, 1, 10, 0, 0, 0));
    OFCHECK(OFDateTime(2000, 2, 30, 10, 0, 0, 0) != OFDateTime(2000, 3, 1, 10, 0, 0, 0));
    /* the order is consistent, also in case of invalid values (here: 60.5 seconds) */
    const OFDateTime dateTimeA(2001, 1, 1, 0, 15, 0, 12);
    const OFDateTime dateTimeB(2000, 12, 31, 13, 0, 0, 0);
    const OFDateTime dateTimeC(2000, 12, 31, 14, 0, 60.5, 0);
    OFCHECK(dateTimeA < dateTimeB);
    OFCHECK(dateTimeC < dateTimeA);
    OFCHECK(dateTimeC < dateTimeB);
}


OFTEST(ofstd_OFDateTime_getISOFormattedDateTime)
{
    const OFDateTime dateTime1(2000, 12, 31, 12, 15, 30, 2);
    OFString tmpString;

    /* check getting ISO formatted date/time */
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString));
    OFCHECK_EQUAL(tmpString, "2000-12-31 12:15:30");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/,
        OFFalse /*showDelimiter*/, OFFalse /*createMissingPart*/, "" /*dateTimeSeparator*/, "" /*timeZoneSeparator*/));
    OFCHECK_EQUAL(tmpString, "20001231121530+0200");
}


OFTEST(ofstd_OFDateTime_setISOFormattedDateTime)
{
    OFDateTime dateTime1(2000, 12, 31, 12, 15, 30, 2);
    OFDateTime dateTime2;

    /* check basic and extended format */
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30" /*timeZone: 0*/));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(dateTime2.setISOFormattedDateTime("2000.12.31  10-15-30" /*timeZone: 0*/));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00"));
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -02:30"));
    OFCHECK(dateTime1.setISOFormattedDateTime("2000-12-31T10:15:30+01:00"));
    OFCHECK(dateTime2.setISOFormattedDateTime("20001231101530+0100"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    /* negative time zone with zero hours */
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -00:30"));
    OFCHECK_EQUAL(dateTime2.getTime().getTimeZone(), -0.5);
    /* the "seconds" part is optional, also if time zone is present */
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31 10:15 -02:30"));
    OFCHECK(dateTime2.setISOFormattedDateTime("200012311015+0100"));

    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530-0230"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530.-0230"));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530.1-0230"));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530.123456-0230"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530.1234567-0230"));

    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -02:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30. -02:30"));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.1 -02:30"));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.123456 -02:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.1234567 -02:30"));

    /* check if date is restored in case setting time failed */
    OFCHECK( dateTime2.setISOFormattedDateTime("2345-12-31 10:15:30 -02:30"));
    const OFDate preDate = dateTime2.getDate();
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -02:3"));
    const OFDate postDate = dateTime2.getDate();
    OFCHECK_EQUAL(preDate, postDate);

    /* check handling of beginning and/or trailing spaces */
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  2000-12-31 10:15:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  2000-12-31 10:15:30  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  20001231101530"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  20001231101530  "));

    OFCHECK(!dateTime2.setISOFormattedDateTime("  2000-12-31 10:15:30 -02:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  2000-12-31 10:15:30 -02:30  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -02:30  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  20001231101530-0230"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("  20001231101530-0230  "));
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530-0230  "));

    /* check separators in ISO formatted date/time (lenient and strict mode) */
    OFCHECK( dateTime1.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_strict));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30 +01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30+01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530+0100", IFC_strict));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31, 10:15:30 +01:00"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31, 10:15:30 +01:00", IFC_strict));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31  10:15:30", IFC_strict));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000.12.31 10:15:30", IFC_strict));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000.12.31  10-15-30", IFC_strict));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31t10:15:30", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231T101530+0100", IFC_strict));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    /* check basic and extended format only */
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231T101530+0100", IFC_basicOnly));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530+0100", IFC_basicOnly));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_basicOnly));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_extendedOnly));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00", IFC_extendedOnly));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231T101530+0100", IFC_extendedOnly));
    /* date, time and time zone formats can only be combined freely in lenient mode */
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231 10:15:30 +0100"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231 10:15:30 +0100", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-3110:15:30+01:00"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-3110:15:30+01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231 101530+0100"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231 101530+0100", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30-0100"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30-0100", IFC_strict));
    /* check malformed ISO formatted date/time values (never accepted) */
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000- 1-31 10:15:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12.31 10:15:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10: 5:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +0:100"));
}


OFTEST(ofstd_OFDateTime_getSecondsSinceUnixEpoch)
{
    OFDateTime dateTime;
    double seconds = 0;
    Sint64 intSeconds = 0;

    /* invalid date/time value */
    OFCHECK(!dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK(!dateTime.getSecondsSinceUnixEpoch(intSeconds));
    /* the epoch itself, no time zone (i.e. UTC) */
    OFCHECK(dateTime.setDateTime(1970, 1, 1, 0, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK_EQUAL(seconds, 0.0);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 0);
    /* explicit time zone (UTC) */
    OFCHECK(dateTime.setDateTime(2000, 1, 1, 0, 0, 0, 0.0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946684800);
    /* "overflow" from one day to another, caused by the time zone */
    OFCHECK(dateTime.setDateTime(2000, 1, 1, 0, 30, 0, 1.0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK_EQUAL(seconds, 946683000.0);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946683000);
    OFCHECK(dateTime.setDateTime(1999, 12, 31, 23, 30, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946683000);
    /* fraction of a second before the epoch: rounded down (and not towards zero) */
    OFCHECK(dateTime.setDateTime(1969, 12, 31, 23, 59, 59.5));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK_EQUAL(seconds, -0.5);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, -1);
    /* beyond the range of a signed 32-bit "time_t" value */
    OFCHECK(dateTime.setDateTime(2038, 1, 19, 3, 14, 8));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, OFstatic_cast(Sint64, 2147483648.0));
    /* leap years and dates long before or after the epoch */
    OFCHECK(dateTime.setDateTime(2024, 2, 29, 12, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 1709208000);
    OFCHECK(dateTime.setDateTime(1900, 1, 1, 0, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, OFstatic_cast(Sint64, -2208988800.0));
    OFCHECK(dateTime.setDateTime(2100, 3, 1, 0, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, OFstatic_cast(Sint64, 4107542400.0));
    OFCHECK(dateTime.setDateTime(1, 1, 1, 0, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, OFstatic_cast(Sint64, -62135596800.0));
    /* fraction of a second and negative time zone */
    OFCHECK(dateTime.setISOFormattedDateTime("2000-12-31 12:15:30.1234 -02:30"));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK(fabs(seconds - 978273930.1234) < 0.000001);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 978273930);
    /* time zone that is not exactly representable in hours (+01:10) */
    OFCHECK(dateTime.setISOFormattedDateTime("2000-01-01 01:10:00 +01:10"));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK(fabs(seconds - 946684800.0) < 0.000001);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946684800);
}


OFTEST(ofstd_OFDateTime_setSecondsSinceUnixEpoch)
{
    OFDateTime dateTime;
    Sint64 seconds = 0;
    double secondsWithFraction = 0;

    /* check the "Unix Epoch" itself (the result is always in UTC) */
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(0));
    OFCHECK_EQUAL(dateTime.getDate(), OFDate(1970, 1, 1));
    OFCHECK_EQUAL(dateTime.getTime().getHour(), 0);
    OFCHECK_EQUAL(dateTime.getTime().getMinute(), 0);
    OFCHECK_EQUAL(dateTime.getTime().getSecond(), 0);
    OFCHECK_EQUAL(dateTime.getTime().getTimeZone(), 0);
    /* check some well-known points in time */
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(946684800));
    OFCHECK_EQUAL(dateTime, OFDateTime(2000, 1, 1, 0, 0, 0, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(951782400));
    OFCHECK_EQUAL(dateTime, OFDateTime(2000, 2, 29, 0, 0, 0, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(978264930));
    OFCHECK_EQUAL(dateTime, OFDateTime(2000, 12, 31, 12, 15, 30, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, 2147483648.0)));
    OFCHECK_EQUAL(dateTime, OFDateTime(2038, 1, 19, 3, 14, 8, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, 4107542400.0)));
    OFCHECK_EQUAL(dateTime, OFDateTime(2100, 3, 1, 0, 0, 0, 0));
    /* check values before the epoch (incl. the fractional part of a second) */
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(-1));
    OFCHECK_EQUAL(dateTime, OFDateTime(1969, 12, 31, 23, 59, 59, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(-1, 0.5));
    OFCHECK_EQUAL(dateTime, OFDateTime(1969, 12, 31, 23, 59, 59.5, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(secondsWithFraction));
    OFCHECK_EQUAL(secondsWithFraction, -0.5);
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, -2208988800.0)));
    OFCHECK_EQUAL(dateTime, OFDateTime(1900, 1, 1, 0, 0, 0, 0));
    /* check the supported range (years 0 to 9999) */
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, -62167219200.0)));
    OFCHECK_EQUAL(dateTime, OFDateTime(0, 1, 1, 0, 0, 0, 0));
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, 253402300799.0), 0.999999));
    OFCHECK_EQUAL(dateTime, OFDateTime(9999, 12, 31, 23, 59, 59.999999, 0));
    OFCHECK(!dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, -62167219201.0)));
    OFCHECK(!dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, 253402300800.0)));
    /* check invalid fractional parts (the current value is not changed) */
    OFCHECK(!dateTime.setSecondsSinceUnixEpoch(0, 1.0));
    OFCHECK(!dateTime.setSecondsSinceUnixEpoch(0, -0.1));
    OFCHECK_EQUAL(dateTime, OFDateTime(9999, 12, 31, 23, 59, 59.999999, 0));
    /* check the roundtrip with getSecondsSinceUnixEpoch() */
    OFCHECK(dateTime.setSecondsSinceUnixEpoch(OFstatic_cast(Sint64, -12345678901.0), 0.25));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds));
    OFCHECK_EQUAL(seconds, OFstatic_cast(Sint64, -12345678901.0));
    OFCHECK_EQUAL(dateTime.getTime().getFractionOfSecond(), 0.25);
}


OFTEST(ofstd_OFDateTime_getDateTimeInTimeZone)
{
    OFDateTime dateTime;
    OFString tmpString;

    /* check conversion to other time zones (also across day, month and year boundaries) */
    dateTime = OFDateTime(2000, 12, 31, 12, 15, 30, 2).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2000-12-31 11:15:30 +01:00");
    dateTime = OFDateTime(2001, 1, 1, 0, 15, 0, 0).getDateTimeInTimeZone(-2.5);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2000-12-31 21:45:00 -02:30");
    dateTime = OFDateTime(2025, 12, 31, 23, 30, 0, -1).getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2026-01-01 00:30:00 +00:00");
    /* check the leap day */
    dateTime = OFDateTime(2024, 2, 28, 23, 0, 0, 0).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2024-02-29 00:00:00 +01:00");
    dateTime = OFDateTime(2024, 3, 1, 0, 30, 0, 1).getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2024-02-29 23:30:00 +00:00");
    /* the date/time value is assumed to be UTC if no time zone is specified */
    dateTime = OFDateTime(2000, 1, 1, 0, 0, 0).getDateTimeInTimeZone(-1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "1999-12-31 23:00:00 -01:00");
    /* the fractional part of a second is preserved */
    dateTime = OFDateTime(2000, 12, 31, 23, 59, 59.25, 0).getDateTimeInTimeZone(14);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2001-01-01 13:59:59.250000 +14:00");
    /* the absence of seconds is preserved */
    dateTime = OFDateTime(2000, 12, 31, 23, 30).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2001-01-01 00:30 +01:00");
    OFCHECK(!dateTime.getTime().hasSecond());
    /* a leap second is preserved (also when converting to UTC) */
    dateTime = OFDateTime(2016, 12, 31, 23, 59, 60, 0).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2017-01-01 00:59:60 +01:00");
    dateTime = dateTime.getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "2016-12-31 23:59:60 +00:00");
    /* check the supported range (years 0 to 9999) */
    dateTime = OFDateTime(9999, 12, 31, 23, 0, 0, 0).getDateTimeInTimeZone(0.5);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/));
    OFCHECK_EQUAL(tmpString, "9999-12-31 23:30:00 +00:30");
    OFCHECK(!OFDateTime(9999, 12, 31, 23, 0, 0, 0).getDateTimeInTimeZone(1).isValid());
    OFCHECK(!OFDateTime(0, 1, 1, 0, 30, 0, 0).getDateTimeInTimeZone(-1).isValid());
    /* an invalid date/time value or time zone results in a default date/time object */
    OFCHECK(!OFDateTime(2000, 12, 31, 12, 15, 30, 2).getDateTimeInTimeZone(15).isValid());
    OFCHECK(!OFDateTime().getCoordinatedUniversalDateTime().isValid());
}


// These tests check that getting the current date and time works.
// The results for this cannot(?) be verified automatically.
#if 0
    OFDate date1;
    OFTime time1;
    OFDateTime dateTime1;
    OFString tmpString;

    /* output current date */
    COUT << OFendl;
    date1.setCurrentDate();
    COUT << "current date (default): " << date1 << OFendl;
    date1.getISOFormattedDate(tmpString, OFFalse /*delimiter*/);
    COUT << "current date (YYYYMMDD): " << tmpString << OFendl;
    COUT << "current year: " << date1.getYear() << OFendl;
    COUT << "current month: " << date1.getMonth() << OFendl;
    COUT << "current day: " << date1.getDay() << OFendl;
    COUT << OFendl;

    /* output current time */
    time1.setCurrentTime();
    COUT << "current time (default): " << time1 << OFendl;
    time1.getISOFormattedTime(tmpString, OFFalse /*seconds*/);
    COUT << "current time (HH:MM): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, OFTrue /*seconds*/, OFFalse /*fraction*/);
    COUT << "current time (HH:MM:SS): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, OFTrue /*seconds*/, OFFalse /*fraction*/, OFTrue /*timeZone*/, OFTrue /*delimiter*/);
    COUT << "current time (HH:MM:SS&ZZ:ZZ): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, OFTrue /*seconds*/, OFTrue /*fraction*/, OFFalse /*timeZone*/, OFTrue /*delimiter*/);
    COUT << "current time (HH:MM:SS.FFFFFF): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, OFTrue /*seconds*/, OFTrue /*fraction*/, OFTrue /*timeZone*/, OFFalse /*delimiter*/);
    COUT << "current time (HHMMSS.FFFFFF&ZZZZ): " << tmpString << OFendl;
    COUT << "current time in UTC: " << time1.getCoordinatedUniversalTime() << OFendl;
    COUT << "current hour: " << time1.getHour() << OFendl;
    COUT << "current minute: " << time1.getMinute() << OFendl;
    COUT << "current second: " << time1.getSecond() << OFendl;
    COUT << "current int second: " << time1.getIntSecond() << OFendl;
    COUT << "current milli second: " << time1.getMilliSecond() << OFendl;
    COUT << "current micro second: " << time1.getMicroSecond() << OFendl;
    COUT << "current time zone: " << time1.getTimeZone() << OFendl;
    COUT << "current time in hours: " << time1.getTimeInHours() << OFendl;
    COUT << "current time in seconds: " << time1.getTimeInSeconds() << OFendl;
    COUT << OFendl;

    /* output current date/time */
    dateTime1.setDateTime(date1, time1);
    COUT << "current date/time (default): " << dateTime1 << OFendl;
    dateTime1.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFFalse /*showFraction*/, OFTrue /*showTimeZone*/);
    COUT << "current date/time (YYYY-MM-DD HH:MM:SS&ZZ:ZZ): " << tmpString << OFendl;
    dateTime1.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/,
        OFFalse /*showDelimiter*/, OFTrue /*createMissingPart*/, /*showDelimiter*/, "" /*dateTimeSeparator*/);
    COUT << "current date/time (YYYYMMDDHHMMSS.FFFFFF&ZZZZ): " << tmpString << OFendl;
#endif
