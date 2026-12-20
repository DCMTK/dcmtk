/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID11_AdministrationRoute
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:39 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid11.h"


// general information on CID 11 (Administration Route)
#define CONTEXT_GROUP_NUMBER  "11"
#define CONTEXT_GROUP_NAME    "Administration Route"
#define CONTEXT_GROUP_KEYWORD "AdministrationRoute"
#define CONTEXT_GROUP_VERSION "20240611"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.9"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID11_CodedEntryStruct
{
    CID11_AdministrationRoute::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID11_CodedEntryStruct StandardCodes[] =
{
    {CID11_AdministrationRoute::IntravenousRoute,             "47625008",   "SCT",  "Intravenous route"},
    {CID11_AdministrationRoute::IntraArterialRoute,           "58100008",   "SCT",  "Intra-arterial route"},
    {CID11_AdministrationRoute::IntramuscularRoute,           "78421000",   "SCT",  "Intramuscular route"},
    {CID11_AdministrationRoute::SubcutaneousRoute,            "34206005",   "SCT",  "Subcutaneous route"},
    {CID11_AdministrationRoute::IntracutaneousRoute,          "372464004",  "SCT",  "Intracutaneous route"},
    {CID11_AdministrationRoute::IntraperitonealRoute,         "38239002",   "SCT",  "Intraperitoneal route"},
    {CID11_AdministrationRoute::IntramedullaryRoute,          "60213007",   "SCT",  "Intramedullary route"},
    {CID11_AdministrationRoute::IntrathecalRoute,             "72607000",   "SCT",  "Intrathecal route"},
    {CID11_AdministrationRoute::IntraArticularRoute,          "12130007",   "SCT",  "Intra-articular route"},
    {CID11_AdministrationRoute::IntraepithelialRoute,         "C38244",     "NCIt", "Intraepithelial route"},
    {CID11_AdministrationRoute::TopicalRoute,                 "6064005",    "SCT",  "Topical route"},
    {CID11_AdministrationRoute::OralRoute,                    "26643006",   "SCT",  "Oral route"},
    {CID11_AdministrationRoute::TransluminalRoute,            "C38306",     "NCIt", "Transluminal route"},
    {CID11_AdministrationRoute::IntraluminalRoute,            "37737002",   "SCT",  "Intraluminal route"},
    {CID11_AdministrationRoute::ExtraluminalRoute,            "C38213",     "NCIt", "Extraluminal route"},
    {CID11_AdministrationRoute::ByInhalation,                 "446406008",  "SCT",  "By inhalation"},
    {CID11_AdministrationRoute::PerRectum,                    "37161004",   "SCT",  "Per rectum"},
    {CID11_AdministrationRoute::VaginalRoute,                 "16857009",   "SCT",  "Vaginal route"},
    {CID11_AdministrationRoute::IntracoronaryRoute,           "372463005",  "SCT",  "Intracoronary route"},
    {CID11_AdministrationRoute::IntracardiacRoute,            "372460008",  "SCT",  "Intracardiac route"},
    {CID11_AdministrationRoute::IntraventricularRouteCardiac, "420287000",  "SCT",  "Intraventricular route - cardiac"},
    {CID11_AdministrationRoute::RetroOrbitalRoute,            "127070",     "DCM",  "Retro-orbital route"},
    {CID11_AdministrationRoute::NasalRoute,                   "46713006",   "SCT",  "Nasal route"},
    {CID11_AdministrationRoute::IntradermalRoute,             "372464004",  "SCT",  "Intradermal route"},
    {CID11_AdministrationRoute::IntratumorRoute,              "447122006",  "SCT",  "Intratumor route"},
    {CID11_AdministrationRoute::IntracorpusCavernosumRoute,   "1259221004", "SCT",  "Intracorpus cavernosum route"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID11_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    21, 14,  9, 12,  8, 25, 17, 11,  3, 16, 19, 18,  4, 23, 13,  5, 20, 15, 24,
    22,  0,  1,  6, 10,  7,  2
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0, 1},
    {"NCIt", 1, 3},
    {"SCT",  4, 22}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID11_AdministrationRoute::CID11_AdministrationRoute(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID11_AdministrationRoute::CID11_AdministrationRoute(const EnumType selectedValue,
                                                     const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID11_AdministrationRoute::selectValue(const EnumType selectedValue,
                                                   const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID11_AdministrationRoute::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                      DSRCodedEntryValue *foundCodedEntry,
                                                      const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID11_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID11_AdministrationRoute::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID11_AdministrationRoute::getCodedEntry(const EnumType value,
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


OFCondition CID11_AdministrationRoute::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
