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
 *  Purpose: Class for date functions (Source)
 *
 */


#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/ofdate.h"
#include "dcmtk/ofstd/ofstdinc.h"
#include "dcmtk/ofstd/ofstd.h"
#include <ctime>


/*------------------*
 *  implementation  *
 *------------------*/

OFDate::OFDate()
  : Year(0),
    Month(0),
    Day(0)
{
}


OFDate::OFDate(const OFDate &dateVal)
  : Year(dateVal.Year),
    Month(dateVal.Month),
    Day(dateVal.Day)
{
}


OFDate::OFDate(const unsigned int year,
               const unsigned int month,
               const unsigned int day)
  : Year(year),
    Month(month),
    Day(day)
{
}


OFDate::~OFDate()
{
}


OFDate &OFDate::operator=(const OFDate &dateVal)
{
    Year = dateVal.Year;
    Month = dateVal.Month;
    Day = dateVal.Day;
    return *this;
}


OFBool OFDate::operator==(const OFDate &dateVal) const
{
    return (Year == dateVal.Year) && (Month == dateVal.Month) && (Day == dateVal.Day);
}


OFBool OFDate::operator!=(const OFDate &dateVal) const
{
    return (Year != dateVal.Year) || (Month != dateVal.Month) || (Day != dateVal.Day);
}


OFBool OFDate::operator<(const OFDate &dateVal) const
{
    return (Year < dateVal.Year) || ((Year == dateVal.Year) && ((Month < dateVal.Month) || ((Month == dateVal.Month) && (Day < dateVal.Day))));
}


OFBool OFDate::operator<=(const OFDate &dateVal) const
{
    return (Year < dateVal.Year) || ((Year == dateVal.Year) && ((Month < dateVal.Month) || ((Month == dateVal.Month) && (Day <= dateVal.Day))));
}


OFBool OFDate::operator>=(const OFDate &dateVal) const
{
    return (Year > dateVal.Year) || ((Year == dateVal.Year) && ((Month > dateVal.Month) || ((Month == dateVal.Month) && (Day >= dateVal.Day))));
}


OFBool OFDate::operator>(const OFDate &dateVal) const
{
    return (Year > dateVal.Year) || ((Year == dateVal.Year) && ((Month > dateVal.Month) || ((Month == dateVal.Month) && (Day > dateVal.Day))));
}


void OFDate::clear()
{
    Year = 0;
    Month = 0;
    Day = 0;
}


OFBool OFDate::isValid() const
{
    /* check current date settings */
    return isDateValid(Year, Month, Day);
}


OFBool OFDate::hasLeapYear() const
{
    /* check current date settings and year */
    return isValid() && isLeapYear(Year);
}



OFBool OFDate::setDate(const unsigned int year,
                       const unsigned int month,
                       const unsigned int day)
{
    OFBool status = OFFalse;
    /* only change if the new date is valid */
    if (isDateValid(year, month, day))
    {
        Year = year;
        Month = month;
        Day = day;
        /* report that a new date has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFDate::setYear(const unsigned int year)
{
    OFBool status = OFFalse;
    /* only change if the new year is valid */
    if (isDateValid(year, Month, Day))
    {
        Year = year;
        /* report that a new year has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFDate::setMonth(const unsigned int month)
{
    OFBool status = OFFalse;
    /* only change if the new month is valid */
    if (isDateValid(Year, month, Day))
    {
        Month = month;
        /* report that a new month has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFDate::setDay(const unsigned int day)
{
    OFBool status = OFFalse;
    /* only change if the new day is valid */
    if (isDateValid(Year, Month, day))
    {
        Day = day;
        /* report that a new day has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFDate::setCurrentDate(const time_t &tt)
{
    OFBool status = OFFalse;
    /* check for valid return value of time() */
    if (tt != OFstatic_cast(time_t, -1))
    {
#ifdef HAVE_LOCALTIME_R
        /* use localtime_r instead of localtime */
        struct tm ltBuf;
        struct tm *lt = localtime_r(&tt, &ltBuf);
#else
        struct tm *lt = localtime(&tt);
#endif
        if (lt != NULL)
        {
            /* store retrieved date */
            const unsigned int year = 1900 + lt->tm_year;
            const unsigned int month = lt->tm_mon + 1;
            const unsigned int day = lt->tm_mday;
            /* set the determined date information (if valid) */
            status = setDate(year, month, day);
        }
    }
    return status;
}


OFBool OFDate::setISOFormattedDate(const OFString &formattedDate,
                                   const E_ISOFormatCheck formatCheck)
{
    OFBool status = OFFalse;
    const size_t length = formattedDate.length();
    const char *date = formattedDate.c_str();
    /* we expect the following formats: YYYYMMDD (basic format) ... */
    if ((length == 8) && (formatCheck != IFC_extendedOnly) && OFStandard::checkDigits<8>(date))
    {
        status = setDate(OFStandard::extractDigits<unsigned int, 4>(date),
                         OFStandard::extractDigits<unsigned int, 2>(date + 4),
                         OFStandard::extractDigits<unsigned int, 2>(date + 6));
    }
    /* ... or YYYY-MM-DD (extended format), in lenient mode also with other delimiters */
    else if ((length == 10) && (formatCheck != IFC_basicOnly) &&
             OFStandard::checkDigits<4>(date) && OFStandard::checkDigits<2>(date + 5) &&
             OFStandard::checkDigits<2>(date + 8) && (date[7] == date[4]))
    {
        /* both delimiters are the same character, so it is sufficient to check the first one */
        if ((date[4] == '-') ||
            ((formatCheck == IFC_lenient) && !isdigit(OFstatic_cast(unsigned char, date[4]))))
        {
            status = setDate(OFStandard::extractDigits<unsigned int, 4>(date),
                             OFStandard::extractDigits<unsigned int, 2>(date + 5),
                             OFStandard::extractDigits<unsigned int, 2>(date + 8));
        }
    }
    return status;
}


unsigned int OFDate::getYear() const
{
    return Year;
}


unsigned int OFDate::getMonth() const
{
    return Month;
}


unsigned int OFDate::getDay() const
{
    return Day;
}


unsigned int OFDate::getDayOfYear() const
{
    unsigned int result = 0;
    if (isValid())
    {
        /* add the number of days of all previous months */
        result = Day;
        for (unsigned int month = 1; month < Month; ++month)
            result += getDaysInMonth(Year, month);
    }
    return result;
}


unsigned int OFDate::getDayOfWeek() const
{
    unsigned int result = 0;
    if (isValid())
    {
        /* number of days since 0000-01-01 (a Saturday in the proleptic Gregorian calendar),
         * i.e. the days of all previous years (incl. leap days) plus the day of the year
         */
        const Uint64 year = Year;
        const Uint64 days = 365 * year + (year + 3) / 4 - (year + 99) / 100 + (year + 399) / 400 + getDayOfYear() - 1;
        /* convert to ISO 8601 numbering, i.e. Monday (1) to Sunday (7) */
        result = OFstatic_cast(unsigned int, (days + 5) % 7) + 1;
    }
    return result;
}


OFBool OFDate::getISOFormattedDate(OFString &formattedDate,
                                   const OFBool showDelimiter) const
{
    OFBool status = OFFalse;
    /* check for valid date first (the result variable is not changed in case of error) */
    if (isValid())
        status = getISOFormattedDate(formattedDate, showDelimiter ? IFF_none : IFF_basicFormat);
    return status;
}


OFBool OFDate::getISOFormattedDate(OFString &formattedDate,
                                   const OFISOFormatFlags flags) const
{
    OFBool status = OFFalse;
    /* check for valid date first */
    if (isValid())
    {
        char buf[32];
        /* format: YYYYMMDD */
        if (flags.contains(IFF_basicFormat))
            OFStandard::snprintf(buf, sizeof(buf), "%04u%02u%02u", Year, Month, Day);
        /* format: YYYY-MM-DD */
        else
            OFStandard::snprintf(buf, sizeof(buf), "%04u-%02u-%02u", Year, Month, Day);
        formattedDate = buf;
        status = OFTrue;
    } else {
        /* clear result variable in case of error (i.e. invalid date) */
        formattedDate.clear();
    }
    return status;
}


// -- static helper functions --

OFDate OFDate::getCurrentDate()
{
    /* create a date object with the current system date set */
    OFDate dateVal;
    /* this call might fail! */
    dateVal.setCurrentDate();
    /* return by-value */
    return dateVal;
}


OFBool OFDate::isDateValid(const unsigned int year,
                           const unsigned int month,
                           const unsigned int day)
{
    /* an invalid month results in 0 days, so the day cannot be valid either */
    return (day >= 1) && (day <= getDaysInMonth(year, month));
}


OFBool OFDate::isLeapYear(const unsigned int year)
{
    /* leap year according to the Gregorian calendar */
    return ((year % 4) == 0) && (((year % 100) != 0) || ((year % 400) == 0));
}


unsigned int OFDate::getDaysInMonth(const unsigned int year,
                                    const unsigned int month)
{
    unsigned int result = 0;
    if ((month >= 1) && (month <= 12))
    {
        /* number of days per month (February in a common year) */
        static const unsigned int daysPerMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        result = ((month == 2) && isLeapYear(year)) ? 29 : daysPerMonth[month - 1];
    }
    return result;
}


OFBool OFDate::setCurrentDate()
{
    /* get the current system date and call the "real" function */
    return setCurrentDate(time(NULL));
}


// -- output operator --

STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                  const OFDate &dateVal)
{
    OFString string;
    /* print the given date in ISO format to the stream */
    if (dateVal.getISOFormattedDate(string, IFF_default))
        stream << string;
    return stream;
}
