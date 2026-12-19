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
 *  Purpose: test program for class OFDateTime
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofdatime.h"
#include "dcmtk/ofstd/ofdiag.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFDateTime)
{
    const OFDate date1(2000, 12, 31);
    const OFDate date2;
    const OFTime time1(12, 15, 30, 2);
    const OFTime time2(12, 15, 30.1234);
    OFDateTime dateTime1, dateTime2;

    /* general tests of class OFDateTime (specific methods are tested separately below) */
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

    /* check getting ISO formatted date/time (using the deprecated method) */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString));
    OFCHECK_EQUAL(tmpString, "2000-12-31 12:15:30");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, OFTrue /*showSeconds*/, OFTrue /*showFraction*/, OFTrue /*showTimeZone*/,
        OFFalse /*showDelimiter*/, OFFalse /*createMissingPart*/, "" /*dateTimeSeparator*/, "" /*timeZoneSeparator*/));
    OFCHECK_EQUAL(tmpString, "20001231121530+0200");
    /* check invalid date or time (result variable is cleared) */
    const OFDateTime dateTime2(2000, 12, 31, 24, 0);
    OFCHECK(!dateTime2.getISOFormattedDateTime(tmpString));
    OFCHECK(tmpString.empty());
    const OFDateTime dateTime3(2000, 12, 32, 12, 0);
    OFCHECK(!dateTime3.getISOFormattedDateTime(tmpString));
    OFCHECK(tmpString.empty());
#include DCMTK_DIAGNOSTIC_POP
}


OFTEST(ofstd_OFDateTime_getISOFormattedDateTimeWithFlags)
{
    OFDateTime dateTime1(2000, 12, 31, 12, 15, 30.25, 2);
    OFString tmpString;

    /* check default flags (extended format with seconds and time zone) */
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default));
    OFCHECK_EQUAL(tmpString, "2000-12-31T12:15:30+02:00");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231T121530+0200");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_showFraction));
    OFCHECK_EQUAL(tmpString, "2000-12-31T12:15:30.250000+02:00");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_none));
    OFCHECK_EQUAL(tmpString, "2000-12-31T12:15");
    /* a numeric or boolean value selects the (deprecated) method with boolean parameters */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, 0 /*showSeconds*/));
    OFCHECK_EQUAL(tmpString, "2000-12-31 12:15");
#include DCMTK_DIAGNOSTIC_POP
    /* check space separator (not ISO 8601 compliant, only in extended format) */
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 12:15:30 +02:00");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 12:15:30");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_useSpaceSeparator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231T121530+0200");
    /* check omitted separator (not ISO 8601 compliant, only in basic format) */
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_omitDateTimeSeparator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231121530+0200");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_showFraction | IFF_omitDateTimeSeparator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231121530.250000+0200");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_omitDateTimeSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31T12:15:30+02:00");
    /* check UTC designator */
    OFCHECK(dateTime1.setDateTime(2000, 12, 31, 10, 15, 30, 0.0));
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_useUTCDesignator));
    OFCHECK_EQUAL(tmpString, "2000-12-31T10:15:30Z");
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_useUTCDesignator | IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231T101530Z");
    /* the output can be parsed again */
    OFDateTime dateTime2;
    OFCHECK(dateTime2.setISOFormattedDateTime(tmpString, IFC_strict));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(dateTime1.getISOFormattedDateTime(tmpString, IFF_default | IFF_useUTCDesignator | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 10:15:30Z");
    OFCHECK(dateTime2.setISOFormattedDateTime(tmpString));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    /* check validity of the flags (contradictory flags are resolved as shown above) */
    OFCHECK(IFF_default.isValid());
    OFCHECK((IFF_default | IFF_useSpaceSeparator).isValid());
    OFCHECK((IFF_default | IFF_useUTCDesignator | IFF_omitDateTimeSeparator | IFF_basicFormat).isValid());
    OFCHECK((IFF_showFraction | IFF_useUTCDesignator).isValid());
    OFCHECK(!(IFF_default | IFF_useSpaceSeparator | IFF_basicFormat).isValid());
    OFCHECK(!(IFF_default | IFF_useUTCDesignator | IFF_useSpaceSeparator).isValid());
    OFCHECK(!(IFF_default | IFF_omitDateTimeSeparator).isValid());
    /* check invalid date or time (result variable is cleared) */
    OFCHECK(!OFDateTime(2000, 12, 31, 24, 0).getISOFormattedDateTime(tmpString, IFF_default));
    OFCHECK(tmpString.empty());
    OFCHECK(!OFDateTime(2000, 12, 32, 12, 0).getISOFormattedDateTime(tmpString, IFF_default));
    OFCHECK(tmpString.empty());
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
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530.1234567-0230"));

    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 -02:30"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30. -02:30"));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.1 -02:30"));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.123456 -02:30"));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30.1234567 -02:30"));

    /* check UTC designator "Z" */
    OFCHECK(dateTime1.setISOFormattedDateTime("2000-12-31T10:15:30+00:00"));
    OFCHECK(dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30Z"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(dateTime2.setISOFormattedDateTime("20001231101530Z"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30.1234567Z", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231T101530Z", IFC_basicOnly));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30Z", IFC_extendedOnly));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30Z "));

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
    OFCHECK( dateTime1.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30 +01:00"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30 +01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30+01:00"));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30+01:00", IFC_strict));
    OFCHECK( dateTime2.setISOFormattedDateTime("20001231101530+0100"));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530+0100", IFC_strict));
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
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("20001231101530+0100", IFC_basicOnly));
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_basicOnly));
    OFCHECK( dateTime2.setISOFormattedDateTime("2000-12-31T10:15:30+01:00", IFC_extendedOnly));
    OFCHECK_EQUAL(dateTime1, dateTime2);
    OFCHECK(!dateTime2.setISOFormattedDateTime("2000-12-31 10:15:30 +01:00", IFC_extendedOnly));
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
    Sint64 intSeconds = 0;
    double fraction = 0.0;

    /* invalid date/time value */
    OFCHECK(!dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK(!dateTime.getSecondsSinceUnixEpoch(intSeconds, fraction));
    /* the epoch itself, no time zone (i.e. UTC) */
    OFCHECK(dateTime.setDateTime(1970, 1, 1, 0, 0, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds, fraction));
    OFCHECK_EQUAL(intSeconds, 0);
    OFCHECK_EQUAL(fraction, 0.0);
    /* explicit time zone (UTC) */
    OFCHECK(dateTime.setDateTime(2000, 1, 1, 0, 0, 0, 0.0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946684800);
    /* "overflow" from one day to another, caused by the time zone */
    OFCHECK(dateTime.setDateTime(2000, 1, 1, 0, 30, 0, 1.0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946683000);
    OFCHECK(dateTime.setDateTime(1999, 12, 31, 23, 30, 0));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, 946683000);
    /* fraction of a second before the epoch: rounded down (and not towards zero) */
    OFCHECK(dateTime.setDateTime(1969, 12, 31, 23, 59, 59.5));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds));
    OFCHECK_EQUAL(intSeconds, -1);
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds, fraction));
    OFCHECK_EQUAL(intSeconds, -1);
    OFCHECK_EQUAL(fraction, 0.5);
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
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds, fraction));
    OFCHECK_EQUAL(intSeconds, 978273930);
    OFCHECK_EQUAL(fraction, OFstatic_cast(double, 0.1234));
    /* time zone that is not exactly representable in hours (+01:10) */
    OFCHECK(dateTime.setISOFormattedDateTime("2000-01-01 01:10:00 +01:10"));
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(intSeconds, fraction));
    OFCHECK_EQUAL(intSeconds, 946684800);
    OFCHECK_EQUAL(fraction, 0.0);
}


OFTEST(ofstd_OFDateTime_setSecondsSinceUnixEpoch)
{
    OFDateTime dateTime;
    Sint64 seconds = 0;
    double fraction = 0.0;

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
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds, fraction));
    OFCHECK_EQUAL(seconds, -1);
    OFCHECK_EQUAL(fraction, 0.5);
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
    OFCHECK(dateTime.getSecondsSinceUnixEpoch(seconds, fraction));
    OFCHECK_EQUAL(seconds, OFstatic_cast(Sint64, -12345678901.0));
    OFCHECK_EQUAL(fraction, 0.25);
}


OFTEST(ofstd_OFDateTime_getDateTimeInTimeZone)
{
    OFDateTime dateTime;
    OFString tmpString;

    /* check conversion to other time zones (also across day, month and year boundaries) */
    dateTime = OFDateTime(2000, 12, 31, 12, 15, 30, 2).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 11:15:30 +01:00");
    dateTime = OFDateTime(2001, 1, 1, 0, 15, 0, 0).getDateTimeInTimeZone(-2.5);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 21:45:00 -02:30");
    dateTime = OFDateTime(2025, 12, 31, 23, 30, 0, -1).getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2026-01-01 00:30:00 +00:00");
    /* check the leap day */
    dateTime = OFDateTime(2024, 2, 28, 23, 0, 0, 0).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2024-02-29 00:00:00 +01:00");
    dateTime = OFDateTime(2024, 3, 1, 0, 30, 0, 1).getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2024-02-29 23:30:00 +00:00");
    /* the date/time value is assumed to be UTC if no time zone is specified */
    dateTime = OFDateTime(2000, 1, 1, 0, 0, 0).getDateTimeInTimeZone(-1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "1999-12-31 23:00:00 -01:00");
    /* the fractional part of a second is preserved */
    dateTime = OFDateTime(2000, 12, 31, 23, 59, 59.25, 0).getDateTimeInTimeZone(14);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2001-01-01 13:59:59.250000 +14:00");
    /* the time zone is rounded to full minutes (see class OFTime) */
    dateTime = OFDateTime(2000, 12, 31, 12, 0, 0, 0).getDateTimeInTimeZone(1.0125);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31 13:01:00 +01:01");
    /* the absence of seconds is preserved */
    dateTime = OFDateTime(2000, 12, 31, 23, 30).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2001-01-01 00:30 +01:00");
    OFCHECK(!dateTime.getTime().hasSecond());
    /* a leap second is preserved (also when converting to UTC) */
    dateTime = OFDateTime(2016, 12, 31, 23, 59, 60, 0).getDateTimeInTimeZone(1);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2017-01-01 00:59:60 +01:00");
    dateTime = dateTime.getCoordinatedUniversalDateTime();
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "2016-12-31 23:59:60 +00:00");
    /* check the supported range (years 0 to 9999) */
    dateTime = OFDateTime(9999, 12, 31, 23, 0, 0, 0).getDateTimeInTimeZone(0.5);
    OFCHECK(dateTime.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator));
    OFCHECK_EQUAL(tmpString, "9999-12-31 23:30:00 +00:30");
    OFCHECK(!OFDateTime(9999, 12, 31, 23, 0, 0, 0).getDateTimeInTimeZone(1).isValid());
    OFCHECK(!OFDateTime(0, 1, 1, 0, 30, 0, 0).getDateTimeInTimeZone(-1).isValid());
    /* an invalid date/time value or time zone results in a default date/time object */
    OFCHECK(!OFDateTime(2000, 12, 31, 12, 15, 30, 2).getDateTimeInTimeZone(15).isValid());
    OFCHECK(!OFDateTime().getCoordinatedUniversalDateTime().isValid());
}


OFTEST(ofstd_OFDateTime_isDateTimeValid)
{
    OFDateTime dateTime;

    /* check valid date/time values (with and without optional components) */
    OFCHECK(OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15));
    OFCHECK(OFDateTime::isDateTimeValid(2000, 2, 29, 0, 0, 0));
    OFCHECK(OFDateTime::isDateTimeValid(2016, 12, 31, 23, 59, 60, 0));
    OFCHECK(OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, 30.5, -12));
    OFCHECK(OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, OFTime::unspecifiedSecond, 14));
    /* check invalid date values */
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 13, 1, 12, 15));
    OFCHECK(!OFDateTime::isDateTimeValid(2001, 2, 29, 12, 15));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 4, 31, 12, 15));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 1, 0, 12, 15));
    /* check invalid time values */
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 24, 0));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 12, 60));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, 60.5));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, -1));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, 30, 14.5));
    OFCHECK(!OFDateTime::isDateTimeValid(2000, 12, 31, 12, 15, 30, -12.5));
    /* the result is the same as for setting the date/time value */
    OFCHECK_EQUAL(OFDateTime::isDateTimeValid(2000, 2, 29, 12, 15, 30, 1), dateTime.setDateTime(2000, 2, 29, 12, 15, 30, 1));
    OFCHECK_EQUAL(OFDateTime::isDateTimeValid(2001, 2, 29, 12, 15, 30, 1), dateTime.setDateTime(2001, 2, 29, 12, 15, 30, 1));
    OFCHECK_EQUAL(OFDateTime::isDateTimeValid(2000, 2, 29, 12, 15, 30, 15), dateTime.setDateTime(2000, 2, 29, 12, 15, 30, 15));
    /* the current value is not changed by an invalid date/time value */
    OFCHECK_EQUAL(dateTime, OFDateTime(2000, 2, 29, 12, 15, 30, 1));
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
    date1.getISOFormattedDate(tmpString, IFF_basicFormat);
    COUT << "current date (YYYYMMDD): " << tmpString << OFendl;
    COUT << "current year: " << date1.getYear() << OFendl;
    COUT << "current month: " << date1.getMonth() << OFendl;
    COUT << "current day: " << date1.getDay() << OFendl;
    COUT << OFendl;

    /* output current time */
    time1.setCurrentTime();
    COUT << "current time (default): " << time1 << OFendl;
    time1.getISOFormattedTime(tmpString, IFF_none);
    COUT << "current time (HH:MM): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, IFF_showSeconds);
    COUT << "current time (HH:MM:SS): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showTimeZone);
    COUT << "current time (HH:MM:SS&ZZ:ZZ): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction);
    COUT << "current time (HH:MM:SS.FFFFFF): " << tmpString << OFendl;
    time1.getISOFormattedTime(tmpString, IFF_basicFormat | IFF_showSeconds | IFF_showFraction | IFF_showTimeZone);
    COUT << "current time (HHMMSS.FFFFFF&ZZZZ): " << tmpString << OFendl;
    COUT << "current time in UTC: " << time1.getCoordinatedUniversalTime() << OFendl;
    COUT << "current hour: " << time1.getHour() << OFendl;
    COUT << "current minute: " << time1.getMinute() << OFendl;
    COUT << "current second: " << time1.getSecond() << OFendl;
    COUT << "current int second: " << time1.getIntSecond() << OFendl;
    COUT << "current millisecond: " << time1.getMilliSecond() << OFendl;
    COUT << "current microsecond: " << time1.getMicroSecond() << OFendl;
    COUT << "current time zone: " << time1.getTimeZone() << OFendl;
    COUT << "current time in hours: " << time1.getTimeInHours() << OFendl;
    COUT << "current time in seconds: " << time1.getTimeInSeconds() << OFendl;
    COUT << OFendl;

    /* output current date/time */
    dateTime1.setDateTime(date1, time1);
    COUT << "current date/time (default): " << dateTime1 << OFendl;
    dateTime1.getISOFormattedDateTime(tmpString, IFF_showSeconds | IFF_showTimeZone);
    COUT << "current date/time (YYYY-MM-DDTHH:MM:SS&ZZ:ZZ): " << tmpString << OFendl;
    dateTime1.getISOFormattedDateTime(tmpString, IFF_basicFormat | IFF_omitDateTimeSeparator | IFF_showSeconds | IFF_showFraction |
        IFF_showTimeZone | IFF_createMissingPart);
    COUT << "current date/time (YYYYMMDDHHMMSS.FFFFFF&ZZZZ): " << tmpString << OFendl;
#endif
