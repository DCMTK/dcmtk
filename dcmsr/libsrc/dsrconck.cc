/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation are maintained by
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
 *    classes: DSRConsistencyChecker, DSRSingleStudyConsistencyChecker
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrconck.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dctagnam.h"
#include "dcmtk/dcmdata/dcvrtm.h"

#include "dcmtk/ofstd/ofstd.h"


/*--------------------*
 *  helper functions  *
 *--------------------*/

// get the first value of an attribute from the dataset (an empty value is returned if missing).
// In contrast to DSRTypes::getStringValueFromDataset(), any value that is not encoded as a
// character string is rejected, and a VR that differs from the data dictionary is not reported.
static OFBool getStringValue(const DcmTagKey &tagKey,
                             DcmItem &dataset,
                             OFString &value)
{
    OFBool result = OFTrue;
    DcmElement *element = NULL;
    value.clear();
    if (dataset.findAndGetElement(tagKey, element).good() && !element->isEmpty())
    {
        const DcmVR vr(element->ident());
        result = vr.isaString();
        if (result)
            element->getOFString(value, 0);
        else
            DCMSR_DEBUG("Cannot use value of " << DcmTagWithName(tagKey) << " in dataset because of unexpected VR " << vr.getVRName());
    }
    return result;
}


// compare an identifier of the document with the one of the dataset (e.g. the Patient ID).
// The names of the document and dataset are only used for log messages. The reason for a
// returned error is only reported as a warning if it cannot be derived from the status.
static OFCondition compareIdentifier(const DcmTagKey &tagKey,
                                     const OFString &documentValue,
                                     const OFString &documentCharset,
                                     DcmItem &dataset,
                                     const OFBool required,
                                     const OFString &documentName,
                                     const OFString &datasetName)
{
    OFCondition result = EC_Normal;
    OFString datasetValue, datasetCharset;
    dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, datasetCharset);
    if (!getStringValue(tagKey, dataset, datasetValue))
    {
        /* there is a value in the dataset, but it is unknown */
        DCMSR_WARN("Cannot use value of " << DcmTagWithName(tagKey) << " in " << datasetName << " because of unexpected VR");
        result = SR_EC_CannotCheckPatientIdentity;
    }
    else if (required && documentValue.empty() && !datasetValue.empty())
    {
        /* otherwise, objects with different values could be added to the document */
        DCMSR_WARN(DcmTagWithName(tagKey) << " missing or empty in " << documentName << ", but available in " << datasetName);
        result = SR_EC_CannotCheckPatientIdentity;
    }
    else if (documentValue.empty() != datasetValue.empty())
    {
        /* in all other cases, a missing value is not regarded as a difference */
        const OFString message = DcmTagWithName(tagKey).toString() + " missing or empty in "
            + (documentValue.empty() ? documentName : datasetName);
        if (required)
            DCMSR_WARN(message << ", assuming that it belongs to the same patient");
        else
            DCMSR_DEBUG(message << ", skipping comparison");
    }
    else if (!documentValue.empty())
    {
        /* compare the values as text, i.e. independent of the character set */
        OFBool sameText = OFFalse;
        const OFCondition status = DcmSpecificCharacterSet::compareStrings(documentValue, documentCharset, datasetValue, datasetCharset, sameText);
        if (status.bad())
        {
            DCMSR_WARN("Cannot compare " << DcmTagWithName(tagKey) << " of " << documentName << " and " << datasetName << ": " << status.text());
            result = SR_EC_CannotCheckPatientIdentity;
        }
        else if (!sameText)
        {
            DCMSR_DEBUG("Different values for " << DcmTagWithName(tagKey) << " in " << documentName << " and " << datasetName);
            result = SR_EC_DifferentPatient;
        }
    }
    return result;
}


// check whether the two given values are different, depending on their value representation
static OFBool isDifferentValue(const DcmEVR evr,
                               const OFString &documentValue,
                               const OFString &documentCharset,
                               const OFString &datasetValue,
                               const OFString &datasetCharset)
{
    OFBool result = (documentValue != datasetValue);
    if (result && (evr == EVR_TM))
    {
        /* the same time might be specified with a different precision (the time zone is not considered) */
        OFTime documentTime, datasetTime;
        if (DcmTime::getOFTimeFromString(documentValue, documentTime).good() && DcmTime::getOFTimeFromString(datasetValue, datasetTime).good())
            result = (documentTime != datasetTime);
    }
    else if (result && (evr == EVR_DS))
    {
        /* the same number might be formatted differently */
        OFBool success1 = OFFalse;
        OFBool success2 = OFFalse;
        const double documentNumber = OFStandard::atof(documentValue.c_str(), &success1);
        const double datasetNumber = OFStandard::atof(datasetValue.c_str(), &success2);
        if (success1 && success2)
            result = (documentNumber != datasetNumber);
    }
    else if (result || (documentCharset != datasetCharset))
    {
        /* values that cannot be compared are not regarded as different */
        OFBool sameText = OFFalse;
        const OFString delimiters = (evr == EVR_PN) ? "^=" : "";
        result = DcmSpecificCharacterSet::compareStrings(documentValue, documentCharset, datasetValue, datasetCharset, sameText, delimiters).good() && !sameText;
    }
    return result;
}


// compare the value of the document with the one of the dataset and append name and tag of the
// attribute to the given string if the values are different (and none of them is missing).
// The parameter 'getValue' is a pointer to the method of DSRDocument that returns the value,
// e.g. &DSRDocument::getPatientName. It is called for the given document with ".*" (see below).
static void compareAttribute(const DcmTagKey &tagKey,
                             const DSRDocument &document,
                             OFCondition (DSRDocument::*getValue)(OFString &, const signed long) const,
                             DcmItem &dataset,
                             OFString &differences)
{
    OFString documentValue, documentCharset, datasetValue, datasetCharset;
    (document.*getValue)(documentValue, 0 /* first component */);
    if (!documentValue.empty() && getStringValue(tagKey, dataset, datasetValue) && !datasetValue.empty())
    {
        DcmTag tag(tagKey);
        document.getSpecificCharacterSet(documentCharset, -1 /* all components */);
        dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, datasetCharset);
        /* use the VR from the data dictionary, since the one in the dataset might be wrong */
        if (isDifferentValue(tag.getEVR(), documentValue, documentCharset, datasetValue, datasetCharset))
        {
            if (!differences.empty())
                differences += ", ";
            differences += DcmTagWithName(tag);
        }
    }
}


// report all attributes with different values (if any)
static void reportDifferences(const OFString &differences,
                              const OFString &documentName,
                              const OFString &datasetName)
{
    /* do not output the values, since they might contain patient information */
    if (!differences.empty())
        DCMSR_WARN(datasetName << " differs from " << documentName << " in value of " << differences);
}


/*------------------*
 *  implementation  *
 *------------------*/

// implementation of class DSRConsistencyChecker

DSRConsistencyChecker::DSRConsistencyChecker()
  : IssuerOfPatientID(),
    IssuerCharacterSet(),
    IssuerDatasetName()
{
}


DSRConsistencyChecker::~DSRConsistencyChecker()
{
}


void DSRConsistencyChecker::clear()
{
    IssuerOfPatientID.clear();
    IssuerCharacterSet.clear();
    IssuerDatasetName.clear();
}


void DSRConsistencyChecker::registerObject(DcmItem &dataset)
{
    /* only remember the first available value */
    if (IssuerOfPatientID.empty() && getStringValue(DCM_IssuerOfPatientID, dataset, IssuerOfPatientID) && !IssuerOfPatientID.empty())
    {
        dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, IssuerCharacterSet);
        IssuerDatasetName = getDatasetName(dataset);
    }
}


OFCondition DSRConsistencyChecker::checkConsistency(const DSRDocument &document,
                                                    DcmItem &dataset)
{
    /* there is no need to compare any other attributes if the patient is different */
    OFCondition result = checkPatientIdentity(document, dataset);
    if (result.good())
        result = checkPatientData(document, dataset);
    if (result.good())
        result = checkStudyData(document, dataset);
    return result;
}


OFCondition DSRConsistencyChecker::checkPatientIdentity(const DSRDocument &document,
                                                        DcmItem &dataset)
{
    OFString patientID, issuerOfPatientID, charset;
    const OFString documentName = getDocumentName();
    const OFString datasetName = getDatasetName(dataset);
    document.getPatientID(patientID);
    document.getIssuerOfPatientID(issuerOfPatientID);
    document.getSpecificCharacterSet(charset, -1 /* all components */);
    /* the Patient ID is essential for this check */
    OFCondition result = compareIdentifier(DCM_PatientID, patientID, charset, dataset, OFTrue /*required*/, documentName, datasetName);
    /* different issuers might use the same Patient ID, but the issuer is optional (type 3) */
    if (result.good())
    {
        if (issuerOfPatientID.empty() && !IssuerOfPatientID.empty())
        {
            /* use the value from one of the objects that have already been added */
            result = compareIdentifier(DCM_IssuerOfPatientID, IssuerOfPatientID, IssuerCharacterSet, dataset, OFFalse /*required*/, IssuerDatasetName, datasetName);
        } else
            result = compareIdentifier(DCM_IssuerOfPatientID, issuerOfPatientID, charset, dataset, OFFalse /*required*/, documentName, datasetName);
    }
    return result;
}


OFCondition DSRConsistencyChecker::checkPatientData(const DSRDocument &document,
                                                    DcmItem &dataset)
{
    OFString differences;
    /* NB: these attributes should be in sync with DSRDocument::readPatientData() */
    compareAttribute(DCM_PatientName, document, &DSRDocument::getPatientName, dataset, differences);
    compareAttribute(DCM_PatientBirthDate, document, &DSRDocument::getPatientBirthDate, dataset, differences);
    compareAttribute(DCM_PatientSex, document, &DSRDocument::getPatientSex, dataset, differences);
    /* differences are only reported, i.e. they are not regarded as an error */
    reportDifferences(differences, getDocumentName(), getDatasetName(dataset));
    return EC_Normal;
}


OFCondition DSRConsistencyChecker::checkStudyData(const DSRDocument &document,
                                                  DcmItem &dataset)
{
    OFString documentUID, datasetUID;
    document.getStudyInstanceUID(documentUID);
    dataset.findAndGetOFString(DCM_StudyInstanceUID, datasetUID);
    /* the attributes are only expected to be the same for the same study */
    if (documentUID == datasetUID)
    {
        OFString differences;
        /* NB: these attributes should be in sync with DSRDocument::readStudyData() */
        compareAttribute(DCM_StudyDate, document, &DSRDocument::getStudyDate, dataset, differences);
        compareAttribute(DCM_StudyTime, document, &DSRDocument::getStudyTime, dataset, differences);
        compareAttribute(DCM_ReferringPhysicianName, document, &DSRDocument::getReferringPhysicianName, dataset, differences);
        compareAttribute(DCM_StudyID, document, &DSRDocument::getStudyID, dataset, differences);
        compareAttribute(DCM_AccessionNumber, document, &DSRDocument::getAccessionNumber, dataset, differences);
        compareAttribute(DCM_StudyDescription, document, &DSRDocument::getStudyDescription, dataset, differences);
        compareAttribute(DCM_PatientAge, document, &DSRDocument::getPatientAge, dataset, differences);
        compareAttribute(DCM_PatientSize, document, &DSRDocument::getPatientSize, dataset, differences);
        compareAttribute(DCM_PatientWeight, document, &DSRDocument::getPatientWeight, dataset, differences);
        /* differences are only reported, i.e. they are not regarded as an error */
        reportDifferences(differences, getDocumentName(), getDatasetName(dataset));
    }
    return EC_Normal;
}


OFString DSRConsistencyChecker::getDocumentName() const
{
    return "document";
}


OFString DSRConsistencyChecker::getDatasetName(DcmItem &dataset) const
{
    OFString instanceUID;
    dataset.findAndGetOFString(DCM_SOPInstanceUID, instanceUID);
    return "SOP Instance \"" + instanceUID + "\"";
}


// implementation of class DSRSingleStudyConsistencyChecker

DSRSingleStudyConsistencyChecker::DSRSingleStudyConsistencyChecker()
  : DSRConsistencyChecker()
{
}


DSRSingleStudyConsistencyChecker::~DSRSingleStudyConsistencyChecker()
{
}


OFCondition DSRSingleStudyConsistencyChecker::checkStudyData(const DSRDocument &document,
                                                             DcmItem &dataset)
{
    OFCondition result = EC_Normal;
    OFString documentUID, datasetUID;
    document.getStudyInstanceUID(documentUID);
    dataset.findAndGetOFString(DCM_StudyInstanceUID, datasetUID);
    if (documentUID == datasetUID)
    {
        /* only report differences in the other study attributes */
        result = DSRConsistencyChecker::checkStudyData(document, dataset);
    } else {
        DCMSR_DEBUG("Different values for " << DcmTagWithName(DCM_StudyInstanceUID) << " in " << getDocumentName() << " and " << getDatasetName(dataset));
        result = SR_EC_DifferentStudy;
    }
    return result;
}
