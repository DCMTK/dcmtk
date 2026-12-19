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
 *  Purpose: Combined class for date and time functions
 *
 */


#ifndef OFDATIME_H
#define OFDATIME_H

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/ofstring.h"   /* for class OFString */
#include "dcmtk/ofstd/ofdeprec.h"   /* for OFdeprecated_msg */
#include "dcmtk/ofstd/ofdate.h"     /* for class OFDate */
#include "dcmtk/ofstd/oftime.h"     /* for class OFTime */
#include "dcmtk/ofstd/oftypes.h"    /* for Sint64 */

// include this file in doxygen documentation

/** @file ofdatime.h
 *  @brief definitions for class OFDateTime
 */

/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class combining OFDate and OFTime.
 *  @note Please note that support for the leap second is limited: a value of 60 seconds is
 *    accepted (i.e. considered valid), but calculations based on such a time value might be
 *    incorrect.
 */
class DCMTK_OFSTD_EXPORT OFDateTime
{

 public:

    /** default constructor.
     *  Initializes 'Date' and 'Time' to their respective default values.
     */
    OFDateTime();

    /** copy constructor
     *  @param dateTime date/time object to be copied
     */
    OFDateTime(const OFDateTime &dateTime);

    /** constructor with date and time object
     *  @param dateVal date object to be copied
     *  @param timeVal time object to be copied
     */
    OFDateTime(const OFDate &dateVal,
               const OFTime &timeVal);

    /** constructor with init values
     *  @param year year value to be set
     *  @param month month value to be set
     *  @param day day value to be set
     *  @param hour hour value to be set
     *  @param minute minute value to be set
     *  @param second optional second value to be set (including fraction of seconds)
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     */
    OFDateTime(const unsigned int year,
               const unsigned int month,
               const unsigned int day,
               const unsigned int hour,
               const unsigned int minute,
               const double second = OFTime::unspecifiedSecond,
               const double timeZone = OFTime::unspecifiedTimeZone);

    /** destructor
     */
    ~OFDateTime();

    /** assignment operator
     *  @param dateTime date/time value to be set
     *  @return reference to this object (with new value)
     */
    OFDateTime &operator=(const OFDateTime &dateTime);

    /** comparison operator (equal).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if given date and time is equal, OFFalse otherwise
     */
    OFBool operator==(const OFDateTime &dateTime) const;

    /** comparison operator (unequal).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if given date or time is unequal, OFFalse otherwise
     */
    OFBool operator!=(const OFDateTime &dateTime) const;

    /** comparison operator (less than).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if the stored date and time is earlier than the given value, OFFalse
     *    otherwise
     */
    OFBool operator<(const OFDateTime &dateTime) const;

    /** comparison operator (less than or equal).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if the stored date and time is earlier than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator<=(const OFDateTime &dateTime) const;

    /** comparison operator (greater than or equal).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if the stored date and time is later than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator>=(const OFDateTime &dateTime) const;

    /** comparison operator (greater than).
     *  Please note that the date/time values are first transformed to the Coordinated Universal
     *  Time (UTC) before they are compared, i.e. the "overflow" from one day to another is also
     *  handled. If no time zone is specified, the time is assumed to be UTC. A leap second (e.g.
     *  "23:59:60") is regarded as earlier than the first second of the next day ("00:00:00").
     *  Invalid date/time values are regarded as earlier than valid ones.
     *  @param dateTime date and time value compared with the currently stored value
     *  @return OFTrue if the stored date and time is later than the given value, OFFalse otherwise
     */
    OFBool operator>(const OFDateTime &dateTime) const;

    /** reset the date/time value.
     *  Sets all date and all time components to "0" (or "unspecified" in case of the second and
     *  the time zone).
     *  Please note that the date becomes invalid.
     */
    void clear();

    /** check whether the currently stored date and time value is valid.
     *  See isDateTimeValid() for details.
     *  @return OFTrue if the stored value is valid, OFFalse otherwise
     */
    OFBool isValid() const;

    /** set the date/time value.
     *  Before the new value is set, it is checked using the isDateTimeValid() method.
     *  @param year new year value to be set
     *  @param month new month value to be set
     *  @param day new day value to be set
     *  @param hour new hour value to be set
     *  @param minute new minute value to be set
     *  @param second optional second value to be set (including fraction of seconds)
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setDateTime(const unsigned int year,
                       const unsigned int month,
                       const unsigned int day,
                       const unsigned int hour,
                       const unsigned int minute,
                       const double second = OFTime::unspecifiedSecond,
                       const double timeZone = OFTime::unspecifiedTimeZone);

    /** set the date component to the specified date.
     *  Before the new value is set, it is checked using the isValid() method.
     *  @param dateVal new date value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setDate(const OFDate &dateVal);

    /** set the time component to the specified time.
     *  Before the new value is set, it is checked using the isValid() method.
     *  @param timeVal new time value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setTime(const OFTime &timeVal);

    /** set the date and time component to the specified date/time.
     *  Before the new value is set, it is checked using the isValid() method.
     *  @param dateVal new date value to be set
     *  @param timeVal new time value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setDateTime(const OFDate &dateVal,
                       const OFTime &timeVal);

    /** set the date and time value to the current system date and time.
     *  This function uses the operating system's local time to determine the current date and
     *  time.
     *  @return OFTrue if the current system date and time have been set (and are valid),
     *    OFFalse otherwise
     */
    OFBool setCurrentDateTime();

    /** set the date/time value to the given ISO formatted date/time string.
     *  The ISO date/time formats supported by this function are
     *  - "YYYY-MM-DD'T'HH:MM[:SS[.FFFFFF]][&ZZ:ZZ|'Z']" (extended format, according to ISO 8601),
     *  - "YYYYMMDD'T'HHMM[SS[.FFFFFF]][&ZZZZ|'Z']" (basic format, according to ISO 8601),
     *  - "YYYY-MM-DD HH:MM[:SS[.FFFFFF]][ &ZZ:ZZ|'Z']" (extended format with spaces, see
     *    IFF_useSpaceSeparator, only in lenient mode) and
     *  - "YYYYMMDDHHMM[SS[.FFFFFF]][&ZZZZ|'Z']" (basic format without "T", useful for DICOM
     *    datetime type, only in lenient mode)
     *
     *  where the brackets enclose optional parts, the "|" separates alternatives, the "&" is a
     *  placeholder for the sign symbol ("+" or "-"), and the 'T' and 'Z' stand for the literal
     *  symbols "T" and "Z" (UTC designator), e.g. "2000-12-31T10:15:30Z". The pattern "FFFFFF"
     *  contains a fractional part of a second. If specified, it shall contain at least one
     *  digit. The decimal sign has to be "." (ISO 8601 also permits ","). More than six digits
     *  are accepted, but the value is rounded to full microseconds (see OFTime). All other
     *  components have to consist of the given number of digits. Leading or trailing spaces are
     *  never accepted.
     *  In lenient mode, date, time and time zone can be separated by any number of non-digit
     *  characters (between date and time) or whitespace characters (between time and time zone),
     *  e.g. "YYYY-MM-DD, HH:MM", and each of these components can be given in any of the
     *  formats accepted by OFDate::setISOFormattedDate(), OFTime::setISOFormattedTime() and
     *  OFTime::setISOFormattedTimeZone() in lenient mode, e.g. "YYYYMMDD HH:MM:SS".
     *  @param formattedDateTime ISO formatted date/time value to be set
     *  @param formatCheck mode for checking the format (see above). With IFC_strict, only the
     *    two ISO 8601 formats are accepted, i.e. either all components (date, time and time
     *    zone) use delimiters or none, with IFC_basicOnly or IFC_extendedOnly only the basic or
     *    extended format. With IFC_lenient, other delimiters, separators and combinations are
     *    also accepted.
     *  @return OFTrue if input is valid and the new value has been set, OFFalse otherwise
     */
    OFBool setISOFormattedDateTime(const OFString &formattedDateTime,
                                   const E_ISOFormatCheck formatCheck = IFC_lenient);

    /** set the date/time value to the given number of seconds since the "Unix Epoch",
     *  i.e.\ since 1970-01-01 00:00:00 Coordinated Universal Time (UTC).
     *  The resulting date/time value is given in UTC, i.e. with the time zone "+00:00". Leap
     *  seconds are not taken into account, i.e. the second value is never 60. Only values within
     *  the years 0 to 9999 are supported. Date/time values before the epoch are given as negative
     *  values, and the optional fractional part of a second is always added, e.g. -0.5 seconds
     *  (1969-12-31 23:59:59.5 UTC) are given as -1 seconds plus a fraction of 0.5.
     *  @param seconds number of seconds since the "Unix Epoch" (integral number of seconds)
     *  @param fraction optional fractional part of a second, in the range [0.0,1.0[
     *  @return OFTrue if the given values are valid and the date/time value has been set, OFFalse
     *    otherwise
     */
    OFBool setSecondsSinceUnixEpoch(const Sint64 seconds,
                                    const double fraction = 0.0);

    /** get the currently stored date component
     *  @return reference to date object
     */
    const OFDate &getDate() const;

    /** get the currently stored time component
     *  @return reference to time object
     */
    const OFTime &getTime() const;

    /** get the currently stored date/time value as the number of seconds since the "Unix Epoch",
     *  i.e.\ since 1970-01-01 00:00:00 Coordinated Universal Time (UTC).
     *  The time zone of the stored value is taken into account. If no time zone is specified,
     *  the time is assumed to be UTC. Date/time values before the epoch result in negative values.
     *  The fractional part of a second is discarded by rounding down (towards negative infinity),
     *  i.e. the result is the largest integer not greater than the exact value, e.g. -1 (and not
     *  0) for 1969-12-31 23:59:59.5 UTC.
     *  @param seconds reference to variable where the result is stored (integral number of
     *    seconds)
     *  @return OFTrue if the stored date/time value is valid and the result variable has been
     *    set, OFFalse otherwise
     */
    OFBool getSecondsSinceUnixEpoch(Sint64 &seconds) const;

    /** get the currently stored date/time value as the number of seconds since the "Unix Epoch",
     *  i.e.\ since 1970-01-01 00:00:00 Coordinated Universal Time (UTC), and the fractional part
     *  of a second.
     *  This is the counterpart of setSecondsSinceUnixEpoch(), i.e. the integral number of seconds
     *  is rounded down (see above) and the fractional part of a second is always added, e.g. -1
     *  seconds and a fraction of 0.5 for 1969-12-31 23:59:59.5 UTC.
     *  @param seconds reference to variable where the integral number of seconds is stored
     *  @param fraction reference to variable where the fractional part of a second is stored,
     *    in the range [0.0,1.0[
     *  @return OFTrue if the stored date/time value is valid and the result variables have been
     *    set, OFFalse otherwise
     */
    OFBool getSecondsSinceUnixEpoch(Sint64 &seconds,
                                    double &fraction) const;

    /** get the currently stored date and time in Coordinated Universal Time (UTC), i.e.\ with
     *  time zone "+00:00". If no time zone is specified for the stored value, it is assumed to
     *  be UTC. See getDateTimeInTimeZone() for details.
     *  @return date/time object with the UTC corrected date and time set
     */
    OFDateTime getCoordinatedUniversalDateTime() const;

    /** get the currently stored date and time in the given time zone.
     *  The time zone is given as the offset (in hours) to the Coordinated Universal Time (UTC).
     *  If the stored value or the given time zone is invalid, or if the resulting date is outside
     *  the supported range (years 0 to 9999), a default date/time object is returned (see
     *  OFDateTime()). If no time zone is specified for the stored value, it is assumed to be UTC.
     *  The state of whether seconds are specified (see OFTime::hasSecond()) is preserved, and so
     *  is a leap second, e.g. "2016-12-31 23:59:60" in UTC results in "2017-01-01 00:59:60" in
     *  the time zone "+01:00".
     *  @param timeZone offset to Coordinated Universal Time (UTC) in hours
     *  @return date/time object with the date and time in the given time zone set
     */
    OFDateTime getDateTimeInTimeZone(const double timeZone) const;

    /** get the currently stored date/time value in ISO format.
     *  The ISO date/time formats supported by this function are
     *  - "YYYY-MM-DD HH:MM[:SS[.FFFFFF]] [&ZZ:ZZ]" (with delimiters),
     *  - "YYYY-MM-DD'T'HH:MM[:SS[.FFFFFF]][&ZZ:ZZ]" (according to ISO 8601) and
     *  - "YYYYMMDDHHMM[SS[.FFFFFF]][&ZZZZ]" (without delimiters, useful for DICOM datetime type)
     *
     *  where the brackets enclose optional parts, the 'T' stands for the literal symbol "T", and
     *  the "&" is a placeholder for the sign symbol ("+" or "-").
     *  @deprecated Please use getISOFormattedDateTime(OFString&,
     *    const OFISOFormatFlags) const instead.
     *  @param formattedDateTime reference to string variable where the result is stored
     *  @param showSeconds add optional seconds (":SS" or "SS") to the resulting string if OFTrue.
     *    Unless 'createMissingPart' is OFTrue, the seconds are only added if a value is specified.
     *  @param showFraction add optional fractional part of a second (".FFFFFF") if OFTrue.
     *    Requires parameter 'showSeconds' to be also OFTrue. Unless 'createMissingPart' is OFTrue,
     *    the fractional part is only added if the second value is not an integer (see
     *    OFTime::hasFractionOfSecond()).
     *  @param showTimeZone add optional time zone ("&ZZ:ZZ" or "&ZZZZ") to the resulting string
     *    if OFTrue. The time zone indicates the offset from the Coordinated Universal Time (UTC)
     *    in hours and minutes. The time zone is only added if a value is specified.
     *  @param showDelimiter flag, indicating whether to use delimiters ("-", ":" and " ") or not
     *  @param createMissingPart if OFTrue, create optional parts (seconds and fractional part of a
     *    second) even if not specified (see OFTime::hasSecond() and OFTime::hasFractionOfSecond())
     *  @param dateTimeSeparator separator between ISO date and time value, e.g. " " (default) or
     *    "T" (for ISO 8601 format). Only used if 'showDelimiter' is true.
     *  @param timeZoneSeparator separator between ISO time value and time zone, e.g. " " (default)
     *    or "" (for ISO 8601 format). Only used if 'showDelimiter' is true.
     *  @return OFTrue if result variable has been set, i.e. the date and time are valid, OFFalse
     *    otherwise
     */
    OFdeprecated_msg("use getISOFormattedDateTime(OFString&, const OFISOFormatFlags) const instead")
    OFBool getISOFormattedDateTime(OFString &formattedDateTime,
                                   const OFBool showSeconds = OFTrue,
                                   const OFBool showFraction = OFFalse,
                                   const OFBool showTimeZone = OFFalse,
                                   const OFBool showDelimiter = OFTrue,
                                   const OFBool createMissingPart = OFFalse,
                                   const OFString &dateTimeSeparator = " ",
                                   const OFString &timeZoneSeparator = " ") const;

    /** get the currently stored date/time value in ISO 8601 format, specified by flags.
     *  The date/time is either formatted as "YYYY-MM-DD'T'HH:MM[:SS[.FFFFFF]][&ZZ:ZZ]"
     *  (extended format) or as "YYYYMMDD'T'HHMM[SS[.FFFFFF]][&ZZZZ]" (basic format), where the
     *  brackets enclose optional parts, the 'T' stands for the literal symbol "T", and the
     *  "&" is a placeholder for the sign symbol ("+" or "-"). Which of the optional parts are
     *  added is specified by the flags. If IFF_useUTCDesignator is set, a time zone offset of
     *  zero is represented by the literal symbol "Z" (UTC designator) instead of "+00:00" or
     *  "+0000", e.g. "2000-12-31T10:15:30Z". If IFF_useSpaceSeparator is set, a space is used
     *  instead of "T" and before the time zone in extended format, e.g.
     *  "2000-12-31 10:15:30 +01:00" (as with the deprecated getISOFormattedDateTime() method),
     *  which does not comply with ISO 8601. Similarly, if IFF_omitDateTimeSeparator is set,
     *  date and time are not separated in basic format, e.g. "20001231101530+0100" (as used
     *  for the DICOM datetime type).
     *  Contradictory flags (see OFISOFormatFlags::isValid()) do not cause an error, but are
     *  resolved as described for the respective flags. See OFDate::getISOFormattedDate()
     *  and OFTime::getISOFormattedTime() for details.
     *  @param formattedDateTime reference to string variable where the result is stored. The
     *    variable is cleared in case of error.
     *  @param flags flags specifying the format and the components of the resulting string
     *    (see OFISOFormatFlags), e.g. IFF_default for the seconds and the time zone (if
     *    specified) in extended format, i.e. "2000-12-31T10:15:30+01:00"
     *  @return OFTrue if result variable has been set, i.e. the date and time are valid,
     *    OFFalse otherwise
     */
    OFBool getISOFormattedDateTime(OFString &formattedDateTime,
                                   const OFISOFormatFlags flags) const;

    /* --- static helper functions --- */

    /** get the current system date and time
     *  @return date/time object with the current system date and time set
     */
    static OFDateTime getCurrentDateTime();

    /** check whether the given date and time is valid.
     *  See OFDate::isDateValid() and OFTime::isTimeValid() for details.
     *  @param year year value to be checked
     *  @param month month value to be checked
     *  @param day day value to be checked
     *  @param hour hour value to be checked
     *  @param minute minute value to be checked
     *  @param second optional second value to be checked
     *  @param timeZone optional offset to Coordinated Universal Time (UTC) in hours
     *  @return OFTrue if the given date and time is valid, OFFalse otherwise
     */
    static OFBool isDateTimeValid(const unsigned int year,
                                  const unsigned int month,
                                  const unsigned int day,
                                  const unsigned int hour,
                                  const unsigned int minute,
                                  const double second = OFTime::unspecifiedSecond,
                                  const double timeZone = OFTime::unspecifiedTimeZone);


 private:

    /// let DcmDateTime access the members directly
    friend class DcmDateTime;
    /// let DcmAttributeMatching access the members directly
    friend class DcmAttributeMatching;

    /// currently stored date value
    OFDate Date;

    /// currently stored time value
    OFTime Time;
};


/** put the given date/time in ISO format on the output stream.
 *  The output format is "YYYY-MM-DD HH:MM[:SS[.FFFFFF]] [&ZZ:ZZ]". Optional parts are not created
 *  if missing. If an error occurs, nothing is printed.
 *  @param stream output stream
 *  @param dateTime OFDateTime object to print
 *  @return reference to the output stream
 */
DCMTK_OFSTD_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                                     const OFDateTime &dateTime);


#endif
