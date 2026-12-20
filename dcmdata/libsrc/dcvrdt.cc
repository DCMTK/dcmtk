/*
 *
 *  Copyright (C) 1994-2026, OFFIS e.V.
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
 *  Module:  dcmdata
 *
 *  Author:  Gerd Ehlers, Andreas Barth, Joerg Riesmeier
 *
 *  Purpose: Implementation of class DcmDateTime
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dcvrdt.h"
#include "dcmtk/dcmdata/dcvrda.h"
#include "dcmtk/dcmdata/dcvrtm.h"
#include "dcmtk/dcmdata/dcmatch.h"
#include "dcmtk/ofstd/ofstring.h"
#include "dcmtk/ofstd/ofstd.h"

#define MAX_DT_LENGTH 26


// ********************************


/* convert the given boolean parameters to flags, starting with the given format
 */
static OFISOFormatFlags convertToFormatFlags(const OFISOFormatFlags format,
                                             const OFBool seconds,
                                             const OFBool fraction,
                                             const OFBool timeZone,
                                             const OFBool createMissingPart)
{
    OFISOFormatFlags flags = format;
    if (seconds)
        flags |= IFF_showSeconds;
    if (fraction)
        flags |= IFF_showFraction;
    if (timeZone)
        flags |= IFF_showTimeZone;
    if (createMissingPart)
        flags |= IFF_createMissingPart;
    return flags;
}


/* get a description of the invalid combination of flags (for debug output)
 */
static const char *getInvalidFlagsText(const OFISOFormatFlags flags)
{
    const char *text = "";
    if (flags.contains(IFF_basicFormat | IFF_useSpaceSeparator))
        text = "IFF_basicFormat with IFF_useSpaceSeparator";
    else if (flags.contains(IFF_useSpaceSeparator | IFF_useUTCDesignator))
        text = "IFF_useSpaceSeparator with IFF_useUTCDesignator";
    else if (flags.contains(IFF_omitDateTimeSeparator) && !flags.contains(IFF_basicFormat))
        text = "IFF_omitDateTimeSeparator without IFF_basicFormat";
    return text;
}


/* determine the flags for the DICOM DT format (i.e. ISO basic format without "T"),
 * only using the relevant parts of the given flags
 */
static OFISOFormatFlags convertToDicomFormatFlags(const OFISOFormatFlags flags)
{
    return convertToFormatFlags(IFF_basicFormat | IFF_omitDateTimeSeparator, flags.contains(IFF_showSeconds), flags.contains(IFF_showFraction),
        flags.contains(IFF_showTimeZone), flags.contains(IFF_createMissingPart));
}


/* convert the given DICOM DT value to ISO format, using the given flags and separators
 */
static OFCondition getFormattedDateTimeFromString(const OFString &dicomDateTime,
                                                  OFString &formattedDateTime,
                                                  const OFISOFormatFlags flags,
                                                  const OFString &dateTimeSeparator,
                                                  const OFString &timeZoneSeparator)
{
    OFCondition l_error = EC_Normal;
    const size_t length = dicomDateTime.length();
    /* minimum DT format: YYYYMMDD */
    if (length >= 8)
    {
        OFString timeString;
        OFDate dateValue;
        /* get formatted date: YYYY-MM-DD or YYYYMMDD */
        l_error = DcmDate::getOFDateFromString(dicomDateTime.substr(0, 8), dateValue, OFFalse /*supportOldFormat*/);
        if (l_error.good())
        {
            dateValue.getISOFormattedDate(formattedDateTime, flags);
            /* get formatted time: [HH[:MM[:SS[.FFFFFF]]]] or [HH[MM[SS[.FFFFFF]]]] */
            const size_t posSign = dicomDateTime.find_first_of("+-", 8);
            OFString dicomTime = (posSign != OFString_npos) ? dicomDateTime.substr(8, posSign - 8) : dicomDateTime.substr(8);
            l_error = DcmTime::getISOFormattedTimeFromString(dicomTime, timeString, flags, OFFalse /*supportOldFormat*/);
            if (l_error.good() && !timeString.empty())
            {
                /* add time string with separator */
                formattedDateTime += dateTimeSeparator;
                formattedDateTime += timeString;
                /* add optional time zone: [+/-HH:MM] or [+/-HHMM] */
                if (flags.contains(IFF_showTimeZone))
                {
                    /* check whether optional time zone is present: &ZZZZ */
                    if ((posSign != OFString_npos) && (length >= posSign + 5))
                    {
                        /* use the UTC designator for a time zone offset of zero (if requested) */
                        if (flags.contains(IFF_useUTCDesignator) && (dicomDateTime.compare(posSign + 1, 4, "0000") == 0))
                            formattedDateTime += "Z";
                        else
                        {
                            formattedDateTime += timeZoneSeparator;
                            formattedDateTime += dicomDateTime[posSign];
                            formattedDateTime += dicomDateTime.substr(posSign + 1, 2);
                            if (!flags.contains(IFF_basicFormat))
                                formattedDateTime += ":";
                            formattedDateTime += dicomDateTime.substr(posSign + 3, 2);
                        }
                    }
                    /* a missing time zone is never created */
                }
            }
        }
    }
    else if (length == 0)
    {
        /* an empty input string is no error ... */
        formattedDateTime.clear();
    } else {
        /* ... but all other formats are (if not handled before) */
        l_error = EC_IllegalParameter;
    }
    /* clear result variable in case of error */
    if (l_error.bad())
        formattedDateTime.clear();
    return l_error;
}


// ********************************


DcmDateTime::DcmDateTime(const DcmTag &tag,
                         const Uint32 len)
  : DcmByteString(tag, len)
{
    setMaxLength(MAX_DT_LENGTH);
    setNonSignificantChars(" \\");
}

DcmDateTime::DcmDateTime(const DcmDateTime &old)
  : DcmByteString(old)
{
}


DcmDateTime::~DcmDateTime()
{
}


DcmDateTime &DcmDateTime::operator=(const DcmDateTime &obj)
{
    DcmByteString::operator=(obj);
    return *this;
}


OFCondition DcmDateTime::copyFrom(const DcmObject &rhs)
{
    if (this != &rhs)
    {
        if (rhs.ident() != ident()) return EC_IllegalCall;
        *this = OFstatic_cast(const DcmDateTime &, rhs);
    }
    return EC_Normal;
}


// ********************************


DcmEVR DcmDateTime::ident() const
{
    return EVR_DT;
}


OFCondition DcmDateTime::checkValue(const OFString &vm,
                                    const OFBool /*oldFormat*/)
{
    OFString strVal;
    /* get "raw value" without any modifications (if possible) */
    OFCondition l_error = getStringValue(strVal);
    if (l_error.good())
        l_error = DcmDateTime::checkStringValue(strVal, vm);
    return l_error;
}


// ********************************


OFCondition DcmDateTime::getOFString(OFString &stringVal,
                                     const unsigned long pos,
                                     OFBool normalize)
{
    OFCondition l_error = DcmByteString::getOFString(stringVal, pos, normalize);
    if (l_error.good() && normalize)
        normalizeString(stringVal, !MULTIPART, !DELETE_LEADING, DELETE_TRAILING);
    return l_error;
}


// ********************************


OFCondition DcmDateTime::getOFDateTime(OFDateTime &dateTimeValue,
                                       const unsigned long pos)
{
    OFString dicomDateTime;
    /* convert the current element value to OFDateTime format */
    OFCondition l_error = getOFString(dicomDateTime, pos);
    if (l_error.good())
        l_error = getOFDateTimeFromString(dicomDateTime, dateTimeValue);
    else
        dateTimeValue.clear();
    return l_error;
}


OFCondition DcmDateTime::getISOFormattedDateTime(OFString &formattedDateTime,
                                                 const unsigned long pos,
                                                 const OFBool seconds,
                                                 const OFBool fraction,
                                                 const OFBool timeZone,
                                                 const OFBool createMissingPart,
                                                 const OFString &dateTimeSeparator,
                                                 const OFString &timeZoneSeparator)
{
    OFString dicomDateTime;
    /* get current element value and convert to ISO formatted date/time */
    OFCondition l_error = getOFString(dicomDateTime, pos);
    if (l_error.good())
    {
        l_error = getFormattedDateTimeFromString(dicomDateTime, formattedDateTime,
            convertToFormatFlags(IFF_none, seconds, fraction, timeZone, createMissingPart), dateTimeSeparator, timeZoneSeparator);
    } else
        formattedDateTime.clear();
    return l_error;
}


OFCondition DcmDateTime::getISOFormattedDateTime(OFString &formattedDateTime,
                                                 const OFISOFormatFlags flags,
                                                 const unsigned long pos)
{
    OFString dicomDateTime;
    /* get current element value and convert to ISO formatted date/time */
    OFCondition l_error = getOFString(dicomDateTime, pos);
    if (l_error.good())
        l_error = getISOFormattedDateTimeFromString(dicomDateTime, formattedDateTime, flags);
    else
        formattedDateTime.clear();
    return l_error;
}


OFCondition DcmDateTime::setCurrentDateTime(const OFBool seconds,
                                            const OFBool fraction,
                                            const OFBool timeZone)
{
    /* convert the boolean parameters to flags */
    return setCurrentDateTime(convertToFormatFlags(IFF_none, seconds, fraction, timeZone, OFFalse /*createMissingPart*/));
}


OFCondition DcmDateTime::setCurrentDateTime(const OFISOFormatFlags flags)
{
    OFString dicomDateTime;
    OFCondition l_error = getCurrentDateTime(dicomDateTime, flags);
    if (l_error.good())
        l_error = putOFStringArray(dicomDateTime);
    return l_error;
}


OFCondition DcmDateTime::setOFDateTime(const OFDateTime &dateTimeValue)
{
    OFString dicomDateTime;
    /* convert OFDateTime value to DICOM DT format and set the element value */
    OFCondition l_error = getDicomDateTimeFromOFDateTime(dateTimeValue, dicomDateTime);
    if (l_error.good())
        l_error = putOFStringArray(dicomDateTime);
    return l_error;
}


// ********************************


OFCondition DcmDateTime::getCurrentDateTime(OFString &dicomDateTime,
                                            const OFBool seconds,
                                            const OFBool fraction,
                                            const OFBool timeZone,
                                            const OFBool createMissingPart)
{
    /* convert the boolean parameters to flags */
    return getCurrentDateTime(dicomDateTime, convertToFormatFlags(IFF_none, seconds, fraction, timeZone, createMissingPart));
}


OFCondition DcmDateTime::getCurrentDateTime(OFString &dicomDateTime,
                                            const OFISOFormatFlags flags)
{
    OFCondition l_error = EC_IllegalCall;
    OFDateTime dateTimeValue;
    /* get the current system time */
    if (dateTimeValue.setCurrentDateTime())
    {
        /* format: YYYYMMDDHHMM[SS[.FFFFFF]][&ZZZZ] */
        if (dateTimeValue.getISOFormattedDateTime(dicomDateTime, convertToDicomFormatFlags(flags)))
            l_error = EC_Normal;
    }
    /* set default date/time if an error occurred */
    if (l_error.bad())
    {
        const OFBool createMissingPart = flags.contains(IFF_createMissingPart);
        /* format: YYYYMMDDHHMM */
        dicomDateTime = "190001010000";
        if (flags.contains(IFF_showSeconds) && createMissingPart)
        {
            /* format: SS */
            dicomDateTime += "00";
            if (flags.contains(IFF_showFraction) && createMissingPart)
            {
                /* format: .FFFFFF */
                dicomDateTime += ".000000";
            }
        }
        /* a missing time zone is never created */
    }
    return l_error;
}


OFCondition DcmDateTime::getDicomDateTimeFromOFDateTime(const OFDateTime &dateTimeValue,
                                                        OFString &dicomDateTime,
                                                        const OFBool seconds,
                                                        const OFBool fraction,
                                                        const OFBool timeZone,
                                                        const OFBool createMissingPart)
{
    /* convert the boolean parameters to flags */
    return getDicomDateTimeFromOFDateTime(dateTimeValue, dicomDateTime, convertToFormatFlags(IFF_none, seconds, fraction, timeZone, createMissingPart));
}


OFCondition DcmDateTime::getDicomDateTimeFromOFDateTime(const OFDateTime &dateTimeValue,
                                                        OFString &dicomDateTime,
                                                        const OFISOFormatFlags flags)
{
    OFCondition l_error = EC_IllegalParameter;
    /* convert OFDateTime value to DICOM DT format */
    if (dateTimeValue.getISOFormattedDateTime(dicomDateTime, convertToDicomFormatFlags(flags)))
        l_error = EC_Normal;
    return l_error;
}


OFCondition DcmDateTime::getOFDateTimeFromString(const OFString &dicomDateTime,
                                                 OFDateTime &dateTimeValue)
{
    return getOFDateTimeFromString(dicomDateTime.c_str(), dicomDateTime.size(), dateTimeValue);
}


OFCondition DcmDateTime::getOFDateTimeFromString(const char *dicomDateTime,
                                                 size_t dicomDateTimeSize,
                                                 OFDateTime &dateTimeValue)
{
    // clear result variable
    dateTimeValue.clear();
    /* minimal check for valid format: YYYY */
    if ((dicomDateTimeSize < 4) || !OFStandard::checkDigits<4>(dicomDateTime))
        return EC_IllegalParameter;
    unsigned int month = 1;
    unsigned int day = 1;
    double timeZone = 0.0;
    // check for/extract time zone
    if ((dicomDateTimeSize >= 9) && DcmTime::getTimeZoneFromString(dicomDateTime + dicomDateTimeSize - 5, 5, timeZone).good())
        dicomDateTimeSize -= 5;
    else
        timeZone = OFTime::unspecifiedTimeZone;
    switch(dicomDateTimeSize)
    {
        default:
            // check whether a time value is contained or it is simply an error
            if (dicomDateTimeSize >= 10)
            {
                OFCondition status = DcmTime::getOFTimeFromString(dicomDateTime + 8,
                                                                  dicomDateTimeSize - 8,
                                                                  dateTimeValue.Time,
                                                                  OFFalse, // no support for HH:MM:SS in VR=DT
                                                                  timeZone);
                if (status.bad())
                    return status;
            }
            else break;

        case 8:
            if (OFStandard::checkDigits<2>(dicomDateTime + 6))
                day = OFStandard::extractDigits<unsigned int, 2>(dicomDateTime + 6);
            else
                break;
        case 6:
            if (OFStandard::checkDigits<2>(dicomDateTime + 4))
                month = OFStandard::extractDigits<unsigned int, 2>(dicomDateTime + 4);
            else
                break;
        case 4:
            if (dateTimeValue.Date.setDate(OFStandard::extractDigits<unsigned int, 4>(dicomDateTime), month, day))
            {
                // set timezone if it hasn't been set
                if (dicomDateTimeSize <= 8)
                    dateTimeValue.Time.setTimeZone(timeZone);
                return EC_Normal;
            }
            break;
    }
    return EC_IllegalParameter;
}


OFCondition DcmDateTime::getISOFormattedDateTimeFromString(const OFString &dicomDateTime,
                                                           OFString &formattedDateTime,
                                                           const OFBool seconds,
                                                           const OFBool fraction,
                                                           const OFBool timeZone,
                                                           const OFBool createMissingPart,
                                                           const OFString &dateTimeSeparator,
                                                           const OFString &timeZoneSeparator)
{
    /* convert the boolean parameters to flags (always use the extended format) */
    return getFormattedDateTimeFromString(dicomDateTime, formattedDateTime,
        convertToFormatFlags(IFF_none, seconds, fraction, timeZone, createMissingPart), dateTimeSeparator, timeZoneSeparator);
}


OFCondition DcmDateTime::getISOFormattedDateTimeFromString(const OFString &dicomDateTime,
                                                           OFString &formattedDateTime,
                                                           const OFISOFormatFlags flags)
{
    OFCondition l_error = EC_Normal;
    /* check for contradictory flags first */
    if (flags.isValid())
    {
        OFString dateTimeSeparator = "T";
        OFString timeZoneSeparator;
        /* determine the separators from the flags */
        if (flags.contains(IFF_basicFormat))
        {
            if (flags.contains(IFF_omitDateTimeSeparator))
                dateTimeSeparator.clear();
        }
        else if (flags.contains(IFF_useSpaceSeparator))
        {
            dateTimeSeparator = " ";
            timeZoneSeparator = " ";
        }
        l_error = getFormattedDateTimeFromString(dicomDateTime, formattedDateTime, flags, dateTimeSeparator, timeZoneSeparator);
    } else {
        DCMDATA_DEBUG("DcmDateTime::getISOFormattedDateTimeFromString() called with invalid flags: " << getInvalidFlagsText(flags));
        l_error = EC_InvalidFlags;
        formattedDateTime.clear();
    }
    return l_error;
}


// ********************************


OFBool DcmDateTime::check(const char *dicomDateTime,
                          const size_t dicomDateTimeSize)
{
    const int vrID = DcmElement::scanValue("dt", dicomDateTime, dicomDateTimeSize);
    return vrID == 7 /* DT */ || vrID == 18 /* dubious DT (pre 1850 or post 2049) */;
}


OFCondition DcmDateTime::checkStringValue(const OFString &value,
                                          const OFString &vm)
{
    OFCondition result = EC_Normal;
    const size_t valLen = value.length();
    if (valLen > 0)
    {
        size_t posStart = 0;
        unsigned long vmNum = 0;
        /* iterate over all value components */
        while (posStart != OFString_npos)
        {
            ++vmNum;
            /* search for next component separator */
            const size_t posEnd = value.find('\\', posStart);
            const size_t length = (posEnd == OFString_npos) ? valLen - posStart : posEnd - posStart;
            /* check length of current value component */
            if (length > MAX_DT_LENGTH)
            {
                result = EC_MaximumLengthViolated;
                break;
            }
            else if (dcmEnableVRCheckerForStringValues.get())
            {
                /* check value representation */
                if (!check(value.data() + posStart, length))
                {
                    result = EC_ValueRepresentationViolated;
                    break;
                }
            }
            posStart = (posEnd == OFString_npos) ? posEnd : posEnd + 1;
        }
        if (result.good() && !vm.empty())
        {
            /* check value multiplicity */
            result = DcmElement::checkVM(vmNum, vm);
        }
    }
    return result;
}


OFBool DcmDateTime::matches(const OFString &key,
                            const OFString &candidate,
                            const OFBool enableWildCardMatching) const
{
    OFstatic_cast(void, enableWildCardMatching);
    return DcmAttributeMatching::rangeMatchingDateTime(key.c_str(), key.length(), candidate.c_str(), candidate.length());
}
