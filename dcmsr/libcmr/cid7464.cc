/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7464_GeneralRegionOfInterestMeasurementModifier
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 19:08:47 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7464.h"


// general information on CID 7464 (General Region of Interest Measurement Modifier)
#define CONTEXT_GROUP_NUMBER  "7464"
#define CONTEXT_GROUP_KEYWORD "GeneralRegionOfInterestMeasurementModifier"
#define CONTEXT_GROUP_VERSION "20121101"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.951"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7464_CodedEntryStruct
{
    CID7464_GeneralRegionOfInterestMeasurementModifier::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7464_CodedEntryStruct StandardCodes[] =
{
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Maximum,               "56851009",  "SCT",  "Maximum"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Minimum,               "255605001", "SCT",  "Minimum"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Mean,                  "373098007", "SCT",  "Mean"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::StandardDeviation,     "386136009", "SCT",  "Standard Deviation"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Total,                 "255619001", "SCT",  "Total"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Median,                "373099004", "SCT",  "Median"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Mode,                  "373100007", "SCT",  "Mode"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::PeakValueWithinROI,    "126031",    "DCM",  "Peak Value Within ROI"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::CoefficientOfVariance, "C0681921",  "UMLS", "Coefficient of Variance"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Skewness,              "126051",    "DCM",  "Skewness"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Kurtosis,              "126052",    "DCM",  "Kurtosis"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::Variance,              "C1711260",  "UMLS", "Variance"},
    {CID7464_GeneralRegionOfInterestMeasurementModifier::RootMeanSquare,        "C2347976",  "UMLS", "Root Mean Square"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7464_CodedEntryStruct);


CID7464_GeneralRegionOfInterestMeasurementModifier::CID7464_GeneralRegionOfInterestMeasurementModifier(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7464_GeneralRegionOfInterestMeasurementModifier::CID7464_GeneralRegionOfInterestMeasurementModifier(const EnumType selectedValue,
                                                                                                       const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7464_GeneralRegionOfInterestMeasurementModifier::selectValue(const EnumType selectedValue,
                                                                            const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7464_GeneralRegionOfInterestMeasurementModifier::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                                               DSRCodedEntryValue *foundCodedEntry,
                                                                               const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    for (size_t i = 0; i < NumberOfStandardCodes; ++i)
    {
        /* if found, exit loop */
        if ((searchForCodedEntry.getCodeValue() == StandardCodes[i].CodeValue) &&
            searchForCodedEntry.hasCodingScheme(StandardCodes[i].CodingSchemeDesignator))
        {
            /* return coded entry (if requested), also set enhanced encoding mode (if enabled) */
            if (foundCodedEntry != NULL)
            {
                if (foundCodedEntry->setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good() && enhancedEncodingMode)
                    setEnhancedEncodingMode(*foundCodedEntry);
            }
            result = SR_EC_CodedEntryInStandardContextGroup;
            break;
        }
    }
    /* if not, continue with extended codes */
    if (result.bad())
    {
        result = DSRContextGroup::findCodedEntry(searchForCodedEntry, foundCodedEntry);
        /* tbd: set "enhanced encoding mode" to mark a local/extended version? */
    }
    return result;
}


void CID7464_GeneralRegionOfInterestMeasurementModifier::printCodes(STD_NAMESPACE ostream &stream) const
{
    /* print standard codes */
    stream << "Standard codes:" << OFendl;
    DSRCodedEntryValue codedEntry;
    /* iterate over coded entry list */
    for (size_t i = 0; i < NumberOfStandardCodes; ++i)
    {
        stream << "  ";
        /* print coded entry (if valid) */
        if (codedEntry.setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good())
            codedEntry.print(stream);
        stream << OFendl;
    }
    /* print extended codes */
    DSRContextGroup::printCodes(stream);
}


// static functions

DSRCodedEntryValue CID7464_GeneralRegionOfInterestMeasurementModifier::getCodedEntry(const EnumType value,
                                                                                     const OFBool enhancedEncodingMode)
{
    DSRCodedEntryValue codedEntry;
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
    {
        /* set the coded entry, also set enhanced encoding mode (if enabled) */
        if (codedEntry.setCode(StandardCodes[index].CodeValue, StandardCodes[index].CodingSchemeDesignator, StandardCodes[index].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good() && enhancedEncodingMode)
            setEnhancedEncodingMode(codedEntry);
    }
    return codedEntry;
}


OFCondition CID7464_GeneralRegionOfInterestMeasurementModifier::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
