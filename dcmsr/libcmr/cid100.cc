/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID100_QuantitativeDiagnosticImagingProcedure
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid100.h"


// general information on CID 100 (Quantitative Diagnostic Imaging Procedure)
#define CONTEXT_GROUP_NUMBER  "100"
#define CONTEXT_GROUP_NAME    "Quantitative Diagnostic Imaging Procedure"
#define CONTEXT_GROUP_KEYWORD "QuantitativeDiagnosticImagingProcedure"
#define CONTEXT_GROUP_VERSION "20250122"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.998"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID100_CodedEntryStruct
{
    CID100_QuantitativeDiagnosticImagingProcedure::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID100_CodedEntryStruct StandardCodes[] =
{
    {CID100_QuantitativeDiagnosticImagingProcedure::ImagingProcedure,                        "363679005", "SCT", "Imaging procedure"},
    {CID100_QuantitativeDiagnosticImagingProcedure::MagneticResonanceImagingGuidance,        "258177008", "SCT", "Magnetic resonance imaging guidance"},
    {CID100_QuantitativeDiagnosticImagingProcedure::MultiparametricMRI,                      "126020",    "DCM", "Multiparametric MRI"},
    {CID100_QuantitativeDiagnosticImagingProcedure::MultiparametricMRIOfProstate,            "719178004", "SCT", "Multiparametric MRI of prostate"},
    {CID100_QuantitativeDiagnosticImagingProcedure::MultiparametricMRIOfWholeBody,           "126022",    "DCM", "Multiparametric MRI of whole body"},
    {CID100_QuantitativeDiagnosticImagingProcedure::DynamicMagneticResonanceImagingOfKnee,   "433139009", "SCT", "Dynamic magnetic resonance imaging of knee"},
    {CID100_QuantitativeDiagnosticImagingProcedure::DynamicMagneticResonanceImagingOfPelvis, "446315002", "SCT", "Dynamic magnetic resonance imaging of pelvis"},
    {CID100_QuantitativeDiagnosticImagingProcedure::CTUnspecifiedBodyRegion,                 "25045-6",   "LN",  "CT unspecified body region"},
    {CID100_QuantitativeDiagnosticImagingProcedure::MRIUnspecifiedBodyRegion,                "25056-3",   "LN",  "MRI unspecified body region"},
    {CID100_QuantitativeDiagnosticImagingProcedure::NMUnspecifiedBodyRegion,                 "49118-3",   "LN",  "NM unspecified body region"},
    {CID100_QuantitativeDiagnosticImagingProcedure::PETUnspecifiedBodyRegion,                "44136-0",   "LN",  "PET unspecified body region"},
    {CID100_QuantitativeDiagnosticImagingProcedure::XRUnspecifiedBodyRegion,                 "43468-8",   "LN",  "XR unspecified body region"},
    {CID100_QuantitativeDiagnosticImagingProcedure::Angiography,                             "77343006",  "SCT", "Angiography"},
    {CID100_QuantitativeDiagnosticImagingProcedure::PETWholeBody,                            "44139-4",   "LN",  "PET whole body"},
    {CID100_QuantitativeDiagnosticImagingProcedure::PETCT_FDGImagingOfWholeBody,             "443271005", "SCT", "PET/CT FDG imaging of whole body"},
    {CID100_QuantitativeDiagnosticImagingProcedure::PETCT_METImagingOfWholeBody,             "764704008", "SCT", "PET/CT MET imaging of whole body"},
    {CID100_QuantitativeDiagnosticImagingProcedure::CTPerfusionHeadWithContrastIV,           "39142-5",   "LN",  "CT perfusion head with contrast IV"},
    {CID100_QuantitativeDiagnosticImagingProcedure::SPECTBrain,                              "39632-5",   "LN",  "SPECT brain"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID100_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    2, 4, 7, 8, 16, 17, 11, 10, 13, 9, 1, 0, 5, 14, 6, 3, 15, 12
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0,  2},
    {"LN",  2,  8},
    {"SCT", 10, 8}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID100_QuantitativeDiagnosticImagingProcedure::CID100_QuantitativeDiagnosticImagingProcedure(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID100_QuantitativeDiagnosticImagingProcedure::CID100_QuantitativeDiagnosticImagingProcedure(const EnumType selectedValue,
                                                                                             const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID100_QuantitativeDiagnosticImagingProcedure::selectValue(const EnumType selectedValue,
                                                                       const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID100_QuantitativeDiagnosticImagingProcedure::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                                          DSRCodedEntryValue *foundCodedEntry,
                                                                          const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID100_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID100_QuantitativeDiagnosticImagingProcedure::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID100_QuantitativeDiagnosticImagingProcedure::getCodedEntry(const EnumType value,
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


OFCondition CID100_QuantitativeDiagnosticImagingProcedure::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
