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
 *  Purpose: Class for time functions
 *
 */


#ifndef OFTIME_H
#define OFTIME_H

#include "dcmtk/config/osconfig.h"

BEGIN_EXTERN_C
#include <sys/types.h>    /* for time_t */
END_EXTERN_C

#include "dcmtk/ofstd/ofstring.h"      /* for class OFString */
#include "dcmtk/ofstd/ofdeprec.h"      /* for OFdeprecated_msg */
#include "dcmtk/ofstd/ofdtfmt.h"       /* for E_ISOFormatCheck */
#include "dcmtk/ofstd/ofoption.h"      /* for class OFoptional */
#include "dcmtk/ofstd/oftypes.h"

// include this file in doxygen documentation

/** @file oftime.h
 *  @brief definitions for class OFTime
 */

/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class providing a collection of time functions.
 *  @note Please note that support for the leap second is limited: a value of 60 seconds is
 *    accepted (i.e. considered valid), but calculations based on such a time value might be
 *    incorrect.
 *  @note The second value is stored with a precision of one microsecond, i.e. the fractional
 *    part of a second is rounded to full microseconds. The integral part of the second value
 *    is never changed by this rounding, e.g. 59.9999996 seconds are stored as 59.999999.
 *  @note The time zone value is stored with a precision of one minute, i.e. it is rounded to
 *    full minutes, e.g. +1.0125 hours (1 hour, 0.75 minutes) are stored as +1 hour and 1 minute.
 */
class DCMTK_OFSTD_EXPORT OFTime
{
    // allow class OFDateTime to access protected class members
    friend class OFDateTime;


 public:

    /** constant value that denotes an unspecified second.
     *  @note Do not use this value for comparison purposes.
     */
    static const double unspecifiedSecond;

    /** constant value that denotes an unspecified time zone.
     *  @note Do not use this value for comparison purposes.
     */
    static const double unspecifiedTimeZone;

    /** default constructor.
     *  Initializes 'Hour' and 'Minute' to 0, and 'Second' as well as 'TimeZone' to "unspecified".
     */
    OFTime();

    /** copy constructor
     *  @param timeVal time object to be copied
     */
    OFTime(const OFTime &timeVal);

    /** constructor with init values
     *  @param hour hour value to be set
     *  @param minute minute value to be set
     *  @param second optional second value to be set (including fraction of seconds)
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     */
    OFTime(const unsigned int hour,
           const unsigned int minute,
           const double second = unspecifiedSecond,
           const double timeZone = unspecifiedTimeZone);

    /** destructor
     */
    ~OFTime();

    /** assignment operator
     *  @param timeVal time value to be set
     *  @return reference to this object (with new value)
     */
    OFTime &operator=(const OFTime &timeVal);

    /** comparison operator (equal).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if given time is equal, OFFalse otherwise
     */
    OFBool operator==(const OFTime &timeVal) const;

    /** comparison operator (unequal).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if given time is unequal, OFFalse otherwise
     */
    OFBool operator!=(const OFTime &timeVal) const;

    /** comparison operator (less than).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if the stored time is earlier than the given value, OFFalse otherwise
     */
    OFBool operator<(const OFTime &timeVal) const;

    /** comparison operator (less than or equal).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if the stored time is earlier than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator<=(const OFTime &timeVal) const;

    /** comparison operator (greater than or equal).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if the stored time is later than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator>=(const OFTime &timeVal) const;

    /** comparison operator (greater than).
     *  The time zone offset is taken into account if specified. Otherwise, UTC is assumed.
     *  Both values are normalized before being compared, i.e. a leap second (e.g. "23:59:60") is
     *  regarded as the first second of the next day ("00:00:00"). Invalid values are also
     *  normalized, e.g. "25:00" is regarded as "01:00".
     *  @param timeVal time value to compare with
     *  @return OFTrue if the stored time is later than the given value, OFFalse otherwise
     */
    OFBool operator>(const OFTime &timeVal) const;

    /** reset the time value.
     *  Sets the hour and minute to 0, and second as well as time zone to "unspecified".
     */
    void clear();

    /** clear the second value, i.e.\ set it to "unspecified"
     */
    void clearSecond();

    /** clear the time zone value, i.e.\ set it to "unspecified"
     */
    void clearTimeZone();

    /** check whether the currently stored time value is valid.
     *  Valid ranges: [0,24[ for 'hour', [0,60[ for 'minute', [0.0,60.0] for 'second'
     *  (including leap second) and [-12.0,+14.0] for 'timeZone' (if specified)
     *  @return OFTrue if the stored value is valid, OFFalse otherwise
     */
    OFBool isValid() const;

    /** check whether a second value is specified
     *  @return OFTrue if a second value is specified, OFFalse otherwise
     */
    OFBool hasSecond() const;

    /** check whether the second value has a fractional part, i.e.\ it is not
     *  an integer
     *  @return OFTrue if fraction of seconds is specified, OFFalse otherwise
     */
    OFBool hasFractionOfSecond() const;

    /** check whether the currently stored time value is a leap second.
     *  See isLeapSecond() for details. Please note that it is not checked whether the hour and
     *  minute values are appropriate for a leap second (e.g. "23:59" in UTC).
     *  @return OFTrue if the stored time value is valid and its second value is a leap second,
     *    OFFalse otherwise
     */
    OFBool hasLeapSecond() const;

    /** check whether a time zone value is specified, i.e.\ an offset to Coordinated Universal
     *  Time (UTC)
     *  @return OFTrue if a time zone value is specified, OFFalse otherwise
     */
    OFBool hasTimeZone() const;

    /** check whether the currently stored time zone is unusual.
     *  See isTimeZoneUnusual() for details.
     *  @return OFTrue if a time zone is specified, valid and unusual, OFFalse otherwise
     */
    OFBool hasUnusualTimeZone() const;

    /** set the time value to the specified time.
     *  Before the new value is set, it is checked using the isTimeValid() method.
     *  @param hour new hour value to be set
     *  @param minute new minute value to be set
     *  @param second optional second value to be set (including fraction of seconds)
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTime(const unsigned int hour,
                   const unsigned int minute,
                   const double second = unspecifiedSecond,
                   const double timeZone = unspecifiedTimeZone);

    /** set the time value to the specified hour.
     *  Before the new value is set, it is checked using the isTimeValid() method.
     *  @param hour new hour value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setHour(const unsigned int hour);

    /** set the time value to the specified minute.
     *  Before the new value is set, it is checked using the isTimeValid() method.
     *  @param minute new minute value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setMinute(const unsigned int minute);

    /** set the time value to the specified second.
     *  Before the new value is set, it is checked using the isTimeValid() method.
     *  @param second new second value to be set (including fraction of seconds)
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setSecond(const double second);

    /** set the time zone to the specified value.
     *  The time zone is given as the offset (in hours) to the Coordinated Universal Time (UTC).
     *  Valid values are for instance "+1.0" (plus one hour) and "-2.5" (minus two and a half
     *  hours, i.e. 2 hours and 30 minutes). Before the new value is set, it is checked using
     *  isTimeZoneSpecified() and isTimeZoneValid().
     *  @param timeZone new time zone value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTimeZone(const double timeZone);

    /** set the time zone to the specified value.
     *  The time zone is given as the offset (in hours and minutes) to the Coordinated Universal
     *  Time (UTC). Before the new value is set, it is checked using the isTimeZoneValid() method.
     *  Please note that a negative time zone with zero hours (e.g. "-00:30") cannot be specified
     *  this way, since the sign is taken from the hour value. Use setTimeZone(const double) or
     *  setISOFormattedTimeZone() instead.
     *  @param hour new hour value to be set for the time zone (including the sign)
     *  @param minute new minute value to be set for the time zone (0..59)
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTimeZone(const signed int hour,
                       const unsigned int minute);

    /** set the time zone to the local time zone.
     *  See getLocalTimeZone() for details.
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setLocalTimeZone();

    /** set the time to the specified number of seconds
     *  @param seconds number of seconds since "00:00:00" to be set
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @param normalize if OFTrue, the 'seconds' value is normalized to the valid range
     *    [0.0,86400.0[ before setting the time. Otherwise, values outside this range are
     *    rejected.
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTimeInSeconds(const double seconds,
                            const double timeZone = unspecifiedTimeZone,
                            const OFBool normalize = OFTrue);

    /** set the time to the specified number of hours
     *  @param hours number of hours since "00:00:00" to be set
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @param normalize if OFTrue, the 'hours' value is normalized to the valid range [0.0,24.0[
     *    before setting the time. Otherwise, values outside this range are rejected.
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTimeInHours(const double hours,
                          const double timeZone = unspecifiedTimeZone,
                          const OFBool normalize = OFTrue);

    /** set the time value to the current system time, including the local time zone.
     *  This function uses the operating system's local time and also tries to determine the local
     *  time zone offset (in the range [-12.0,+14.0]).
     *  @return OFTrue if the current system time has been set (and is valid), OFFalse otherwise
     */
    OFBool setCurrentTime();

    /** set the time value to the given ISO formatted time string.
     *  The ISO time formats supported by this function are
     *  - "HH:MM[:SS[.FFFFFF]][&ZZ:ZZ|'Z']" (extended format, according to ISO 8601),
     *  - "HHMM[SS[.FFFFFF]][&ZZZZ|'Z']" (basic format, according to ISO 8601, useful for DICOM
     *    time type) and
     *  - "HH:MM[:SS[.FFFFFF]][ &ZZ:ZZ|'Z']" (extended format with space, see
     *    IFF_useSpaceSeparator, only in lenient mode)
     *
     *  where the brackets enclose optional parts, the "|" separates alternatives, the "&" is a
     *  placeholder for the sign symbol ("+" or "-"), and the 'Z' stands for the literal symbol
     *  "Z" (UTC designator), e.g. "12:15:30Z". The pattern "FFFFFF" contains a fractional part
     *  of a second. If specified, it shall contain at least one digit. The decimal sign has to
     *  be "." (ISO 8601 also permits ","). More than six digits are accepted, but the value is
     *  rounded to full microseconds (see class description). All other components have to
     *  consist of the given number of digits. Leading or trailing spaces are never accepted.
     *  In lenient mode, an arbitrary delimiter (except for a digit or ".") can be used instead
     *  of ":", but the same character has to be used for all delimiters of the time
     *  components. Furthermore, the time zone component can use the delimiter ":", the same
     *  delimiter as the time components or none, and it can be preceded by any number of
     *  whitespace characters, e.g. "HHMMSS +HH:MM".
     *  @param formattedTime ISO formatted time value to be set
     *  @param formatCheck mode for checking the format (see above). With IFC_strict, only the
     *    two ISO 8601 time formats are accepted, i.e. either all components (including the time
     *    zone) use delimiters or none, with IFC_basicOnly or IFC_extendedOnly only the basic or
     *    extended format. With IFC_lenient, other delimiters and combinations are also accepted.
     *  @return OFTrue if input is valid and the new value has been set, OFFalse otherwise
     */
    OFBool setISOFormattedTime(const OFString &formattedTime,
                               const E_ISOFormatCheck formatCheck = IFC_lenient);

    /** set the time zone value to the given ISO formatted time zone string.
     *  The two ISO time zone formats supported by this function are
     *  - "&HH:MM" (extended format, according to ISO 8601) and
     *  - "&HHMM" (basic format, useful for DICOM attribute TimezoneOffsetFromUTC).
     *
     *  where the "&" is a placeholder for the sign symbol ("+" or "-"). The components "HH" and
     *  "MM" have to consist of two digits each. Alternatively, the literal symbol "Z" (UTC
     *  designator) can be used, which is accepted in all modes and stands for an offset of zero.
     *  In lenient mode, an arbitrary delimiter (except for a digit) can be used instead of ":".
     *  @note If the parameter 'formattedTimeZone' is an empty string, the time zone value
     *    is set to "unspecified".
     *  @param formattedTimeZone ISO formatted time zone value to be set, or an empty string
     *  @param formatCheck mode for checking the format (see above). With IFC_strict, only the
     *    two ISO time zone formats are accepted, with IFC_basicOnly or IFC_extendedOnly only one
     *    of them. With IFC_lenient, other delimiters are also accepted.
     *  @return OFTrue if input is valid and the new value has been set, OFFalse otherwise
     */
    OFBool setISOFormattedTimeZone(const OFString &formattedTimeZone,
                                   const E_ISOFormatCheck formatCheck = IFC_lenient);

    /** get the currently stored hour value
     *  @return hour value (might be invalid, i.e. out of range)
     */
    unsigned int getHour() const;

    /** get the currently stored minute value
     *  @return minute value (might be invalid, i.e. out of range)
     */
    unsigned int getMinute() const;

    /** get the currently stored second value
     *  @return second value (might be unspecified or invalid, i.e. out of range)
     */
    double getSecond() const;

    /** get the integral part of the currently stored second value
     *  @return second value (might be invalid, i.e. out of range), 0 if unspecified
     */
    unsigned int getIntSecond() const;

    /** get the millisecond part of the currently stored second value
     *  @return millisecond part (0..999), 0 if unspecified
     */
    unsigned int getMilliSecond() const;

    /** get the microsecond part of the currently stored second value
     *  @return microsecond part (0..999999), 0 if unspecified
     */
    unsigned int getMicroSecond() const;

    /** get the fractional part of the currently stored second value
     *  @return fractional part of a second in the range [0.0,1.0[, 0.0 if unspecified
     */
    double getFractionOfSecond() const;

    /** get the currently stored time zone value.
     *  The time zone is given as the offset (in hours) to the Coordinated Universal Time (UTC).
     *  Valid values are for instance "+1.0" (plus one hour) and "-2.5" (minus two and a half
     *  hours, i.e. 2 hours and 30 minutes).
     *  Use hasTimeZone() to make sure that a time zone value is actually specified.
     *  Alternatively, the static functions isTimeZoneValid() and isTimeZoneSpecified() can be
     *  used to check whether the returned value is valid and/or specified.
     *  @return time zone value (might be unspecified or invalid, i.e. out of range)
     */
    double getTimeZone() const;

    /** get the currently stored time zone value in hours and minutes.
     *  The time zone is given as the offset (in hours and minutes) to the Coordinated Universal
     *  Time (UTC). Please note that a negative time zone with zero hours (e.g. "-00:30") cannot
     *  be retrieved this way, since the sign is taken from the hour value. Use getTimeZone() or
     *  getISOFormattedTimeZone() instead.
     *  @param hour reference to variable where the hour value of the time zone is stored
     *    (including the sign)
     *  @param minute reference to variable where the minute value of the time zone is stored
     *    (0..59)
     *  @return OFTrue if the time zone is specified and valid and if it could be retrieved,
     *    OFFalse otherwise (the output parameters are not changed in this case)
     */
    OFBool getTimeZone(signed int &hour,
                       unsigned int &minute) const;

    /** get the currently stored time in seconds
     *  @param useTimeZone use the currently set time zone to correct the result
     *  @param normalize if OFTrue, the resulting value is normalized to the valid range
     *    [0.0,86400.0[. Otherwise, values outside this range might be returned (e.g. when
     *    applying the time zone offset).
     *  @return number of seconds since "00:00:00"
     */
    double getTimeInSeconds(const OFBool useTimeZone = OFFalse,
                            const OFBool normalize = OFTrue) const;

    /** get the currently stored time in hours
     *  @param useTimeZone use the currently set time zone to correct the result
     *  @param normalize if OFTrue, the resulting value is normalized to the valid range
     *    [0.0,24.0[. Otherwise, values outside this range might be returned (e.g. when
     *    applying the time zone offset).
     *  @return number of hours since "00:00:00" (including fraction of hours)
     */
    double getTimeInHours(const OFBool useTimeZone = OFFalse,
                          const OFBool normalize = OFTrue) const;

    /** get the currently stored time in Coordinated Universal Time (UTC), i.e.\ with time zone
     *  "+00:00". If the stored time is invalid, a default time object (00:00) is returned. If no
     *  time zone is specified for the stored time, it is assumed to be UTC. The state of whether
     *  seconds are specified (see hasSecond()) is preserved, and so is a leap second.
     *  See getTimeInTimeZone() for details.
     *  @return time object with the UTC corrected time set
     */
    OFTime getCoordinatedUniversalTime() const;

    /** get the currently stored time in the given time zone.
     *  The time zone is given as the offset (in hours) to the Coordinated Universal Time (UTC).
     *  If the stored time or the given time zone is invalid, a default time object (00:00) is
     *  returned. If no time zone is specified for the stored time, it is assumed to be UTC.
     *  The state of whether seconds are specified (see hasSecond()) is preserved, and so is a
     *  leap second, e.g. "23:59:60" in UTC results in "00:59:60" in the time zone "+01:00".
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours
     *  @return time object with the time in the given time zone set
     */
    OFTime getTimeInTimeZone(const double timeZone) const;

    /** get the currently stored time in local time, i.e.\ using the local time zone of the system.
     *  If the stored time is invalid, a default time object (00:00) is returned. If no time zone
     *  is specified for the stored time, it is assumed to be UTC. The state of whether seconds
     *  are specified (see hasSecond()) is preserved, and so is a leap second. If the local time
     *  zone cannot be determined, the time is converted to UTC, but the time zone of the
     *  resulting time object remains unspecified.
     *  @note The local time zone is determined for the current system time (see
     *    getLocalTimeZone()). Since a time value has no date, it cannot be taken into account
     *    that the offset might be different for other dates, e.g. because of daylight saving time.
     *  @return time object with the corrected time set
     */
    OFTime getLocalTime() const;

    /** get the currently stored time value in ISO format.
     *  The ISO time formats supported by this function are
     *  - "HH:MM[:SS[.FFFFFF]] [&ZZ:ZZ]" (with delimiters),
     *  - "HH:MM[:SS[.FFFFFF]][&ZZ:ZZ]" (according to ISO 8601) and
     *  - "HHMM[SS[.FFFFFF]][&ZZZZ]" (without delimiters, useful for DICOM time type)
     *
     *  where the brackets enclose optional parts and the "&" is a placeholder for the sign symbol
     *  ("+" or "-").
     *  @note If no time zone is specified, but the output of the time zone is requested,
     *    it is not added to the output parameter 'formattedTime'.
     *  @deprecated Please use getISOFormattedTime(OFString&,
     *    const OFISOFormatFlags) const instead.
     *  @param formattedTime reference to string variable where the result is stored
     *  @param showSeconds add optional seconds (":SS" or "SS") to the resulting string if OFTrue.
     *    Unless 'createMissingPart' is OFTrue, the seconds are only added if a value is specified.
     *  @param showFraction add optional fractional part of a second (".FFFFFF") if OFTrue.
     *    Requires parameter 'showSeconds' to be also OFTrue. Unless 'createMissingPart' is OFTrue,
     *    the fractional part is only added if the second value is not an integer (see
     *    hasFractionOfSecond()).
     *  @param showTimeZone add optional time zone ("&ZZ:ZZ" or "&ZZZZ") to the resulting string
     *    if OFTrue. The time zone indicates the offset from the Coordinated Universal Time (UTC)
     *    in hours and minutes. The time zone is only added if a value is specified.
     *  @param showDelimiter flag, indicating whether to use delimiters (":" and " ") or not
     *  @param createMissingPart if OFTrue, create optional parts (seconds and fractional part of
     *    a second) even if not specified (see hasSecond() and hasFractionOfSecond())
     *  @param timeZoneSeparator separator between ISO time value and time zone, e.g. " " (default)
     *    or "" (for ISO 8601 format). Only used if 'showDelimiter' is true.
     *  @return OFTrue if result variable has been set, i.e. the time is valid, OFFalse otherwise
     */
    OFdeprecated_msg("use getISOFormattedTime(OFString&, const OFISOFormatFlags) const instead")
    OFBool getISOFormattedTime(OFString &formattedTime,
                               const OFBool showSeconds = OFTrue,
                               const OFBool showFraction = OFFalse,
                               const OFBool showTimeZone = OFFalse,
                               const OFBool showDelimiter = OFTrue,
                               const OFBool createMissingPart = OFFalse,
                               const OFString &timeZoneSeparator = " ") const;

    /** get the currently stored time zone value in ISO format.
     *  The two ISO time zone formats supported by this function are
     *  - "&HH:MM" (with delimiter, e.g. for ISO 8601 format) and
     *  - "&HHMM" (without delimiter, useful for DICOM attribute TimezoneOffsetFromUTC)
     *
     *  where the "&" is a placeholder for the sign symbol ("+" or "-").
     *  @note If no time zone is specified, the output parameter 'formattedTimeZone' is cleared.
     *  @param formattedTimeZone reference to string variable where the result is stored
     *  @param showDelimiter flag, indicating whether to use a delimiter (":") or not
     *  @return OFTrue if result variable has been set, i.e. the time zone is valid, OFFalse
     *    otherwise
     */
    OFBool getISOFormattedTimeZone(OFString &formattedTimeZone,
                                   const OFBool showDelimiter = OFTrue) const;

    /** get the currently stored time value in ISO 8601 format, specified by flags.
     *  The time is either formatted as "HH:MM[:SS[.FFFFFF]][&ZZ:ZZ]" (extended format) or as
     *  "HHMM[SS[.FFFFFF]][&ZZZZ]" (basic format), where the brackets enclose optional parts
     *  and the "&" is a placeholder for the sign symbol ("+" or "-"). Which of the optional
     *  parts are added is specified by the flags. If IFF_useUTCDesignator is set, a time zone
     *  offset of zero is represented by the literal symbol "Z" (UTC designator) instead of
     *  "+00:00" or "+0000", e.g. "12:15:30Z". If IFF_useSpaceSeparator is set, the time zone
     *  is preceded by a space in extended format, e.g. "12:15:30 +01:00" (as with the deprecated
     *  getISOFormattedTime() method), which does not comply with ISO 8601. Contradictory
     *  flags (see OFISOFormatFlags::isValid()) do not cause an error, but are resolved as
     *  described for the respective flags, e.g. "12:15:30Z" for IFF_useSpaceSeparator in
     *  combination with IFF_useUTCDesignator.
     *  @param formattedTime reference to string variable where the result is stored. The
     *    variable is cleared in case of error.
     *  @param flags flags specifying the format and the components of the resulting string
     *    (see OFISOFormatFlags), e.g. IFF_default for the seconds and the time zone (if
     *    specified) in extended format, i.e. "12:15:30+01:00"
     *  @return OFTrue if result variable has been set, i.e. the time is valid, OFFalse
     *    otherwise
     */
    OFBool getISOFormattedTime(OFString &formattedTime,
                               const OFISOFormatFlags flags) const;

    /* --- static helper functions --- */

    /** get the current system time
     *  @return time object with the current system time set
     */
    static OFTime getCurrentTime();

    /** get the local time zone.
     *  This function uses operating system dependent routines to determine the local time zone.
     *  The returned value is the offset (in hours) to the Coordinated Universal Time (UTC) in
     *  the range [-12.0,+14.0].
     *  @return local time zone if available, "unspecified" otherwise
     */
    static double getLocalTimeZone();

    /** check whether the given time is valid.
     *  Valid ranges: [0,24[ for 'hour', [0,60[ for 'minute', [0.0,60.0] for 'second' (including
     *  leap second) and [-12.0,+14.0] for 'timeZone' (if specified). The second value is checked
     *  after its fractional part has been rounded to full microseconds (see class description).
     *  @param hour hour value to be checked
     *  @param minute minute value to be checked
     *  @param second optional second value to be checked
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the given time is valid, OFFalse otherwise
     */
    static OFBool isTimeValid(const unsigned int hour,
                              const unsigned int minute,
                              const double second = unspecifiedSecond,
                              const double timeZone = unspecifiedTimeZone);

    /** check whether the given second value is specified
     *  @param second second value to be checked
     *  @return OFTrue if the given second value is specified, OFFalse otherwise
     */
    static OFBool isSecondSpecified(const double second);

    /** check whether the given second value is a leap second.
     *  A leap second is the 61st second of a minute, i.e. its value is 60. The second value is
     *  checked after its fractional part has been rounded to full microseconds (see class
     *  description), e.g. 60.0000004 is regarded as a leap second, but 60.5 is not.
     *  @param second second value to be checked
     *  @return OFTrue if the given second value is specified and is a leap second, OFFalse
     *    otherwise
     */
    static OFBool isLeapSecond(const double second);

    /** check whether the given time zone is valid, i.e.\ within the valid range, or unspecified
     *  if explicitly accepted.
     *  Valid range: [-12.0,+14.0]. The time zone is checked after it has been rounded to full
     *  minutes (see class description).
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours
     *  @param acceptUnspecified also accept unspecified time zone if OFTrue
     *  @return OFTrue if the given time zone is valid, OFFalse otherwise
     */
    static OFBool isTimeZoneValid(const double timeZone,
                                  const OFBool acceptUnspecified = OFFalse);

    /** check whether the given time zone is valid, i.e.\ within the valid range (see above for
     *  details).
     *  The time zone is given as the offset (in hours and minutes) to the Coordinated Universal
     *  Time (UTC). Please note that a negative time zone with zero hours (e.g. "-00:30") cannot
     *  be specified this way, since the sign is taken from the hour value.
     *  @param hour hour value of the time zone (including the sign)
     *  @param minute minute value of the time zone (0..59)
     *  @return OFTrue if the given time zone is valid, OFFalse otherwise (also if the minute
     *    value is out of range)
     */
    static OFBool isTimeZoneValid(const signed int hour,
                                  const unsigned int minute);

    /** check whether the given time zone is unusual, i.e.\ whether it is valid but not a multiple
     *  of 15 minutes. All time zones that are currently used are a multiple of 15 minutes (e.g.
     *  "+05:45"). The time zone is checked after it has been rounded to full minutes (see class
     *  description).
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the given time zone is valid and unusual, OFFalse otherwise (also if
     *    the time zone is invalid or unspecified)
     */
    static OFBool isTimeZoneUnusual(const double timeZone);

    /** check whether the given time zone is unusual (see above for details).
     *  The time zone is given as the offset (in hours and minutes) to the Coordinated Universal
     *  Time (UTC). Please note that a negative time zone with zero hours (e.g. "-00:30") cannot
     *  be specified this way, since the sign is taken from the hour value.
     *  @param hour hour value of the time zone (including the sign)
     *  @param minute minute value of the time zone (0..59)
     *  @return OFTrue if the given time zone is valid and unusual, OFFalse otherwise (also if
     *    the minute value is out of range)
     */
    static OFBool isTimeZoneUnusual(const signed int hour,
                                    const unsigned int minute);

    /** check whether the given time zone is specified
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the given time zone is specified, OFFalse otherwise
     */
    static OFBool isTimeZoneSpecified(const double timeZone);


 protected:

    /// type of the internal representation of the time zone, i.e.\ offset to UTC in minutes
    typedef signed int TimeZoneType;

    /** set the time to the specified system time.
     *  This function uses the operating system's local time for the given 'tt' value and also
     *  tries to determine the local time zone offset (in the range [-12.0,+14.0]). Please
     *  note that the fractional part of a second (milli-/microseconds), if requested, is
     *  retrieved from the current system time, not from 'tt'.
     *  @param tt system time (in seconds since 1970-01-01 00:00:00 UTC) to be set
     *  @param includeFraction if OFTrue, the fractional part of a second is also
     *    retrieved. Otherwise, only integral seconds are set.
     *  @return OFTrue if the given time is valid and has been set, OFFalse otherwise
     */
    OFBool setCurrentTime(const time_t &tt,
                          const OFBool includeFraction = OFTrue);

    /** set the time to the given system time.
     *  This function uses the operating system's local time for the given 'tt' value and also
     *  tries to determine the local time zone offset (in the range [-12.0,+14.0]).
     *  @param tt system time (in seconds since 1970-01-01 00:00:00 UTC) to be set
     *  @param microSeconds fractional part of a second in microseconds (0..999999) to be set
     *  @return OFTrue if the given time is valid and has been set, OFFalse otherwise
     */
    OFBool setSystemTime(const time_t &tt,
                         const unsigned int microSeconds);

    /** get the currently stored time zone value in minutes.
     *  This is the internal representation of the time zone, i.e. the offset to Coordinated
     *  Universal Time (UTC) in minutes, which avoids rounding issues of floating-point numbers.
     *  @return time zone value in minutes (might be invalid, i.e. out of range), 0 if unspecified
     */
    TimeZoneType getTimeZoneInMinutes() const;

    /* --- static helper functions --- */

    /** get the current system time with a precision of one microsecond (if available).
     *  The integral number of seconds and the fractional part of a second are retrieved by a
     *  single call of an operating system function, i.e. they belong to the same point in time.
     *  @param seconds reference to variable where the number of seconds since 1970-01-01
     *    00:00:00 UTC is stored
     *  @param microSeconds reference to variable where the fractional part of a second in
     *    microseconds (0..999999) is stored
     *  @return OFTrue if the current system time could be retrieved, OFFalse otherwise
     */
    static OFBool getSystemTime(time_t &seconds,
                                unsigned int &microSeconds);

    /** get the given time in seconds
     *  @param hour hour value of the given time (0..23)
     *  @param minute minute value of the given time (0..59)
     *  @param second second value of the given time [0.0,60.0] or "unspecified"
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @param normalize if OFTrue, the resulting value is normalized to the valid range
     *    [0.0,86400.0[. Otherwise, values outside this range might be returned.
     *  @return number of seconds since "00:00:00"
     */
    static double getTimeInSeconds(const unsigned int hour,
                                   const unsigned int minute,
                                   const double second,
                                   const double timeZone = unspecifiedTimeZone,
                                   const OFBool normalize = OFTrue);

    /** get the given time in hours
     *  @param hour hour value of the given time (0..23)
     *  @param minute minute value of the given time (0..59)
     *  @param second second value of the given time [0.0,60.0] or "unspecified"
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @param normalize if OFTrue, the resulting value is normalized to the valid range
     *    [0.0,24.0[. Otherwise, values outside this range might be returned.
     *  @return number of hours since "00:00:00" (including fraction of hours)
     */
    static double getTimeInHours(const unsigned int hour,
                                 const unsigned int minute,
                                 const double second,
                                 const double timeZone = unspecifiedTimeZone,
                                 const OFBool normalize = OFTrue);


 private:

    /// value of the internal representation that denotes an invalid time zone (out of range)
    static const TimeZoneType invalidTimeZone;

    /** Internal structure defining the second value, i.e.\ the integral part and the
     *  fractional part of a second
     */
    struct SecondStruct
    {
        /** constructor.
         *  The fractional part is rounded to full microseconds, but the integral part is never
         *  changed by this rounding, e.g. 59.9999996 results in 59 and 999999. Values that are
         *  outside the range of the integral part (including infinite values and "Not a Number")
         *  are limited to this range.
         *  @param second second value (including the fractional part of a second)
         */
        explicit SecondStruct(const double second);

        /** get the second value (including the fractional part of a second)
         *  @return second value as a floating-point number
         */
        double getValue() const;

        /** check whether the second value is valid, i.e.\ within the range of 0 to 60 seconds
         *  (including leap second)
         *  @return OFTrue if the second value is valid, OFFalse otherwise
         */
        OFBool isValid() const;

        /** check whether the second value is a leap second, i.e.\ exactly 60 seconds
         *  @return OFTrue if the second value is a leap second, OFFalse otherwise
         */
        OFBool isLeapSecond() const;

        /// integral part of the second value (0..60 if valid)
        signed int Integral;

        /// fractional part of the second value in microseconds (0..999999, 0 = no fraction)
        unsigned int MicroSecond;
    };

    /** convert the given second value to the internal representation (without checking it).
     *  See SecondStruct::SecondStruct() for details on rounding and limiting.
     *  @param second second value to be converted, or "unspecified"
     *  @return internal representation of the second value (not set if unspecified)
     */
    static OFoptional<SecondStruct> convertSecond(const double second);

    /** check whether the given time is valid.
     *  This function uses the internal representation of the second and time zone value (see
     *  isTimeValid() for details).
     *  @param hour hour value to be checked
     *  @param minute minute value to be checked
     *  @param second second value to be checked (not set if unspecified)
     *  @param timeZone time zone value to be checked (not set if unspecified)
     *  @return OFTrue if the given time is valid, OFFalse otherwise
     */
    static OFBool checkTime(const unsigned int hour,
                            const unsigned int minute,
                            const OFoptional<SecondStruct> &second,
                            const OFoptional<TimeZoneType> &timeZone);

    /** convert the given time zone value to the internal representation (without checking it).
     *  The time zone is rounded to full minutes, and values that are outside the range of the
     *  internal representation (including infinite values) are limited to this range.
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours, or "unspecified"
     *  @return internal representation of the time zone, i.e.\ offset to Coordinated Universal
     *    Time (UTC) in minutes (not set if unspecified)
     */
    static OFoptional<TimeZoneType> convertTimeZone(const double timeZone);

    /** convert the given time zone value to the internal representation (without checking it).
     *  The time zone is given as the offset (in hours and minutes) to the Coordinated Universal
     *  Time (UTC). If the minute value is out of range (or the hour value is far out of range),
     *  the value 'invalidTimeZone' is returned.
     *  @param hour hour value of the time zone (including the sign)
     *  @param minute minute value of the time zone (0..59)
     *  @return internal representation of the time zone, i.e.\ offset to Coordinated Universal
     *    Time (UTC) in minutes
     */
    static OFoptional<TimeZoneType> convertTimeZone(const signed int hour,
                                                    const unsigned int minute);

    /** check whether the given time zone is valid.
     *  This function uses the internal representation of the time zone value (see
     *  isTimeZoneValid() for details).
     *  @param timeZone time zone value to be checked (not set if unspecified)
     *  @param acceptUnspecified also accept unspecified time zone if OFTrue
     *  @return OFTrue if the given time zone is valid, OFFalse otherwise
     */
    static OFBool checkTimeZone(const OFoptional<TimeZoneType> &timeZone,
                                const OFBool acceptUnspecified);

    /** check whether the given time zone is unusual.
     *  This function uses the internal representation of the time zone value (see
     *  isTimeZoneUnusual() for details).
     *  @param timeZone time zone value to be checked (not set if unspecified)
     *  @return OFTrue if the given time zone is valid and unusual, OFFalse otherwise
     */
    static OFBool checkUnusualTimeZone(const OFoptional<TimeZoneType> &timeZone);

    /** parse the given ISO formatted time zone, i.e.\ "&HHMM" (basic format) or "&HH:MM"
     *  (extended format, in lenient mode also with another delimiter instead of ":").
     *  The sign is handled separately, since it would get lost when scanning "-00" as a signed
     *  number, e.g. "-0030".
     *  @param formattedTimeZone ISO formatted time zone to be parsed
     *  @param length length of the ISO formatted time zone (number of characters)
     *  @param strictCheck if OFTrue, only ":" is accepted as a delimiter
     *  @param delimiterUsed reference to variable where it is stored whether a delimiter is used
     *  @param timeZone reference to variable where the parsed time zone is stored (in minutes)
     *  @return OFTrue if the given time zone could be parsed, OFFalse otherwise
     */
    static OFBool parseISOFormattedTimeZone(const char *formattedTimeZone,
                                            const size_t length,
                                            const OFBool strictCheck,
                                            OFBool &delimiterUsed,
                                            TimeZoneType &timeZone);

    /** set the time value to the given values in the internal representation.
     *  Before the new value is set, it is checked using checkTime().
     *  @param hour new hour value to be set
     *  @param minute new minute value to be set
     *  @param second new second value to be set (not set if unspecified)
     *  @param timeZone new time zone value to be set (not set if unspecified)
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool storeTime(const unsigned int hour,
                     const unsigned int minute,
                     const OFoptional<SecondStruct> &second,
                     const OFoptional<TimeZoneType> &timeZone);

    /** get the currently stored time in microseconds since "00:00:00" UTC (if a time zone is
     *  specified). The resulting value is normalized to the range of one day, i.e. a leap second
     *  is regarded as the first second of the next day. An unspecified second is regarded as 0.
     *  @return normalized time in microseconds since "00:00:00" (in the range [0,86400000000[)
     */
    Sint64 getNormalizedTimeInMicroSeconds() const;

    /** set the time to the given number of microseconds since "00:00:00" (without changing the
     *  time zone). The value is normalized to the range of one day before it is set.
     *  @param microSeconds number of microseconds since "00:00:00" (might be out of range)
     */
    void setTimeInMicroSeconds(const Sint64 microSeconds);

    /// currently stored hour value
    unsigned int Hour;

    /// currently stored minute value
    unsigned int Minute;

    /// currently stored second value (not set if unspecified)
    OFoptional<SecondStruct> Second;

    /// currently stored time zone value (not set if unspecified)
    OFoptional<TimeZoneType> TimeZone;
};


/** put the given time in ISO format on the output stream.
 *  The output format is "HH:MM[:SS[.FFFFFF]] [&ZZ:ZZ]". Optional parts are not created if
 *  missing. If an error occurs, nothing is printed.
 *  @param stream output stream
 *  @param timeVal OFTime object to print
 *  @return reference to the output stream
 */
DCMTK_OFSTD_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                                     const OFTime &timeVal);


#endif
