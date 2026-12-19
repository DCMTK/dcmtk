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
 *  Purpose: Class for date functions
 *
 */


#ifndef OFDATE_H
#define OFDATE_H

#include "dcmtk/config/osconfig.h"

BEGIN_EXTERN_C
#include <sys/types.h>    /* for time_t */
END_EXTERN_C

#include "dcmtk/ofstd/ofstring.h"      /* for class OFString */
#include "dcmtk/ofstd/ofdeprec.h"      /* for OFdeprecated_msg */
#include "dcmtk/ofstd/ofstream.h"      /* for ostream */
#include "dcmtk/ofstd/ofdtfmt.h"       /* for E_ISOFormatCheck */
#include "dcmtk/ofstd/oftypes.h"

// include this file in doxygen documentation

/** @file ofdate.h
 *  @brief definitions for class OFDate
 */

/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class providing a collection of date functions
 */
class DCMTK_OFSTD_EXPORT OFDate
{
    // allow class OFDateTime to access protected class members
    friend class OFDateTime;


 public:

    /** default constructor.
     *  Initializes 'Year', 'Month' and 'Day' to 0.
     */
    OFDate();

    /** copy constructor
     *  @param dateVal date object to be copied
     */
    OFDate(const OFDate &dateVal);

    /** constructor with init values
     *  @param year year value to be set
     *  @param month month value to be set
     *  @param day day value to be set
     */
    OFDate(const unsigned int year,
           const unsigned int month,
           const unsigned int day);

    /** destructor
     */
    ~OFDate();

    /** assignment operator
     *  @param dateVal date value to be set
     *  @return reference to this object (with new value)
     */
    OFDate &operator=(const OFDate &dateVal);

    /** comparison operator (equal).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if given date is equal, OFFalse otherwise
     */
    OFBool operator==(const OFDate &dateVal) const;

    /** comparison operator (unequal).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if given date is unequal, OFFalse otherwise
     */
    OFBool operator!=(const OFDate &dateVal) const;

    /** comparison operator (less than).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if the stored date is earlier than the given value, OFFalse otherwise
     */
    OFBool operator<(const OFDate &dateVal) const;

    /** comparison operator (less than or equal).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if the stored date is earlier than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator<=(const OFDate &dateVal) const;

    /** comparison operator (greater than or equal).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if the stored date is later than or identical to the given value,
     *    OFFalse otherwise
     */
    OFBool operator>=(const OFDate &dateVal) const;

    /** comparison operator (greater than).
     *  The date values are compared component by component (year, month and day), i.e. it is
     *  not checked whether they are valid (see isValid()).
     *  @param dateVal date value compared with the currently stored value
     *  @return OFTrue if the stored date is later than the given value, OFFalse otherwise
     */
    OFBool operator>(const OFDate &dateVal) const;

    /** reset the date value.
     *  Sets the year, month and day to "0". Please note that the date becomes invalid.
     */
    void clear();

    /** check whether the currently stored date value is valid.
     *  See isDateValid() for details.
     *  @return OFTrue if the stored value is valid, OFFalse otherwise
     */
    OFBool isValid() const;

    /** check whether the currently stored date value is in a leap year.
     *  See isLeapYear() for details.
     *  @return OFTrue if the stored date value is valid and its year is a leap year,
     *    OFFalse otherwise
     */
    OFBool hasLeapYear() const;

    /** set the date value to the specified date.
     *  Before the new value is set, it is checked using the isDateValid() method.
     *  @param year new year value to be set
     *  @param month new month value to be set
     *  @param day new day value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setDate(const unsigned int year,
                   const unsigned int month,
                   const unsigned int day);

    /** set the date value to the specified year.
     *  Before the new value is set, it is checked using the isDateValid() method.
     *  @param year new year value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setYear(const unsigned int year);

    /** set the date value to the specified month.
     *  Before the new value is set, it is checked using the isDateValid() method.
     *  @param month new month value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setMonth(const unsigned int month);

    /** set the date value to the specified day.
     *  Before the new value is set, it is checked using the isDateValid() method.
     *  @param day new day value to be set
     *  @return OFTrue if the new value is valid and has been set, OFFalse otherwise
     */
    OFBool setDay(const unsigned int day);

    /** set the date value to the current system date.
     *  This function uses the operating system's local time to determine the current date.
     *  @return OFTrue if the current system date has been set (and is valid), OFFalse otherwise
     */
    OFBool setCurrentDate();

    /** set the date value to the given ISO formatted date string.
     *  The two ISO date formats supported by this function are "YYYY-MM-DD" (extended format)
     *  and "YYYYMMDD" (basic format, useful for DICOM date type). Each component has to
     *  consist of the given number of digits. Leading or trailing spaces are not accepted.
     *  In lenient mode, an arbitrary delimiter (except for a digit) can be used instead of "-",
     *  e.g. "YYYY.MM.DD", but both delimiters have to be the same character.
     *  @param formattedDate ISO formatted date value to be set
     *  @param formatCheck mode for checking the format (see above). With IFC_strict, only the
     *    two ISO date formats are accepted, with IFC_basicOnly or IFC_extendedOnly only one of
     *    them. With IFC_lenient, other delimiters are also accepted.
     *  @return OFTrue if input is valid and the new value has been set, OFFalse otherwise
     */
    OFBool setISOFormattedDate(const OFString &formattedDate,
                               const E_ISOFormatCheck formatCheck = IFC_lenient);

    /** get the currently stored year value
     *  @return year value (might be invalid, i.e. out of range)
     */
    unsigned int getYear() const;

    /** get the currently stored month value
     *  @return month value (might be invalid, i.e. out of range)
     */
    unsigned int getMonth() const;

    /** get the currently stored day value
     *  @return day value (might be invalid, i.e. out of range)
     */
    unsigned int getDay() const;

    /** get the day of the year of the currently stored date value.
     *  The days are counted from January 1 (day 1) to December 31 (day 365, or day 366 in a
     *  leap year).
     *  @return day of the year (1..366), or 0 if the stored date value is invalid
     */
    unsigned int getDayOfYear() const;

    /** get the day of the week of the currently stored date value.
     *  The days are numbered according to ISO 8601, i.e. from Monday (1) to Sunday (7). The
     *  rules of the Gregorian calendar are also applied to dates before its introduction
     *  (proleptic Gregorian calendar).
     *  @return day of the week (1..7), or 0 if the stored date value is invalid
     */
    unsigned int getDayOfWeek() const;

    /** get the currently stored date value in ISO format.
     *  The two ISO date formats supported by this function are "YYYY-MM-DD" (with delimiters)
     *  and "YYYYMMDD" (without delimiters, useful for DICOM date type).
     *  @deprecated Please use getISOFormattedDate(OFString&,
     *    const OFISOFormatFlags) const instead.
     *  @param formattedDate reference to string variable where the result is stored
     *  @param showDelimiter flag, indicating whether to use delimiters ("-") or not
     *  @return OFTrue if result variable has been set, i.e. the date is valid, OFFalse
     *    otherwise
     */
    OFdeprecated_msg("use getISOFormattedDate(OFString&, const OFISOFormatFlags) const instead")
    OFBool getISOFormattedDate(OFString &formattedDate,
                               const OFBool showDelimiter = OFTrue) const;

    /** get the currently stored date value in ISO 8601 format, specified by flags.
     *  The date is either formatted as "YYYY-MM-DD" (extended format) or as "YYYYMMDD"
     *  (basic format). Of the flags, only IFF_basicFormat is evaluated by this method.
     *  @param formattedDate reference to string variable where the result is stored. The
     *    variable is cleared in case of error.
     *  @param flags flags specifying the format of the resulting string (see
     *    OFISOFormatFlags). Without IFF_basicFormat (e.g. IFF_default), the extended
     *    format is used.
     *  @return OFTrue if result variable has been set, i.e. the date is valid, OFFalse
     *    otherwise
     */
    OFBool getISOFormattedDate(OFString &formattedDate,
                               const OFISOFormatFlags flags) const;

    /* --- static helper functions --- */

    /** get the current system date
     *  @return date object with the current system date set
     */
    static OFDate getCurrentDate();

    /** check whether the given date is valid.
     *  This method checks whether the month is within the range of 1 to 12 and whether the
     *  day exists in this month of the Gregorian calendar, taking leap years into account,
     *  e.g. 2000-02-29 is valid but 2001-02-29 and 2000-04-31 are not. The year itself is
     *  not checked.
     *  @param year year value to be checked
     *  @param month month value to be checked
     *  @param day day value to be checked
     *  @return OFTrue if the given date is valid, OFFalse otherwise
     */
    static OFBool isDateValid(const unsigned int year,
                              const unsigned int month,
                              const unsigned int day);

    /** check whether the given year is a leap year.
     *  The rules of the Gregorian calendar are applied, i.e. a year is a leap year if it is
     *  divisible by 4, except for years that are divisible by 100 but not by 400. These rules
     *  are also applied to years before the introduction of the Gregorian calendar.
     *  @param year year value to be checked
     *  @return OFTrue if the given year is a leap year, OFFalse otherwise
     */
    static OFBool isLeapYear(const unsigned int year);

    /** get the number of days in the given month.
     *  The rules of the Gregorian calendar are applied, i.e. February has 29 days in a leap
     *  year (see isLeapYear()) and 28 days otherwise.
     *  @param year year value (only used to determine whether it is a leap year)
     *  @param month month value (1..12)
     *  @return number of days in the given month (28..31), or 0 if the month is invalid
     */
    static unsigned int getDaysInMonth(const unsigned int year,
                                       const unsigned int month);


 protected:

    /** set the date value to the specified system date.
     *  This function uses the operating system's local time for the given 'tt' value.
     *  @param tt system time (in seconds since 1970-01-01 00:00:00 UTC) to be set
     *  @return OFTrue if the given date is valid and has been set, OFFalse otherwise
     */
    OFBool setCurrentDate(const time_t &tt);


 private:

    /// currently stored year value
    unsigned int Year;

    /// currently stored month value
    unsigned int Month;

    /// currently stored day value
    unsigned int Day;
};


/** put the given date in ISO format on the output stream.
 *  If an error occurs, nothing is printed.
 *  @param stream output stream
 *  @param dateVal OFDate object to print
 *  @return reference to the output stream
 */
DCMTK_OFSTD_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream,
                                                     const OFDate &dateVal);


#endif
