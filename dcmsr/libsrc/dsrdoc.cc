/*
 *
 *  Copyright (C) 2000-2026, OFFIS e.V.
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRDocument
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsrxmld.h"
#include "dcmtk/dcmsr/dsrpnmtn.h"
#include "dcmtk/dcmsr/dsrdattn.h"
#include "dcmtk/dcmsr/dsrdtitn.h"
#include "dcmtk/dcmsr/dsrtimtn.h"

#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dctagnam.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcvrdt.h"

#include "dcmtk/ofstd/ofchrenc.h"
#include "dcmtk/ofstd/ofmap.h"
#include "dcmtk/ofstd/ofutil.h"


/*---------------------*
 *  macro definitions  *
 *---------------------*/

#define DCMSR_PRINT_HEADER_FIELD_START(header_name, delimiter)         \
    DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_HEADER_NAME)   \
    stream << header_name;                                             \
    DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_DELIMITER)     \
    stream << delimiter;                                               \
    DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_HEADER_VALUE)

#define DCMSR_PRINT_HEADER_FIELD_END                                   \
    DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_RESET)         \
    stream << OFendl;


/*--------------------*
 *  helper functions  *
 *--------------------*/

// check whether the character set of the dataset is valid and matches the values of the attributes.
// Also determine the first element with a value that depends on the character set (if any).
static OFCondition checkCharacterSet(DcmItem &attributes,
                                     const OFString &newCharset,
                                     const OFString &oldCharset,
                                     DcmElement *&affectedElement,
                                     OFOStringStream &message)
{
    OFCondition result = EC_Normal;
    if (!DcmSpecificCharacterSet::isValidCharacterSet(newCharset))
    {
        message << "Value \"" << newCharset << "\" of " << DcmTagWithName(DCM_SpecificCharacterSet) << " is invalid or unknown";
        result = SR_EC_InvalidCharacterSet;
    }
    DcmStack stack;
    /* iterate over all elements, including those within sequences */
    while (attributes.nextObject(stack, OFTrue /*intoSub*/).good())
    {
        DcmObject *object = stack.top();
        if (object->isLeaf() && object->isAffectedBySpecificCharacterSet())
        {
            DcmElement *element = OFstatic_cast(DcmElement *, object);
            OFString value;
            element->getOFStringArray(value);
            const OFBool nonASCII = DcmSpecificCharacterSet::containsNonASCIICharacters(value, newCharset);
            /* ASCII characters might also be different, e.g. the tilde with "ISO_IR 13" */
            if ((affectedElement == NULL) && (nonASCII || DcmSpecificCharacterSet::containsNonASCIICharacters(value, oldCharset)))
                affectedElement = element;
            /* only report the first problem */
            if (result.good() && nonASCII && newCharset.empty())
            {
                message << "Value of " << DcmTagWithName(element->getTag()) << " contains non-ASCII characters but no extended character set is declared in the dataset";
                result = SR_EC_MissingCharacterSet;
            }
            else if (result.good() && (newCharset == "ISO_IR 192") && !OFCharacterEncoding::isValidUTF8String(value))
            {
                message << "Value of " << DcmTagWithName(element->getTag()) << " is not encoded in UTF-8 as declared in the dataset";
                result = SR_EC_InvalidCharacterSet;
            }
        }
    }
    return result;
}


// get the value of an attribute from the dataset.  An empty value is returned if the attribute is
// missing or if its VR differs from the given element, since such a value is never read.
static void getValueWithSameVR(DcmItem &dataset,
                               const DcmElement &delem,
                               OFString &stringValue)
{
    DcmElement *element = NULL;
    if (dataset.findAndGetElement(delem.getTag(), element).good() && (element->ident() == delem.ident()))
        DSRTypes::getStringValueFromElement(*element, stringValue);
    else
        stringValue.clear();
}


// type used for the fast lookup of composite objects (SOP Instance UID -> SOP Class UID)
typedef OFMap<OFString, OFString> CompositeObjectMap;


// add all composite objects of the given list to the map (the first SOP Class is used)
static void addObjectsToMap(const OFList<DSRCompositeReferenceValue> &objectList,
                            CompositeObjectMap &objectMap)
{
    OFListConstIterator(DSRCompositeReferenceValue) iter = objectList.begin();
    const OFListConstIterator(DSRCompositeReferenceValue) last = objectList.end();
    while (iter != last)
    {
        objectMap.insert(OFMake_pair(iter->getSOPInstanceUID(), iter->getSOPClassUID()));
        ++iter;
    }
}


// get SOP Class UID of the composite object with the given SOP Instance UID (NULL if not in the map)
static const OFString *findSOPClassInMap(const CompositeObjectMap &objectMap,
                                         const OFString &sopInstanceUID)
{
    const OFString *result = NULL;
    const CompositeObjectMap::const_iterator iter = objectMap.find(sopInstanceUID);
    if (iter != objectMap.end())
        result = &iter->second;
    return result;
}


// check the evidence of a document that uses the Key Object Document Module.  The DICOM standard
// states for the Current Requested Procedure Evidence Sequence: "List of all Composite SOP Instances
// referenced in the Content Sequence.  No other instances shall be included in this Sequence."
// (PS3.3, Table C.17.6-2)
static OFCondition checkKeyObjectDocumentEvidence(const OFList<DSRCompositeReferenceValue> &objectList,
                                                  const DSRSOPInstanceReferenceList &evidence,
                                                  OFList<DSRCompositeReferenceValue> *missingObjects,
                                                  OFList<DSRCompositeReferenceValue> *superfluousObjects)
{
    OFCondition result = EC_Normal;
    /* collect all objects that are listed in the evidence sequence and use a map for fast lookup */
    OFList<DSRCompositeReferenceValue> evidenceList;
    CompositeObjectMap evidenceMap;
    evidence.collectInstances(evidenceList);
    addObjectsToMap(evidenceList, evidenceMap);
    /* first, check whether all referenced objects are listed in the evidence sequence */
    OFListConstIterator(DSRCompositeReferenceValue) iter = objectList.begin();
    OFListConstIterator(DSRCompositeReferenceValue) last = objectList.end();
    while (iter != last)
    {
        const OFString &sopClassUID = iter->getSOPClassUID();
        const OFString &sopInstanceUID = iter->getSOPInstanceUID();
        const OFString *evidenceClassUID = findSOPClassInMap(evidenceMap, sopInstanceUID);
        /* the SOP Instance has to be listed with the same SOP Class */
        if ((evidenceClassUID == NULL) || (*evidenceClassUID != sopClassUID))
        {
            if (evidenceClassUID != NULL)
            {
                DCMSR_WARN("Referenced SOP Instance \"" << sopInstanceUID << "\" (SOP Class \"" << sopClassUID << "\") listed in "
                    << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " with different SOP Class \"" << *evidenceClassUID << "\"");
            } else {
                DCMSR_WARN("Referenced SOP Instance \"" << sopInstanceUID << "\" (SOP Class \"" << sopClassUID << "\") not listed in "
                    << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence));
            }
            if (missingObjects != NULL)
                missingObjects->push_back(*iter);
            /* report the first problem */
            if (result.good())
                result = SR_EC_IncompleteEvidence;
        }
        ++iter;
    }
    /* then, check that no other objects are listed in the evidence sequence; if all referenced
     * objects are listed and the number of entries is the same, this is the case (shortcut) */
    if (result.bad() || (evidenceList.size() != objectList.size()))
    {
        CompositeObjectMap objectMap;
        addObjectsToMap(objectList, objectMap);
        iter = evidenceList.begin();
        last = evidenceList.end();
        while (iter != last)
        {
            const OFString *objectClassUID = findSOPClassInMap(objectMap, iter->getSOPInstanceUID());
            if ((objectClassUID == NULL) || (*objectClassUID != iter->getSOPClassUID()))
            {
                if (objectClassUID != NULL)
                {
                    DCMSR_WARN("SOP Instance \"" << iter->getSOPInstanceUID() << "\" (SOP Class \"" << iter->getSOPClassUID() << "\") listed in "
                        << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " but referenced in the Document Tree with different SOP Class \""
                        << *objectClassUID << "\"");
                } else {
                    DCMSR_WARN("SOP Instance \"" << iter->getSOPInstanceUID() << "\" (SOP Class \"" << iter->getSOPClassUID() << "\") listed in "
                        << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " but not referenced in the Document Tree");
                }
                if (superfluousObjects != NULL)
                    superfluousObjects->push_back(*iter);
                /* report the first problem */
                if (result.good())
                    result = SR_EC_InconsistentEvidence;
            }
            ++iter;
        }
    }
    return result;
}


// check the evidence of all other SR documents, i.e. each referenced object has to be listed in one of
// the two evidence sequences.  The DICOM standard states: "This requires that the same SOP Instance
// shall not be referenced in both of these Sequences." (PS3.3, Section C.17.2.3)
static OFCondition checkSRDocumentEvidence(const OFList<DSRCompositeReferenceValue> &objectList,
                                           const DSRSOPInstanceReferenceList &evidence,
                                           const DSRSOPInstanceReferenceList &otherEvidence,
                                           OFList<DSRCompositeReferenceValue> *missingObjects,
                                           OFList<DSRCompositeReferenceValue> *superfluousObjects)
{
    OFCondition result = EC_Normal;
    /* collect all objects that are listed in the evidence sequences and use maps for fast lookup */
    OFList<DSRCompositeReferenceValue> evidenceList;
    OFList<DSRCompositeReferenceValue> otherEvidenceList;
    CompositeObjectMap evidenceMap;
    CompositeObjectMap otherEvidenceMap;
    evidence.collectInstances(evidenceList);
    addObjectsToMap(evidenceList, evidenceMap);
    otherEvidence.collectInstances(otherEvidenceList);
    addObjectsToMap(otherEvidenceList, otherEvidenceMap);
    /* first, check whether all referenced objects are listed in one of the evidence sequences */
    OFListConstIterator(DSRCompositeReferenceValue) iter = objectList.begin();
    OFListConstIterator(DSRCompositeReferenceValue) last = objectList.end();
    while (iter != last)
    {
        const OFString &sopClassUID = iter->getSOPClassUID();
        const OFString &sopInstanceUID = iter->getSOPInstanceUID();
        const OFString *evidenceClassUID = findSOPClassInMap(evidenceMap, sopInstanceUID);
        const OFString *otherEvidenceClassUID = findSOPClassInMap(otherEvidenceMap, sopInstanceUID);
        /* the SOP Instance has to be listed with the same SOP Class */
        if (((evidenceClassUID == NULL) || (*evidenceClassUID != sopClassUID)) &&
            ((otherEvidenceClassUID == NULL) || (*otherEvidenceClassUID != sopClassUID)))
        {
            if (evidenceClassUID != NULL)
            {
                DCMSR_WARN("Referenced SOP Instance \"" << sopInstanceUID << "\" (SOP Class \"" << sopClassUID << "\") listed in "
                    << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " with different SOP Class \"" << *evidenceClassUID << "\"");
            }
            else if (otherEvidenceClassUID != NULL)
            {
                DCMSR_WARN("Referenced SOP Instance \"" << sopInstanceUID << "\" (SOP Class \"" << sopClassUID << "\") listed in "
                    << DcmTagWithName(DCM_PertinentOtherEvidenceSequence) << " with different SOP Class \"" << *otherEvidenceClassUID << "\"");
            } else {
                DCMSR_WARN("Referenced SOP Instance \"" << sopInstanceUID << "\" (SOP Class \"" << sopClassUID << "\") not listed in "
                    << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " or " << DcmTagWithName(DCM_PertinentOtherEvidenceSequence));
            }
            if (missingObjects != NULL)
                missingObjects->push_back(*iter);
            /* report the first problem */
            if (result.good())
                result = SR_EC_IncompleteEvidence;
        }
        ++iter;
    }
    /* then, check that no SOP Instance is listed in both sequences */
    iter = evidenceList.begin();
    last = evidenceList.end();
    while (iter != last)
    {
        if (findSOPClassInMap(otherEvidenceMap, iter->getSOPInstanceUID()) != NULL)
        {
            DCMSR_WARN("SOP Instance \"" << iter->getSOPInstanceUID() << "\" (SOP Class \"" << iter->getSOPClassUID() << "\") listed in both "
                << DcmTagWithName(DCM_CurrentRequestedProcedureEvidenceSequence) << " and " << DcmTagWithName(DCM_PertinentOtherEvidenceSequence));
            if (superfluousObjects != NULL)
                superfluousObjects->push_back(*iter);
            /* report the first problem */
            if (result.good())
                result = SR_EC_InconsistentEvidence;
        }
        ++iter;
    }
    return result;
}


/* check condition of Identical Documents Sequence in Key Object Document Module */
static OFBool checkKeyObjectDocumentIdenticalDocuments(const DSRSOPInstanceReferenceList &identicalDocuments,
                                                       const DSRSOPInstanceReferenceList &evidence)
{
    OFBool result = OFTrue;
    /* type 1C: required if instances of more than one study are referenced */
    if (identicalDocuments.isEmpty() && (evidence.getNumberOfStudies() > 1))
    {
        DCMSR_WARN(DcmTagWithName(DCM_IdenticalDocumentsSequence) << " missing or empty in KeyObjectDocumentModule (type 1C), "
            << "although instances of more than one study are referenced");
        result = OFFalse;
    }
    return result;
}


// read a list of references as part of a document module.  Most problems are only reported (e.g. if a
// required sequence is missing), i.e. an error is only returned if reading should be aborted.
static OFCondition readReferenceList(DSRSOPInstanceReferenceList &referenceList,
                                     DcmItem &dataset,
                                     const OFString &type,
                                     const size_t flags)
{
    OFCondition result = referenceList.read(dataset, type, flags);
    /* ignore all other errors */
    if ((result != EC_MemoryExhausted) && (result != SR_EC_SOPInstanceInDifferentSeries) && (result != SR_EC_SeriesInDifferentStudy))
        result = EC_Normal;
    return result;
}


/*------------------*
 *  implementation  *
 *------------------*/

DSRDocument::DSRDocument(const E_DocumentType documentType)
  : DocumentTree(documentType),
    FinalizedFlag(OFFalse),
    PreliminaryFlagEnum(PF_invalid),
    CompletionFlagEnum(CF_invalid),
    VerificationFlagEnum(VF_invalid),
    SpecificCharacterSetEnum(CS_default),
    GeneratedStudyInstanceUID(),
    SOPClassUID(DCM_SOPClassUID),
    SOPInstanceUID(DCM_SOPInstanceUID),
    SpecificCharacterSet(DCM_SpecificCharacterSet),
    InstanceCreationDate(DCM_InstanceCreationDate),
    InstanceCreationTime(DCM_InstanceCreationTime),
    InstanceCreatorUID(DCM_InstanceCreatorUID),
    CodingSchemeIdentification(),
    TimezoneOffsetFromUTC(DCM_TimezoneOffsetFromUTC),
    StudyInstanceUID(DCM_StudyInstanceUID),
    StudyDate(DCM_StudyDate),
    StudyTime(DCM_StudyTime),
    ReferringPhysicianName(DCM_ReferringPhysicianName),
    StudyID(DCM_StudyID),
    AccessionNumber(DCM_AccessionNumber),
    StudyDescription(DCM_StudyDescription),
    PatientName(DCM_PatientName),
    PatientID(DCM_PatientID),
    IssuerOfPatientID(DCM_IssuerOfPatientID),
    PatientBirthDate(DCM_PatientBirthDate),
    PatientSex(DCM_PatientSex),
    PatientAge(DCM_PatientAge),
    PatientSize(DCM_PatientSize),
    PatientWeight(DCM_PatientWeight),
    Manufacturer(DCM_Manufacturer),
    ManufacturerModelName(DCM_ManufacturerModelName),
    DeviceSerialNumber(DCM_DeviceSerialNumber),
    SoftwareVersions(DCM_SoftwareVersions),
    SynchronizationFrameOfReferenceUID(DCM_SynchronizationFrameOfReferenceUID),
    SynchronizationTrigger(DCM_SynchronizationTrigger),
    AcquisitionTimeSynchronized(DCM_AcquisitionTimeSynchronized),
    Modality(DCM_Modality),
    SeriesInstanceUID(DCM_SeriesInstanceUID),
    SeriesNumber(DCM_SeriesNumber),
    SeriesDate(DCM_SeriesDate),
    SeriesTime(DCM_SeriesTime),
    ProtocolName(DCM_ProtocolName),
    SeriesDescription(DCM_SeriesDescription),
    ReferencedPerformedProcedureStep(DCM_ReferencedPerformedProcedureStepSequence),
    InstanceNumber(DCM_InstanceNumber),
    PreliminaryFlag(DCM_PreliminaryFlag),
    CompletionFlag(DCM_CompletionFlag),
    CompletionFlagDescription(DCM_CompletionFlagDescription),
    VerificationFlag(DCM_VerificationFlag),
    ContentDate(DCM_ContentDate),
    ContentTime(DCM_ContentTime),
    VerifyingObserver(DCM_VerifyingObserverSequence),
    PredecessorDocuments(DCM_PredecessorDocumentsSequence),
    IdenticalDocuments(DCM_IdenticalDocumentsSequence),
    PerformedProcedureCode(DCM_PerformedProcedureCodeSequence),
    CurrentRequestedProcedureEvidence(DCM_CurrentRequestedProcedureEvidenceSequence),
    PertinentOtherEvidence(DCM_PertinentOtherEvidenceSequence),
    ReferencedInstances()
{
    DCMSR_DEBUG("Initializing all DICOM header attributes");
    /* set initial values for a new SOP Instance */
    updateAttributes(OFTrue /*updateAll*/, OFFalse /*verboseMode*/);
}


DSRDocument::~DSRDocument()
{
}


void DSRDocument::clear()
{
    /* clear SR document tree */
    DocumentTree.clear();
    FinalizedFlag = OFFalse;
    /* clear enumerated values */
    PreliminaryFlagEnum = PF_invalid;
    CompletionFlagEnum = CF_invalid;
    VerificationFlagEnum = VF_invalid;
    SpecificCharacterSetEnum = CS_default;
    /* clear internal values */
    GeneratedStudyInstanceUID.clear();
    /* clear all DICOM attributes */
    SOPClassUID.clear();
    SOPInstanceUID.clear();
    SpecificCharacterSet.clear();
    InstanceCreationDate.clear();
    InstanceCreationTime.clear();
    InstanceCreatorUID.clear();
    CodingSchemeIdentification.clear();
    TimezoneOffsetFromUTC.clear();
    StudyInstanceUID.clear();
    StudyDate.clear();
    StudyTime.clear();
    ReferringPhysicianName.clear();
    StudyID.clear();
    AccessionNumber.clear();
    StudyDescription.clear();
    PatientName.clear();
    PatientID.clear();
    IssuerOfPatientID.clear();
    PatientBirthDate.clear();
    PatientSex.clear();
    PatientAge.clear();
    PatientSize.clear();
    PatientWeight.clear();
    Manufacturer.clear();
    ManufacturerModelName.clear();
    DeviceSerialNumber.clear();
    SoftwareVersions.clear();
    SynchronizationFrameOfReferenceUID.clear();
    SynchronizationTrigger.clear();
    AcquisitionTimeSynchronized.clear();
    Modality.clear();
    SeriesInstanceUID.clear();
    SeriesNumber.clear();
    SeriesDate.clear();
    SeriesTime.clear();
    ProtocolName.clear();
    SeriesDescription.clear();
    ReferencedPerformedProcedureStep.clear();
    InstanceNumber.clear();
    PreliminaryFlag.clear();
    CompletionFlag.clear();
    CompletionFlagDescription.clear();
    VerificationFlag.clear();
    ContentDate.clear();
    ContentTime.clear();
    VerifyingObserver.clear();
    PerformedProcedureCode.clear();
    /* clear list structures */
    PredecessorDocuments.clear();
    IdenticalDocuments.clear();
    CurrentRequestedProcedureEvidence.clear();
    PertinentOtherEvidence.clear();
    ReferencedInstances.clear();
}


OFBool DSRDocument::isValid()
{
    /* document is valid if the document tree is valid and ... */
    return DocumentTree.isValid() && !SOPClassUID.isEmpty() && !SOPInstanceUID.isEmpty();
}


OFBool DSRDocument::isFinalized() const
{
    return FinalizedFlag;
}


OFCondition DSRDocument::print(STD_NAMESPACE ostream &stream,
                               const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (isValid())
    {
        OFString tmpString, string2;
        /* update only some DICOM attributes */
        updateAttributes(OFFalse /*updateAll*/);
        /* check whether general SR modules are used */
        const OFBool usesGeneralSRModules = usesSRDocumentGeneralModule(getDocumentType());

        // --- print some general document information ---

        if (!(flags & PF_printNoDocumentHeader))
        {
            /* document type/title */
            DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_DOCUMENT_TYPE)
            stream << documentTypeToDocumentTitle(getDocumentType(), tmpString);
            DCMSR_PRINT_ANSI_ESCAPE_CODE(DCMSR_ANSI_ESCAPE_CODE_RESET)
            stream << OFendl << OFendl;
            /* patient related information */
            if (!PatientName.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Patient            ", " : ")
                stream << getPrintStringFromElement(PatientName, tmpString);
                OFString patientStr;
                if (!PatientSex.isEmpty())
                    patientStr += getPrintStringFromElement(PatientSex, tmpString);
                if (!PatientBirthDate.isEmpty())
                {
                    if (!patientStr.empty())
                        patientStr += ", ";
                    patientStr += dicomToReadableDate(getStringValueFromElement(PatientBirthDate, tmpString), string2);
                }
                if (!PatientID.isEmpty())
                {
                    if (!patientStr.empty())
                        patientStr += ", ";
                    patientStr += '#';
                    patientStr += getPrintStringFromElement(PatientID, tmpString);
                    if (!IssuerOfPatientID.isEmpty())
                    {
                        patientStr += ":";
                        patientStr += getPrintStringFromElement(IssuerOfPatientID, tmpString);
                    }
                }
                if (!patientStr.empty())
                    stream << " (" << patientStr << ")";
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* referring physician */
            if (!ReferringPhysicianName.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Referring Physician", " : ")
                stream << getPrintStringFromElement(ReferringPhysicianName, tmpString);
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* study-related information */
            if (!StudyDescription.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Study              ", " : ")
                stream << getPrintStringFromElement(StudyDescription, tmpString);
                if (!StudyID.isEmpty())
                    stream << " (#" << getPrintStringFromElement(StudyID, tmpString) << ")";
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* series-related information */
            if (!SeriesDescription.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Series             ", " : ")
                stream << getPrintStringFromElement(SeriesDescription, tmpString);
                if (!SeriesNumber.isEmpty())
                    stream << " (#" << getPrintStringFromElement(SeriesNumber, tmpString) << ")";
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* protocol name */
            if (!ProtocolName.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Protocol           ", " : ")
                stream << getPrintStringFromElement(ProtocolName, tmpString);
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* manufacturer and device */
            if (!Manufacturer.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Manufacturer       ", " : ")
                stream << getPrintStringFromElement(Manufacturer, tmpString);
                OFString deviceStr;
                if (!ManufacturerModelName.isEmpty())
                    deviceStr += getPrintStringFromElement(ManufacturerModelName, tmpString);
                if (!DeviceSerialNumber.isEmpty())
                {
                    if (!deviceStr.empty())
                        deviceStr += ", ";
                    deviceStr += '#';
                    deviceStr += getPrintStringFromElement(DeviceSerialNumber, tmpString);
                }
                if (!deviceStr.empty())
                    stream << " (" << deviceStr << ")";
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* not all SR IODs contain the SR Document General Module */
            if (usesGeneralSRModules)
            {
                /* Preliminary Flag */
                if (!PreliminaryFlag.isEmpty())
                {
                    DCMSR_PRINT_HEADER_FIELD_START("Preliminary Flag   ", " : ")
                    stream << getStringValueFromElement(PreliminaryFlag, tmpString);
                    DCMSR_PRINT_HEADER_FIELD_END
                }
                /* Completion Flag */
                DCMSR_PRINT_HEADER_FIELD_START("Completion Flag    ", " : ")
                stream << getStringValueFromElement(CompletionFlag, tmpString);
                DCMSR_PRINT_HEADER_FIELD_END
                if (!CompletionFlagDescription.isEmpty())
                {
                    DCMSR_PRINT_HEADER_FIELD_START("                   ", "   ")
                    stream << getPrintStringFromElement(CompletionFlagDescription, tmpString);
                    DCMSR_PRINT_HEADER_FIELD_END
                }
                /* predecessor documents */
                if (!PredecessorDocuments.isEmpty())
                {
                    DCMSR_PRINT_HEADER_FIELD_START("Predecessor Docs   ", " : ")
                    stream << PredecessorDocuments.getNumberOfInstances();
                    DCMSR_PRINT_HEADER_FIELD_END
                }
            }
            /* identical documents */
            if (!IdenticalDocuments.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Identical Docs     ", " : ")
                stream << IdenticalDocuments.getNumberOfInstances();
                DCMSR_PRINT_HEADER_FIELD_END
            }
            /* referenced instances */
            if (!ReferencedInstances.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("References Objects ", " : ")
                stream << ReferencedInstances.getNumberOfItems();
                DCMSR_PRINT_HEADER_FIELD_END
            }
            if (usesGeneralSRModules)
            {
                /* Verification Flag */
                DCMSR_PRINT_HEADER_FIELD_START("Verification Flag  ", " : ")
                stream << getStringValueFromElement(VerificationFlag, tmpString);
                DCMSR_PRINT_HEADER_FIELD_END
                /* verifying observer */
                const size_t obsCount = getNumberOfVerifyingObservers();
                for (size_t i = 1; i <= obsCount; i++)
                {
                    OFString dateTime, obsName, organization;
                    DSRCodedEntryValue obsCode;
                    if (getVerifyingObserver(i, dateTime, obsName, obsCode, organization).good())
                    {
                        if (i == 1)
                        {
                            DCMSR_PRINT_HEADER_FIELD_START("Verifying Observers", " : ")
                        } else {
                            DCMSR_PRINT_HEADER_FIELD_START("                   ", "   ")
                        }
                        stream << dicomToReadableDateTime(dateTime, tmpString) << ", " << obsName;
                        if (obsCode.isValid() || (flags & PF_printInvalidCodes))
                        {
                            stream << " ";
                            obsCode.print(stream, (flags & PF_printAllCodes) > 0 /*printCodeValue*/, flags);
                        }
                        stream << ", " << organization;
                        DCMSR_PRINT_HEADER_FIELD_END
                    }
                }
            }
            /* content date and time */
            if (!ContentDate.isEmpty() && !ContentTime.isEmpty())
            {
                DCMSR_PRINT_HEADER_FIELD_START("Content Date/Time  ", " : ")
                stream << dicomToReadableDate(getStringValueFromElement(ContentDate, tmpString), string2) << " ";
                stream << dicomToReadableTime(getStringValueFromElement(ContentTime, tmpString), string2);
                DCMSR_PRINT_HEADER_FIELD_END
            }
            stream << OFendl;
        }

        // --- dump document tree to stream ---
        result = DocumentTree.print(stream, flags);
    }
    return result;
}


OFCondition DSRDocument::checkDatasetForReading(DcmItem &dataset,
                                                E_DocumentType &documentType)
{
    OFCondition result = EC_Normal;
    OFString tmpString;
    DcmUniqueIdentifier sopClassUID(DCM_SOPClassUID);
    DcmCodeString modality(DCM_Modality);
    /* check SOP Class UID */
    result = getAndCheckElementFromDataset(dataset, sopClassUID, "1", "1", "SOPCommonModule");
    if (result.good())
    {
        documentType = sopClassUIDToDocumentType(getStringValueFromElement(sopClassUID, tmpString));
        DCMSR_DEBUG("Value of " << DcmTagWithName(DCM_SOPClassUID) << " is \"" << tmpString << "\"");
        if (documentType == DT_invalid)
        {
            DCMSR_ERROR("Value \"" << tmpString << "\" of " << DcmTagWithName(DCM_SOPClassUID) << " does not match one of the known SR document classes");
            result = SR_EC_UnknownDocumentType;
        }
        else if (!isDocumentTypeSupported(documentType))
        {
            DCMSR_ERROR("Unsupported value \"" << tmpString << "\" of " << DcmTagWithName(DCM_SOPClassUID) << " (not yet implemented)");
            result = SR_EC_UnsupportedValue;
        } else
            DCMSR_DEBUG("Type of SR document is " << documentTypeToReadableName(documentType));
    } else {
        /* no SOP Class UID means no document type */
        documentType = DT_invalid;
    }
    /* check modality */
    if (result.good())
    {
        if (usesKeyObjectDocumentSeriesModule(documentType))
            result = getAndCheckElementFromDataset(dataset, modality, "1", "1", "KeyObjectDocumentSeriesModule");
        else
            result = getAndCheckElementFromDataset(dataset, modality, "1", "1", "SRDocumentSeriesModule");
        if (result.good())
        {
            if (getStringValueFromElement(modality, tmpString) != documentTypeToModality(documentType))
            {
                DCMSR_WARN("Value \"" << tmpString << "\" of " << DcmTagWithName(DCM_Modality) << " does not match '"
                    << documentTypeToModality(documentType) << "' for " << documentTypeToReadableName(documentType));
            }
        }
    }
    return result;
}


OFCondition DSRDocument::read(DcmItem &dataset,
                              const size_t flags)
{
    OFCondition result = EC_Normal;
    E_DocumentType documentType = DT_invalid;
    DCMSR_DEBUG("Reading SR document from DICOM dataset");
    /* re-initialize SR document */
    clear();
    /* check SOP Class UID and modality first */
    result = checkDatasetForReading(dataset, documentType);
    /* dataset is OK */
    if (result.good())
    {
        OFString tmpString;

        /* type 3 element and attributes which have already been checked are not checked */

        // --- SOP Common Module ---
        getElementFromDataset(dataset, SOPClassUID);   /* already checked */
        getAndCheckElementFromDataset(dataset, SOPInstanceUID, "1", "1", "SOPCommonModule");
        getAndCheckElementFromDataset(dataset, SpecificCharacterSet, "1-n", "1C", "SOPCommonModule");
        getStringValueFromElement(SpecificCharacterSet, tmpString, -1 /* all components */);
        /* currently, the VR checker in 'dcmdata' only supports ASCII and Latin-1 */
        if (!tmpString.empty() && (tmpString != "ISO_IR 6") && (tmpString != "ISO_IR 100"))
            DCMSR_WARN("The VR checker does not support the value \"" << tmpString << "\" of " << DcmTagWithName(DCM_SpecificCharacterSet));
        getAndCheckElementFromDataset(dataset, InstanceCreationDate, "1", "3", "SOPCommonModule");
        getAndCheckElementFromDataset(dataset, InstanceCreationTime, "1", "3", "SOPCommonModule");
        getAndCheckElementFromDataset(dataset, InstanceCreatorUID, "1", "3", "SOPCommonModule");
        CodingSchemeIdentification.read(dataset, flags);
        if (requiresTimezoneModule(documentType))
        {
            // --- Timezone Module ---
            getAndCheckElementFromDataset(dataset, TimezoneOffsetFromUTC, "1", "1", "TimezoneModule");
        } else {
            // --- SOP Common Module ---
            getAndCheckElementFromDataset(dataset, TimezoneOffsetFromUTC, "1", "3", "SOPCommonModule");
        }

        // --- General Study and Patient Module ---

        /* the character set has already been read above (a missing one is not an error here),
         * and a single value that cannot be used should not affect all other values */
        result = readStudyData(dataset, flags | RF_ignoreCharacterSet | RF_ignoreUnexpectedVR);

        if (requiresEnhancedEquipmentModule(documentType))
        {
            // --- Enhanced General Equipment Module ---
            getAndCheckElementFromDataset(dataset, Manufacturer, "1", "1", "EnhancedGeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, ManufacturerModelName, "1", "1", "EnhancedGeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, DeviceSerialNumber, "1", "1", "EnhancedGeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, SoftwareVersions, "1-n", "1", "EnhancedGeneralEquipmentModule");
        } else {
            // --- General Equipment Module ---
            getAndCheckElementFromDataset(dataset, Manufacturer, "1", "2", "GeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, ManufacturerModelName, "1", "3", "GeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, DeviceSerialNumber, "1", "3", "GeneralEquipmentModule");
            getAndCheckElementFromDataset(dataset, SoftwareVersions, "1-n", "3", "GeneralEquipmentModule");
        }

        // --- Synchronization Module ---
        if (requiresSynchronizationModule(documentType) /* either the IOD requires this module */ ||
            dataset.tagExistsWithValue(DCM_SynchronizationFrameOfReferenceUID) || dataset.tagExistsWithValue(DCM_SynchronizationTrigger) ||
            dataset.tagExistsWithValue(DCM_AcquisitionTimeSynchronized) /* or all attributes should be absent */ )
        {
            getAndCheckElementFromDataset(dataset, SynchronizationFrameOfReferenceUID, "1", "1", "SynchronizationModule");
            getAndCheckElementFromDataset(dataset, SynchronizationTrigger, "1", "1", "SynchronizationModule");
            getAndCheckElementFromDataset(dataset, AcquisitionTimeSynchronized, "1", "1", "SynchronizationModule");
        }

        // --- SR Document Series Module / Key Object Document Series Module ---
        if (result.good())
        {
            if (usesKeyObjectDocumentSeriesModule(documentType))
                result = readKeyObjectDocumentSeriesModule(dataset, flags);
            else
                result = readSRDocumentSeriesModule(dataset, flags);
        }

        // --- SR Document General Module / Key Object Document Module ---
        if (result.good())
        {
            if (usesKeyObjectDocumentModule(documentType))
                result = readKeyObjectDocumentModule(dataset, flags);
            else
                result = readSRDocumentGeneralModule(dataset, documentType, flags);
        }

        /* update internal enumerated value and check Specific Character Set */
        getStringValueFromElement(SpecificCharacterSet, tmpString, -1 /* all components */);
        SpecificCharacterSetEnum = definedTermToCharacterSet(tmpString);
        /* there is not always a mapping to HTML/XML, so also check for a valid character set */
        if ((SpecificCharacterSetEnum == CS_invalid) && !DcmSpecificCharacterSet::isValidCharacterSet(tmpString))
            printUnknownValueWarningMessage(DCM_SpecificCharacterSet, tmpString.c_str());

        /* read SR document tree */
        if (result.good())
            result = DocumentTree.read(dataset, documentType, flags);
    }
    return result;
}


OFCondition DSRDocument::readSRDocumentSeriesModule(DcmItem &dataset,
                                                    const size_t /*flags*/)
{
    getElementFromDataset(dataset, Modality);   /* already checked */
    getAndCheckElementFromDataset(dataset, SeriesInstanceUID, "1", "1", "SRDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesNumber, "1", "1", "SRDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesDate, "1", "3", "SRDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesTime, "1", "3", "SRDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, ProtocolName, "1", "3", "SRDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesDescription, "1", "3", "SRDocumentSeriesModule");
    /* need to check sequence in two steps (avoids additional getAndCheck... method) */
    const OFCondition searchCond = getElementFromDataset(dataset, ReferencedPerformedProcedureStep);
    checkElementValue(ReferencedPerformedProcedureStep, "1", "2", searchCond, "SRDocumentSeriesModule");
    /* remove possible signature sequences */
    removeAttributeFromSequence(ReferencedPerformedProcedureStep, DCM_MACParametersSequence);
    removeAttributeFromSequence(ReferencedPerformedProcedureStep, DCM_DigitalSignaturesSequence);
    /* always return success */
    return EC_Normal;
}


OFCondition DSRDocument::readKeyObjectDocumentSeriesModule(DcmItem &dataset,
                                                           const size_t /*flags*/)
{
    getElementFromDataset(dataset, Modality);   /* already checked */
    getAndCheckElementFromDataset(dataset, SeriesInstanceUID, "1", "1", "KeyObjectDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesNumber, "1", "1", "KeyObjectDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesDate, "1", "3", "KeyObjectDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesTime, "1", "3", "KeyObjectDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, ProtocolName, "1", "3", "KeyObjectDocumentSeriesModule");
    getAndCheckElementFromDataset(dataset, SeriesDescription, "1", "3", "KeyObjectDocumentSeriesModule");
    /* need to check sequence in two steps (avoids additional getAndCheck... method) */
    const OFCondition searchCond = getElementFromDataset(dataset, ReferencedPerformedProcedureStep);
    checkElementValue(ReferencedPerformedProcedureStep, "1", "2", searchCond, "KeyObjectDocumentSeriesModule");
    /* remove possible signature sequences */
    removeAttributeFromSequence(ReferencedPerformedProcedureStep, DCM_MACParametersSequence);
    removeAttributeFromSequence(ReferencedPerformedProcedureStep, DCM_DigitalSignaturesSequence);
    /* always return success */
    return EC_Normal;
}


OFCondition DSRDocument::readSRDocumentGeneralModule(DcmItem &dataset,
                                                     const E_DocumentType documentType,
                                                     const size_t flags)
{
    OFString tmpString;
    OFCondition result = EC_Normal;
    getAndCheckElementFromDataset(dataset, InstanceNumber, "1", "1", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, ContentDate, "1", "1", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, ContentTime, "1", "1", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, PreliminaryFlag, "1", "3", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, CompletionFlag, "1", "1", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, CompletionFlagDescription, "1", "3", "SRDocumentGeneralModule");
    getAndCheckElementFromDataset(dataset, VerificationFlag, "1", "1", "SRDocumentGeneralModule");
    const OFCondition obsSearchCond = getElementFromDataset(dataset, VerifyingObserver);
    result = readReferenceList(PredecessorDocuments, dataset, "1C", flags);
    /* need to check sequence in two steps (avoids additional getAndCheck... method) */
    const OFCondition searchCond = getElementFromDataset(dataset, PerformedProcedureCode);
    checkElementValue(PerformedProcedureCode, "1-n", "2", searchCond, "SRDocumentGeneralModule");
    if (result.good())
        result = readReferenceList(PertinentOtherEvidence, dataset, "1C", flags);
    ReferencedInstances.read(dataset, flags);
    if (result.good())
        result = readReferenceList(IdenticalDocuments, dataset, "1C", flags);
    if (result.good())
        result = readReferenceList(CurrentRequestedProcedureEvidence, dataset, "1C", flags);
    /* remove possible signature sequences */
    removeAttributeFromSequence(VerifyingObserver, DCM_MACParametersSequence);
    removeAttributeFromSequence(VerifyingObserver, DCM_DigitalSignaturesSequence);
    removeAttributeFromSequence(PerformedProcedureCode, DCM_MACParametersSequence);
    removeAttributeFromSequence(PerformedProcedureCode, DCM_DigitalSignaturesSequence);
    /* get and check Preliminary Flag (if present) */
    if (!PreliminaryFlag.isEmpty())
    {
        PreliminaryFlagEnum = enumeratedValueToPreliminaryFlag(getStringValueFromElement(PreliminaryFlag, tmpString));
        if (PreliminaryFlagEnum == PF_invalid)
            printUnknownValueWarningMessage(DCM_PreliminaryFlag, tmpString.c_str());
    }
    /* get and check Completion Flag */
    CompletionFlagEnum = enumeratedValueToCompletionFlag(getStringValueFromElement(CompletionFlag, tmpString));
    if (CompletionFlagEnum == CF_invalid)
        printUnknownValueWarningMessage(DCM_CompletionFlag, tmpString.c_str());
    else if ((documentType == DT_XRayRadiationDoseSR) && (CompletionFlagEnum != CF_Complete))
        DCMSR_WARN("Invalid value for " << DcmTagWithName(DCM_CompletionFlag) << ", should be 'COMPLETE' for X-Ray Radiation Dose SR");
    /* get and check Verification Flag / Verifying Observer Sequence */
    VerificationFlagEnum = enumeratedValueToVerificationFlag(getStringValueFromElement(VerificationFlag, tmpString));
    if (VerificationFlagEnum == VF_invalid)
        printUnknownValueWarningMessage(DCM_VerificationFlag, tmpString.c_str());
    else if ((VerificationFlagEnum == VF_Unverified) && obsSearchCond.good())
    {
        /* sequence should be absent (type 1C), check whether it is empty or not */
        if (VerifyingObserver.isEmpty())
            DCMSR_WARN(DcmTagWithName(DCM_VerifyingObserverSequence) << " present but empty although "
                << DcmTagWithName(DCM_VerificationFlag) << " is 'UNVERIFIED'");
        else
            DCMSR_WARN(DcmTagWithName(DCM_VerifyingObserverSequence) << " contains items although "
                << DcmTagWithName(DCM_VerificationFlag) << " is 'UNVERIFIED'");
    }
    else if (VerificationFlagEnum == VF_Verified)
        checkElementValue(VerifyingObserver, "1-n", "1", obsSearchCond, "SRDocumentGeneralModule");
    return result;
}


OFCondition DSRDocument::readKeyObjectDocumentModule(DcmItem &dataset,
                                                     const size_t flags)
{
    getAndCheckElementFromDataset(dataset, InstanceNumber, "1", "1", "KeyObjectDocumentModule");
    getAndCheckElementFromDataset(dataset, ContentDate, "1", "1", "KeyObjectDocumentModule");
    getAndCheckElementFromDataset(dataset, ContentTime, "1", "1", "KeyObjectDocumentModule");
    OFCondition result = readReferenceList(IdenticalDocuments, dataset, "1C", flags);
    if (result.good())
        result = readReferenceList(CurrentRequestedProcedureEvidence, dataset, "1", flags);
    if (result.good())
        checkKeyObjectDocumentIdenticalDocuments(IdenticalDocuments, CurrentRequestedProcedureEvidence);
    return result;
}


OFCondition DSRDocument::copyAndConvertAttributes(DcmItem &dataset,
                                                  const OFVector<DcmTagKey> &tagKeys,
                                                  const size_t flags,
                                                  DcmItem &attributes)
{
    OFCondition result = EC_Normal;
    /* determine the character set of this document (old) and of the dataset (new) */
    OFString oldCharset, newCharset;
    getStringValueFromElement(SpecificCharacterSet, oldCharset, -1 /* all components */);
    /* also copy the character set, since it is needed when checking the values */
    dataset.findAndInsertCopyOfElement(DCM_SpecificCharacterSet, &attributes);
    attributes.findAndGetOFStringArray(DCM_SpecificCharacterSet, newCharset);
    /* some implementations write "ISO_IR 6" for ASCII, although it is not a defined term in DICOM */
    if (oldCharset == "ISO_IR 6")
        oldCharset.clear();
    if (newCharset == "ISO_IR 6")
        newCharset.clear();
    const OFBool sameCharset = DcmSpecificCharacterSet::isSameCharacterSet(oldCharset, newCharset);
    /* copy the given attributes, those that are missing in the dataset are skipped */
    for (size_t i = 0; (i < tagKeys.size()) && result.good(); ++i)
    {
        DcmElement *element = NULL;
        if (dataset.findAndGetElement(tagKeys[i], element, OFFalse /*searchIntoSub*/, OFTrue /*createCopy*/).good())
        {
            result = attributes.insert(element);
            if (result.bad())
                delete element;
            /* the patient and study cannot be identified if the VR is not as expected (e.g. UN) */
            else if (!(flags & RF_ignoreUnexpectedVR) &&
                (((tagKeys[i] == DCM_PatientID) && (element->ident() != EVR_LO)) ||
                ((tagKeys[i] == DCM_IssuerOfPatientID) && (element->ident() != EVR_LO)) ||
                ((tagKeys[i] == DCM_StudyInstanceUID) && (element->ident() != EVR_UI))))
            {
                DCMSR_ERROR(DcmTagWithName(tagKeys[i]) << " has unexpected VR " << DcmVR(element->ident()).getVRName());
                result = EC_UnexpectedVR;
            }
        }
    }
    /* the document has not been changed so far, this is only done after all checks passed */
    if (result.good() && !(flags & RF_ignoreCharacterSet))
    {
        /* check whether the copied values can be used with the character set of the dataset,
         * and whether any of them depends on the character set (affected element) */
        DcmElement *affectedElement = NULL;
        OFOStringStream stream;
        result = checkCharacterSet(attributes, newCharset, oldCharset, affectedElement, stream);
        if (result.bad())
        {
            stream << OFStringStream_ends;
            OFSTRINGSTREAM_GETOFSTRING(stream, message)
            /* values with an unknown encoding cannot be converted, so they are only accepted unchanged */
            const OFBool canBeAccepted = oldCharset.empty() || (affectedElement == NULL) ||
                (sameCharset && !(flags & RF_convertCharacterSet));
            if ((flags & RF_acceptInvalidCharacterSet) && canBeAccepted)
            {
                DCMSR_WARN(message << ", accepting it anyway");
                result = EC_Normal;
            } else
                DCMSR_ERROR(message);
        }
        /* the document has no character set yet, so use the one of the dataset */
        if (result.good() && oldCharset.empty() && !newCharset.empty())
        {
            DCMSR_DEBUG("Taking over value \"" << newCharset << "\" of " << DcmTagWithName(DCM_SpecificCharacterSet) << " from dataset");
            result = setSpecificCharacterSet(newCharset, OFFalse /* check */);
        }
        /* the character sets are different, which only matters if there is an affected element */
        else if (result.good() && !oldCharset.empty() && !sameCharset && (affectedElement != NULL))
        {
            const OFString message = "from " + (newCharset.empty() ? OFString("ASCII") : "character set \"" + newCharset + "\"")
                + " to character set \"" + oldCharset + "\"";
            if (flags & RF_convertCharacterSet)
            {
                DCMSR_DEBUG("Converting attribute values " << message);
                DcmSpecificCharacterSet converter;
                result = converter.selectCharacterSet(newCharset, oldCharset);
                if (result.good())
                    result = attributes.convertCharacterSet(converter);
                /* the copied character set should always match the copied values */
                if (result.good())
                    result = attributes.putAndInsertOFStringArray(DCM_SpecificCharacterSet, oldCharset);
                if (result.bad())
                    DCMSR_ERROR("Cannot convert attribute values " << message << ": " << result.text());
            } else {
                DCMSR_ERROR("Value of " << DcmTagWithName(affectedElement->getTag()) << " has to be converted " << message << " first");
                result = SR_EC_IncompatibleCharacterSet;
            }
        }
    }
    return result;
}


OFBool DSRDocument::isDifferentPatient(DcmItem &dataset) const
{
    OFBool result = OFFalse;
    OFString documentCharset, datasetCharset;
    getStringValueFromElement(SpecificCharacterSet, documentCharset, -1 /* all components */);
    dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, datasetCharset);
    const DcmLongString *elements[] = { &PatientID, &IssuerOfPatientID };
    const size_t numElements = sizeof(elements) / sizeof(elements[0]);
    for (size_t i = 0; (i < numElements) && !result; ++i)
    {
        OFString documentValue, datasetValue;
        getStringValueFromElement(*elements[i], documentValue);
        getValueWithSameVR(dataset, *elements[i], datasetValue);
        /* a missing value does not mean that the patient is different */
        if (!documentValue.empty() && !datasetValue.empty())
        {
            /* the same applies to values that cannot be compared */
            OFBool sameText = OFFalse;
            result = DcmSpecificCharacterSet::compareStrings(documentValue, documentCharset, datasetValue, datasetCharset, sameText).good() && !sameText;
        }
    }
    return result;
}


OFBool DSRDocument::isDifferentStudy(DcmItem &dataset) const
{
    OFString documentUID, datasetUID;
    getStringValueFromElement(StudyInstanceUID, documentUID);
    getValueWithSameVR(dataset, StudyInstanceUID, datasetUID);
    /* a UID that has been generated for this document does not refer to an existing study */
    return !documentUID.empty() && !datasetUID.empty() && (documentUID != datasetUID) && (documentUID != GeneratedStudyInstanceUID);
}


void DSRDocument::clearPatientData()
{
    PatientName.clear();
    PatientID.clear();
    IssuerOfPatientID.clear();
    PatientBirthDate.clear();
    PatientSex.clear();
}


void DSRDocument::clearStudyData()
{
    StudyInstanceUID.clear();
    StudyDate.clear();
    StudyTime.clear();
    ReferringPhysicianName.clear();
    StudyID.clear();
    AccessionNumber.clear();
    StudyDescription.clear();
    /* also need to clear the attributes from the Patient Study Module */
    PatientAge.clear();
    PatientSize.clear();
    PatientWeight.clear();
}


void DSRDocument::readPatientModule(DcmItem &dataset)
{
    // --- Patient Module ---
    getAndCheckElementFromDataset(dataset, PatientName, "1", "2", "PatientModule");
    getAndCheckElementFromDataset(dataset, PatientID, "1", "2", "PatientModule");
    getAndCheckElementFromDataset(dataset, IssuerOfPatientID, "1", "3", "PatientModule");
    getAndCheckElementFromDataset(dataset, PatientBirthDate, "1", "2", "PatientModule");
    getAndCheckElementFromDataset(dataset, PatientSex, "1", "2", "PatientModule");
}


OFCondition DSRDocument::readPatientData(DcmItem &dataset,
                                         const size_t flags)
{
    /* copy all attributes from below and convert them if needed (the dataset is not changed) */
    /* NB: this list should be in sync with DSRConsistencyChecker::checkPatientData() */
    static const OFVector<DcmTagKey> tagKeys = { DCM_PatientName, DCM_PatientID, DCM_IssuerOfPatientID, DCM_PatientBirthDate, DCM_PatientSex };
    DcmDataset attributes;
    OFCondition result = copyAndConvertAttributes(dataset, tagKeys, flags, attributes);
    if (result.good())
    {
        /* do not mix data of different patients, since some attributes might be missing in the dataset */
        if (isDifferentPatient(attributes))
        {
            DCMSR_DEBUG("Dataset belongs to a different patient, clearing patient data of the document");
            clearPatientData();
        }
        readPatientModule(attributes);
    }
    return result;
}


OFCondition DSRDocument::readStudyData(DcmItem &dataset,
                                       const size_t flags)
{
    /* copy all attributes from below (including patient data) and convert them if needed */
    /* NB: this list should be in sync with DSRConsistencyChecker::checkStudyData() */
    static const OFVector<DcmTagKey> tagKeys =
    {
        DCM_StudyInstanceUID,  DCM_StudyDate,        DCM_StudyTime,        DCM_ReferringPhysicianName,
        DCM_StudyID,           DCM_AccessionNumber,  DCM_StudyDescription, DCM_PatientAge,
        DCM_PatientSize,       DCM_PatientWeight,    DCM_PatientName,      DCM_PatientID,
        DCM_IssuerOfPatientID, DCM_PatientBirthDate, DCM_PatientSex
    };
    DcmDataset attributes;
    OFCondition result = copyAndConvertAttributes(dataset, tagKeys, flags, attributes);
    if (result.good())
    {
        /* do not mix data of different patients or studies, see also readPatientData() */
        if (isDifferentPatient(attributes))
        {
            DCMSR_DEBUG("Dataset belongs to a different patient, clearing patient and study data of the document");
            clearPatientData();
            clearStudyData();
        }
        else if (isDifferentStudy(attributes))
        {
            DCMSR_DEBUG("Dataset belongs to a different study, clearing study data of the document");
            clearStudyData();
        }
        // --- General Study Module ---
        getAndCheckElementFromDataset(attributes, StudyInstanceUID, "1", "1", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, StudyDate, "1", "2", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, StudyTime, "1", "2", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, ReferringPhysicianName, "1", "2", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, StudyID, "1", "2", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, AccessionNumber, "1", "2", "GeneralStudyModule");
        getAndCheckElementFromDataset(attributes, StudyDescription, "1", "3", "GeneralStudyModule");
        // --- Patient Study Module ---
        getAndCheckElementFromDataset(attributes, PatientAge, "1", "3", "PatientStudyModule");
        getAndCheckElementFromDataset(attributes, PatientSize, "1", "3", "PatientStudyModule");
        getAndCheckElementFromDataset(attributes, PatientWeight, "1", "3", "PatientStudyModule");
        /* also read data from Patient Module */
        readPatientModule(attributes);
    }
    return result;
}


OFCondition DSRDocument::write(DcmItem &dataset,
                               DcmStack *markedItems)
{
    OFCondition result = EC_Normal;
    /* only write valid documents */
    if (isValid())
    {
        DCMSR_DEBUG("Writing SR document to DICOM dataset");
        /* update all DICOM attributes */
        updateAttributes();

        /* write general document attributes */

        // --- SOP Common Module ---
        addElementToDataset(result, dataset, new DcmUniqueIdentifier(SOPClassUID), "1", "1", "SOPCommonModule");
        addElementToDataset(result, dataset, new DcmUniqueIdentifier(SOPInstanceUID), "1", "1", "SOPCommonModule");
        /* never write Specific Character Set for ASCII (default character repertoire) */
        if (SpecificCharacterSetEnum != CS_ASCII)
            addElementToDataset(result, dataset, new DcmCodeString(SpecificCharacterSet), "1-n", "1C", "SOPCommonModule");
        addElementToDataset(result, dataset, new DcmDate(InstanceCreationDate), "1", "3", "SOPCommonModule");
        addElementToDataset(result, dataset, new DcmTime(InstanceCreationTime), "1", "3", "SOPCommonModule");
        addElementToDataset(result, dataset, new DcmUniqueIdentifier(InstanceCreatorUID), "1", "3", "SOPCommonModule");
        CodingSchemeIdentification.write(dataset);
        if (requiresTimezoneModule(getDocumentType()))
        {
            // --- Timezone Module ---
            addElementToDataset(result, dataset, new DcmShortString(TimezoneOffsetFromUTC), "1", "1", "TimezoneModule");
        } else {
            // --- SOP Common Module ---
            addElementToDataset(result, dataset, new DcmShortString(TimezoneOffsetFromUTC), "1", "3", "SOPCommonModule");
        }

        // --- General Study Module ---
        addElementToDataset(result, dataset, new DcmUniqueIdentifier(StudyInstanceUID), "1", "1", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmDate(StudyDate), "1", "2", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmTime(StudyTime), "1", "2", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmPersonName(ReferringPhysicianName), "1", "2", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmShortString(StudyID), "1", "2", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmShortString(AccessionNumber), "1", "2", "GeneralStudyModule");
        addElementToDataset(result, dataset, new DcmLongString(StudyDescription), "1", "3", "GeneralStudyModule");

        // --- Patient Module ---
        addElementToDataset(result, dataset, new DcmPersonName(PatientName), "1", "2", "PatientModule");
        addElementToDataset(result, dataset, new DcmLongString(PatientID), "1", "2", "PatientModule");
        addElementToDataset(result, dataset, new DcmLongString(IssuerOfPatientID), "1", "3", "PatientModule");
        addElementToDataset(result, dataset, new DcmDate(PatientBirthDate), "1", "2", "PatientModule");
        addElementToDataset(result, dataset, new DcmCodeString(PatientSex), "1", "2", "PatientModule");

        // --- Patient Study Module ---
        addElementToDataset(result, dataset, new DcmAgeString(PatientAge), "1", "3", "PatientStudyModule");
        addElementToDataset(result, dataset, new DcmDecimalString(PatientSize), "1", "3", "PatientStudyModule");
        addElementToDataset(result, dataset, new DcmDecimalString(PatientWeight), "1", "3", "PatientStudyModule");

        if (requiresEnhancedEquipmentModule(getDocumentType()))
        {
            // --- Enhanced General Equipment Module ---
            addElementToDataset(result, dataset, new DcmLongString(Manufacturer), "1", "1", "EnhancedGeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(ManufacturerModelName), "1", "1", "EnhancedGeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(DeviceSerialNumber), "1", "1", "EnhancedGeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(SoftwareVersions), "1-n", "1", "EnhancedGeneralEquipmentModule");
        } else {
            // --- General Equipment Module ---
            addElementToDataset(result, dataset, new DcmLongString(Manufacturer), "1", "2", "GeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(ManufacturerModelName), "1", "3", "GeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(DeviceSerialNumber), "1", "3", "GeneralEquipmentModule");
            addElementToDataset(result, dataset, new DcmLongString(SoftwareVersions), "1-n", "3", "GeneralEquipmentModule");
        }

        // --- Synchronization Module ---
        if (requiresSynchronizationModule(getDocumentType()) /* module required for some IODs */ ||
            !SynchronizationFrameOfReferenceUID.isEmpty() || !SynchronizationTrigger.isEmpty() || !AcquisitionTimeSynchronized.isEmpty())
        {
            addElementToDataset(result, dataset, new DcmUniqueIdentifier(SynchronizationFrameOfReferenceUID), "1", "1", "SynchronizationModule");
            addElementToDataset(result, dataset, new DcmCodeString(SynchronizationTrigger), "1", "1", "SynchronizationModule");
            addElementToDataset(result, dataset, new DcmCodeString(AcquisitionTimeSynchronized), "1", "1", "SynchronizationModule");
        }

        // --- SR Document Series Module / Key Object Document Series Module ---
        if (result.good())
        {
            if (usesKeyObjectDocumentSeriesModule(getDocumentType()))
                result = writeKeyObjectDocumentSeriesModule(dataset);
            else
                result = writeSRDocumentSeriesModule(dataset);
        }

        // --- SR Document General Module / Key Object Document Module ---
        if (result.good())
        {
            if (usesKeyObjectDocumentModule(getDocumentType()))
                result = writeKeyObjectDocumentModule(dataset);
            else
                result = writeSRDocumentGeneralModule(dataset);
        }

        /* write SR document tree */
        if (result.good())
            result = DocumentTree.write(dataset, markedItems);
    } else
        result = SR_EC_InvalidDocument;
    return result;
}


OFCondition DSRDocument::readXML(const OFString &filename,
                                 const size_t flags)
{
    DSRXMLDocument doc;
    DCMSR_DEBUG("Reading SR document from XML format");
    /* read, parse and validate XML document */
    OFCondition result = doc.read(filename, flags);
    if (result.good())
    {
        /* re-initialize SR document */
        clear();
        /* start with document root node */
        DSRXMLCursor cursor(doc.getRootNode());
        /* check whether we really parse a "report" document */
        result = doc.checkNode(cursor, "report");
        if (result.good())
        {
            /* goto sub-element "sopclass" (first child node!) */
            result = doc.checkNode(cursor.gotoChild(), "sopclass");
            if (result.good())
            {
                /* determine document type (SOP Class) */
                result = doc.getElementFromAttribute(cursor, SOPClassUID, "uid");
                if (result.good())
                {
                    OFString sopClassUID;
                    getSOPClassUID(sopClassUID);
                    /* change document type (also checks for support) */
                    result = changeDocumentType(sopClassUIDToDocumentType(sopClassUID));
                    if (result.good())
                    {
                        /* proceed with document header */
                        result = readXMLDocumentHeader(doc, cursor.gotoNext(), flags);
                    } else {
                        OFString tmpString;
                        DCMSR_ERROR("Unknown/unsupported value \"" << sopClassUID << "\" of XML attribute 'uid' in "
                            << DSRXMLDocument::getNodeLocation(cursor, tmpString));
                    }
                }
            }
        }
    }
    return result;
}


OFCondition DSRDocument::writeSRDocumentSeriesModule(DcmItem &dataset)
{
    OFCondition result = EC_Normal;
    addElementToDataset(result, dataset, new DcmCodeString(Modality), "1", "1", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmUniqueIdentifier(SeriesInstanceUID), "1", "1", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmIntegerString(SeriesNumber), "1", "1", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmDate(SeriesDate), "1", "3", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmTime(SeriesTime), "1", "3", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmLongString(ProtocolName), "1", "3", "SRDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmLongString(SeriesDescription), "1", "3", "SRDocumentSeriesModule");
    /* always write empty sequence since not yet fully supported */
    ReferencedPerformedProcedureStep.clear();
    addElementToDataset(result, dataset, new DcmSequenceOfItems(ReferencedPerformedProcedureStep), "1", "2", "SRDocumentSeriesModule");
    return result;
}


OFCondition DSRDocument::writeKeyObjectDocumentSeriesModule(DcmItem &dataset)
{
    OFCondition result = EC_Normal;
    addElementToDataset(result, dataset, new DcmCodeString(Modality), "1", "1", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmUniqueIdentifier(SeriesInstanceUID), "1", "1", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmIntegerString(SeriesNumber), "1", "1", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmDate(SeriesDate), "1", "3", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmTime(SeriesTime), "1", "3", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmLongString(ProtocolName), "1", "3", "KeyObjectDocumentSeriesModule");
    addElementToDataset(result, dataset, new DcmLongString(SeriesDescription), "1", "3", "KeyObjectDocumentSeriesModule");
    /* always write empty sequence since not yet fully supported */
    ReferencedPerformedProcedureStep.clear();
    addElementToDataset(result, dataset, new DcmSequenceOfItems(ReferencedPerformedProcedureStep), "1", "2", "KeyObjectDocumentSeriesModule");
    return result;
}


OFCondition DSRDocument::writeSRDocumentGeneralModule(DcmItem &dataset)
{
    OFCondition result = EC_Normal;
    /* check particular values */
    if ((getDocumentType() == DT_XRayRadiationDoseSR) && (CompletionFlagEnum != CF_Complete))
        DCMSR_WARN("Invalid value for " << DcmTagWithName(DCM_CompletionFlag) << ", should be 'COMPLETE' for X-Ray Radiation Dose SR");
    addElementToDataset(result, dataset, new DcmIntegerString(InstanceNumber), "1", "1", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmDate(ContentDate), "1", "1", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmTime(ContentTime), "1", "1", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmCodeString(PreliminaryFlag), "1", "3", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmCodeString(CompletionFlag), "1", "1", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmLongString(CompletionFlagDescription), "1", "3", "SRDocumentGeneralModule");
    addElementToDataset(result, dataset, new DcmCodeString(VerificationFlag), "1", "1", "SRDocumentGeneralModule");
    if (VerificationFlagEnum == VF_Verified)
        addElementToDataset(result, dataset, new DcmSequenceOfItems(VerifyingObserver), "1-n", "1", "SRDocumentGeneralModule");
    if (result.good())
        PredecessorDocuments.write(dataset);    /* optional */
    /* always write empty sequence since not yet fully supported */
    PerformedProcedureCode.clear();
    addElementToDataset(result, dataset, new DcmSequenceOfItems(PerformedProcedureCode), "1-n", "2", "SRDocumentGeneralModule");
    if (result.good())
        result = PertinentOtherEvidence.write(dataset);
    if (result.good())
        result = ReferencedInstances.write(dataset);
    if (result.good())
        IdenticalDocuments.write(dataset);      /* optional */
    if (result.good())
        result = CurrentRequestedProcedureEvidence.write(dataset);
    return result;
}


OFCondition DSRDocument::writeKeyObjectDocumentModule(DcmItem &dataset)
{
    OFCondition result = EC_Normal;
    addElementToDataset(result, dataset, new DcmIntegerString(InstanceNumber), "1", "1", "KeyObjectDocumentModule");
    addElementToDataset(result, dataset, new DcmDate(ContentDate), "1", "1", "KeyObjectDocumentModule");
    addElementToDataset(result, dataset, new DcmTime(ContentTime), "1", "1", "KeyObjectDocumentModule");
    if (result.good())
    {
        /* type 1C, condition not checked by the write() method of the list */
        if (checkKeyObjectDocumentIdenticalDocuments(IdenticalDocuments, CurrentRequestedProcedureEvidence))
            IdenticalDocuments.write(dataset);
        else
            result = SR_EC_MandatoryAttributeMissing;
    }
    if (result.good())
    {
        /* type 1, but not checked by the write() method of the list */
        if (CurrentRequestedProcedureEvidence.isEmpty())
        {
            /* report missing "type 1" attribute (same message as in addElementToDataset()) */
            result = SR_EC_MandatoryAttributeMissing;
            checkElementValue(NULL, DCM_CurrentRequestedProcedureEvidenceSequence, "1-n", "1", result, "KeyObjectDocumentModule");
        } else
            result = CurrentRequestedProcedureEvidence.write(dataset);
    }
    return result;
}


OFCondition DSRDocument::readXMLDocumentHeader(DSRXMLDocument &doc,
                                               DSRXMLCursor cursor,
                                               const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (doc.valid() && cursor.valid())
    {
        result = EC_Normal;
        /* iterate over all nodes */
        while (cursor.valid() && result.good())
        {
            /* check for known element tags */
            if (doc.matchNode(cursor, "charset"))
            {
                /* use "charset" to decode special characters (has to be at the beginning) */
                if (!doc.encodingHandlerValid())
                {
                    OFString tmpString, locString;
                    /* check for known character set */
                    setSpecificCharacterSet(doc.getStringFromNodeContent(cursor, tmpString));
                    if (tmpString.empty())
                        DCMSR_WARN("Empty XML element " << DSRXMLDocument::getNodeLocation(cursor, locString) << ", ignoring");
                    else {
                        const char *encString = characterSetToXMLName(SpecificCharacterSetEnum);
                        if ((strcmp(encString, "?") == 0) || doc.setEncodingHandler(encString).bad())
                            DCMSR_WARN("Reading unknown/unsupported value \"" << tmpString << "\" of XML element "
                                << DSRXMLDocument::getNodeLocation(cursor, locString));
                    }
                } else {
                    /* only one "charset" node allowed */
                    doc.printUnexpectedNodeWarning(cursor);
                }
            }
            else if (doc.matchNode(cursor, "timezone"))
            {
                doc.getElementFromNodeContent(cursor, TimezoneOffsetFromUTC, NULL, OFTrue /*encoding*/);
            }
            else if (doc.matchNode(cursor, "modality"))
            {
                OFString tmpString, locString;
                /* compare the XML node content */
                if (doc.getStringFromNodeContent(cursor, tmpString) != documentTypeToModality(getDocumentType()))
                    DCMSR_WARN("Incorrect value \"" << tmpString << "\" of XML element "
                        << DSRXMLDocument::getNodeLocation(cursor, locString) << ", '"
                        << documentTypeToModality(getDocumentType()) << "' expected, ignoring");
            }
            else if (doc.matchNode(cursor, "device"))
            {
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "manufacturer", OFFalse /*required*/), Manufacturer, NULL, OFTrue /*encoding*/);
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "model"), ManufacturerModelName, NULL, OFTrue /*encoding*/);
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "serial", OFFalse /*required*/), DeviceSerialNumber, NULL, OFTrue /*encoding*/);
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "version", OFFalse /*required*/), SoftwareVersions, NULL, OFTrue /*encoding*/);
            }
            else if (doc.matchNode(cursor, "manufacturer"))
                doc.getElementFromNodeContent(cursor, Manufacturer, "manufacturer", OFTrue /*encoding*/);
            else if (doc.matchNode(cursor, "synchronization"))
            {
                doc.getElementFromAttribute(cursor, SynchronizationFrameOfReferenceUID, "uid");
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "trigger"), SynchronizationTrigger);
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "acquisitiontime"), AcquisitionTimeSynchronized);
            }
            else if (doc.matchNode(cursor, "referringphysician"))
            {
                /* goto sub-element "name" */
                const DSRXMLCursor childNode = doc.getNamedChildNode(cursor, "name");
                if (childNode.valid())
                {
                    /* Referring Physician's Name */
                    OFString tmpString;
                    DSRPNameTreeNode::getValueFromXMLNodeContent(doc, childNode.getChild(), tmpString);
                    ReferringPhysicianName.putOFStringArray(tmpString);
                }
            }
            else if (doc.matchNode(cursor, "patient"))
                result = readXMLPatientData(doc, cursor.getChild(), flags);
            else if (doc.matchNode(cursor, "study"))
                result = readXMLStudyData(doc, cursor, flags);
            else if (doc.matchNode(cursor, "series"))
                result = readXMLSeriesData(doc, cursor, flags);
            else if (doc.matchNode(cursor, "instance"))
                result = readXMLInstanceData(doc, cursor, flags);
            else if (doc.matchNode(cursor, "coding"))
            {
                const DSRXMLCursor childNode = cursor.getChild();
                if (childNode.valid())
                    result = CodingSchemeIdentification.readXML(doc, childNode, flags);
            }
            else if (doc.matchNode(cursor, "evidence"))
            {
                OFString typeString;
                /* check "type" attribute for corresponding sequence */
                if (doc.getStringFromAttribute(cursor, typeString, "type") == "Current Requested Procedure")
                    result = CurrentRequestedProcedureEvidence.readXML(doc, cursor.getChild(), flags);
                else if (typeString == "Pertinent Other")
                {
                    if (usesSRDocumentGeneralModule(getDocumentType()))
                        result = PertinentOtherEvidence.readXML(doc, cursor.getChild(), flags);
                    else
                        doc.printUnexpectedNodeWarning(cursor);
                } else // none of the standard defined evidence types
                    doc.printUnknownAttributeValueWarning(cursor, "type", typeString);
            }
            else if (doc.matchNode(cursor, "reference"))
            {
                const DSRXMLCursor childNode = cursor.getChild();
                if (childNode.valid())
                    result = ReferencedInstances.readXML(doc, childNode, flags);
            }
            else if (doc.matchNode(cursor, "document"))
                result = readXMLDocumentData(doc, cursor.getChild(), flags);
            else
                doc.printUnexpectedNodeWarning(cursor);
            /* print node error message (if any) */
            doc.printGeneralNodeError(cursor, result);
            /* proceed with next node */
            cursor.gotoNext();
        }
    }
    return result;
}


OFCondition DSRDocument::readXMLPatientData(const DSRXMLDocument &doc,
                                            DSRXMLCursor cursor,
                                            const size_t /*flags*/)
{
    /* the "patient" element might be empty (all attributes are type 2) */
    OFCondition result = EC_Normal;
    if (cursor.valid())
    {
        OFString tmpString;
        /* iterate over all nodes */
        while (cursor.valid())
        {
            /* check for known element tags (all type 2) */
            if (doc.matchNode(cursor, "name"))
            {
                /* Patient's Name */
                DSRPNameTreeNode::getValueFromXMLNodeContent(doc, cursor.getChild(), tmpString);
                PatientName.putOFStringArray(tmpString);
            }
            else if (doc.matchNode(cursor, "birthday"))
            {
                /* Patient's Birth Date */
                DSRDateTreeNode::getValueFromXMLNodeContent(doc, doc.getNamedChildNode(cursor, "date"), tmpString);
                PatientBirthDate.putOFStringArray(tmpString);
            }
            else if (doc.getElementFromNodeContent(cursor, PatientID, "id").bad() &&
                     doc.getElementFromNodeContent(cursor, IssuerOfPatientID, "issuer").bad() &&
                     doc.getElementFromNodeContent(cursor, PatientSex, "sex").bad() &&
                     /* strictly speaking, Patient's Age, Size and Weight belong to the Study IE */
                     doc.getElementFromNodeContent(cursor, PatientAge, "age").bad() &&
                     doc.getElementFromNodeContent(cursor, PatientSize, "size").bad() &&
                     doc.getElementFromNodeContent(cursor, PatientWeight, "weight").bad())
            {
                doc.printUnexpectedNodeWarning(cursor);
            }
            /* proceed with next node */
            cursor.gotoNext();
        }
    }
    return result;
}


OFCondition DSRDocument::readXMLStudyData(const DSRXMLDocument &doc,
                                          DSRXMLCursor cursor,
                                          const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        OFString tmpString;
        /* get Study Instance UID from XML attribute */
        if (flags & XF_acceptEmptyStudySeriesInstanceUID)
        {
            if (doc.getElementFromAttribute(cursor, StudyInstanceUID, "uid", OFFalse /*encoding*/, OFFalse /*required*/).bad())
                doc.printMissingAttributeWarning(cursor, "uid");
            result = EC_Normal;
        } else
            result = doc.getElementFromAttribute(cursor, StudyInstanceUID, "uid");
        /* goto first sub-element */
        cursor.gotoChild();
        /* iterate over all nodes */
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.matchNode(cursor, "accession"))
            {
                /* goto sub-element "number" */
                doc.getElementFromNodeContent(doc.getNamedChildNode(cursor, "number"), AccessionNumber);
            }
            else if (doc.matchNode(cursor, "date"))
            {
                DSRDateTreeNode::getValueFromXMLNodeContent(doc, cursor, tmpString);
                StudyDate.putOFStringArray(tmpString);
            }
            else if (doc.matchNode(cursor, "time"))
            {
                DSRTimeTreeNode::getValueFromXMLNodeContent(doc, cursor, tmpString);
                StudyTime.putOFStringArray(tmpString);
            }
            else if (doc.getElementFromNodeContent(cursor, StudyID, "id").bad() &&
                     doc.getElementFromNodeContent(cursor, StudyDescription, "description", OFTrue /*encoding*/).bad())
            {
                doc.printUnexpectedNodeWarning(cursor);
            }
            /* proceed with next node */
            cursor.gotoNext();
        }
        /* check required element values */
        checkElementValue(StudyInstanceUID, "1", "1");
    }
    return result;
}


OFCondition DSRDocument::readXMLSeriesData(const DSRXMLDocument &doc,
                                           DSRXMLCursor cursor,
                                           const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        OFString tmpString;
        /* get Series Instance UID from XML attribute */
        if (flags & XF_acceptEmptyStudySeriesInstanceUID)
        {
            if (doc.getElementFromAttribute(cursor, SeriesInstanceUID, "uid", OFFalse /*encoding*/, OFFalse /*required*/).bad())
                doc.printMissingAttributeWarning(cursor, "uid");
            result = EC_Normal;
        } else
            result = doc.getElementFromAttribute(cursor, SeriesInstanceUID, "uid");
        /* goto first sub-element */
        cursor.gotoChild();
        /* iterate over all nodes */
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.matchNode(cursor, "date"))
            {
                DSRDateTreeNode::getValueFromXMLNodeContent(doc, cursor, tmpString);
                SeriesDate.putOFStringArray(tmpString);
            }
            else if (doc.matchNode(cursor, "time"))
            {
                DSRTimeTreeNode::getValueFromXMLNodeContent(doc, cursor, tmpString);
                SeriesTime.putOFStringArray(tmpString);
            }
            else if (doc.getElementFromNodeContent(cursor, SeriesNumber, "number").bad() &&
                doc.getElementFromNodeContent(cursor, ProtocolName, "protocol", OFTrue /*encoding*/).bad() &&
                doc.getElementFromNodeContent(cursor, SeriesDescription, "description", OFTrue /*encoding*/).bad())
            {
                doc.printUnexpectedNodeWarning(cursor);
            }
            /* proceed with next node */
            cursor.gotoNext();
        }
        /* check required element values */
        checkElementValue(SeriesInstanceUID, "1", "1");
        checkElementValue(SeriesNumber, "1", "1");
    }
    return result;
}


OFCondition DSRDocument::readXMLInstanceData(const DSRXMLDocument &doc,
                                             DSRXMLCursor cursor,
                                             const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        OFString tmpString;
        /* get SOP Instance UID from XML attribute */
        if (flags & XF_acceptEmptyStudySeriesInstanceUID)
        {
            if (doc.getElementFromAttribute(cursor, SOPInstanceUID, "uid", OFFalse /*encoding*/, OFFalse /*required*/).bad())
                doc.printMissingAttributeWarning(cursor, "uid");
            result = EC_Normal;
        } else
            result = doc.getElementFromAttribute(cursor, SOPInstanceUID, "uid");
        /* goto first sub-element */
        cursor.gotoChild();
        /* iterate over all nodes */
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.matchNode(cursor, "creation"))
            {
                /* Instance Creator UID */
                doc.getElementFromAttribute(cursor, InstanceCreatorUID, "uid", OFFalse /*encoding*/, OFFalse /*required*/);
                /* Instance Creation Date */
                DSRDateTreeNode::getValueFromXMLNodeContent(doc, doc.getNamedChildNode(cursor, "date", OFFalse /*required*/), tmpString);
                InstanceCreationDate.putOFStringArray(tmpString);
                /* Instance Creation Time */
                DSRTimeTreeNode::getValueFromXMLNodeContent(doc, doc.getNamedChildNode(cursor, "time", OFFalse /*required*/), tmpString);
                InstanceCreationTime.putOFStringArray(tmpString);
            }
            else if (doc.getElementFromNodeContent(cursor, InstanceNumber, "number").bad())
                doc.printUnexpectedNodeWarning(cursor);
            /* proceed with next node */
            cursor.gotoNext();
        }
        /* check required element values */
        checkElementValue(SOPInstanceUID, "1", "1");
    }
    return result;
}


OFCondition DSRDocument::readXMLDocumentData(const DSRXMLDocument &doc,
                                             DSRXMLCursor cursor,
                                             const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        OFString tmpString;
        /* check whether general SR modules are used */
        const OFBool usesGeneralSRModules = usesSRDocumentGeneralModule(getDocumentType());
        result = EC_Normal;
        /* iterate over all nodes */
        while (cursor.valid() && result.good())
        {
            /* check for known element tags
               (not all SR IODs contain the SR Document General Module) */
            if (usesGeneralSRModules && doc.matchNode(cursor, "preliminary"))
            {
                /* Preliminary Flag */
                PreliminaryFlagEnum = enumeratedValueToPreliminaryFlag(doc.getStringFromAttribute(cursor, tmpString, "flag"));
                if (PreliminaryFlagEnum == PF_invalid)
                    doc.printUnknownAttributeValueWarning(cursor, "flag", tmpString);
            }
            else if (usesGeneralSRModules && doc.matchNode(cursor, "completion"))
            {
                /* Completion Flag */
                CompletionFlagEnum = enumeratedValueToCompletionFlag(doc.getStringFromAttribute(cursor, tmpString, "flag"));
                if (CompletionFlagEnum != CF_invalid)
                {
                    /* Completion Flag Description (optional) */
                    const DSRXMLCursor childCursor = doc.getNamedChildNode(cursor, "description", OFFalse /*required*/);
                    if (childCursor.valid())
                        doc.getElementFromNodeContent(childCursor, CompletionFlagDescription, NULL /*name*/, OFTrue /*encoding*/);
                } else
                    doc.printUnknownAttributeValueWarning(cursor, "flag", tmpString);
            }
            else if (usesGeneralSRModules && doc.matchNode(cursor, "verification"))
            {
                /* Verification Flag */
                VerificationFlagEnum = enumeratedValueToVerificationFlag(doc.getStringFromAttribute(cursor, tmpString, "flag"));
                if (VerificationFlagEnum != VF_invalid)
                {
                    /* Verifying Observers (required if VERIFIED) */
                    result = readXMLVerifyingObserverData(doc, cursor.getChild(), flags);
                    /* check presence depending on the flag (only warn, as when reading a dataset) */
                    if (VerificationFlagEnum == VF_Unverified)
                    {
                        if (!VerifyingObserver.isEmpty())
                        {
                            OFString locString;
                            DCMSR_WARN("XML element " << DSRXMLDocument::getNodeLocation(cursor, locString)
                                << " contains 'observer' elements although XML attribute 'flag' is 'UNVERIFIED'");
                        }
                        /* ignore errors on reading the observer data (not needed anyway) */
                        result = EC_Normal;
                    }
                    else if (VerifyingObserver.isEmpty())
                    {
                        OFString locString;
                        DCMSR_WARN("Required XML element 'observer' missing in " << DSRXMLDocument::getNodeLocation(cursor, locString)
                            << " (XML attribute 'flag' is 'VERIFIED')");
                    }
                } else
                    doc.printUnknownAttributeValueWarning(cursor, "flag", tmpString);
            }
            else if (usesGeneralSRModules && doc.matchNode(cursor, "predecessor"))
            {
                /* Predecessor Documents Sequence (optional) */
                result = PredecessorDocuments.readXML(doc, cursor.getChild(), flags);
            }
            else if (doc.matchNode(cursor, "identical"))
            {
                /* Identical Documents Sequence (optional) */
                result = IdenticalDocuments.readXML(doc, cursor.getChild(), flags);
            }
            else if (doc.matchNode(cursor, "content"))
            {
                /* Content Date */
                DSRDateTreeNode::getValueFromXMLNodeContent(doc, doc.getNamedChildNode(cursor, "date"), tmpString);
                ContentDate.putOFStringArray(tmpString);
                /* Content Time */
                DSRTimeTreeNode::getValueFromXMLNodeContent(doc, doc.getNamedChildNode(cursor, "time"), tmpString);
                ContentTime.putOFStringArray(tmpString);
                /* proceed with document tree */
                result = DocumentTree.readXML(doc, cursor.getChild(), flags);
            } else
                doc.printUnexpectedNodeWarning(cursor);
            /* print node error message (if any) */
            doc.printGeneralNodeError(cursor, result);
            /* proceed with next node */
            cursor.gotoNext();
        }
    }
    return result;
}


OFCondition DSRDocument::readXMLVerifyingObserverData(const DSRXMLDocument &doc,
                                                      DSRXMLCursor cursor,
                                                      const size_t flags)
{
    /* the "verification" element might be empty (absence is checked by the caller) */
    OFCondition result = EC_Normal;
    if (cursor.valid())
    {
        /* iterate over all nodes */
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.matchNode(cursor, "observer"))
            {
                DcmItem *ditem = new DcmItem();
                if (ditem != NULL)
                {
                    OFString dateTimeString, nameString, orgaString;
                    DSRCodedEntryValue codeValue;
                    DSRXMLCursor childCursor = cursor.getChild();
                    /* iterate over all child nodes */
                    while (childCursor.valid())
                    {
                        /* check for known element tags */
                        if (doc.matchNode(childCursor, "code"))
                        {
                            /* Verifying Observer Code */
                            codeValue.readXML(doc, childCursor, flags);
                        }
                        else if (doc.matchNode(childCursor, "name"))
                        {
                            /* Verifying Observer Name */
                            DSRPNameTreeNode::getValueFromXMLNodeContent(doc, childCursor.getChild(), nameString);
                        }
                        else if (doc.matchNode(childCursor, "datetime"))
                        {
                            /* Verification DateTime */
                            DSRDateTimeTreeNode::getValueFromXMLNodeContent(doc, childCursor, dateTimeString);
                        } else {
                            /* Verifying Observer Organization */
                            doc.getStringFromNodeContent(childCursor, orgaString, "organization", OFTrue /*encoding*/, OFFalse /*clearString*/);
                        }
                        /* proceed with next node */
                        childCursor.gotoNext();
                    }
                    /* put string values into the sequence item */
                    putStringValueToDataset(*ditem, DCM_VerificationDateTime, dateTimeString);
                    putStringValueToDataset(*ditem, DCM_VerifyingObserverName, nameString);
                    putStringValueToDataset(*ditem, DCM_VerifyingOrganization, orgaString);
                    /* write code value to sequence item (might be empty, type 2) */
                    codeValue.writeSequence(*ditem, DCM_VerifyingObserverIdentificationCodeSequence);
                    /* insert items into sequence */
                    VerifyingObserver.insert(ditem);
                }
            } else
                doc.printUnexpectedNodeWarning(cursor);
            /* proceed with next node */
            cursor.gotoNext();
        }
    }
    return result;
}


OFCondition DSRDocument::writeXML(STD_NAMESPACE ostream &stream,
                                  const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    /* only write valid documents */
    if (isValid())
    {
        DCMSR_DEBUG("Writing SR document to XML format");
        /* used for multiple purposes */
        OFString tmpString;
        /* update all DICOM attributes */
        updateAttributes();
        /* check whether general SR modules are used */
        const OFBool usesGeneralSRModules = usesSRDocumentGeneralModule(getDocumentType());

        // --- XML document structure (start) ---

        stream << "<?xml version=\"1.0\"";
        /* optional character set */
        tmpString = characterSetToXMLName(SpecificCharacterSetEnum);
        if (!tmpString.empty() && (tmpString != "?"))
            stream << " encoding=\"" << tmpString << "\"";
        else if (!SpecificCharacterSet.isEmpty())
            DCMSR_WARN("Cannot map SpecificCharacterSet to equivalent XML encoding");
        stream << "?>" << OFendl;

        stream << "<report";
        /* optional namespace declaration */
        if (flags & XF_useDcmsrNamespace)
            stream << " xmlns=\"" << DCMSR_XML_NAMESPACE_URI << "\"";
        /* optional XML Schema reference */
        if (flags & XF_addSchemaReference)
        {
            if (flags & XF_useDcmsrNamespace)
                stream << OFendl << "       ";
            stream << " xmlns:xsi=\"" XML_SCHEMA_INSTANCE_URI "\"" << OFendl << "       "
                   << " xsi:noNamespaceSchemaLocation=\"" DCMSR_XML_XSD_FILE "\"" << OFendl << "       ";
        }
        stream << " type=\"" << documentTypeToReadableName(getDocumentType()) << "\">" << OFendl;

        // --- write some general document information ---

        stream << "<sopclass uid=\"" << getMarkupStringFromElement(SOPClassUID, tmpString) << "\">";
        /* retrieve name of SOP Class (if known) */
        stream << dcmFindNameOfUID(tmpString.c_str(), "" /* empty value as default */);
        stream << "</sopclass>" << OFendl;
        writeStringFromElementToXML(stream, SpecificCharacterSet, "charset", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, TimezoneOffsetFromUTC, "timezone", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, Modality, "modality", (flags & XF_writeEmptyTags) > 0);
        /* check for additional device information */
        if (!ManufacturerModelName.isEmpty())
        {
            stream << "<device>" << OFendl;
            writeStringFromElementToXML(stream, Manufacturer, "manufacturer", (flags & XF_writeEmptyTags) > 0);
            writeStringFromElementToXML(stream, ManufacturerModelName, "model", (flags & XF_writeEmptyTags) > 0);
            writeStringFromElementToXML(stream, DeviceSerialNumber, "serial", (flags & XF_writeEmptyTags) > 0);
            writeStringFromElementToXML(stream, SoftwareVersions, "version", (flags & XF_writeEmptyTags) > 0);
            stream << "</device>" << OFendl;
        } else
            writeStringFromElementToXML(stream, Manufacturer, "manufacturer", (flags & XF_writeEmptyTags) > 0);

        if ((flags & XF_writeEmptyTags) || !SynchronizationFrameOfReferenceUID.isEmpty() ||
            !SynchronizationTrigger.isEmpty() || !AcquisitionTimeSynchronized.isEmpty())
        {
            stream << "<synchronization";
            if (!SynchronizationFrameOfReferenceUID.isEmpty())
                stream << " uid=\"" << getMarkupStringFromElement(SynchronizationFrameOfReferenceUID, tmpString) << "\"";
            stream << ">" << OFendl;
            writeStringFromElementToXML(stream, SynchronizationTrigger, "trigger", (flags & XF_writeEmptyTags) > 0);
            writeStringFromElementToXML(stream, AcquisitionTimeSynchronized, "acquisitiontime", (flags & XF_writeEmptyTags) > 0);
            stream << "</synchronization>" << OFendl;
        }

        if ((flags & XF_writeEmptyTags) || !ReferringPhysicianName.isEmpty())
        {
            stream << "<referringphysician>" << OFendl;
            writeStringFromElementToXML(stream, ReferringPhysicianName, "name", (flags & XF_writeEmptyTags) > 0);
            stream << "</referringphysician>" << OFendl;
        }

        stream << "<patient>" << OFendl;
        writeStringFromElementToXML(stream, PatientID, "id", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, IssuerOfPatientID, "issuer", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, PatientName, "name", (flags & XF_writeEmptyTags) > 0);
        if ((flags & XF_writeEmptyTags) || !PatientBirthDate.isEmpty())
        {
            stream << "<birthday>" << OFendl;
            PatientBirthDate.getISOFormattedDate(tmpString);
            writeStringValueToXML(stream, tmpString, "date", (flags & XF_writeEmptyTags) > 0);
            stream << "</birthday>" << OFendl;
        }
        writeStringFromElementToXML(stream, PatientSex, "sex", (flags & XF_writeEmptyTags) > 0);
        /* strictly speaking, Patient's Age, Size and Weight belong to the Study IE */
        writeStringFromElementToXML(stream, PatientAge, "age", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, PatientSize, "size", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, PatientWeight, "weight", (flags & XF_writeEmptyTags) > 0);
        stream << "</patient>" << OFendl;

        stream << "<study uid=\"" << getMarkupStringFromElement(StudyInstanceUID, tmpString) << "\">" << OFendl;
        writeStringFromElementToXML(stream, StudyID, "id", (flags & XF_writeEmptyTags) > 0);
        StudyDate.getISOFormattedDate(tmpString);
        writeStringValueToXML(stream, tmpString, "date", (flags & XF_writeEmptyTags) > 0);
        StudyTime.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction);
        writeStringValueToXML(stream, tmpString, "time", (flags & XF_writeEmptyTags) > 0);
        if ((flags & XF_writeEmptyTags) || !AccessionNumber.isEmpty())
        {
            stream << "<accession>" << OFendl;
            writeStringFromElementToXML(stream, AccessionNumber, "number", (flags & XF_writeEmptyTags) > 0);
            stream << "</accession>" << OFendl;
        }
        writeStringFromElementToXML(stream, StudyDescription, "description", (flags & XF_writeEmptyTags) > 0);
        stream << "</study>" << OFendl;

        stream << "<series uid=\"" << getMarkupStringFromElement(SeriesInstanceUID, tmpString) << "\">" << OFendl;
        writeStringFromElementToXML(stream, SeriesNumber, "number", (flags & XF_writeEmptyTags) > 0);
        SeriesDate.getISOFormattedDate(tmpString);
        writeStringValueToXML(stream, tmpString, "date", (flags & XF_writeEmptyTags) > 0);
        SeriesTime.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction);
        writeStringValueToXML(stream, tmpString, "time", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, ProtocolName, "protocol", (flags & XF_writeEmptyTags) > 0);
        writeStringFromElementToXML(stream, SeriesDescription, "description", (flags & XF_writeEmptyTags) > 0);
        stream << "</series>" << OFendl;

        stream << "<instance uid=\"" << getMarkupStringFromElement(SOPInstanceUID, tmpString) << "\">" << OFendl;
        writeStringFromElementToXML(stream, InstanceNumber, "number", (flags & XF_writeEmptyTags) > 0);
        if ((flags & XF_writeEmptyTags) || !InstanceCreatorUID.isEmpty() ||
            !InstanceCreationDate.isEmpty() || !InstanceCreationTime.isEmpty())
        {
            stream << "<creation";
            if (!InstanceCreatorUID.isEmpty())
                stream << " uid=\"" << getMarkupStringFromElement(InstanceCreatorUID, tmpString) << "\"";
            stream << ">" << OFendl;
            InstanceCreationDate.getISOFormattedDate(tmpString);
            writeStringValueToXML(stream, tmpString, "date", (flags & XF_writeEmptyTags) > 0);
            InstanceCreationTime.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction);
            writeStringValueToXML(stream, tmpString, "time", (flags & XF_writeEmptyTags) > 0);
            stream << "</creation>" << OFendl;
        }
        stream << "</instance>" << OFendl;

        if ((flags & XF_writeEmptyTags) || !CodingSchemeIdentification.isEmpty())
        {
            stream << "<coding>" << OFendl;
            CodingSchemeIdentification.writeXML(stream, flags);
            stream << "</coding>" << OFendl;
        }
        if ((flags & XF_writeEmptyTags) || !CurrentRequestedProcedureEvidence.isEmpty())
        {
            stream << "<evidence type=\"Current Requested Procedure\">" << OFendl;
            CurrentRequestedProcedureEvidence.writeXML(stream, flags);
            stream << "</evidence>" << OFendl;
        }
        if (usesGeneralSRModules)
        {
            if ((flags & XF_writeEmptyTags) || !PertinentOtherEvidence.isEmpty())
            {
                stream << "<evidence type=\"Pertinent Other\">" << OFendl;
                PertinentOtherEvidence.writeXML(stream, flags);
                stream << "</evidence>" << OFendl;
            }
            if ((flags & XF_writeEmptyTags) || !ReferencedInstances.isEmpty())
            {
                stream << "<reference>" << OFendl;
                ReferencedInstances.writeXML(stream, flags);
                stream << "</reference>" << OFendl;
            }
        }

        stream << "<document>" << OFendl;
        if (usesGeneralSRModules)
        {
            if (!PreliminaryFlag.isEmpty())
                stream << "<preliminary flag=\"" << getStringValueFromElement(PreliminaryFlag, tmpString) << "\"/>" << OFendl;
            stream << "<completion flag=\"" << getStringValueFromElement(CompletionFlag, tmpString) << "\">" << OFendl;
            writeStringFromElementToXML(stream, CompletionFlagDescription, "description", (flags & XF_writeEmptyTags) > 0);
            stream << "</completion>" << OFendl;

            stream << "<verification flag=\"" << getStringValueFromElement(VerificationFlag, tmpString) << "\">" << OFendl;
            const size_t obsCount = getNumberOfVerifyingObservers();
            for (size_t i = 1; i <= obsCount; i++)
            {
                stream << "<observer pos=\"" << i << "\">" << OFendl;
                DSRCodedEntryValue obsCode;
                OFString dateTime, obsName, organization;
                if (getVerifyingObserver(i, dateTime, obsName, obsCode, organization).good())
                {
                    /* output time in ISO 8601 format */
                    DcmDateTime::getISOFormattedDateTimeFromString(dateTime, tmpString, IFF_showSeconds | IFF_showFraction | IFF_showTimeZone);
                    writeStringValueToXML(stream, tmpString, "datetime", (flags & XF_writeEmptyTags) > 0);
                    if (!obsName.empty() || (flags & XF_writeEmptyTags))
                        stream << "<name>" << OFendl << dicomToXMLPersonName(obsName, tmpString) << OFendl << "</name>" << OFendl;
                    if (obsCode.isValid())
                    {
                        if (flags & DSRTypes::XF_codeComponentsAsAttribute)
                            stream << "<code";     // bracket ">" is closed in next writeXML() call
                        else
                            stream << "<code>" << OFendl;
                        obsCode.writeXML(stream, flags);
                        stream << "</code>" << OFendl;
                    }
                    writeStringValueToXML(stream, organization, "organization", (flags & XF_writeEmptyTags) > 0);
                }
                stream << "</observer>" << OFendl;
            }
            stream << "</verification>" << OFendl;

            if ((flags & XF_writeEmptyTags) || !PredecessorDocuments.isEmpty())
            {
                stream << "<predecessor>" << OFendl;
                PredecessorDocuments.writeXML(stream, flags);
                stream << "</predecessor>" << OFendl;
            }
        }
        if ((flags & XF_writeEmptyTags) || !IdenticalDocuments.isEmpty())
        {
            stream << "<identical>" << OFendl;
            IdenticalDocuments.writeXML(stream, flags);
            stream << "</identical>" << OFendl;
        }

        // --- write document content/tree to stream ---

        stream << "<content>" << OFendl;
        ContentDate.getISOFormattedDate(tmpString);
        writeStringValueToXML(stream, tmpString, "date", (flags & XF_writeEmptyTags) > 0);
        ContentTime.getISOFormattedTime(tmpString, IFF_showSeconds | IFF_showFraction);
        writeStringValueToXML(stream, tmpString, "time", (flags & XF_writeEmptyTags) > 0);
        result = DocumentTree.writeXML(stream, flags);
        stream << "</content>" << OFendl;
        stream << "</document>" << OFendl;

        // --- XML document structure (end) ---

        stream << "</report>" << OFendl;
    }
    return result;
}


void DSRDocument::renderHTMLPatientData(STD_NAMESPACE ostream &stream,
                                        const size_t flags)
{
    OFString tmpString, string2;
    OFString htmlString;
    stream << convertToHTMLString(dicomToReadablePersonName(getStringValueFromElement(PatientName, tmpString), string2), htmlString, flags);
    OFString patientStr;
    if (!PatientSex.isEmpty())
    {
        getPrintStringFromElement(PatientSex, tmpString);
        if (tmpString == "M")
            patientStr += "male";
        else if (tmpString == "F")
            patientStr += "female";
        else if (tmpString == "O")
            patientStr += "other";
        else
            patientStr += convertToHTMLString(tmpString, htmlString, flags);
    }
    if (!PatientBirthDate.isEmpty())
    {
        if (!patientStr.empty())
            patientStr += ", ";
        patientStr += '*';
        patientStr += dicomToReadableDate(getStringValueFromElement(PatientBirthDate, tmpString), string2);
    }
    if (!PatientID.isEmpty())
    {
        if (!patientStr.empty())
            patientStr += ", ";
        patientStr += '#';
        patientStr += convertToHTMLString(getStringValueFromElement(PatientID, tmpString), htmlString, flags);
        if (!IssuerOfPatientID.isEmpty())
        {
            patientStr += ":";
            patientStr += convertToHTMLString(getStringValueFromElement(IssuerOfPatientID, tmpString), htmlString, flags);
        }
    }
    if (!patientStr.empty())
        stream << " (" << patientStr << ")";
}


void DSRDocument::renderHTMLReferenceList(STD_NAMESPACE ostream &stream,
                                          DSRSOPInstanceReferenceList &refList,
                                          const size_t flags,
                                          const char *urlPrefix)
{
    /* goto first list item (if not empty) */
    if (refList.gotoFirstItem().good())
    {
        OFString tmpString;
        DSRCodedEntryValue codeValue;
        unsigned int i = 0;
        const char *urlPrefixToCompositeObjects = (urlPrefix == NULL ? DEFAULT_HTML_HYPERLINK_PREFIX_FOR_COMPOSITE_OBJECTS : urlPrefix);
        /* iterate over all list items */
        do {
            if (i > 0)
            {
                stream << "</tr>" << OFendl;
                stream << "<tr>" << OFendl;
                stream << "<td></td>" << OFendl;
            }
            /* hyperlink to composite object */
            OFString sopClass, sopInstance;
            if (!refList.getSOPClassUID(sopClass).empty() && !refList.getSOPInstanceUID(sopInstance).empty())
            {
                stream << "<td><a href=\"" << urlPrefixToCompositeObjects;
                stream << "?composite=" << sopClass << "+" << sopInstance << "\">";
                /* check whether referenced object has a well-known SOP Class */
                stream << dcmFindNameOfUID(sopClass.c_str(), "unknown composite object");
                stream << "</a>";
                /* try to get the purpose of reference code, which is optional */
                if (refList.getPurposeOfReference(codeValue).good() && !codeValue.getCodeMeaning().empty())
                    stream << " (" << DSRTypes::convertToHTMLString(codeValue.getCodeMeaning(), tmpString, flags) << ")";
                stream << "</td>" << OFendl;
            } else
                stream << "<td><i>invalid object reference</i></td>" << OFendl;
            i++;
        } while (refList.gotoNextItem().good());
    }
}


void DSRDocument::renderHTMLReferenceList(STD_NAMESPACE ostream &stream,
                                          DSRReferencedInstanceList &refList,
                                          const size_t flags,
                                          const char *urlPrefix)
{
    /* goto first list item (if not empty) */
    if (refList.gotoFirstItem().good())
    {
        OFString tmpString;
        DSRCodedEntryValue codeValue;
        unsigned int i = 0;
        const char *urlPrefixToCompositeObjects = (urlPrefix == NULL ? DEFAULT_HTML_HYPERLINK_PREFIX_FOR_COMPOSITE_OBJECTS : urlPrefix);
        /* iterate over all list items */
        do {
            if (i > 0)
            {
                stream << "</tr>" << OFendl;
                stream << "<tr>" << OFendl;
                stream << "<td></td>" << OFendl;
            }
            /* hyperlink to composite object */
            OFString sopClass, sopInstance;
            if (!refList.getSOPClassUID(sopClass).empty() && !refList.getSOPInstanceUID(sopInstance).empty())
            {
                stream << "<td><a href=\"" << urlPrefixToCompositeObjects;
                stream << "?composite=" << sopClass << "+" << sopInstance << "\">";
                /* retrieve name of SOP Class (if known) */
                stream << dcmFindNameOfUID(sopClass.c_str(), "unknown composite object");
                stream << "</a>";
                /* try to get the purpose of reference code (at least the code meaning) */
                if (refList.getPurposeOfReference(codeValue).good() && !codeValue.getCodeMeaning().empty())
                    stream << " (" << DSRTypes::convertToHTMLString(codeValue.getCodeMeaning(), tmpString, flags) << ")";
                stream << "</td>" << OFendl;
            } else
                stream << "<td><i>invalid reference</i></td>" << OFendl;
            i++;
        } while (refList.gotoNextItem().good());
    }
}


OFCondition DSRDocument::renderHTML(STD_NAMESPACE ostream &stream,
                                    const size_t flags,
                                    const char *styleSheet,
                                    const char *urlPrefix)
{
    OFCondition result = SR_EC_InvalidDocument;

    /* only render valid documents */
    if (isValid())
    {
        size_t newFlags = flags;
        if (flags & HF_XHTML11Compatibility)
            newFlags = (flags & ~DSRTypes::HF_HTML32Compatibility);
        else if (flags & HF_HTML32Compatibility)
        {
            /* fixes for HTML 3.2 */
            newFlags = (flags & ~HF_useCodeDetailsTooltip) | HF_convertNonASCIICharacters;
            /* ignore CSS (if any) */
            styleSheet = NULL;
        }

        /* used for multiple purposes */
        OFString tmpString, string2;
        /* used for HTML tmpString conversion */
        OFString htmlString;
        /* update only some DICOM attributes */
        updateAttributes(OFFalse /*updateAll*/);
        /* check whether general SR modules are used */
        const OFBool usesGeneralSRModules = usesSRDocumentGeneralModule(getDocumentType());

        // --- HTML/XHTML document structure (start) ---

        if (newFlags & HF_XHTML11Compatibility)
        {
            stream << "<?xml version=\"1.0\"";
            /* optional character set */
            tmpString = characterSetToXMLName(SpecificCharacterSetEnum);
            if ((SpecificCharacterSetEnum == CS_invalid) || (tmpString == "?"))
                DCMSR_WARN("Cannot map SpecificCharacterSet to equivalent XML encoding");
            else if (!tmpString.empty())
                stream << " encoding=\"" << tmpString << "\"";
            stream << "?>" << OFendl;
        }

        /* optional document type definition */
        if (newFlags & HF_addDocumentTypeReference)
        {
            if (newFlags & HF_XHTML11Compatibility)
                stream << "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\" \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">" << OFendl;
            else {
                if (newFlags & HF_HTML32Compatibility)
                    stream << "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 3.2//EN\">" << OFendl;
                else
                    stream << "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">" << OFendl;
            }
        }
        stream << "<html";
        if (newFlags & HF_XHTML11Compatibility)
            stream << " xmlns=\"http://www.w3.org/1999/xhtml\"";
        stream << ">" << OFendl;
        stream << "<head>" << OFendl;
        /* document title */
        stream << "<title>";
        if (newFlags & HF_renderPatientTitle)
            renderHTMLPatientData(stream, newFlags);
        else
            stream << documentTypeToDocumentTitle(getDocumentType(), tmpString);
        stream << "</title>" << OFendl;
        /* for HTML 4.01 and XHTML 1.1 only */
        if (!(newFlags & HF_HTML32Compatibility))
        {
            /* optional cascading style sheet */
            if (styleSheet != NULL)
            {
                if (newFlags & HF_copyStyleSheetContent)
                {
                    /* copy content from CSS file */
                    STD_NAMESPACE ifstream cssFile(styleSheet, OFopenmode_in_nocreate);
                    if (cssFile)
                    {
                        char c;
                        stream << "<style type=\"text/css\">" << OFendl;
                        stream << "<!--" << OFendl;
                        /* copy all characters */
                        while (cssFile.get(c))
                            stream << c;
                        stream << "//-->" << OFendl;
                        stream << "</style>" << OFendl;
                    } else
                        DCMSR_WARN("Could not open CSS file \"" << styleSheet << "\", ignoring");
                } else {
                    /* just add a reference to the CSS file (might be an URL) */
                    stream << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << styleSheet << "\"";
                    if (newFlags & HF_XHTML11Compatibility)
                        stream << " /";
                    stream << ">" << OFendl;
                }
            }
            /* optional character set */
            tmpString = characterSetToHTMLName(SpecificCharacterSetEnum);
            if ((SpecificCharacterSetEnum == CS_invalid) || (tmpString == "?"))
                DCMSR_WARN("Cannot map SpecificCharacterSet to equivalent HTML charset");
            else if (!tmpString.empty())
            {
                stream << "<meta http-equiv=\"Content-Type\" content=\"text/html; charset=" << tmpString << "\"";
                if (newFlags & HF_XHTML11Compatibility)
                    stream << " /";
                stream << ">" << OFendl;
            }
        }
        /* generator meta element referring to the DCMTK */
        if (!(newFlags & HF_omitGeneratorMetaElement))
        {
            stream << "<meta name=\"generator\" content=\"OFFIS DCMTK " << OFFIS_DCMTK_VERSION << "\"";
            if (newFlags & HF_XHTML11Compatibility)
                stream << " /";
            stream << ">" << OFendl;
        }
        stream << "</head>" << OFendl;
        stream << "<body>" << OFendl;

        // --- render some general document information ---

        if (!(newFlags & HF_renderNoDocumentHeader))
        {
            /* create a table for this purpose */
            stream << "<table>" << OFendl;
            /* patient related information */
            if (!PatientName.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Patient:</b></td>" << OFendl;
                stream << "<td>";
                renderHTMLPatientData(stream, newFlags);
                stream << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* referring physician */
            if (!ReferringPhysicianName.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Referring Physician:</b></td>" << OFendl;
                stream << "<td>" << convertToHTMLString(dicomToReadablePersonName(getStringValueFromElement(ReferringPhysicianName, tmpString), string2), htmlString, newFlags);
                stream << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* study-related information */
            if (!StudyDescription.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Study:</b></td>" << OFendl;
                stream << "<td>" << convertToHTMLString(getStringValueFromElement(StudyDescription, tmpString), htmlString, newFlags);
                if (!StudyID.isEmpty())
                    stream << " (#" << convertToHTMLString(getStringValueFromElement(StudyID, tmpString), htmlString, newFlags) << ")";
                stream << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* series-related information */
            if (!SeriesDescription.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Series:</b></td>" << OFendl;
                stream << "<td>" << convertToHTMLString(getStringValueFromElement(SeriesDescription, tmpString), htmlString, newFlags);
                if (!SeriesNumber.isEmpty())
                    stream << " (#" << convertToHTMLString(getStringValueFromElement(SeriesNumber, tmpString), htmlString, newFlags) << ")";
                stream << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* protocol name */
            if (!ProtocolName.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Protocol:</b></td>" << OFendl;
                stream << "<td>" << convertToHTMLString(getStringValueFromElement(ProtocolName, tmpString), htmlString, newFlags) << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* manufacturer */
            if (!Manufacturer.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Manufacturer:</b></td>" << OFendl;
                stream << "<td>" << convertToHTMLString(getStringValueFromElement(Manufacturer, tmpString), htmlString, newFlags);
                OFString deviceStr;
                if (!ManufacturerModelName.isEmpty())
                    deviceStr += convertToHTMLString(getStringValueFromElement(ManufacturerModelName, tmpString), htmlString, newFlags);
                if (!DeviceSerialNumber.isEmpty())
                {
                   if (!deviceStr.empty())
                       deviceStr += ", ";
                   deviceStr += '#';
                   deviceStr += convertToHTMLString(getStringValueFromElement(DeviceSerialNumber, tmpString), htmlString, newFlags);
                }
                if (!deviceStr.empty())
                    stream << " (" << deviceStr << ")";
                stream << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            if (usesGeneralSRModules)
            {
                /* Preliminary Flag */
                if (!PreliminaryFlag.isEmpty())
                {
                    stream << "<tr>" << OFendl;
                    stream << "<td><b>Preliminary Flag:</b></td>" << OFendl;
                    stream << "<td>" << getStringValueFromElement(PreliminaryFlag, tmpString) << "</td>" << OFendl;
                    stream << "</tr>" << OFendl;
                }
                /* Completion Flag */
                stream << "<tr>" << OFendl;
                stream << "<td><b>Completion Flag:</b></td>" << OFendl;
                stream << "<td>" << getStringValueFromElement(CompletionFlag, tmpString) << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
                /* Completion Flag Description */
                if (!CompletionFlagDescription.isEmpty())
                {
                    stream << "<tr>" << OFendl;
                    stream << "<td></td>" << OFendl;
                    stream << "<td>" << convertToHTMLString(getStringValueFromElement(CompletionFlagDescription, tmpString), htmlString, newFlags);
                    stream << "</td>" << OFendl;
                    stream << "</tr>" << OFendl;
                }
                /* predecessor documents */
                if (!PredecessorDocuments.isEmpty())
                {
                    stream << "<tr>" << OFendl;
                    stream << "<td><b>Predecessor Docs:</b></td>" << OFendl;
                    renderHTMLReferenceList(stream, PredecessorDocuments, flags, urlPrefix);
                    stream << "</tr>" << OFendl;
                }
            }
            /* identical documents */
            if (!IdenticalDocuments.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Identical Docs:</b></td>" << OFendl;
                renderHTMLReferenceList(stream, IdenticalDocuments, flags, urlPrefix);
                stream << "</tr>" << OFendl;
            }
            /* referenced instances */
            if (!ReferencedInstances.isEmpty())
            {
                stream << "<tr>" << OFendl;
                stream << "<td><b>Referenced Objects:</b></td>" << OFendl;
                renderHTMLReferenceList(stream, ReferencedInstances, flags, urlPrefix);
                stream << "</tr>" << OFendl;
            }
            if (usesGeneralSRModules)
            {
                /* Verification Flag */
                stream << "<tr>" << OFendl;
                stream << "<td><b>Verification Flag:</b></td>" << OFendl;
                stream << "<td>" << getStringValueFromElement(VerificationFlag, tmpString) << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
                /* verifying observer */
                const size_t obsCount = getNumberOfVerifyingObservers();
                for (size_t i = 1; i <= obsCount; i++)
                {
                    OFString dateTime, obsName, organization;
                    DSRCodedEntryValue obsCode;
                    if (getVerifyingObserver(i, dateTime, obsName, obsCode, organization).good())
                    {
                        stream << "<tr>" << OFendl;
                        if (i == 1)
                            stream << "<td><b>Verifying Observers:</b></td>" << OFendl;
                        else
                            stream << "<td></td>" << OFendl;
                        stream << "<td>";
                        stream << dicomToReadableDateTime(dateTime, string2) << " - ";
                        /* render code details as a tooltip (HTML 4.01 or above) */
                        if (obsCode.isValid() && (newFlags & DSRTypes::HF_useCodeDetailsTooltip))
                        {
                            if (newFlags & HF_XHTML11Compatibility)
                                stream << "<span class=\"code\" title=\"(";
                            else /* HTML 4.01 */
                                stream << "<span class=\"under\" title=\"(";
                            stream << convertToHTMLString(obsCode.getCodeValue(), htmlString, newFlags) << ", ";
                            stream << convertToHTMLString(obsCode.getCodingSchemeDesignator(), htmlString, newFlags);
                            if (!obsCode.getCodingSchemeVersion().empty())
                                stream << " [" << convertToHTMLString(obsCode.getCodingSchemeVersion(), htmlString, newFlags) << "]";
                            stream << ", &quot;" << convertToHTMLString(obsCode.getCodeMeaning(), htmlString, newFlags) << "&quot;)\">";
                        }
                        stream << convertToHTMLString(dicomToReadablePersonName(obsName, string2), htmlString, newFlags);
                        if (obsCode.isValid() && (newFlags & DSRTypes::HF_useCodeDetailsTooltip))
                            stream << "</span>";
                        else {
                            /* render code in a conventional manner */
                            if (obsCode.isValid() && ((newFlags & HF_renderAllCodes) == HF_renderAllCodes))
                            {
                                stream << " (" << convertToHTMLString(obsCode.getCodeValue(), htmlString, newFlags);
                                stream << ", " << convertToHTMLString(obsCode.getCodingSchemeDesignator(), htmlString, newFlags);
                                if (!obsCode.getCodingSchemeVersion().empty())
                                    stream << " [" << convertToHTMLString(obsCode.getCodingSchemeVersion(), htmlString, newFlags) << "]";
                                stream << ", &quot;" << convertToHTMLString(obsCode.getCodeMeaning(), htmlString, newFlags) << "&quot;)";
                            }
                        }
                        stream << ", " << convertToHTMLString(organization, htmlString, newFlags);
                        stream << "</td>" << OFendl;
                        stream << "</tr>" << OFendl;
                    }
                }
            }
            if (!ContentDate.isEmpty() && !ContentTime.isEmpty())
            {
                /* content date and time */
                stream << "<tr>" << OFendl;
                stream << "<td><b>Content Date/Time:</b></td>" << OFendl;
                stream << "<td>" << dicomToReadableDate(getStringValueFromElement(ContentDate, tmpString), string2) << " ";
                stream << dicomToReadableTime(getStringValueFromElement(ContentTime, tmpString), string2) << "</td>" << OFendl;
                stream << "</tr>" << OFendl;
            }
            /* end of table */
            stream << "</table>" << OFendl;

            if (newFlags & HF_XHTML11Compatibility)
                stream << "<hr />" << OFendl;
            else
                stream << "<hr>" << OFendl;
        }

        // --- render document tree to stream ---

        /* create memory output stream for the annex */
        OFOStringStream annexStream;
        /* render document tree two the streams */
        result = DocumentTree.renderHTML(stream, annexStream, newFlags, urlPrefix);
        /* append annex (with heading) to main document */
        if (result.good())
            result = appendStream(stream, annexStream, "<h1>Annex</h1>");

        // --- footnote ---

        if (newFlags & HF_renderDcmtkFootnote)
        {
            if (newFlags & HF_XHTML11Compatibility)
            {
                stream << "<hr />" << OFendl;
                stream << "<div class=\"footnote\">" << OFendl;
            } else {
                stream << "<hr>" << OFendl;
                if (newFlags & HF_HTML32Compatibility)
                    stream << "<div>" << OFendl;
                else /* HTML 4.01 */
                    stream << "<div class=\"footnote\">" << OFendl;
                stream << "<small>" << OFendl;
            }
            stream << "This page was generated from a DICOM Structured Reporting document by ";
            stream << "<a href=\"" << DCMTK_INTERNET_URL << "\">OFFIS DCMTK</a> " << OFFIS_DCMTK_VERSION << "." << OFendl;
            if (!(newFlags & HF_XHTML11Compatibility))
                stream << "</small>" << OFendl;
            stream << "</div>" << OFendl;
        }

        // --- HTML document structure (end) ---

        stream << "</body>" << OFendl;
        stream << "</html>" << OFendl;
    }
    return result;
}


DSRTypes::E_DocumentType DSRDocument::getDocumentType() const
{
    return DocumentTree.getDocumentType();
}


OFCondition DSRDocument::setTree(const DSRDocumentTree &tree)
{
    OFCondition result = SR_EC_InvalidDocumentTree;
    /* make sure that the new tree is valid */
    if (tree.isValid())
    {
        /* replace current tree with given one */
        DocumentTree = tree;
        /* reset FinalizedFlag */
        FinalizedFlag = OFFalse;
        /* update IOD-specific DICOM attributes */
        updateAttributes(OFFalse /*updateAll*/);
        result = EC_Normal;
    }
    return result;
}


OFCondition DSRDocument::setTreeFromRootTemplate(DSRRootTemplate &rootTemplate,
                                                 const OFBool expandTree,
                                                 const OFBool checkTemplate)
{
    OFCondition result = EC_Normal;
    /* make sure that the root template is valid (if not disabled) and
     * check whether to expand the included templates (if any) */
    if (checkTemplate && !rootTemplate.isValid())
        result = SR_EC_InvalidTemplateStructure;
    else if (expandTree)
    {
        DSRDocumentSubTree *tree = NULL;
        /* expand tree managed by the template and replace the currently stored tree */
        result = rootTemplate.getTree().createExpandedSubTree(tree);
        if (result.good())
            result = DocumentTree.changeDocumentType(rootTemplate.getDocumentType(), OFTrue /*deleteTree*/);
        if (result.good())
        {
            /* reset FinalizedFlag (since the tree has been deleted) */
            FinalizedFlag = OFFalse;
            result = DocumentTree.insertSubTree(tree, AM_belowCurrent, RT_unknown, OFFalse /*deleteIfFail*/);
        }
        /* update IOD-specific DICOM attributes */
        updateAttributes(OFFalse /*updateAll*/);
        /* in case of error, free memory */
        if (result.bad())
            delete tree;
    } else {
        /* call the functions doing the real work */
        result = setTree(rootTemplate.getTree());
    }
    return result;
}


const char *DSRDocument::getSpecificCharacterSet() const
{
    /* never return NULL */
    return OFSTRING_GUARD(getStringValueFromElement(SpecificCharacterSet));
}


DSRTypes::E_CharacterSet DSRDocument::getSpecificCharacterSetType() const
{
    return SpecificCharacterSetEnum;
}


OFCondition DSRDocument::setSpecificCharacterSetType(const E_CharacterSet characterSet)
{
    SpecificCharacterSetEnum = characterSet;
    return SpecificCharacterSet.putString(characterSetToDefinedTerm(SpecificCharacterSetEnum));
}


DSRTypes::E_PreliminaryFlag DSRDocument::getPreliminaryFlag() const
{
    return PreliminaryFlagEnum;
}


OFCondition DSRDocument::setPreliminaryFlag(const E_PreliminaryFlag flag)
{
    OFCondition result = EC_IllegalCall;
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(getDocumentType()))
    {
        PreliminaryFlagEnum = flag;
        result = EC_Normal;
    }
    return result;
}


DSRTypes::E_CompletionFlag DSRDocument::getCompletionFlag() const
{
    return CompletionFlagEnum;
}


DSRTypes::E_VerificationFlag DSRDocument::getVerificationFlag() const
{
    return VerificationFlagEnum;
}


OFBool DSRDocument::hasVerifyingObservers() const
{
    return (VerifyingObserver.card() > 0);
}


size_t DSRDocument::getNumberOfVerifyingObservers() const
{
    return OFstatic_cast(size_t, VerifyingObserver.card());
}


OFCondition DSRDocument::getVerifyingObserver(const size_t idx,
                                              OFString &dateTime,
                                              OFString &observerName,
                                              OFString &organization)
{
    DSRCodedEntryValue dummyCode;
    return getVerifyingObserver(idx, dateTime, observerName, dummyCode, organization);
}


OFCondition DSRDocument::getVerifyingObserver(const size_t idx,
                                              OFString &dateTime,
                                              OFString &observerName,
                                              DSRCodedEntryValue &observerCode,
                                              OFString &organization)
{
    OFCondition result = EC_IllegalParameter;
    /* clear all reference variables */
    dateTime.clear();
    observerName.clear();
    observerCode.clear();
    organization.clear();
    /* get specified entry */
    if ((idx > 0) && (idx <= getNumberOfVerifyingObservers()))
    {
        /* access by index is currently not very efficient */
        DcmItem *ditem = VerifyingObserver.getItem(OFstatic_cast(unsigned long, idx - 1));
        if (ditem != NULL)
        {
            result = getStringValueFromDataset(*ditem, DCM_VerificationDateTime, dateTime);
            if (result.good())
                result = getStringValueFromDataset(*ditem, DCM_VerifyingObserverName, observerName);
            if (result.good())
            {
                /* code is optional (type 2) */
                observerCode.readSequence(*ditem, DCM_VerifyingObserverIdentificationCodeSequence, "2" /*type*/);
                result = getStringValueFromDataset(*ditem, DCM_VerifyingOrganization, organization);
            }
            if (result.good())
            {
                if (dateTime.empty() || observerName.empty() || organization.empty())
                    result = SR_EC_InvalidValue;
            }
        }
    }
    return result;
}


DSRSOPInstanceReferenceList &DSRDocument::getPredecessorDocuments()
{
    /* pass current value of Specific Character Set */
    PredecessorDocuments.setSpecificCharacterSet(getSpecificCharacterSet());
    return PredecessorDocuments;
}


DSRSOPInstanceReferenceList &DSRDocument::getIdenticalDocuments()
{
    /* pass current value of Specific Character Set */
    IdenticalDocuments.setSpecificCharacterSet(getSpecificCharacterSet());
    return IdenticalDocuments;
}


DSRSOPInstanceReferenceList &DSRDocument::getCurrentRequestedProcedureEvidence()
{
    /* pass current value of Specific Character Set */
    CurrentRequestedProcedureEvidence.setSpecificCharacterSet(getSpecificCharacterSet());
    return CurrentRequestedProcedureEvidence;
}


DSRSOPInstanceReferenceList &DSRDocument::getPertinentOtherEvidence()
{
    /* pass current value of Specific Character Set */
    PertinentOtherEvidence.setSpecificCharacterSet(getSpecificCharacterSet());
    return PertinentOtherEvidence;
}


OFCondition DSRDocument::checkEvidence(OFList<DSRCompositeReferenceValue> *missingObjects,
                                       OFList<DSRCompositeReferenceValue> *superfluousObjects) const
{
    OFCondition result;
    /* collect all composite objects that are referenced in the document tree */
    OFList<DSRCompositeReferenceValue> objectList;
    DocumentTree.collectReferencedCompositeObjects(objectList);
    /* the rules for the evidence sequences depend on the document type */
    if (usesKeyObjectDocumentModule(getDocumentType()))
        result = checkKeyObjectDocumentEvidence(objectList, CurrentRequestedProcedureEvidence, missingObjects, superfluousObjects);
    else
        result = checkSRDocumentEvidence(objectList, CurrentRequestedProcedureEvidence, PertinentOtherEvidence, missingObjects, superfluousObjects);
    return result;
}


DSRReferencedInstanceList &DSRDocument::getReferencedInstances()
{
    return ReferencedInstances;
}


DSRCodingSchemeIdentificationList &DSRDocument::getCodingSchemeIdentification()
{
    /* pass current value of Specific Character Set */
    CodingSchemeIdentification.setSpecificCharacterSet(getSpecificCharacterSet());
    return CodingSchemeIdentification;
}


// --- get attributes (C++ string) ---

OFCondition DSRDocument::getSpecificCharacterSet(OFString &value,
                                                 const signed long pos) const
{
    return getStringValueFromElement(SpecificCharacterSet, value, pos);
}


OFCondition DSRDocument::getCompletionFlagDescription(OFString &value,
                                                     const signed long pos) const
{
    return getStringValueFromElement(CompletionFlagDescription, value, pos);
}


OFCondition DSRDocument::getModality(OFString &value,
                                     const signed long pos) const
{
    return getStringValueFromElement(Modality, value, pos);
}


OFCondition DSRDocument::getSOPClassUID(OFString &value,
                                        const signed long pos) const
{
    return getStringValueFromElement(SOPClassUID, value, pos);
}


OFCondition DSRDocument::getStudyInstanceUID(OFString &value,
                                             const signed long pos) const
{
    return getStringValueFromElement(StudyInstanceUID, value, pos);
}


OFCondition DSRDocument::getSeriesInstanceUID(OFString &value,
                                              const signed long pos) const
{
    return getStringValueFromElement(SeriesInstanceUID, value, pos);
}


OFCondition DSRDocument::getSOPInstanceUID(OFString &value,
                                           const signed long pos) const
{
    return getStringValueFromElement(SOPInstanceUID, value, pos);
}


OFCondition DSRDocument::getInstanceCreatorUID(OFString &value,
                                               const signed long pos) const
{
    return getStringValueFromElement(InstanceCreatorUID, value, pos);
}


OFCondition DSRDocument::getTimezoneOffsetFromUTC(OFString &value,
                                                  const signed long pos) const
{
    return getStringValueFromElement(TimezoneOffsetFromUTC, value, pos);
}


OFCondition DSRDocument::getPatientName(OFString &value,
                                        const signed long pos) const
{
    return getStringValueFromElement(PatientName, value, pos);
}


OFCondition DSRDocument::getPatientBirthDate(OFString &value,
                                             const signed long pos) const
{
    return getStringValueFromElement(PatientBirthDate, value, pos);
}


OFCondition DSRDocument::getPatientSex(OFString &value,
                                       const signed long pos) const
{
    return getStringValueFromElement(PatientSex, value, pos);
}


OFCondition DSRDocument::getPatientAge(OFString &value,
                                       const signed long pos) const
{
    return getStringValueFromElement(PatientAge, value, pos);
}


OFCondition DSRDocument::getPatientSize(OFString &value,
                                        const signed long pos) const
{
    return getStringValueFromElement(PatientSize, value, pos);
}


OFCondition DSRDocument::getPatientWeight(OFString &value,
                                          const signed long pos) const
{
    return getStringValueFromElement(PatientWeight, value, pos);
}


OFCondition DSRDocument::getReferringPhysicianName(OFString &value,
                                                   const signed long pos) const
{
    return getStringValueFromElement(ReferringPhysicianName, value, pos);
}


OFCondition DSRDocument::getStudyDescription(OFString &value,
                                             const signed long pos) const
{
    return getStringValueFromElement(StudyDescription, value, pos);
}


OFCondition DSRDocument::getSeriesDescription(OFString &value,
                                              const signed long pos) const
{
    return getStringValueFromElement(SeriesDescription, value, pos);
}


OFCondition DSRDocument::getProtocolName(OFString &value,
                                         const signed long pos) const
{
    return getStringValueFromElement(ProtocolName, value, pos);
}


OFCondition DSRDocument::getManufacturer(OFString &value,
                                         const signed long pos) const
{
    return getStringValueFromElement(Manufacturer, value, pos);
}


OFCondition DSRDocument::getManufacturerModelName(OFString &value,
                                                  const signed long pos) const
{
    return getStringValueFromElement(ManufacturerModelName, value, pos);
}


OFCondition DSRDocument::getDeviceSerialNumber(OFString &value,
                                               const signed long pos) const
{
    return getStringValueFromElement(DeviceSerialNumber, value, pos);
}


OFCondition DSRDocument::getSoftwareVersions(OFString &value,
                                             const signed long pos) const
{
    return getStringValueFromElement(SoftwareVersions, value, pos);
}


OFCondition DSRDocument::getSynchronizationFrameOfReferenceUID(OFString &value,
                                                               const signed long pos) const
{
    return getStringValueFromElement(SynchronizationFrameOfReferenceUID, value, pos);
}


OFCondition DSRDocument::getSynchronizationTrigger(OFString &value,
                                                   const signed long pos) const
{
    return getStringValueFromElement(SynchronizationTrigger, value, pos);
}


OFCondition DSRDocument::getAcquisitionTimeSynchronized(OFString &value,
                                                        const signed long pos) const
{
    return getStringValueFromElement(AcquisitionTimeSynchronized, value, pos);
}


OFCondition DSRDocument::getStudyDate(OFString &value,
                                      const signed long pos) const
{
    return getStringValueFromElement(StudyDate, value, pos);
}


OFCondition DSRDocument::getStudyTime(OFString &value,
                                      const signed long pos) const
{
    return getStringValueFromElement(StudyTime, value, pos);
}


OFCondition DSRDocument::getSeriesDate(OFString &value,
                                       const signed long pos) const
{
    return getStringValueFromElement(SeriesDate, value, pos);
}


OFCondition DSRDocument::getSeriesTime(OFString &value,
                                       const signed long pos) const
{
    return getStringValueFromElement(SeriesTime, value, pos);
}


OFCondition DSRDocument::getInstanceCreationDate(OFString &value,
                                                 const signed long pos) const
{
    return getStringValueFromElement(InstanceCreationDate, value, pos);
}


OFCondition DSRDocument::getInstanceCreationTime(OFString &value,
                                                 const signed long pos) const
{
    return getStringValueFromElement(InstanceCreationTime, value, pos);
}


OFCondition DSRDocument::getContentDate(OFString &value,
                                        const signed long pos) const
{
    return getStringValueFromElement(ContentDate, value, pos);
}


OFCondition DSRDocument::getContentTime(OFString &value,
                                        const signed long pos) const
{
    return getStringValueFromElement(ContentTime, value, pos);
}


OFCondition DSRDocument::getStudyID(OFString &value,
                                    const signed long pos) const
{
    return getStringValueFromElement(StudyID, value, pos);
}


OFCondition DSRDocument::getPatientID(OFString &value,
                                      const signed long pos) const
{
    return getStringValueFromElement(PatientID, value, pos);
}


OFCondition DSRDocument::getIssuerOfPatientID(OFString &value,
                                              const signed long pos) const
{
    return getStringValueFromElement(IssuerOfPatientID, value, pos);
}


OFCondition DSRDocument::getSeriesNumber(OFString &value,
                                         const signed long pos) const
{
    return getStringValueFromElement(SeriesNumber, value, pos);
}


OFCondition DSRDocument::getInstanceNumber(OFString &value,
                                           const signed long pos) const
{
    return getStringValueFromElement(InstanceNumber, value, pos);
}


OFCondition DSRDocument::getAccessionNumber(OFString &value,
                                            const signed long pos) const
{
    return getStringValueFromElement(AccessionNumber, value, pos);
}


// --- set attributes ---

OFCondition DSRDocument::setSpecificCharacterSet(const OFString &value,
                                                 const OFBool check)
{
    OFCondition result = (check) ? DcmCodeString::checkStringValue(value, "1-n") : EC_Normal;
    if (result.good())
    {
        /* try to map the given string to an enum value */
        SpecificCharacterSetEnum = definedTermToCharacterSet(value);
        /* there is not always a mapping to HTML/XML, so also check for a valid character set */
        if ((SpecificCharacterSetEnum == CS_unknown) && !DcmSpecificCharacterSet::isValidCharacterSet(value))
            DCMSR_WARN("Setting unknown/unsupported value \"" << value << "\" for SpecificCharacterSet");
        /* in any case, store the passed string value */
        result = SpecificCharacterSet.putOFStringArray(value);
    }
    return result;
}


OFCondition DSRDocument::setCompletionFlagDescription(const OFString &value,
                                                      const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(getDocumentType()))
    {
        if (check)
            result = DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet());
        if (result.good())
            result = CompletionFlagDescription.putOFStringArray(value);
    }
    return result;
}


OFCondition DSRDocument::setTimezoneOffsetFromUTC(const OFString &value,
                                                  const OFBool check)
{
    OFCondition result = (check) ? DcmShortString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = TimezoneOffsetFromUTC.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientName(const OFString &value,
                                        const OFBool check)
{
    OFCondition result = (check) ? DcmPersonName::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = PatientName.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientBirthDate(const OFString &value,
                                             const OFBool check)
{
    OFCondition result = (check) ? DcmDate::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = PatientBirthDate.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientSex(const OFString &value,
                                       const OFBool check)
{
    OFCondition result = (check) ? DcmCodeString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = PatientSex.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientAge(const OFString &value,
                                       const OFBool check)
{
    OFCondition result = (check) ? DcmAgeString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = PatientAge.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientSize(const OFString &value,
                                        const OFBool check)
{
    OFCondition result = (check) ? DcmDecimalString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = PatientSize.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientWeight(const OFString &value,
                                          const OFBool check)
{
    OFCondition result = (check) ? DcmDecimalString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = PatientWeight.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setReferringPhysicianName(const OFString &value,
                                                   const OFBool check)
{
    OFCondition result = (check) ? DcmPersonName::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = ReferringPhysicianName.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setStudyDescription(const OFString &value,
                                             const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = StudyDescription.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSeriesDescription(const OFString &value,
                                              const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = SeriesDescription.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setProtocolName(const OFString &value,
                                         const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = ProtocolName.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setManufacturer(const OFString &value,
                                         const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = Manufacturer.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setManufacturerModelName(const OFString &value,
                                                  const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = ManufacturerModelName.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setDeviceSerialNumber(const OFString &value,
                                               const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = DeviceSerialNumber.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSoftwareVersions(const OFString &value,
                                             const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1-n", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = SoftwareVersions.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSynchronizationFrameOfReferenceUID(const OFString &value,
                                                               const OFBool check)
{
    OFCondition result = (check) ? DcmUniqueIdentifier::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = SynchronizationFrameOfReferenceUID.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSynchronizationTrigger(const OFString &value,
                                                   const OFBool check)
{
    OFCondition result = (check) ? DcmCodeString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = SynchronizationTrigger.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setAcquisitionTimeSynchronized(const OFString &value,
                                                        const OFBool check)
{
    OFCondition result = (check) ? DcmCodeString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = AcquisitionTimeSynchronized.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setContentDate(const OFString &value,
                                        const OFBool check)
{
    OFCondition result = (check) ? DcmDate::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = ContentDate.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setContentTime(const OFString &value,
                                        const OFBool check)
{
    OFCondition result = (check) ? DcmTime::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = ContentTime.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setStudyDate(const OFString &value,
                                      const OFBool check)
{
    OFCondition result = (check) ? DcmDate::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = StudyDate.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setStudyTime(const OFString &value,
                                      const OFBool check)
{
    OFCondition result = (check) ? DcmTime::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = StudyTime.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSeriesDate(const OFString &value,
                                       const OFBool check)
{
    OFCondition result = (check) ? DcmDate::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = SeriesDate.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSeriesTime(const OFString &value,
                                       const OFBool check)
{
    OFCondition result = (check) ? DcmTime::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = SeriesTime.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setStudyID(const OFString &value,
                                    const OFBool check)
{
    OFCondition result = (check) ? DcmShortString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = StudyID.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setPatientID(const OFString &value,
                                      const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = PatientID.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setIssuerOfPatientID(const OFString &value,
                                              const OFBool check)
{
    OFCondition result = (check) ? DcmLongString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = IssuerOfPatientID.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setSeriesNumber(const OFString &value,
                                         const OFBool check)
{
    OFCondition result = (check) ? DcmIntegerString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = SeriesNumber.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setInstanceNumber(const OFString &value,
                                           const OFBool check)
{
    OFCondition result = (check) ? DcmIntegerString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = InstanceNumber.putOFStringArray(value);
    return result;
}


OFCondition DSRDocument::setAccessionNumber(const OFString &value,
                                            const OFBool check)
{
    OFCondition result = (check) ? DcmShortString::checkStringValue(value, "1", getSpecificCharacterSet()) : EC_Normal;
    if (result.good())
        result = AccessionNumber.putOFStringArray(value);
    return result;
}


// --- document management functions

void DSRDocument::createNewStudy()
{
    /* clear all study-related attributes (including the Patient Study Module) */
    clearStudyData();
    /* the following method also creates new a study (since UID is empty) and SOP Instance */
    createNewSeries();
}


void DSRDocument::createNewSeries()
{
    /* clear all series-related attributes */
    SeriesInstanceUID.clear();
    SeriesNumber.clear();
    SeriesDate.clear();
    SeriesTime.clear();
    SeriesDescription.clear();
    /* also creates new series (since UID is empty) */
    createNewSOPInstance();
}


OFCondition DSRDocument::createNewSeriesInStudy(const OFString &studyUID,
                                                const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    if (!studyUID.empty())
    {
        /* check parameter for conformance with VR and VM (if needed) */
        result = (check) ? DcmUniqueIdentifier::checkStringValue(studyUID, "1") : EC_Normal;
        if (result.good())
        {
            StudyInstanceUID.putOFStringArray(studyUID);
            /* also creates new SOP Instance */
            createNewSeries();
        }
    }
    return result;
}


void DSRDocument::createNewSOPInstance()
{
    SOPInstanceUID.clear();
    /* reset FinalizedFlag */
    FinalizedFlag = OFFalse;
    /* update all DICOM attributes (incl. empty UIDs) */
    updateAttributes();
}


OFCondition DSRDocument::createNewDocument()
{
    /* create new document with the same type as the current one */
    return createNewDocument(getDocumentType());
}


OFCondition DSRDocument::createNewDocument(const E_DocumentType documentType)
{
    /* document type is stored only once (namely in the document tree) */
    OFCondition result = DocumentTree.changeDocumentType(documentType, OFTrue /*deleteTree*/);
    if (result.good())
    {
        /* clear object (all member variables) */
        clear();
        /* set initial values for a new SOP Instance */
        createNewSOPInstance();
    }
    return result;
}


OFCondition DSRDocument::changeDocumentType(const E_DocumentType documentType)
{
    const E_DocumentType oldDocumentType = getDocumentType();
    /* document type is stored only once (namely in the document tree) */
    OFCondition result = DocumentTree.changeDocumentType(documentType, OFFalse /*deleteTree*/);
    if (result.good())
    {
        /* reset FinalizedFlag (if document type has changed) */
        if (documentType != oldDocumentType)
            FinalizedFlag = OFFalse;
        /* update IOD-specific DICOM attributes */
        updateAttributes(OFFalse /*updateAll*/);
    }
    return result;
}


OFCondition DSRDocument::createRevisedVersion(const OFBool clearList)
{
    OFCondition result = EC_IllegalCall;
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(getDocumentType()))
    {
        /* check whether document is already completed */
        if (CompletionFlagEnum == CF_Complete)
        {
            if (clearList)
                PredecessorDocuments.clear();
            /* add current document */
            OFString studyUID, seriesUID, classUID, instanceUID;
            result = PredecessorDocuments.addItem(getStringValueFromElement(StudyInstanceUID, studyUID),
                                                  getStringValueFromElement(SeriesInstanceUID, seriesUID),
                                                  getStringValueFromElement(SOPClassUID, classUID),
                                                  getStringValueFromElement(SOPInstanceUID, instanceUID));
            if (result.good())
            {
                IdenticalDocuments.clear();
                /* reset Completion Flag, delete description */
                CompletionFlagEnum = CF_invalid;
                CompletionFlagDescription.clear();
                /* clear content date/time, will be set automatically in updateAttributes() */
                ContentDate.clear();
                ContentTime.clear();
                /* clear list of verifying observers and set flag to UNVERIFIED */
                removeVerification();
                /* remove digital signatures from document tree */
                DocumentTree.removeSignatures();
                /* create new instance UID, update creation date/time and reset finalized flag */
                createNewSOPInstance();
            }
        }
    }
    return result;
}


OFCondition DSRDocument::completeDocument()
{
    /* complete document with empty/absent completion description */
    return completeDocument("");
}


OFCondition DSRDocument::completeDocument(const OFString &description,
                                          const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(getDocumentType()))
    {
        /* if document is not already completed */
        if (CompletionFlagEnum != CF_Complete)
        {
            /* check parameter for conformance with VR and VM (if needed) */
            result = (check) ? DcmLongString::checkStringValue(description, "1", getSpecificCharacterSet()) : EC_Normal;
            if (result.good())
            {
                /* completed for now and ever */
                CompletionFlagEnum = CF_Complete;
                /* Completion Flag Description */
                setCompletionFlagDescription(description);
            }
        }
    }
    return result;
}


OFCondition DSRDocument::verifyDocument(const OFString &observerName,
                                        const OFString &organization,
                                        const OFString &dateTime,
                                        const OFBool check)
{
    /* empty CodedEntryValue */
    return verifyDocument(observerName, DSRCodedEntryValue() /*dummy*/, organization, dateTime, check);
}


OFCondition DSRDocument::verifyDocument(const OFString &observerName,
                                        const DSRCodedEntryValue &observerCode,
                                        const OFString &organization,
                                        const OFString &dateTime,
                                        const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(getDocumentType()))
    {
        /* verify completed documents only */
        if (CompletionFlagEnum == CF_Complete)
        {
            /* empty strings are not allowed (type 1 attributes) */
            if (!observerName.empty() && !organization.empty())
            {
                /* check parameters for conformance with VR and VM (if needed) */
                if (check)
                {
                    if (observerCode.isEmpty() || observerCode.isValid())
                        result = EC_Normal;
                    if (result.good())
                        result = DcmPersonName::checkStringValue(observerName, "1", getSpecificCharacterSet());
                    if (result.good())
                        result = DcmLongString::checkStringValue(organization, "1", getSpecificCharacterSet());
                    if (result.good())
                        result = DcmDateTime::checkStringValue(dateTime, "1");
                } else {
                    /* no checks, so everything is fine */
                    result = EC_Normal;
                }
                if (result.good())
                {
                    DcmItem *ditem = new DcmItem();
                    if (ditem != NULL)
                    {
                        /* write Verifying Observer Name */
                        putStringValueToDataset(*ditem, DCM_VerifyingObserverName, observerName);
                        /* write Verifying Observer Identification Code Sequence (might be empty, type 2) */
                        observerCode.writeSequence(*ditem, DCM_VerifyingObserverIdentificationCodeSequence);
                        /* write Verifying Organization */
                        putStringValueToDataset(*ditem, DCM_VerifyingOrganization, organization);
                        /* write Verification DateTime */
                        if (dateTime.empty())
                        {
                            OFString tmpString;
                            /* format: YYYYMMDDHHMMSS */
                            currentDateTime(tmpString);
                            putStringValueToDataset(*ditem, DCM_VerificationDateTime, tmpString);
                        } else
                            putStringValueToDataset(*ditem, DCM_VerificationDateTime, dateTime);
                        /* insert items into sequence */
                        VerifyingObserver.insert(ditem);
                        /* set Verification Flag to VERIFIED */
                        VerificationFlagEnum = VF_Verified;
                        /* reset FinalizedFlag */
                        FinalizedFlag = OFFalse;
                    } else
                        result = EC_MemoryExhausted;
                }
            } else
                result = EC_IllegalParameter;
        }
    }
    return result;
}


void DSRDocument::removeVerification()
{
    /* clear list of verifying observers and set flag to UNVERIFIED */
    VerifyingObserver.clear();
    VerificationFlagEnum = VF_Unverified;
    /* reset FinalizedFlag */
    FinalizedFlag = OFFalse;
}


OFCondition DSRDocument::finalizeDocument()
{
    OFCondition result = EC_IllegalCall;
    /* document can only be finalized if it is already completed */
    if (CompletionFlagEnum == CF_Complete)
    {
        /* set FinalizedFlag */
        FinalizedFlag = OFTrue;
        result = EC_Normal;
    }
    return result;
}


void DSRDocument::updateAttributes(const OFBool updateAll,
                                   const OFBool verboseMode)
{
    if (verboseMode)
        DCMSR_DEBUG("Updating " << (updateAll ? "all " : "") << "DICOM header attributes");
    const E_DocumentType documentType = getDocumentType();
    /* retrieve SOP Class UID from internal document type */
    SOPClassUID.putString(documentTypeToSOPClassUID(documentType));
    /* put modality string depending on document type */
    Modality.putString(documentTypeToModality(documentType));
    if (updateAll)
    {
        OFString tmpString;
        /* determine local timezone (if required) */
        if (requiresTimezoneModule(documentType) && TimezoneOffsetFromUTC.isEmpty())
        {
            DCMSR_DEBUG("  Determining local timezone for TimezoneOffsetFromUTC");
            TimezoneOffsetFromUTC.putOFStringArray(localTimezone(tmpString));
        }

        /* create new instance number if required (type 1) */
        if (InstanceNumber.isEmpty())
            InstanceNumber.putString("1");
        /* create new series number if required (type 1) */
        if (SeriesNumber.isEmpty())
            SeriesNumber.putString("1");

        char uid[100];
        /* create new SOP Instance UID if required */
        if (SOPInstanceUID.isEmpty())
        {
            if (verboseMode)
                DCMSR_DEBUG("  Generating new value for SOPInstanceUID");
            SOPInstanceUID.putString(dcmGenerateUniqueIdentifier(uid, SITE_INSTANCE_UID_ROOT));
            /* set instance creation date to current date (YYYYMMDD) */
            InstanceCreationDate.putOFStringArray(currentDate(tmpString));
            /* set instance creation time to current time (HHMMSS) */
            InstanceCreationTime.putOFStringArray(currentTime(tmpString));
        }
        /* create new Study Instance UID if required */
        if (StudyInstanceUID.isEmpty())
        {
            if (verboseMode)
                DCMSR_DEBUG("  Generating new value for StudyInstanceUID");
            StudyInstanceUID.putString(dcmGenerateUniqueIdentifier(uid, SITE_STUDY_UID_ROOT));
            /* remember this value, see isDifferentStudy() */
            GeneratedStudyInstanceUID = uid;
        }
        /* create new Series Instance UID if required */
        if (SeriesInstanceUID.isEmpty())
        {
            if (verboseMode)
                DCMSR_DEBUG("  Generating new value for SeriesInstanceUID");
            SeriesInstanceUID.putString(dcmGenerateUniqueIdentifier(uid, SITE_SERIES_UID_ROOT));
        }

        /* check and set content date if required */
        if (ContentDate.isEmpty())
            ContentDate.putString(getStringValueFromElement(InstanceCreationDate));
        /* check and set content time if required */
        if (ContentTime.isEmpty())
            ContentTime.putString(getStringValueFromElement(InstanceCreationTime));
    }
    /* not all SR IODs contain the SR Document General Module */
    if (usesSRDocumentGeneralModule(documentType))
    {
        /* set Preliminary Flag */
        PreliminaryFlag.putString(preliminaryFlagToEnumeratedValue(PreliminaryFlagEnum));
        /* check and adjust Completion Flag if required */
        if (CompletionFlagEnum == CF_invalid)
            CompletionFlagEnum = CF_Partial;
        CompletionFlag.putString(completionFlagToEnumeratedValue(CompletionFlagEnum));
        /* check and adjust Verification Flag if required */
        if (VerificationFlagEnum == VF_invalid)
            VerificationFlagEnum = VF_Unverified;
        VerificationFlag.putString(verificationFlagToEnumeratedValue(VerificationFlagEnum));
    } else {
        /* if not, reset the various flags and clear related information */
        PreliminaryFlagEnum = PF_invalid;
        CompletionFlagEnum = CF_invalid;
        VerificationFlagEnum = VF_invalid;
        PreliminaryFlag.clear();
        CompletionFlag.clear();
        CompletionFlagDescription.clear();
        VerificationFlag.clear();
        VerifyingObserver.clear();
    }
}
