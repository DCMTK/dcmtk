/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7011_RejectedForQualityReason
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7011.h"


// general information on CID 7011 (Rejected for Quality Reason)
#define CONTEXT_GROUP_NUMBER  "7011"
#define CONTEXT_GROUP_NAME    "Rejected for Quality Reason"
#define CONTEXT_GROUP_KEYWORD "RejectedForQualityReason"
#define CONTEXT_GROUP_VERSION "20020904"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.491"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7011_CodedEntryStruct
{
    CID7011_RejectedForQualityReason::EnumType Type;
    const char *Keyword;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7011_CodedEntryStruct StandardCodes[] =
{
    {CID7011_RejectedForQualityReason::ImageArtifacts,                           "ImageArtifacts",                           "111207", "DCM", "Image artifact(s)"},
    {CID7011_RejectedForQualityReason::GridArtifacts,                            "GridArtifacts",                            "111208", "DCM", "Grid artifact(s)"},
    {CID7011_RejectedForQualityReason::Positioning,                              "Positioning",                              "111209", "DCM", "Positioning"},
    {CID7011_RejectedForQualityReason::MotionBlur,                               "MotionBlur",                               "111210", "DCM", "Motion blur"},
    {CID7011_RejectedForQualityReason::UnderExposed,                             "UnderExposed",                             "111211", "DCM", "Under exposed"},
    {CID7011_RejectedForQualityReason::OverExposed,                              "OverExposed",                              "111212", "DCM", "Over exposed"},
    {CID7011_RejectedForQualityReason::NoImage,                                  "NoImage",                                  "111213", "DCM", "No image"},
    {CID7011_RejectedForQualityReason::DetectorArtifacts,                        "DetectorArtifacts",                        "111214", "DCM", "Detector artifact(s)"},
    {CID7011_RejectedForQualityReason::ArtifactsOtherThanGridOrDetectorArtifact, "ArtifactsOtherThanGridOrDetectorArtifact", "111215", "DCM", "Artifact(s) other than grid or detector artifact"},
    {CID7011_RejectedForQualityReason::MechanicalFailure,                        "MechanicalFailure",                        "111216", "DCM", "Mechanical failure"},
    {CID7011_RejectedForQualityReason::ElectricalFailure,                        "ElectricalFailure",                        "111217", "DCM", "Electrical failure"},
    {CID7011_RejectedForQualityReason::SoftwareFailure,                          "SoftwareFailure",                          "111218", "DCM", "Software failure"},
    {CID7011_RejectedForQualityReason::InappropriateImageProcessing,             "InappropriateImageProcessing",             "111219", "DCM", "Inappropriate image processing"},
    {CID7011_RejectedForQualityReason::OtherFailure,                             "OtherFailure",                             "111220", "DCM", "Other failure"},
    {CID7011_RejectedForQualityReason::UnknownFailure,                           "UnknownFailure",                           "111221", "DCM", "Unknown failure"},
    {CID7011_RejectedForQualityReason::DoubleExposure,                           "DoubleExposure",                           "113026", "DCM", "Double exposure"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7011_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
};


// indices of the standard coded entries (sorted by keyword)

static const Uint16 SortedKeywordIndices[] =
{
    8, 7, 15, 10, 1, 0, 12, 9, 3, 6, 13, 5, 2, 11, 4, 14
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 16}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7011_RejectedForQualityReason::CID7011_RejectedForQualityReason(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7011_RejectedForQualityReason::CID7011_RejectedForQualityReason(const EnumType selectedValue,
                                                                   const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7011_RejectedForQualityReason::selectValue(const EnumType selectedValue,
                                                          const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7011_RejectedForQualityReason::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                             DSRCodedEntryValue *foundCodedEntry,
                                                             const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7011_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
    if (code != NULL)
    {
        /* return coded entry (if requested), also set enhanced encoding mode (if enabled) */
        if (foundCodedEntry != NULL)
        {
            if (foundCodedEntry->setCode(code->CodeValue, code->CodingSchemeDesignator, code->CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good() && enhancedEncodingMode)
                setEnhancedEncodingMode(*foundCodedEntry);
        }
        result = SR_EC_CodedEntryInStandardContextGroup;
    }
    /* if not, continue with extended codes */
    if (result.bad())
    {
        result = DSRContextGroup::findCodedEntry(searchForCodedEntry, foundCodedEntry);
        /* tbd: set "enhanced encoding mode" to mark a local/extended version? */
    }
    return result;
}


void CID7011_RejectedForQualityReason::printCodes(STD_NAMESPACE ostream &stream) const
{
    /* print standard codes */
    stream << "Standard codes:" << OFendl;
    DSRCodedEntryValue codedEntry;
    /* iterate over coded entry list */
    for (size_t i = 0; i < NumberOfStandardCodes; ++i)
    {
        stream << "  ";
        /* print coded entry (if valid) */
        if (codedEntry.setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good())
            codedEntry.print(stream);
        stream << OFendl;
    }
    /* print extended codes */
    DSRContextGroup::printCodes(stream);
}


// static functions

DSRCodedEntryValue CID7011_RejectedForQualityReason::getCodedEntry(const EnumType value,
                                                                   const OFBool enhancedEncodingMode)
{
    DSRCodedEntryValue codedEntry;
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
    {
        /* set the coded entry, also set enhanced encoding mode (if enabled) */
        if (codedEntry.setCode(StandardCodes[index].CodeValue, StandardCodes[index].CodingSchemeDesignator, StandardCodes[index].CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good() && enhancedEncodingMode)
            setEnhancedEncodingMode(codedEntry);
    }
    return codedEntry;
}


const char *CID7011_RejectedForQualityReason::getKeyword(const EnumType value)
{
    const char *keyword = "";
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
        keyword = StandardCodes[index].Keyword;
    return keyword;
}


OFCondition CID7011_RejectedForQualityReason::findKeyword(const OFString &keyword,
                                                          EnumType &value)
{
    OFCondition result = SR_EC_KeywordNotInContextGroup;
    /* search for the keyword in the list of standard coded entries */
    const CID7011_CodedEntryStruct *code = findStandardKeyword(keyword, StandardCodes, NumberOfStandardCodes, SortedKeywordIndices);
    if (code != NULL)
    {
        value = code->Type;
        result = EC_Normal;
    }
    return result;
}


OFCondition CID7011_RejectedForQualityReason::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
