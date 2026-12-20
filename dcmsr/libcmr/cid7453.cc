/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7453_PerformingRole
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7453.h"


// general information on CID 7453 (Performing Role)
#define CONTEXT_GROUP_NUMBER  "7453"
#define CONTEXT_GROUP_NAME    "Performing Role"
#define CONTEXT_GROUP_KEYWORD "PerformingRole"
#define CONTEXT_GROUP_VERSION "20180326"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.517"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7453_CodedEntryStruct
{
    CID7453_PerformingRole::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7453_CodedEntryStruct StandardCodes[] =
{
    {CID7453_PerformingRole::Performing,               "121094",    "DCM",  "Performing"},
    {CID7453_PerformingRole::Referring,                "C1709880",  "UMLS", "Referring"},
    {CID7453_PerformingRole::Requesting,               "121096",    "DCM",  "Requesting"},
    {CID7453_PerformingRole::Recording,                "121097",    "DCM",  "Recording"},
    {CID7453_PerformingRole::Verifying,                "121098",    "DCM",  "Verifying"},
    {CID7453_PerformingRole::Assisting,                "121099",    "DCM",  "Assisting"},
    {CID7453_PerformingRole::CirculatingNurse,         "413854007", "SCT",  "Circulating Nurse"},
    {CID7453_PerformingRole::Standby,                  "121101",    "DCM",  "Standby"},
    {CID7453_PerformingRole::IrradiationAuthorizing,   "113850",    "DCM",  "Irradiation Authorizing"},
    {CID7453_PerformingRole::IrradiationAdministering, "113851",    "DCM",  "Irradiation Administering"},
    {CID7453_PerformingRole::Reader,                   "C28747",    "NCIt", "Reader"},
    {CID7453_PerformingRole::EligibilityReader,        "129001",    "DCM",  "Eligibility Reader"},
    {CID7453_PerformingRole::Adjudicator,              "C96561",    "NCIt", "Adjudicator"},
    {CID7453_PerformingRole::Reviewer,                 "C54634",    "NCIt", "Reviewer"},
    {CID7453_PerformingRole::Designator,               "129002",    "DCM",  "Designator"},
    {CID7453_PerformingRole::ImageQualityController,   "129003",    "DCM",  "Image Quality Controller"},
    {CID7453_PerformingRole::ResultsQualityController, "129004",    "DCM",  "Results Quality Controller"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7453_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    8, 9, 0, 2, 3, 4, 5, 7, 11, 14, 15, 16, 10, 13, 12, 6, 1
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0,  12},
    {"NCIt", 12, 3},
    {"SCT",  15, 1},
    {"UMLS", 16, 1}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7453_PerformingRole::CID7453_PerformingRole(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7453_PerformingRole::CID7453_PerformingRole(const EnumType selectedValue,
                                               const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7453_PerformingRole::selectValue(const EnumType selectedValue,
                                                const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7453_PerformingRole::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                   DSRCodedEntryValue *foundCodedEntry,
                                                   const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7453_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID7453_PerformingRole::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID7453_PerformingRole::getCodedEntry(const EnumType value,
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


OFCondition CID7453_PerformingRole::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
