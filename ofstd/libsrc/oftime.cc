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
 *  Purpose: Class for time functions (Source)
 *
 */


#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/oftime.h"
#include "dcmtk/ofstd/ofstdinc.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/oflimits.h"
#include "dcmtk/ofstd/ofmath.h"
#include "dcmtk/ofstd/ofdiag.h"

#include <ctime>
#include <cmath>

BEGIN_EXTERN_C
#ifdef HAVE_SYS_TIME_H
#include <sys/time.h>     /* for struct timeval on Linux */
#endif
END_EXTERN_C

#ifdef HAVE_WINDOWS_H
#define WIN32_LEAN_AND_MEAN
#include <windows.h>      /* for Windows time functions */
#endif


/*------------------------*
 *  constant definitions  *
 *------------------------*/

const double OFTime::unspecifiedSecond = OFnumeric_limits<double>::quiet_NaN();
const double OFTime::unspecifiedTimeZone = OFnumeric_limits<double>::quiet_NaN();

// any value outside the valid range of [-720,+840] minutes (i.e. [-12:00,+14:00]) would work here
const OFTime::TimeZoneType OFTime::invalidTimeZone = OFnumeric_limits<OFTime::TimeZoneType>::max();


/*--------------------*
 *  helper functions  *
 *--------------------*/

/* check whether the given format (with or without delimiters, i.e. extended or basic format) is
 * permitted by the given check mode
 */
static OFBool checkFormat(const E_ISOFormatCheck formatCheck,
                          const OFBool delimiterUsed)
{
    return ((formatCheck != IFC_basicOnly) || !delimiterUsed) &&
           ((formatCheck != IFC_extendedOnly) || delimiterUsed);
}


/* check whether the given ISO formatted time zone is the UTC designator "Z"
 */
static OFBool isUTCDesignator(const char *formattedTimeZone,
                              const size_t length)
{
    return (length == 1) && (formattedTimeZone[0] == 'Z');
}


/* normalize the given number of seconds since "00:00:00" to the valid range of [0.0,86400.0[
 */
static double normalizeSecondsOfDay(const double seconds)
{
    double result = fmod(seconds, 86400.0);
    if (result < 0.0)
        result += 86400.0;
    /* avoid floating-point rounding issues (e.g. result == 86400.0) */
    if (result >= 86400.0)
        result = 0.0;
    return result;
}


/*------------------*
 *  implementation  *
 *------------------*/

// implementation of the internal structure for the second value

OFTime::SecondStruct::SecondStruct(const double second)
  : Integral(0),
    MicroSecond(0)
{
    const double integralValue = floor(second);
    /* this is no validity check: values outside the range of the integral part are limited,
     * since converting them would be undefined (the negated comparisons also catch "Not a Number")
     */
    if (!(integralValue >= OFstatic_cast(double, OFnumeric_limits<signed int>::min())))
    {
        Integral = OFnumeric_limits<signed int>::min();
    }
    else if (!(integralValue <= OFstatic_cast(double, OFnumeric_limits<signed int>::max())))
    {
        Integral = OFnumeric_limits<signed int>::max();
    } else {
        Integral = OFstatic_cast(signed int, integralValue);
        /* round the fractional part to full microseconds, but stay within the current second */
        const double fraction = floor((second - integralValue) * 1000000.0 + 0.5);
        MicroSecond = (fraction < 1000000.0) ? OFstatic_cast(unsigned int, fraction) : 999999;
    }
}


double OFTime::SecondStruct::getValue() const
{
    /* compute the value in one step in order to get the closest floating-point number */
#ifndef __i386__
    return (OFstatic_cast(double, Integral) * 1000000.0 + OFstatic_cast(double, MicroSecond)) / 1000000.0;
#else
    /* store the value in memory in order to round it to double precision (x87 FPU) */
    volatile double result = (OFstatic_cast(double, Integral) * 1000000.0 + OFstatic_cast(double, MicroSecond)) / 1000000.0;
    return result;
#endif
}


OFBool OFTime::SecondStruct::isValid() const
{
    return (Integral >= 0) && ((Integral < 60) || isLeapSecond());
}


OFBool OFTime::SecondStruct::isLeapSecond() const
{
    return (Integral == 60) && (MicroSecond == 0);
}


// implementation of the main class

OFTime::OFTime()
  : Hour(0),
    Minute(0),
    Second(),
    TimeZone()
{
}


OFTime::OFTime(const OFTime &timeVal)
  : Hour(timeVal.Hour),
    Minute(timeVal.Minute),
    Second(timeVal.Second),
    TimeZone(timeVal.TimeZone)
{
}


OFTime::OFTime(const unsigned int hour,
               const unsigned int minute,
               const double second,
               const double timeZone)
  : Hour(hour),
    Minute(minute),
    Second(convertSecond(second)),
    TimeZone(convertTimeZone(timeZone))
{
}


OFTime::~OFTime()
{
}


OFTime &OFTime::operator=(const OFTime &timeVal)
{
    Hour = timeVal.Hour;
    Minute = timeVal.Minute;
    Second = timeVal.Second;
    TimeZone = timeVal.TimeZone;
    return *this;
}


OFBool OFTime::operator==(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() == timeVal.getNormalizedTimeInMicroSeconds());
}


OFBool OFTime::operator!=(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() != timeVal.getNormalizedTimeInMicroSeconds());
}


OFBool OFTime::operator<(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() < timeVal.getNormalizedTimeInMicroSeconds());
}


OFBool OFTime::operator<=(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() <= timeVal.getNormalizedTimeInMicroSeconds());
}


OFBool OFTime::operator>=(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() >= timeVal.getNormalizedTimeInMicroSeconds());
}


OFBool OFTime::operator>(const OFTime &timeVal) const
{
    return (getNormalizedTimeInMicroSeconds() > timeVal.getNormalizedTimeInMicroSeconds());
}


void OFTime::clear()
{
    Hour = 0;
    Minute = 0;
    clearSecond();
    clearTimeZone();
}


void OFTime::clearSecond()
{
    Second = OFnullopt;
}


void OFTime::clearTimeZone()
{
    TimeZone = OFnullopt;
}


OFBool OFTime::isValid() const
{
    /* check current time settings */
    return checkTime(Hour, Minute, Second, TimeZone);
}


OFBool OFTime::hasSecond() const
{
    return (Second) ? OFTrue : OFFalse;
}


OFBool OFTime::hasFractionOfSecond() const
{
    return (Second) && (Second->MicroSecond != 0);
}


OFBool OFTime::hasLeapSecond() const
{
    return isValid() && (Second) && Second->isLeapSecond();
}


OFBool OFTime::hasTimeZone() const
{
    return (TimeZone) ? OFTrue : OFFalse;
}


OFBool OFTime::hasUnusualTimeZone() const
{
    return checkUnusualTimeZone(TimeZone);
}


OFBool OFTime::setTime(const unsigned int hour,
                       const unsigned int minute,
                       const double second,
                       const double timeZone)
{
    /* convert to internal representation and set the time (if valid) */
    return storeTime(hour, minute, convertSecond(second), convertTimeZone(timeZone));
}


OFBool OFTime::setHour(const unsigned int hour)
{
    OFBool status = OFFalse;
    /* only change the currently stored value if the new hour is valid */
    if (checkTime(hour, Minute, Second, TimeZone))
    {
        Hour = hour;
        /* report that a new hour has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setMinute(const unsigned int minute)
{
    OFBool status = OFFalse;
    /* only change the currently stored value if the new minute is valid */
    if (checkTime(Hour, minute, Second, TimeZone))
    {
        Minute = minute;
        /* report that a new minute has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setSecond(const double second)
{
    OFBool status = OFFalse;
    /* convert to internal representation */
    const OFoptional<SecondStruct> secondValue = convertSecond(second);
    /* only change the currently stored value if the new second is valid */
    if (checkTime(Hour, Minute, secondValue, TimeZone))
    {
        Second = secondValue;
        /* report that a new second has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setTimeZone(const double timeZone)
{
    OFBool status = OFFalse;
    /* convert to internal representation */
    const OFoptional<TimeZoneType> timeZoneValue = convertTimeZone(timeZone);
    /* only change the currently stored value if the new time zone is valid */
    if (checkTimeZone(timeZoneValue, OFFalse /*acceptUnspecified*/))
    {
        TimeZone = timeZoneValue;
        /* report that a new time zone has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setTimeZone(const signed int hour,
                           const unsigned int minute)
{
    OFBool status = OFFalse;
    /* convert to internal representation */
    const OFoptional<TimeZoneType> timeZoneValue = convertTimeZone(hour, minute);
    /* only change the currently stored value if the new time zone is valid */
    if (checkTimeZone(timeZoneValue, OFFalse /*acceptUnspecified*/))
    {
        TimeZone = timeZoneValue;
        /* report that a new time zone has been set */
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setLocalTimeZone()
{
    /* set local time zone (if available) */
    return setTimeZone(getLocalTimeZone());
}


OFBool OFTime::setTimeInSeconds(const double seconds,
                                const double timeZone,
                                const OFBool normalize)
{
    OFBool status = OFFalse;
    /* first, normalize the value to the valid range of [0.0,86400.0[ */
    const double normalizedSeconds = (normalize) ? normalizeSecondsOfDay(seconds) : seconds;
    /* convert time zone to internal representation */
    const OFoptional<TimeZoneType> timeZoneValue = convertTimeZone(timeZone);
    /* only change if the new time and time zone are valid (leap second is not supported!) */
    if ((normalizedSeconds >= 0) && (normalizedSeconds < 86400.0) && checkTimeZone(timeZoneValue, OFTrue /*acceptUnspecified*/))
    {
        /* split into the number of seconds since "00:00:00" and the fractional part (rounded
         * to full microseconds without changing the integral part, i.e. it is less than 86400)
         */
        SecondStruct secondValue(normalizedSeconds);
        const unsigned int secondOfDay = OFstatic_cast(unsigned int, secondValue.Integral);
        Hour = secondOfDay / 3600;
        Minute = (secondOfDay % 3600) / 60;
        secondValue.Integral = OFstatic_cast(signed int, secondOfDay % 60);
        Second = secondValue;
        TimeZone = timeZoneValue;
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::setTimeInHours(const double hours,
                              const double timeZone,
                              const OFBool normalize)
{
    /* convert hours to seconds and delegate to setTimeInSeconds() */
    return setTimeInSeconds(hours * 3600.0, timeZone, normalize);
}


OFBool OFTime::setCurrentTime()
{
    OFBool status = OFFalse;
    time_t seconds = 0;
    unsigned int microSeconds = 0;
    /* get the current system time (including the fractional part of a second) */
    if (getSystemTime(seconds, microSeconds))
        status = setSystemTime(seconds, microSeconds);
    return status;
}


OFBool OFTime::setCurrentTime(const time_t &tt,
                              const OFBool includeFraction)
{
    unsigned int microSeconds = 0;
    /* the fractional part of a second is retrieved from the current system time (if requested) */
    if (includeFraction)
    {
        time_t seconds = 0;
        if (!getSystemTime(seconds, microSeconds))
            microSeconds = 0;
    }
    return setSystemTime(tt, microSeconds);
}


/* GCC might report a false positive when the optional time zone is copied (after inlining) */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_MAYBE_UNINITIALIZED

OFBool OFTime::setSystemTime(const time_t &tt,
                             const unsigned int microSeconds)
{
    OFBool status = OFFalse;
    /* check for valid system time (e.g. return value of time()) */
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
            /* store retrieved time */
            const unsigned int hours = lt->tm_hour;
            const unsigned int minutes = lt->tm_min;
            double seconds = lt->tm_sec;
            OFoptional<TimeZoneType> timeZone;
#ifdef HAVE_GMTIME_R
            /* use gmtime_r instead of gmtime */
            struct tm gtBuf;
            struct tm *gt = gmtime_r(&tt, &gtBuf);
#else
            /* avoid overwriting of local time structure by calling gmtime() */
            struct tm ltBuf = *lt;
            lt = &ltBuf;
            struct tm *gt = gmtime(&tt);
#endif
            if (gt != NULL)
            {
                /* determine day difference between local time and UTC */
                int dayDiff = 0;
                if (lt->tm_year > gt->tm_year)
                    dayDiff = 1;
                else if (lt->tm_year < gt->tm_year)
                    dayDiff = -1;
                else if (lt->tm_yday > gt->tm_yday)
                    dayDiff = 1;
                else if (lt->tm_yday < gt->tm_yday)
                    dayDiff = -1;
                /* retrieve and store the time zone in minutes (supports range [-12.0,+14.0]) */
                timeZone = OFstatic_cast(TimeZoneType, (lt->tm_hour - gt->tm_hour + dayDiff * 24) * 60 + (lt->tm_min - gt->tm_min));
            }
            /* add fractional part of a second */
            seconds += OFstatic_cast(double, microSeconds) / 1000000;
            /* avoid invalid second value in case of leap second (tm_sec == 60) */
            if (seconds > 60.0)
                seconds = 60.0;
            /* set the determined time information (if valid) */
            status = storeTime(hours, minutes, convertSecond(seconds), timeZone);
        }
    }
    return status;
}


OFBool OFTime::setISOFormattedTime(const OFString &formattedTime,
                                   const E_ISOFormatCheck formatCheck)
{
    OFBool status = OFFalse;
    const size_t length = formattedTime.length();
    const char *value = formattedTime.c_str();
    const char delimiter = (length > 2) ? value[2] : '\0';
    const OFBool delimiterUsed = (length > 2) && !isdigit(OFstatic_cast(unsigned char, delimiter));
    const OFBool strictCheck = (formatCheck != IFC_lenient);
    unsigned int hours = 0;
    unsigned int minutes = 0;
    double seconds = OFTime::unspecifiedSecond;
    OFoptional<TimeZoneType> timeZone;
    size_t pos = (delimiterUsed) ? 3 : 2;
    /* scan for HHMM or HH:MM (hours and minutes), in lenient mode also with another delimiter
     * (except for "."), which then has to be used for all time components
     */
    if ((length >= pos + 2) && checkFormat(formatCheck, delimiterUsed) &&
        OFStandard::checkDigits<2>(value) && OFStandard::checkDigits<2>(value + pos) &&
        (!delimiterUsed || (delimiter == ':') || (!strictCheck && (delimiter != '.'))))
    {
        hours = OFStandard::extractDigits<unsigned int, 2>(value);
        minutes = OFStandard::extractDigits<unsigned int, 2>(value + pos);
        pos += 2;
        status = OFTrue;
    }
    /* scan for SS or :SS (seconds), if present */
    if (status && (pos < length) && ((delimiterUsed && (value[pos] == delimiter)) ||
        (!delimiterUsed && isdigit(OFstatic_cast(unsigned char, value[pos])))))
    {
        if (delimiterUsed)
            ++pos;
        if ((length >= pos + 2) && OFStandard::checkDigits<2>(value + pos))
        {
            seconds = OFStandard::extractDigits<unsigned int, 2>(value + pos);
            pos += 2;
            /* scan for .F... (fractional part of a second with any number of digits), if present */
            if ((pos < length) && (value[pos] == '.'))
            {
                const size_t start = pos++;
                while ((pos < length) && isdigit(OFstatic_cast(unsigned char, value[pos])))
                    ++pos;
                /* at least one digit is required */
                if (pos - start > 1)
                {
                    /* use the decimal point and at most 9 digits for the conversion, which is
                     * sufficient for the internal precision of one microsecond and avoids that
                     * too many digits (e.g. ".99999999999999999") are rounded to 1.0
                     */
                    const OFString fraction = formattedTime.substr(start, (pos - start > 10) ? 10 : pos - start);
                    seconds += OFStandard::atof(fraction.c_str(), &status);
                }
                else
                    status = OFFalse;
            }
        }
        else
            status = OFFalse;
    }
    /* scan for &ZZZZ or &ZZ:ZZ (time zone), if present */
    if (status && (pos < length))
    {
        /* in lenient mode, any number of whitespace characters is allowed
         * (in strict mode, the time zone has to follow the time directly)
         */
        if (!strictCheck)
        {
            while ((pos < length) && isspace(OFstatic_cast(unsigned char, value[pos])))
                ++pos;
        }
        /* the UTC designator "Z" is permitted in both basic and extended format */
        if (isUTCDesignator(value + pos, length - pos))
            timeZone = 0;
        else
        {
            /* the remaining input has to be a valid time zone (i.e. no trailing spaces) */
            OFBool tzDelimiterUsed = OFFalse;
            TimeZoneType timeZoneValue = 0;
            status = parseISOFormattedTimeZone(value + pos, length - pos, strictCheck, tzDelimiterUsed, timeZoneValue);
            if (status)
                timeZone = timeZoneValue;
            if (strictCheck)
            {
                /* in strict mode, delimiters are either used for all components or for none */
                if (tzDelimiterUsed != delimiterUsed)
                    status = OFFalse;
            }
            else if (tzDelimiterUsed)
            {
                /* in lenient mode, the delimiter is ":" or the same as for the time components */
                const char tzDelimiter = value[pos + 3];
                if ((tzDelimiter != ':') && (tzDelimiter != delimiter))
                    status = OFFalse;
            }
        }
    }
    /* finally, set the time value (if valid) */
    if (status)
        status = storeTime(hours, minutes, convertSecond(seconds), timeZone);
    return status;
}


#include DCMTK_DIAGNOSTIC_POP


OFBool OFTime::setISOFormattedTimeZone(const OFString &formattedTimeZone,
                                       const E_ISOFormatCheck formatCheck)
{
    OFBool status = OFFalse;
    const size_t length = formattedTimeZone.length();
    OFBool delimiterUsed = OFFalse;
    TimeZoneType timeZone = 0;
    /* empty value */
    if (length == 0)
    {
        TimeZone = OFnullopt;
        status = OFTrue;
    }
    /* format: Z (UTC designator, permitted in both basic and extended format) */
    else if (isUTCDesignator(formattedTimeZone.c_str(), length))
    {
        TimeZone = OFstatic_cast(TimeZoneType, 0);
        status = OFTrue;
    }
    /* format: &HHMM or &HH:MM */
    else if (parseISOFormattedTimeZone(formattedTimeZone.c_str(), length, (formatCheck != IFC_lenient), delimiterUsed, timeZone) &&
             checkFormat(formatCheck, delimiterUsed))
    {
        /* only change the currently stored value if the new time zone is valid */
        const OFoptional<TimeZoneType> timeZoneValue(timeZone);
        if (checkTimeZone(timeZoneValue, OFFalse /*acceptUnspecified*/))
        {
            TimeZone = timeZoneValue;
            status = OFTrue;
        }
    }
    return status;
}


unsigned int OFTime::getHour() const
{
    return Hour;
}


unsigned int OFTime::getMinute() const
{
    return Minute;
}


double OFTime::getSecond() const
{
    return (Second) ? Second->getValue() : unspecifiedSecond;
}


unsigned int OFTime::getIntSecond() const
{
    /* return integral value of seconds */
    return (Second) ? OFstatic_cast(unsigned int, Second->Integral) : 0;
}


unsigned int OFTime::getMilliSecond() const
{
    return (Second) ? Second->MicroSecond / 1000 : 0;
}


unsigned int OFTime::getMicroSecond() const
{
    return (Second) ? Second->MicroSecond : 0;
}


double OFTime::getFractionOfSecond() const
{
    double result = 0.0;
    if (Second)
    {
        /* return fractional part of seconds */
#ifndef __i386__
        result = OFstatic_cast(double, Second->MicroSecond) / 1000000.0;
#else
        /* store the value in memory in order to round it to double precision (x87 FPU) */
        volatile double value = OFstatic_cast(double, Second->MicroSecond) / 1000000.0;
        result = value;
#endif
    }
    return result;
}


/* GCC might report a false positive when the optional time zone is read (after inlining) */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_MAYBE_UNINITIALIZED

double OFTime::getTimeZone() const
{
    double result = unspecifiedTimeZone;
    if (TimeZone)
    {
        /* convert minutes to hours in the same way as the parser does, i.e. the sign is handled
         * separately, in order to get the same floating-point number for the same time zone
         */
        const unsigned int tzTotal = OFstatic_cast(unsigned int, (*TimeZone < 0) ? -*TimeZone : *TimeZone);
        const unsigned int tzHours = tzTotal / 60;
        const unsigned int tzMinutes = tzTotal % 60;
#ifndef __i386__
        const double value = OFstatic_cast(double, tzHours) + OFstatic_cast(double, tzMinutes) / 60;
#else
        /* store the values in memory in order to round them to double precision (x87 FPU) */
        volatile double fraction = OFstatic_cast(double, tzMinutes) / 60;
        volatile double value = OFstatic_cast(double, tzHours) + fraction;
#endif
        result = (*TimeZone < 0) ? -value : value;
    }
    return result;
}


#include DCMTK_DIAGNOSTIC_POP


OFBool OFTime::getTimeZone(signed int &hour,
                           unsigned int &minute) const
{
    OFBool status = OFFalse;
    /* check for valid time zone, a negative one with zero hours (e.g. "-00:30") cannot be returned */
    if (checkTimeZone(TimeZone, OFFalse /*acceptUnspecified*/) && ((*TimeZone >= 0) || (*TimeZone <= -60)))
    {
        /* convert time zone from minutes to hours and minutes (the sign is taken from the hour value) */
        const unsigned int tzTotal = OFstatic_cast(unsigned int, (*TimeZone < 0) ? -*TimeZone : *TimeZone);
        const signed int tzHours = OFstatic_cast(signed int, tzTotal / 60);
        hour = (*TimeZone < 0) ? -tzHours : tzHours;
        minute = tzTotal % 60;
        status = OFTrue;
    }
    return status;
}


OFTime::TimeZoneType OFTime::getTimeZoneInMinutes() const
{
    /* return the internal representation (or 0 if unspecified) */
    return TimeZone.value_or(0);
}


double OFTime::getTimeInSeconds(const OFBool useTimeZone,
                                const OFBool normalize) const
{
    /* compute number of seconds since 00:00:00 (use the time zone in minutes for exact results) */
    const double minutes = OFstatic_cast(double, Hour) * 60 + Minute - ((useTimeZone) ? TimeZone.value_or(0) : 0);
    const double result = minutes * 60 + ((Second) ? Second->getValue() : 0.0);
    /* normalize the value to the valid range of [0.0,86400.0[ if requested */
    return (normalize) ? normalizeSecondsOfDay(result) : result;
}


double OFTime::getTimeInHours(const OFBool useTimeZone,
                              const OFBool normalize) const
{
    /* compute seconds and convert to hours */
    return getTimeInSeconds(useTimeZone, normalize) / 3600.0;
}


double OFTime::getTimeInSeconds(const unsigned int hour,
                                const unsigned int minute,
                                const double second,
                                const double timeZone,
                                const OFBool normalize)
{
    const double secondValue = isSecondSpecified(second) ? second : 0;
    const double timeZoneOffset = isTimeZoneSpecified(timeZone) ? timeZone : 0;
    /* compute number of seconds since 00:00:00 */
    const double result = ((OFstatic_cast(double, hour) - timeZoneOffset) * 60 + OFstatic_cast(double, minute)) * 60 + secondValue;
    /* normalize the value to the valid range of [0.0,86400.0[ if requested */
    return (normalize) ? normalizeSecondsOfDay(result) : result;
}


double OFTime::getTimeInHours(const unsigned int hour,
                              const unsigned int minute,
                              const double second,
                              const double timeZone,
                              const OFBool normalize)
{
    /* compute seconds and convert to hours */
    return getTimeInSeconds(hour, minute, second, timeZone, normalize) / 3600.0;

}


OFTime OFTime::getCoordinatedUniversalTime() const
{
    /* convert time to UTC */
    return getTimeInTimeZone(0.0 /*timeZone*/);
}


OFTime OFTime::getTimeInTimeZone(const double timeZone) const
{
    /* create a new time object */
    OFTime timeVal;
    const OFoptional<TimeZoneType> timeZoneValue = convertTimeZone(timeZone);
    if (isValid() && checkTimeZone(timeZoneValue, OFFalse /*acceptUnspecified*/))
    {
        /* a leap second is converted based on the preceding second (see below) */
        const OFBool leapSecond = hasLeapSecond();
        const Sint64 microSeconds = getNormalizedTimeInMicroSeconds() - ((leapSecond) ? 1000000 : 0);
        /* convert time to the given time zone (use integer arithmetic to avoid rounding errors) */
        timeVal.setTimeInMicroSeconds(microSeconds + OFstatic_cast(Sint64, *timeZoneValue) * 60000000);
        timeVal.TimeZone = timeZoneValue;
        /* restore the leap second, i.e. second 59 becomes 60 */
        if (leapSecond)
            timeVal.Second->Integral += 1;
        /* preserve the presence or absence of seconds */
        if (!hasSecond())
            timeVal.clearSecond();
    }
    /* return by-value */
    return timeVal;
}


OFTime OFTime::getLocalTime() const
{
    /* create a new time object */
    OFTime timeVal;
    if (isValid())
    {
        const double localTimeZone = getLocalTimeZone();
        if (!isTimeZoneSpecified(localTimeZone))
        {
            /* the local time zone is unknown, so convert to UTC but leave the time zone unspecified */
            timeVal = getCoordinatedUniversalTime();
            timeVal.clearTimeZone();
        }
        else if (!hasTimeZone() || (TimeZone.value() != convertTimeZone(localTimeZone).value()))
        {
            /* convert time to local time (also preserves a leap second) */
            timeVal = getTimeInTimeZone(localTimeZone);
        } else {
            /* same time zone, return currently stored time */
            timeVal = *this;
        }
    }
    /* return by-value */
    return timeVal;
}


OFBool OFTime::getISOFormattedTime(OFString &formattedTime,
                                   const OFBool showSeconds,
                                   const OFBool showFraction,
                                   const OFBool showTimeZone,
                                   const OFBool showDelimiter,
                                   const OFBool createMissingPart,
                                   const OFString &timeZoneSeparator) const
{
    OFBool status = OFFalse;
    /* check for valid time first (the result variable is not changed in case of error) */
    if (isValid())
    {
        /* convert the boolean parameters to flags (the time zone is added below) */
        OFISOFormatFlags flags = showDelimiter ? IFF_none : IFF_basicFormat;
        if (showSeconds)
            flags |= IFF_showSeconds;
        if (showFraction)
            flags |= IFF_showFraction;
        if (createMissingPart)
            flags |= IFF_createMissingPart;
        status = getISOFormattedTime(formattedTime, flags);
        /* only add the time zone if requested _and_ a value is specified */
        if (status && showTimeZone)
        {
            OFString formattedTimeZone;
            if (getISOFormattedTimeZone(formattedTimeZone, showDelimiter))
            {
                if (!formattedTimeZone.empty())
                {
                    if (showDelimiter)
                        formattedTime += timeZoneSeparator;
                    /* append time zone part to the result variable */
                    formattedTime += formattedTimeZone;
                }
            }
        }
    }
    return status;
}


OFBool OFTime::getISOFormattedTime(OFString &formattedTime,
                                   const OFISOFormatFlags flags) const
{
    OFBool status = OFFalse;
    /* check for valid time first */
    if (isValid())
    {
        const OFBool showDelimiter = !flags.contains(IFF_basicFormat);
        const OFBool createMissingPart = flags.contains(IFF_createMissingPart);
        char buf[32];
        /* format: HH:MM */
        if (showDelimiter)
            OFStandard::snprintf(buf, sizeof(buf), "%02u:%02u", Hour, Minute);
        /* format: HHMM */
        else
            OFStandard::snprintf(buf, sizeof(buf), "%02u%02u", Hour, Minute);
        /* only show seconds if requested and a value is specified (or should be created) */
        if (flags.contains(IFF_showSeconds) && (hasSecond() || createMissingPart))
        {
            /* the second value is valid, i.e. the integral part is in the range of 0 to 60 */
            const unsigned int secondValue = (Second) ? OFstatic_cast(unsigned int, Second->Integral) : 0;
            const unsigned int microSecond = (Second) ? Second->MicroSecond : 0;
            /* only show fractional part of a second if requested and a value is specified (or should be created) */
            if (flags.contains(IFF_showFraction) && (hasFractionOfSecond() || createMissingPart))
            {
                char buf2[12];
                /* format: HH:MM:SS.FFFFFF */
                if (showDelimiter)
                    OFStandard::snprintf(buf2, sizeof(buf2), ":%02u.%06u", secondValue, microSecond);
                /* format: HHMMSS.FFFFFF */
                else
                    OFStandard::snprintf(buf2, sizeof(buf2), "%02u.%06u", secondValue, microSecond);
                OFStandard::strlcat(buf, buf2, sizeof(buf));
            } else {
                char buf2[12];
                /* format: HH:MM:SS */
                if (showDelimiter)
                    OFStandard::snprintf(buf2, sizeof(buf2), ":%02u", secondValue);
                /* format: HHMMSS */
                else
                    OFStandard::snprintf(buf2, sizeof(buf2), "%02u", secondValue);
                OFStandard::strlcat(buf, buf2, sizeof(buf));
            }
        }
        /* copy converted part so far to the result variable */
        formattedTime.assign(buf);
        /* only add the time zone if requested _and_ a value is specified */
        if (flags.contains(IFF_showTimeZone))
        {
            /* use the UTC designator for a time zone offset of zero (if requested) */
            if (flags.contains(IFF_useUTCDesignator) && TimeZone && (*TimeZone == 0))
            {
                formattedTime += 'Z';
            } else {
                OFString formattedTimeZone;
                if (getISOFormattedTimeZone(formattedTimeZone, showDelimiter))
                {
                    if (!formattedTimeZone.empty())
                    {
                        if (showDelimiter && flags.contains(IFF_useSpaceSeparator))
                            formattedTime += ' ';
                        /* append time zone part to the result variable */
                        formattedTime += formattedTimeZone;
                    }
                }
            }
        }
        status = OFTrue;
    } else {
        /* clear result variable in case of error (i.e. invalid time) */
        formattedTime.clear();
    }
    return status;
}


OFBool OFTime::getISOFormattedTimeZone(OFString &formattedTimeZone,
                                       const OFBool showDelimiter) const
{
    OFBool status = OFFalse;
    /* first, check for valid time zone (either specified or unspecified) */
    if (checkTimeZone(TimeZone, OFTrue /*acceptUnspecified*/))
    {
        /* check whether time zone is specified */
        if (TimeZone)
        {
            char buf[32];
            /* convert time zone from minutes to hours and minutes (valid range, see above) */
            const char tzSign = (*TimeZone < 0) ? '-' : '+';
            const unsigned int tzTotal = OFstatic_cast(unsigned int, (*TimeZone < 0) ? -*TimeZone : *TimeZone);
            const unsigned int tzHours = tzTotal / 60;
            const unsigned int tzMinutes = tzTotal % 60;
            /* format: +HH:MM or -HH:MM */
            if (showDelimiter)
                OFStandard::snprintf(buf, sizeof(buf), "%c%02u:%02u", tzSign, tzHours, tzMinutes);
            /* format: +HHMM or -HHMM */
            else
                OFStandard::snprintf(buf, sizeof(buf), "%c%02u%02u", tzSign, tzHours, tzMinutes);
            /* assign value to the result variable */
            formattedTimeZone.assign(buf);
        } else {
            /* clear result variable if time zone is unspecified */
            formattedTimeZone.clear();
        }
        status = OFTrue;
    }
    return status;
}


OFBool OFTime::storeTime(const unsigned int hour,
                         const unsigned int minute,
                         const OFoptional<SecondStruct> &second,
                         const OFoptional<TimeZoneType> &timeZone)
{
    OFBool status = OFFalse;
    /* only change if the new time is valid */
    if (checkTime(hour, minute, second, timeZone))
    {
        Hour = hour;
        Minute = minute;
        Second = second;
        TimeZone = timeZone;
        /* report that a new time has been set */
        status = OFTrue;
    }
    return status;
}


Sint64 OFTime::getNormalizedTimeInMicroSeconds() const
{
    const Sint64 microSecondsPerDay = OFstatic_cast(Sint64, 86400) * 1000000;
    /* the hour is reduced first in order to avoid an overflow for invalid values */
    const Sint64 minutes = OFstatic_cast(Sint64, Hour % 24) * 60 + Minute - TimeZone.value_or(0);
    const Sint64 seconds = minutes * 60 + ((Second) ? Second->Integral : 0);
    /* compute number of microseconds and normalize it to the range of one day */
    Sint64 result = (seconds * 1000000 + ((Second) ? Second->MicroSecond : 0)) % microSecondsPerDay;
    if (result < 0)
        result += microSecondsPerDay;
    return result;
}


void OFTime::setTimeInMicroSeconds(const Sint64 microSeconds)
{
    const Sint64 microSecondsPerDay = OFstatic_cast(Sint64, 86400) * 1000000;
    /* normalize the value to the range of one day */
    Sint64 value = microSeconds % microSecondsPerDay;
    if (value < 0)
        value += microSecondsPerDay;
    /* split into the components of the time value */
    const unsigned int secondOfDay = OFstatic_cast(unsigned int, value / 1000000);
    SecondStruct secondValue(OFstatic_cast(double, secondOfDay % 60));
    secondValue.MicroSecond = OFstatic_cast(unsigned int, value % 1000000);
    Hour = secondOfDay / 3600;
    Minute = (secondOfDay % 3600) / 60;
    Second = secondValue;
}


// -- static helper functions --

OFBool OFTime::getSystemTime(time_t &seconds,
                             unsigned int &microSeconds)
{
    OFBool status = OFFalse;
#ifdef HAVE_WINDOWS_H
    FILETIME fileTime;
#if defined(_WIN32_WINNT) && (_WIN32_WINNT >= 0x0602)
    /* Windows 8 and newer: precision of less than one microsecond */
    GetSystemTimePreciseAsFileTime(&fileTime);
#else
    GetSystemTimeAsFileTime(&fileTime);
#endif
    /* convert 100-nanosecond intervals since 1601-01-01 to microseconds since 1970-01-01, the
     * offset between both dates is 116444736000000000 (in 100-nanosecond intervals)
     */
    const Uint64 ticks = (OFstatic_cast(Uint64, fileTime.dwHighDateTime) << 32) | fileTime.dwLowDateTime;
    const Uint64 offset = OFstatic_cast(Uint64, 116444736) * 1000000000;
    const Uint64 value = (ticks - offset) / 10;
    seconds = OFstatic_cast(time_t, value / 1000000);
    microSeconds = OFstatic_cast(unsigned int, value % 1000000);
    status = OFTrue;
#else /* Unix */
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == 0)
    {
        seconds = tv.tv_sec;
        microSeconds = OFstatic_cast(unsigned int, tv.tv_usec);
        status = OFTrue;
    }
#endif
    return status;
}


OFTime OFTime::getCurrentTime()
{
    /* create a time object with the current system time set */
    OFTime timeVal;
    /* this call might fail! */
    timeVal.setCurrentTime();
    /* return by-value */
    return timeVal;
}


double OFTime::getLocalTimeZone()
{
    double result = unspecifiedTimeZone;
    /* determine local time zone */
    OFTime timeVal;
    if (timeVal.setCurrentTime(time(NULL), OFFalse /*includeFraction*/))
        result = timeVal.getTimeZone();
    return result;
}


OFBool OFTime::isTimeValid(const unsigned int hour,
                           const unsigned int minute,
                           const double second,
                           const double timeZone)
{
    /* check the values that would be stored, i.e. after rounding them */
    return checkTime(hour, minute, convertSecond(second), convertTimeZone(timeZone));
}


OFBool OFTime::checkTime(const unsigned int hour,
                         const unsigned int minute,
                         const OFoptional<SecondStruct> &second,
                         const OFoptional<TimeZoneType> &timeZone)
{
    /* check whether given time is valid (also support leap second) */
    return (hour < 24) && (minute < 60) && (!second || second->isValid()) && checkTimeZone(timeZone, OFTrue /*acceptUnspecified*/);
}


OFoptional<OFTime::SecondStruct> OFTime::convertSecond(const double second)
{
    OFoptional<SecondStruct> result;
    /* convert to internal representation (if specified) */
    if (isSecondSpecified(second))
        result = SecondStruct(second);
    return result;
}


OFBool OFTime::isSecondSpecified(const double second)
{
    return !(OFMath::isnan)(second);
}


OFBool OFTime::isLeapSecond(const double second)
{
    /* check the second value that would be stored, i.e. after rounding the fractional part */
    const OFoptional<SecondStruct> secondValue = convertSecond(second);
    return (secondValue) && secondValue->isLeapSecond();
}


OFBool OFTime::isTimeZoneValid(const double timeZone,
                               const OFBool acceptUnspecified)
{
    /* check the time zone that would be stored, i.e. after rounding it to full minutes */
    return checkTimeZone(convertTimeZone(timeZone), acceptUnspecified);
}


OFBool OFTime::isTimeZoneValid(const signed int hour,
                               const unsigned int minute)
{
    /* check the time zone that would be stored */
    return checkTimeZone(convertTimeZone(hour, minute), OFFalse /*acceptUnspecified*/);
}


OFBool OFTime::isTimeZoneUnusual(const double timeZone)
{
    /* check the time zone that would be stored, i.e. after rounding it to full minutes */
    return checkUnusualTimeZone(convertTimeZone(timeZone));
}


OFBool OFTime::isTimeZoneUnusual(const signed int hour,
                                 const unsigned int minute)
{
    /* check the time zone that would be stored */
    return checkUnusualTimeZone(convertTimeZone(hour, minute));
}


OFoptional<OFTime::TimeZoneType> OFTime::convertTimeZone(const double timeZone)
{
    OFoptional<TimeZoneType> result;
    /* convert to internal representation (if specified) */
    if (isTimeZoneSpecified(timeZone))
    {
        /* round to full minutes, the sign is handled separately (i.e. round half away from zero) */
        const double minutes = floor(fabs(timeZone) * 60.0 + 0.5);
        /* the negated comparison also catches "Not a Number" (if not used as "unspecified") */
        const TimeZoneType value = (!(minutes <= OFstatic_cast(double, OFnumeric_limits<TimeZoneType>::max()))) ?
            OFnumeric_limits<TimeZoneType>::max() : OFstatic_cast(TimeZoneType, minutes);
        result = (timeZone < 0) ? -value : value;
    }
    return result;
}


OFoptional<OFTime::TimeZoneType> OFTime::convertTimeZone(const signed int hour,
                                                         const unsigned int minute)
{
    /* the value is invalid if the minute value is out of range, the hour value is also checked
     * here in order to avoid an integer overflow (the resulting time zone is checked later)
     */
    TimeZoneType value = invalidTimeZone;
    if ((minute < 60) && (hour >= -14) && (hour <= 14))
    {
        /* convert hour and minute values to minutes (the sign is taken from the hour value) */
        const TimeZoneType minutes = OFstatic_cast(TimeZoneType, minute);
        value = (hour < 0) ? hour * 60 - minutes : hour * 60 + minutes;
    }
    return OFoptional<TimeZoneType>(value);
}


OFBool OFTime::checkTimeZone(const OFoptional<TimeZoneType> &timeZone,
                             const OFBool acceptUnspecified)
{
    /* check whether given time zone is unspecified and/or within the valid range */
    return (timeZone) ? ((*timeZone >= -12 * 60) && (*timeZone <= 14 * 60)) : acceptUnspecified;
}


OFBool OFTime::checkUnusualTimeZone(const OFoptional<TimeZoneType> &timeZone)
{
    /* all time zones that are currently used are a multiple of 15 minutes */
    return checkTimeZone(timeZone, OFFalse /*acceptUnspecified*/) && (*timeZone % 15 != 0);
}


OFBool OFTime::parseISOFormattedTimeZone(const char *formattedTimeZone,
                                         const size_t length,
                                         const OFBool strictCheck,
                                         OFBool &delimiterUsed,
                                         TimeZoneType &timeZone)
{
    OFBool status = OFFalse;
    const char *tz = formattedTimeZone;
    if ((length >= 5) && ((tz[0] == '+') || (tz[0] == '-')) && OFStandard::checkDigits<2>(tz + 1))
    {
        unsigned int tzMinutes = 0;
        /* format: &HHMM */
        if ((length == 5) && OFStandard::checkDigits<2>(tz + 3))
        {
            tzMinutes = OFStandard::extractDigits<unsigned int, 2>(tz + 3);
            delimiterUsed = OFFalse;
            status = OFTrue;
        }
        /* format: &HH:MM */
        else if ((length == 6) && OFStandard::checkDigits<2>(tz + 4) && ((tz[3] == ':') ||
                 (!strictCheck && !isdigit(OFstatic_cast(unsigned char, tz[3])))))
        {
            tzMinutes = OFStandard::extractDigits<unsigned int, 2>(tz + 4);
            delimiterUsed = OFTrue;
            status = OFTrue;
        }
        if (status)
        {
            /* convert to the internal representation, i.e. minutes (the sign is handled separately) */
            const unsigned int tzHours = OFStandard::extractDigits<unsigned int, 2>(tz + 1);
            const TimeZoneType value = OFstatic_cast(TimeZoneType, tzHours * 60 + tzMinutes);
            timeZone = (tz[0] == '-') ? -value : value;
        }
    }
    return status;
}


OFBool OFTime::isTimeZoneSpecified(const double timeZone)
{
    return !(OFMath::isnan)(timeZone);
}


// -- output operator --

STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                  const OFTime &timeVal)
{
    OFString tmpString;
    /* print the given time in ISO format to the stream */
    if (timeVal.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone | IFF_useSpaceSeparator))
        stream << tmpString;
    return stream;
}
