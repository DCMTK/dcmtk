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
 *  Purpose: Class for date and time functions (Source)
 *
 */


#include "dcmtk/config/osconfig.h"

BEGIN_EXTERN_C
#include <sys/types.h>    /* for time_t */
END_EXTERN_C

#include "dcmtk/ofstd/ofdatime.h"
#include "dcmtk/ofstd/ofstdinc.h"
#include <ctime>
#include <cmath>


/*--------------------*
 *  helper functions  *
 *--------------------*/

/* get the number of days since 1970-01-01 for the given date of the Gregorian calendar.
 * The algorithm is based on "days_from_civil()" by Howard Hinnant, see
 * https://howardhinnant.github.io/date_algorithms.html
 */
static Sint64 getDaysSinceUnixEpoch(const unsigned int year,
                                    const unsigned int month,
                                    const unsigned int day)
{
    /* treat January and February as the last months of the previous year */
    const Sint64 yearValue = OFstatic_cast(Sint64, year) - ((month <= 2) ? 1 : 0);
    const Sint64 monthValue = OFstatic_cast(Sint64, month) + ((month <= 2) ? 9 : -3);      // [0,11]
    const Sint64 era = ((yearValue >= 0) ? yearValue : yearValue - 399) / 400;
    const Sint64 yearOfEra = yearValue - era * 400;                                        // [0,399]
    const Sint64 dayOfYear = (153 * monthValue + 2) / 5 + OFstatic_cast(Sint64, day) - 1;  // [0,365]
    const Sint64 dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear; // [0,146096]
    return era * 146097 + dayOfEra - 719468;
}


/* get the date of the Gregorian calendar for the given number of days since 1970-01-01.
 * The algorithm is based on "civil_from_days()" by Howard Hinnant, see
 * https://howardhinnant.github.io/date_algorithms.html
 */
static void getDateFromDaysSinceUnixEpoch(const Sint64 days,
                                          unsigned int &year,
                                          unsigned int &month,
                                          unsigned int &day)
{
    const Sint64 dayValue = days + 719468;
    const Sint64 era = ((dayValue >= 0) ? dayValue : dayValue - 146096) / 146097;
    const Sint64 dayOfEra = dayValue - era * 146097;                                          // [0,146096]
    const Sint64 yearOfEra = (dayOfEra - dayOfEra / 1460 + dayOfEra / 36524 - dayOfEra / 146096) / 365;
    const Sint64 dayOfYear = dayOfEra - (365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100);  // [0,365]
    const Sint64 monthValue = (5 * dayOfYear + 2) / 153;                                      // [0,11]
    /* January and February are treated as the last months of the previous year */
    month = OFstatic_cast(unsigned int, (monthValue < 10) ? monthValue + 3 : monthValue - 9); // [1,12]
    day = OFstatic_cast(unsigned int, dayOfYear - (153 * monthValue + 2) / 5 + 1);            // [1,31]
    year = OFstatic_cast(unsigned int, yearOfEra + era * 400 + ((month <= 2) ? 1 : 0));
}


/* compare the given date/time values with regard to their position on the time axis, i.e.
 * after both values have been transformed to Coordinated Universal Time (UTC). Returns a
 * negative value if the first value is earlier than the second one, 0 if both values are
 * equal and a positive value if the first value is later than the second one. Invalid
 * values are regarded as earlier than valid ones, and they are compared with each other
 * by their date and time component (as it was done before for all values).
 */
static int compareDateTime(const OFDateTime &dateTime1,
                           const OFDateTime &dateTime2)
{
    int result = 0;
    Sint64 seconds1 = 0;
    Sint64 seconds2 = 0;
    double fraction1 = 0.0;
    double fraction2 = 0.0;
    const OFBool valid1 = dateTime1.getSecondsSinceUnixEpoch(seconds1, fraction1);
    const OFBool valid2 = dateTime2.getSecondsSinceUnixEpoch(seconds2, fraction2);
    if (valid1 && valid2)
    {
        if (seconds1 != seconds2)
            result = (seconds1 < seconds2) ? -1 : 1;
        else
        {
            /* a leap second (e.g. 23:59:60) results in the same number of seconds as the first
             * second of the next day (00:00:00), but it is actually earlier
             */
            const OFBool leapSecond1 = dateTime1.getTime().hasLeapSecond();
            const OFBool leapSecond2 = dateTime2.getTime().hasLeapSecond();
            if (leapSecond1 != leapSecond2)
                result = (leapSecond1) ? -1 : 1;
            else
            {
                /* the integral number of seconds is identical, so compare the fractional part */
                if (fraction1 != fraction2)
                    result = (fraction1 < fraction2) ? -1 : 1;
            }
        }
    }
    /* invalid values are earlier than valid ones */
    else if (valid1 != valid2)
        result = (valid1) ? 1 : -1;
    /* compare two invalid values by their date and time component */
    else if (dateTime1.getDate() != dateTime2.getDate())
        result = (dateTime1.getDate() < dateTime2.getDate()) ? -1 : 1;
    else if (dateTime1.getTime() != dateTime2.getTime())
        result = (dateTime1.getTime() < dateTime2.getTime()) ? -1 : 1;
    return result;
}


/*------------------*
 *  implementation  *
 *------------------*/

OFDateTime::OFDateTime()
  : Date(),
    Time()
{
}


OFDateTime::OFDateTime(const OFDateTime &dateTime)
  : Date(dateTime.Date),
    Time(dateTime.Time)
{
}


OFDateTime::OFDateTime(const OFDate &dateVal,
                       const OFTime &timeVal)
  : Date(dateVal),
    Time(timeVal)
{
}


OFDateTime::OFDateTime(const unsigned int year,
                       const unsigned int month,
                       const unsigned int day,
                       const unsigned int hour,
                       const unsigned int minute,
                       const double second,
                       const double timeZone)
  : Date(year, month, day),
    Time(hour, minute, second, timeZone)
{
}


OFDateTime::~OFDateTime()
{
}


OFDateTime &OFDateTime::operator=(const OFDateTime &dateTime)
{
    Date = dateTime.Date;
    Time = dateTime.Time;
    return *this;
}


OFBool OFDateTime::operator==(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) == 0);
}


OFBool OFDateTime::operator!=(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) != 0);
}


OFBool OFDateTime::operator<(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) < 0);
}


OFBool OFDateTime::operator<=(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) <= 0);
}


OFBool OFDateTime::operator>(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) > 0);
}


OFBool OFDateTime::operator>=(const OFDateTime &dateTime) const
{
    return (compareDateTime(*this, dateTime) >= 0);
}


void OFDateTime::clear()
{
    Date.clear();
    Time.clear();
}


OFBool OFDateTime::isValid() const
{
    /* check current date settings */
    return Date.isValid() && Time.isValid();
}


OFBool OFDateTime::setDateTime(const unsigned int year,
                               const unsigned int month,
                               const unsigned int day,
                               const unsigned int hour,
                               const unsigned int minute,
                               const double second,
                               const double timeZone)
{
    OFBool result = OFFalse;
    /* check whether new date and time are valid */
    if (isDateTimeValid(year, month, day, hour, minute, second, timeZone))
        result = Date.setDate(year, month, day) && Time.setTime(hour, minute, second, timeZone);
    return result;
}


OFBool OFDateTime::setDate(const OFDate &dateVal)
{
    OFBool result = OFFalse;
    /* check whether new date is valid */
    if (dateVal.isValid())
    {
        Date = dateVal;
        result = OFTrue;
    }
    return result;
}


OFBool OFDateTime::setTime(const OFTime &timeVal)
{
    OFBool result = OFFalse;
    /* check whether new time is valid */
    if (timeVal.isValid())
    {
        Time = timeVal;
        result = OFTrue;
    }
    return result;
}


OFBool OFDateTime::setDateTime(const OFDate &dateVal,
                               const OFTime &timeVal)
{
    const OFBool result = setDate(dateVal);
    /* make sure that time value is set even if date is invalid */
    return setTime(timeVal) && result;
}


OFBool OFDateTime::setCurrentDateTime()
{
    OFBool status = OFFalse;
    time_t seconds = 0;
    unsigned int microSeconds = 0;
    /* set current system date and time, use the same point in time to avoid inconsistencies */
    if (OFTime::getSystemTime(seconds, microSeconds))
        status = Date.setCurrentDate(seconds) && Time.setSystemTime(seconds, microSeconds);
    return status;
}


OFBool OFDateTime::setISOFormattedDateTime(const OFString &formattedDateTime,
                                           const E_ISOFormatCheck formatCheck)
{
    OFBool status = OFFalse;
    const size_t length = formattedDateTime.length();
    const char *value = formattedDateTime.c_str();
    /* the date is either given as YYYYMMDD (basic format) or as YYYY-MM-DD (extended format) */
    const OFBool dateDelimiterUsed = (length > 4) && !isdigit(OFstatic_cast(unsigned char, value[4]));
    size_t pos = (dateDelimiterUsed) ? 10 : 8;
    /* the time is mandatory */
    if (length > pos)
    {
        /* remember the current date in case setting the formatted time will fail */
        const OFDate preDate = getDate();
        if (Date.setISOFormattedDate(formattedDateTime.substr(0, pos), formatCheck))
        {
            OFBool separatorValid = OFTrue;
            if (formatCheck != IFC_lenient)
            {
                /* in strict mode, date and time are always separated by "T" (in both formats) */
                if (value[pos] == 'T')
                    ++pos;
                else
                    separatorValid = OFFalse;
                /* in strict mode, delimiters are either used for all components or for none */
                const OFBool timeDelimiterUsed = (length > pos + 2) && !isdigit(OFstatic_cast(unsigned char, value[pos + 2]));
                if (timeDelimiterUsed != dateDelimiterUsed)
                    separatorValid = OFFalse;
            }
            else
            {
                /* in lenient mode, skip any number of non-digit characters */
                while ((pos < length) && !isdigit(OFstatic_cast(unsigned char, value[pos])))
                    ++pos;
            }
            if (separatorValid)
                status = Time.setISOFormattedTime(formattedDateTime.substr(pos), formatCheck);
            if (!status)
            {
                /* setting the time failed, restore the former date */
                if (preDate.isValid())
                    setDate(preDate);
                else
                    Date.clear();
            }
        }
    }
    return status;
}


const OFDate &OFDateTime::getDate() const
{
    return Date;
}


const OFTime &OFDateTime::getTime() const
{
    return Time;
}


OFBool OFDateTime::setSecondsSinceUnixEpoch(const Sint64 seconds,
                                            const double fraction)
{
    OFBool result = OFFalse;
    /* only the years 0 to 9999 are supported */
    const Sint64 minSeconds = getDaysSinceUnixEpoch(0, 1, 1) * 86400;
    const Sint64 maxSeconds = getDaysSinceUnixEpoch(10000, 1, 1) * 86400 - 1;
    if ((seconds >= minSeconds) && (seconds <= maxSeconds) && (fraction >= 0.0) && (fraction < 1.0))
    {
        /* split into days and seconds of the day (rounded down for negative values) */
        Sint64 days = seconds / 86400;
        Sint64 secondOfDay = seconds % 86400;
        if (secondOfDay < 0)
        {
            secondOfDay += 86400;
            --days;
        }
        unsigned int year, month, day;
        getDateFromDaysSinceUnixEpoch(days, year, month, day);
        const unsigned int hour = OFstatic_cast(unsigned int, secondOfDay / 3600);
        const unsigned int minute = OFstatic_cast(unsigned int, (secondOfDay % 3600) / 60);
        const double second = OFstatic_cast(double, secondOfDay % 60) + fraction;
        result = setDateTime(year, month, day, hour, minute, second, 0.0 /*timeZone*/);
    }
    return result;
}


OFBool OFDateTime::getSecondsSinceUnixEpoch(Sint64 &seconds) const
{
    OFBool result = OFFalse;
    if (isValid())
    {
        const Sint64 days = getDaysSinceUnixEpoch(Date.getYear(), Date.getMonth(), Date.getDay());
        /* use integer arithmetic in order to avoid rounding errors (the time zone in minutes) */
        const Sint64 second = (Time.hasSecond()) ? OFstatic_cast(Sint64, floor(Time.getSecond())) : 0;
        const Sint64 timeZone = OFstatic_cast(Sint64, Time.getTimeZoneInMinutes()) * 60;
        seconds = days * 86400 + OFstatic_cast(Sint64, Time.getHour()) * 3600 + OFstatic_cast(Sint64, Time.getMinute()) * 60 + second - timeZone;
        result = OFTrue;
    }
    return result;
}


OFBool OFDateTime::getSecondsSinceUnixEpoch(Sint64 &seconds,
                                            double &fraction) const
{
    OFBool result = OFFalse;
    if (getSecondsSinceUnixEpoch(seconds))
    {
        /* the fractional part of a second does not depend on the time zone (full minutes) */
        fraction = Time.getFractionOfSecond();
        result = OFTrue;
    }
    return result;
}


OFDateTime OFDateTime::getCoordinatedUniversalDateTime() const
{
    /* convert date and time to UTC */
    return getDateTimeInTimeZone(0.0 /*timeZone*/);
}


OFDateTime OFDateTime::getDateTimeInTimeZone(const double timeZone) const
{
    /* create a new date/time object */
    OFDateTime dateTime;
    Sint64 seconds = 0;
    double fraction = 0.0;
    if (OFTime::isTimeZoneValid(timeZone) && getSecondsSinceUnixEpoch(seconds, fraction))
    {
        /* a leap second is converted based on the preceding second (see below) */
        const OFBool leapSecond = Time.hasLeapSecond();
        /* the time zone is rounded to full minutes in the same way as by class OFTime */
        OFTime timeZoneValue;
        timeZoneValue.setTimeZone(timeZone);
        /* use integer arithmetic in order to avoid rounding errors (see getSecondsSinceUnixEpoch) */
        const Sint64 offset = OFstatic_cast(Sint64, timeZoneValue.getTimeZoneInMinutes()) * 60;
        /* the date/time value is set in UTC, so the time zone has to be changed afterwards */
        if (dateTime.setSecondsSinceUnixEpoch(seconds - ((leapSecond) ? 1 : 0) + offset, fraction) &&
            dateTime.Time.setTimeZone(timeZone))
        {
            /* restore the leap second, i.e. second 59 becomes 60 */
            if (leapSecond)
                dateTime.Time.setSecond(60);
            /* preserve the presence or absence of seconds */
            if (!Time.hasSecond())
                dateTime.Time.clearSecond();
        }
    }
    /* return by-value */
    return dateTime;
}


OFBool OFDateTime::getISOFormattedDateTime(OFString &formattedDateTime,
                                           const OFBool showSeconds,
                                           const OFBool showFraction,
                                           const OFBool showTimeZone,
                                           const OFBool showDelimiter,
                                           const OFBool createMissingPart,
                                           const OFString &dateTimeSeparator,
                                           const OFString &timeZoneSeparator) const
{
    OFBool result = OFFalse;
    /* convert the boolean parameters to flags (the separators and time zone are added below) */
    OFISOFormatFlags flags = showDelimiter ? IFF_none : IFF_basicFormat;
    if (showSeconds)
        flags |= IFF_showSeconds;
    if (showFraction)
        flags |= IFF_showFraction;
    if (createMissingPart)
        flags |= IFF_createMissingPart;
    /* get formatted date component first */
    if (Date.getISOFormattedDate(formattedDateTime, flags))
    {
        /* ... then get the formatted time component */
        OFString timeString;
        if (Time.getISOFormattedTime(timeString, flags))
        {
            if (showDelimiter)
                formattedDateTime += dateTimeSeparator;
            formattedDateTime += timeString;
            /* only add the time zone if requested _and_ a value is specified */
            if (showTimeZone)
            {
                OFString formattedTimeZone;
                if (Time.getISOFormattedTimeZone(formattedTimeZone, showDelimiter))
                {
                    if (!formattedTimeZone.empty())
                    {
                        if (showDelimiter)
                            formattedDateTime += timeZoneSeparator;
                        /* append time zone part to the result variable */
                        formattedDateTime += formattedTimeZone;
                    }
                }
            }
            result = OFTrue;
        }
    }
    /* clear result variable in case of error (i.e. invalid date or time) */
    if (!result)
        formattedDateTime.clear();
    return result;
}


OFBool OFDateTime::getISOFormattedDateTime(OFString &formattedDateTime,
                                           const OFISOFormatFlags flags) const
{
    OFBool result = OFFalse;
    /* get formatted date component first */
    if (Date.getISOFormattedDate(formattedDateTime, flags))
    {
        /* ... then get the formatted time component (separated by "T", by a space or not at all) */
        OFString timeString;
        if (Time.getISOFormattedTime(timeString, flags))
        {
            if (flags.contains(IFF_basicFormat))
            {
                if (!flags.contains(IFF_omitDateTimeSeparator))
                    formattedDateTime += 'T';
            }
            else
                formattedDateTime += flags.contains(IFF_useSpaceSeparator) ? ' ' : 'T';
            formattedDateTime += timeString;
            result = OFTrue;
        }
    }
    /* clear result variable in case of error (i.e. invalid date or time) */
    if (!result)
        formattedDateTime.clear();
    return result;
}


// -- static helper functions --

OFDateTime OFDateTime::getCurrentDateTime()
{
    /* create a date/time object with the current system date/time set */
    OFDateTime dateTime;
    /* this call might fail! */
    dateTime.setCurrentDateTime();
    /* return by-value */
    return dateTime;
}


OFBool OFDateTime::isDateTimeValid(const unsigned int year,
                                   const unsigned int month,
                                   const unsigned int day,
                                   const unsigned int hour,
                                   const unsigned int minute,
                                   const double second,
                                   const double timeZone)
{
    /* check whether given date and time are valid */
    return OFDate::isDateValid(year, month, day) && OFTime::isTimeValid(hour, minute, second, timeZone);
}


// -- output operator --

STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                  const OFDateTime &dateTime)
{
    OFString string;
    /* print the given date and time in ISO format to the stream */
    if (dateTime.getISOFormattedDateTime(string, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator))
        stream << string;
    return stream;
}
