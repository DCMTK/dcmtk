/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID4020_PETRadionuclide
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid4020.h"


// general information on CID 4020 (PET Radionuclide)
#define CONTEXT_GROUP_NUMBER  "4020"
#define CONTEXT_GROUP_NAME    "PET Radionuclide"
#define CONTEXT_GROUP_KEYWORD "PETRadionuclide"
#define CONTEXT_GROUP_VERSION "20160119"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.304"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID4020_CodedEntryStruct
{
    CID4020_PETRadionuclide::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID4020_CodedEntryStruct StandardCodes[] =
{
    {CID4020_PETRadionuclide::_11_Carbon,      "40565003",  "SCT", "^11^Carbon"},
    {CID4020_PETRadionuclide::_13_Nitrogen,    "21576001",  "SCT", "^13^Nitrogen"},
    {CID4020_PETRadionuclide::_14_Oxygen,      "424875009", "SCT", "^14^Oxygen"},
    {CID4020_PETRadionuclide::_15_Oxygen,      "129504001", "SCT", "^15^Oxygen"},
    {CID4020_PETRadionuclide::_18_Fluorine,    "77004003",  "SCT", "^18^Fluorine"},
    {CID4020_PETRadionuclide::_22_Sodium,      "71633006",  "SCT", "^22^Sodium"},
    {CID4020_PETRadionuclide::_38_Potassium,   "423764008", "SCT", "^38^Potassium"},
    {CID4020_PETRadionuclide::_43_Scandium,    "126605",    "DCM", "^43^Scandium"},
    {CID4020_PETRadionuclide::_44_Scandium,    "126600",    "DCM", "^44^Scandium"},
    {CID4020_PETRadionuclide::_45_Titanium,    "75696008",  "SCT", "^45^Titanium"},
    {CID4020_PETRadionuclide::_51_Manganese,   "126601",    "DCM", "^51^Manganese"},
    {CID4020_PETRadionuclide::_52_Iron,        "69089000",  "SCT", "^52^Iron"},
    {CID4020_PETRadionuclide::_52_Manganese,   "37225000",  "SCT", "^52^Manganese"},
    {CID4020_PETRadionuclide::_52m_Manganese,  "126607",    "DCM", "^52m^Manganese"},
    {CID4020_PETRadionuclide::_60_Copper,      "425364008", "SCT", "^60^Copper"},
    {CID4020_PETRadionuclide::_61_Copper,      "71425003",  "SCT", "^61^Copper"},
    {CID4020_PETRadionuclide::_62_Copper,      "422934004", "SCT", "^62^Copper"},
    {CID4020_PETRadionuclide::_62_Zinc,        "65054007",  "SCT", "^62^Zinc"},
    {CID4020_PETRadionuclide::_64_Copper,      "3932008",   "SCT", "^64^Copper"},
    {CID4020_PETRadionuclide::_66_Gallium,     "79477007",  "SCT", "^66^Gallium"},
    {CID4020_PETRadionuclide::_68_Gallium,     "35337001",  "SCT", "^68^Gallium"},
    {CID4020_PETRadionuclide::_68_Germanium,   "53315004",  "SCT", "^68^Germanium"},
    {CID4020_PETRadionuclide::_70_Arsenic,     "126602",    "DCM", "^70^Arsenic"},
    {CID4020_PETRadionuclide::_72_Arsenic,     "2705002",   "SCT", "^72^Arsenic"},
    {CID4020_PETRadionuclide::_73_Selenium,    "87437000",  "SCT", "^73^Selenium"},
    {CID4020_PETRadionuclide::_75_Bromine,     "17910003",  "SCT", "^75^Bromine"},
    {CID4020_PETRadionuclide::_76_Bromine,     "79523006",  "SCT", "^76^Bromine"},
    {CID4020_PETRadionuclide::_77_Bromine,     "86521004",  "SCT", "^77^Bromine"},
    {CID4020_PETRadionuclide::_82_Rubidium,    "79197006",  "SCT", "^82^Rubidium"},
    {CID4020_PETRadionuclide::_86_Yttrium,     "10738001",  "SCT", "^86^Yttrium"},
    {CID4020_PETRadionuclide::_89_Zirconium,   "63360001",  "SCT", "^89^Zirconium"},
    {CID4020_PETRadionuclide::_90_Niobium,     "126603",    "DCM", "^90^Niobium"},
    {CID4020_PETRadionuclide::_90_Yttrium,     "14691008",  "SCT", "^90^Yttrium"},
    {CID4020_PETRadionuclide::_94m_Technetium, "424079002", "SCT", "^94m^Technetium"},
    {CID4020_PETRadionuclide::_124_Iodine,     "40937006",  "SCT", "^124^Iodine"},
    {CID4020_PETRadionuclide::_152_Terbium,    "126606",    "DCM", "^152^Terbium"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID4020_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
     8, 10, 22, 31,  7, 35, 13, 29,  3, 32, 25,  1, 23, 20, 12, 18,  0, 34, 16,
     6, 33,  2, 14, 21, 30, 17, 11, 15,  5,  9,  4, 28, 19, 26, 27, 24
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 7},
    {"SCT", 7, 29}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID4020_PETRadionuclide::CID4020_PETRadionuclide(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID4020_PETRadionuclide::CID4020_PETRadionuclide(const EnumType selectedValue,
                                                 const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID4020_PETRadionuclide::selectValue(const EnumType selectedValue,
                                                 const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID4020_PETRadionuclide::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                    DSRCodedEntryValue *foundCodedEntry,
                                                    const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID4020_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID4020_PETRadionuclide::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID4020_PETRadionuclide::getCodedEntry(const EnumType value,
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


OFCondition CID4020_PETRadionuclide::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
