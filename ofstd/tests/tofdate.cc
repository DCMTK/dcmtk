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
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for class OFDate
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofdate.h"
#include "dcmtk/ofstd/ofdiag.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFDate)
{
    OFDate date1, date2;

    /* general tests of class OFDate (specific methods are tested separately below) */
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
    /* invalid date values are compared component by component */
    OFCHECK(OFDate(2000, 2, 30) == OFDate(2000, 2, 30));
    OFCHECK(OFDate(2000, 2, 30) > OFDate(2000, 2, 29));
    OFCHECK(OFDate(2000, 2, 30) < OFDate(2000, 3, 1));
    OFCHECK(OFDate() < OFDate(0, 1, 1));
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


OFTEST(ofstd_OFDate_getDaysInMonth)
{
    /* check the number of days per month (incl. leap years) */
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 1), 31);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 2), 28);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2000, 2), 29);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(1900, 2), 28);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 4), 30);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 12), 31);
    /* an invalid month results in 0 days */
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 0), 0);
    OFCHECK_EQUAL(OFDate::getDaysInMonth(2001, 13), 0);
    /* the sum of all months is the number of days per year */
    unsigned int days2000 = 0;
    unsigned int days2001 = 0;
    for (unsigned int month = 1; month <= 12; ++month)
    {
        days2000 += OFDate::getDaysInMonth(2000, month);
        days2001 += OFDate::getDaysInMonth(2001, month);
    }
    OFCHECK_EQUAL(days2000, 366);
    OFCHECK_EQUAL(days2001, 365);
}


OFTEST(ofstd_OFDate_getDayOfWeek)
{
    /* check some well-known dates (ISO 8601 numbering: Monday = 1, ..., Sunday = 7) */
    OFCHECK_EQUAL(OFDate(1970, 1, 1).getDayOfWeek(), 4);    // Thursday
    OFCHECK_EQUAL(OFDate(2000, 1, 1).getDayOfWeek(), 6);    // Saturday
    OFCHECK_EQUAL(OFDate(2000, 2, 29).getDayOfWeek(), 2);   // Tuesday
    OFCHECK_EQUAL(OFDate(2000, 12, 31).getDayOfWeek(), 7);  // Sunday
    OFCHECK_EQUAL(OFDate(2001, 12, 31).getDayOfWeek(), 1);  // Monday
    OFCHECK_EQUAL(OFDate(2026, 12, 5).getDayOfWeek(), 6);   // Saturday
    /* check dates of the proleptic Gregorian calendar and the end of the four-digit years */
    OFCHECK_EQUAL(OFDate(1582, 10, 15).getDayOfWeek(), 5);  // Friday
    OFCHECK_EQUAL(OFDate(1, 1, 1).getDayOfWeek(), 1);       // Monday
    OFCHECK_EQUAL(OFDate(0, 1, 1).getDayOfWeek(), 6);       // Saturday
    OFCHECK_EQUAL(OFDate(9999, 12, 31).getDayOfWeek(), 5);  // Friday
    /* consecutive days result in consecutive days of the week */
    OFCHECK_EQUAL(OFDate(2000, 2, 28).getDayOfWeek() % 7 + 1, OFDate(2000, 2, 29).getDayOfWeek());
    OFCHECK_EQUAL(OFDate(2000, 2, 29).getDayOfWeek() % 7 + 1, OFDate(2000, 3, 1).getDayOfWeek());
    /* an invalid date results in 0 */
    OFCHECK_EQUAL(OFDate(2001, 2, 29).getDayOfWeek(), 0);
    OFCHECK_EQUAL(OFDate().getDayOfWeek(), 0);
}


OFTEST(ofstd_OFDate_getDayOfYear)
{
    /* check the first and last day of the year (incl. leap years) */
    OFCHECK_EQUAL(OFDate(2001, 1, 1).getDayOfYear(), 1);
    OFCHECK_EQUAL(OFDate(2001, 12, 31).getDayOfYear(), 365);
    OFCHECK_EQUAL(OFDate(2000, 12, 31).getDayOfYear(), 366);
    /* check days after February (with and without leap day) */
    OFCHECK_EQUAL(OFDate(2000, 2, 29).getDayOfYear(), 60);
    OFCHECK_EQUAL(OFDate(2100, 3, 1).getDayOfYear(), 60);
    OFCHECK_EQUAL(OFDate(2026, 12, 5).getDayOfYear(), 339);
    /* an invalid date results in 0 */
    OFCHECK_EQUAL(OFDate(2001, 2, 29).getDayOfYear(), 0);
    OFCHECK_EQUAL(OFDate().getDayOfYear(), 0);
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


OFTEST(ofstd_OFDate_getISOFormattedDateWithFlags)
{
    const OFDate date1(2000, 12, 31);
    OFString tmpString;

    /* check extended and basic format */
    OFCHECK(date1.getISOFormattedDate(tmpString, IFF_default));
    OFCHECK_EQUAL(tmpString, "2000-12-31");
    OFCHECK(date1.getISOFormattedDate(tmpString, IFF_basicFormat));
    OFCHECK_EQUAL(tmpString, "20001231");
    /* flags for the time component are ignored */
    OFCHECK(date1.getISOFormattedDate(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useUTCDesignator | IFF_useSpaceSeparator | IFF_omitDateTimeSeparator));
    OFCHECK_EQUAL(tmpString, "2000-12-31");
    /* a numeric or boolean value selects the (deprecated) method with boolean parameter */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(date1.getISOFormattedDate(tmpString, 0 /*showDelimiter*/));
    OFCHECK_EQUAL(tmpString, "20001231");
#include DCMTK_DIAGNOSTIC_POP
    /* check invalid date (result variable is cleared) */
    OFCHECK(!OFDate(2000, 12, 32).getISOFormattedDate(tmpString, IFF_default));
    OFCHECK(tmpString.empty());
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
