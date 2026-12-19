/*
 *
 *  Copyright (C) 2026, OFFIS e.V.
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
 *  Purpose: Definitions for formatted date and time values
 *
 */


#ifndef OFDTFMT_H
#define OFDTFMT_H

#include "dcmtk/config/osconfig.h"
#include "dcmtk/ofstd/oftypes.h"    /* for OFBool */

// include this file in doxygen documentation

/** @file ofdtfmt.h
 *  @brief definitions for formatted date and time values
 */


/*---------------------*
 *  type declarations  *
 *---------------------*/

/** check mode for parsing ISO formatted date and time values.
 *  ISO 8601 defines a "basic format" without delimiters (e.g. "YYYYMMDD", "HHMMSS" and
 *  "&HHMM") and an "extended format" with delimiters (e.g. "YYYY-MM-DD", "HH:MM:SS" and
 *  "&HH:MM"). See the respective parsing methods of the classes OFDate, OFTime and OFDateTime
 *  for details.
 */
enum E_ISOFormatCheck
{
    /// accept ISO basic and extended format, as well as other delimiters and separators
    IFC_lenient,
    /// accept ISO basic and extended format only, without mixing both formats within a value
    IFC_strict,
    /// accept ISO basic format only (e.g. as used for DICOM date and time)
    IFC_basicOnly,
    /// accept ISO extended format only (e.g. as used for XML)
    IFC_extendedOnly
};


/** flags for creating ISO formatted date and time values.
 *  The flags can be combined using the bitwise "or" operator, e.g.
 *  IFF_showSeconds | IFF_showTimeZone. See the respective output methods
 *  getISOFormatted...() of the classes OFDate, OFTime and OFDateTime for details.
 *  Some of the flags contradict each other (see isValid()). The output methods of the
 *  classes OFDate, OFTime and OFDateTime then use a fixed precedence, which is described
 *  for the respective flags, whereas the corresponding methods in module "dcmdata" report
 *  an error.
 *  @note This is a class and not an integer or enumeration type, so a numeric or boolean
 *    value cannot be used accidentally (i.e. it is not converted implicitly). This also
 *    allows for overloading the existing output methods that have boolean parameters.
 */
class OFISOFormatFlags
{

 public:

    /** constructor
     *  @param value numeric value of the flags (bit mask)
     */
    explicit constexpr OFISOFormatFlags(const unsigned int value)
      : Value(value)
    {
    }

    /** combine the given flags with the current flags (bitwise "or" operator)
     *  @param flags flags to be combined with the current flags
     *  @return combined flags
     */
    constexpr OFISOFormatFlags operator|(const OFISOFormatFlags &flags) const
    {
        return OFISOFormatFlags(Value | flags.Value);
    }

    /** add the given flags to the current flags (bitwise "or" assignment operator)
     *  @param flags flags to be added to the current flags
     *  @return reference to this object
     */
    OFISOFormatFlags &operator|=(const OFISOFormatFlags &flags)
    {
        Value |= flags.Value;
        return *this;
    }

    /** check whether all of the given flags are set
     *  @param flags flags to be checked
     *  @return OFTrue if all of the given flags are set, OFFalse otherwise
     */
    constexpr OFBool contains(const OFISOFormatFlags &flags) const
    {
        return (Value & flags.Value) == flags.Value;
    }

    /** check whether the current flags are valid, i.e. do not contradict each other.
     *  The following combinations of flags are regarded as invalid: IFF_basicFormat with
     *  IFF_useSpaceSeparator, IFF_useSpaceSeparator with IFF_useUTCDesignator, as well as
     *  IFF_omitDateTimeSeparator without IFF_basicFormat (i.e. in extended format). Flags
     *  that have no effect in a particular context (e.g. IFF_showFraction without
     *  IFF_showSeconds) are not regarded as invalid.
     *  @return OFTrue if the current flags are valid, OFFalse otherwise
     */
    constexpr OFBool isValid() const;

 private:

    /// numeric value of the flags (bit mask)
    unsigned int Value;
};


/// use the ISO extended format and show only the mandatory components (e.g. "HH:MM")
constexpr OFISOFormatFlags IFF_none(0);

/// use the ISO basic format without delimiters (e.g. "YYYYMMDD", "HHMMSS" and "&HHMM")
constexpr OFISOFormatFlags IFF_basicFormat(1 << 0);

/** use a space instead of "T" between date and time, and a space before the time zone.
 *  This flag is only evaluated in extended format, i.e. it is ignored in combination with
 *  IFF_basicFormat. The resulting value does not comply with ISO 8601 (e.g.
 *  "2000-12-31 10:15:30 +01:00"). The UTC designator "Z" is never preceded by a space, so
 *  this flag should not be combined with IFF_useUTCDesignator.
 */
constexpr OFISOFormatFlags IFF_useSpaceSeparator(1 << 1);

/** omit the separator "T" between date and time.
 *  This flag is only evaluated in basic format, i.e. it is ignored without
 *  IFF_basicFormat. The resulting value does not comply with ISO 8601, but it is useful
 *  for the DICOM datetime type (e.g. "20001231101530+0100").
 */
constexpr OFISOFormatFlags IFF_omitDateTimeSeparator(1 << 2);

/// show the seconds (if specified, see IFF_createMissingPart)
constexpr OFISOFormatFlags IFF_showSeconds(1 << 3);

/// show the fractional part of a second (if specified, requires IFF_showSeconds)
constexpr OFISOFormatFlags IFF_showFraction(1 << 4);

/** create the seconds and the fractional part of a second even if not specified.
 *  Only the parts requested by IFF_showSeconds and IFF_showFraction are created, i.e.
 *  missing seconds are shown as "00" and a missing fractional part as ".000000".
 */
constexpr OFISOFormatFlags IFF_createMissingPart(1 << 5);

/// show the time zone (if specified)
constexpr OFISOFormatFlags IFF_showTimeZone(1 << 6);

/// show the literal symbol "Z" for a time zone offset of zero (requires IFF_showTimeZone)
constexpr OFISOFormatFlags IFF_useUTCDesignator(1 << 7);

/// default: ISO extended format with seconds and time zone (if specified)
constexpr OFISOFormatFlags IFF_default = IFF_showSeconds | IFF_showTimeZone;


/*-------------------------*
 *  inline implementation  *
 *-------------------------*/

constexpr OFBool OFISOFormatFlags::isValid() const
{
    return !(contains(IFF_basicFormat | IFF_useSpaceSeparator) ||
             contains(IFF_useSpaceSeparator | IFF_useUTCDesignator) ||
             (contains(IFF_omitDateTimeSeparator) && !contains(IFF_basicFormat)));
}


#endif
