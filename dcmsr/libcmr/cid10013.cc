/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID10013_CTAcquisitionType
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:41 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid10013.h"


// general information on CID 10013 (CT Acquisition Type)
#define CONTEXT_GROUP_NUMBER  "10013"
#define CONTEXT_GROUP_NAME    "CT Acquisition Type"
#define CONTEXT_GROUP_KEYWORD "CTAcquisitionType"
#define CONTEXT_GROUP_VERSION "20160314"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.545"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID10013_CodedEntryStruct
{
    CID10013_CTAcquisitionType::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID10013_CodedEntryStruct StandardCodes[] =
{
    {CID10013_CTAcquisitionType::SequencedAcquisition,     "113804",    "DCM", "Sequenced Acquisition"},
    {CID10013_CTAcquisitionType::SpiralAcquisition,        "116152004", "SCT", "Spiral Acquisition"},
    {CID10013_CTAcquisitionType::ConstantAngleAcquisition, "113805",    "DCM", "Constant Angle Acquisition"},
    {CID10013_CTAcquisitionType::StationaryAcquisition,    "113806",    "DCM", "Stationary Acquisition"},
    {CID10013_CTAcquisitionType::FreeAcquisition,          "113807",    "DCM", "Free Acquisition"},
    {CID10013_CTAcquisitionType::ConeBeamAcquisition,      "702569007", "SCT", "Cone Beam Acquisition"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID10013_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    0, 2, 3, 4, 1, 5
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 4},
    {"SCT", 4, 2}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID10013_CTAcquisitionType::CID10013_CTAcquisitionType(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID10013_CTAcquisitionType::CID10013_CTAcquisitionType(const EnumType selectedValue,
                                                       const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID10013_CTAcquisitionType::selectValue(const EnumType selectedValue,
                                                    const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID10013_CTAcquisitionType::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                       DSRCodedEntryValue *foundCodedEntry,
                                                       const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID10013_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID10013_CTAcquisitionType::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID10013_CTAcquisitionType::getCodedEntry(const EnumType value,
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


OFCondition CID10013_CTAcquisitionType::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
