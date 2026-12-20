/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7452_OrganizationalRole
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7452.h"


// general information on CID 7452 (Organizational Role)
#define CONTEXT_GROUP_NUMBER  "7452"
#define CONTEXT_GROUP_NAME    "Organizational Role"
#define CONTEXT_GROUP_KEYWORD "OrganizationalRole"
#define CONTEXT_GROUP_VERSION "20170626"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.516"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7452_CodedEntryStruct
{
    CID7452_OrganizationalRole::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7452_CodedEntryStruct StandardCodes[] =
{
    {CID7452_OrganizationalRole::MedicalPractitioner,                "158965000", "SCT",  "Medical Practitioner"},
    {CID7452_OrganizationalRole::Physician,                          "309343006", "SCT",  "Physician"},
    {CID7452_OrganizationalRole::HeadOfRadiology,                    "128670",    "DCM",  "Head of Radiology"},
    {CID7452_OrganizationalRole::ChairOfProtocolCommittee,           "128671",    "DCM",  "Chair of Protocol Committee"},
    {CID7452_OrganizationalRole::RepresentativeOfProtocolCommittee,  "128676",    "DCM",  "Representative of Protocol Committee"},
    {CID7452_OrganizationalRole::RepresentativeOfEthicsCommittee,    "128677",    "DCM",  "Representative of Ethics Committee"},
    {CID7452_OrganizationalRole::HeadOfCardiology,                   "128675",    "DCM",  "Head of Cardiology"},
    {CID7452_OrganizationalRole::AdministratorOfRadiologyDepartment, "128673",    "DCM",  "Administrator of Radiology Department"},
    {CID7452_OrganizationalRole::Nurse,                              "106292003", "SCT",  "Nurse"},
    {CID7452_OrganizationalRole::RadiologicTechnologist,             "159016003", "SCT",  "Radiologic Technologist"},
    {CID7452_OrganizationalRole::LeadRadiologicTechnologist,         "128674",    "DCM",  "Lead Radiologic Technologist"},
    {CID7452_OrganizationalRole::RadiationTherapist,                 "3430008",   "SCT",  "Radiation Therapist"},
    {CID7452_OrganizationalRole::Radiographer,                       "159016003", "SCT",  "Radiographer"},
    {CID7452_OrganizationalRole::Intern,                             "C1144859",  "UMLS", "Intern"},
    {CID7452_OrganizationalRole::Resident,                           "405277009", "SCT",  "Resident"},
    {CID7452_OrganizationalRole::Registrar,                          "158971006", "SCT",  "Registrar"},
    {CID7452_OrganizationalRole::Fellow,                             "121088",    "DCM",  "Fellow"},
    {CID7452_OrganizationalRole::Attending,                          "405279007", "SCT",  "Attending"},
    {CID7452_OrganizationalRole::Consultant,                         "309390008", "SCT",  "Consultant"},
    {CID7452_OrganizationalRole::ConsultingPhysician,                "C1441532",  "UMLS", "Consulting Physician"},
    {CID7452_OrganizationalRole::ScrubNurse,                         "415506007", "SCT",  "Scrub nurse"},
    {CID7452_OrganizationalRole::Surgeon,                            "304292004", "SCT",  "Surgeon"},
    {CID7452_OrganizationalRole::Sonologist,                         "121092",    "DCM",  "Sonologist"},
    {CID7452_OrganizationalRole::Sonographer,                        "C1954848",  "UMLS", "Sonographer"},
    {CID7452_OrganizationalRole::RadiationPhysicist,                 "C2985483",  "UMLS", "Radiation Physicist"},
    {CID7452_OrganizationalRole::MedicalPhysicist,                   "C1708969",  "UMLS", "Medical Physicist"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7452_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    16, 22,  2,  3,  7, 10,  6,  4,  5,  8,  0, 15,  9, 12, 21,  1, 18, 11, 14,
    17, 20, 13, 19, 25, 23, 24
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0,  9},
    {"SCT",  9,  12},
    {"UMLS", 21, 5}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7452_OrganizationalRole::CID7452_OrganizationalRole(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7452_OrganizationalRole::CID7452_OrganizationalRole(const EnumType selectedValue,
                                                       const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7452_OrganizationalRole::selectValue(const EnumType selectedValue,
                                                    const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7452_OrganizationalRole::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                       DSRCodedEntryValue *foundCodedEntry,
                                                       const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7452_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID7452_OrganizationalRole::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID7452_OrganizationalRole::getCodedEntry(const EnumType value,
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


OFCondition CID7452_OrganizationalRole::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
