/*
 *
 *  Copyright (C) 2014-2027, J. Riesmeier, Oldenburg, Germany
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
 *    test program for class DSRDocument
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstream.h"

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsriodcc.h"
#include "dcmtk/dcmsr/dsrxmld.h"
#include "dcmtk/dcmsr/codes/dcm.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */


OFTEST(dcmsr_setAndGetPatientData)
{
    DSRDocument doc;
    OFString value;
    /* check whether the values are set correctly */
    OFCHECK(doc.setPatientName("Dow^John").good());
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Dow^John");
    OFCHECK(doc.setPatientBirthDate("19600707").good());
    OFCHECK(doc.getPatientBirthDate(value).good());
    OFCHECK_EQUAL(value, "19600707");
    OFCHECK(doc.setPatientID("0815").good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "0815");
    OFCHECK(doc.setIssuerOfPatientID("The Assigning Authority").good());
    OFCHECK(doc.getIssuerOfPatientID(value).good());
    OFCHECK_EQUAL(value, "The Assigning Authority");
    OFCHECK(doc.setPatientSex("M").good());
    OFCHECK(doc.getPatientSex(value).good());
    OFCHECK_EQUAL(value, "M");
    /* also check some recently introduced attributes */
    OFCHECK(doc.setPatientAge("042Y").good());
    OFCHECK(doc.getPatientAge(value).good());
    OFCHECK_EQUAL(value, "042Y");
    OFCHECK(doc.setPatientSize("1.88").good());
    OFCHECK(doc.getPatientSize(value).good());
    OFCHECK_EQUAL(value, "1.88");
    OFCHECK(doc.setPatientWeight("80").good());
    OFCHECK(doc.getPatientWeight(value).good());
    OFCHECK_EQUAL(value, "80");
}


OFTEST(dcmsr_setSpecificCharacterSet)
{
    /* first, create an SR document and set the character set */
    DSRDocument doc;
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
    OFCHECK(doc.setSpecificCharacterSet("ISO_IR 100").good());
    /* then pass a value with special or invalid characters to a setXXX() method */
    OFCHECK(doc.setPatientName("Riesmeier^J\366rg", OFTrue /*check*/).good());
    OFCHECK(doc.setPatientName("^^^^^^", OFTrue /*check*/).bad());
    OFCHECK(doc.setPatientName("^^^^^^", OFFalse /*check*/).good());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFTrue /*check*/).bad());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFFalse /*check*/).good());
    /* the character set is also used for the lists of referenced SOP Instances */
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().setStorageMediaFileSetID("J\366RG", OFTrue /*check*/).good());
    OFCHECK(doc.getPertinentOtherEvidence().addItem("1.2.3", "1.2.3.5", UID_CTImageStorage, "1.2.3.5.1").good());
    OFCHECK(doc.getPertinentOtherEvidence().setStorageMediaFileSetID("J\366RG", OFTrue /*check*/).good());
    /* disable VR checker by setting and invalid character set and try again */
    OFCHECK(doc.setSpecificCharacterSet("UNKNOWN").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_invalid);
    OFCHECK(doc.setPatientName("^^^^^^", OFTrue /*check*/).good());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFTrue /*check*/).good());
    /* set default character repertoire (ASCII) and try again */
    OFCHECK(doc.setSpecificCharacterSet("").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
    OFCHECK(doc.setPatientName("Riesmeier^J\366rg", OFTrue /*check*/).bad());
    OFCHECK(doc.setSpecificCharacterSet("ISO_IR 6").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
}


/* create a dataset with the patient and study data to be read */
static void createPatientStudyData(DcmDataset &dataset,
                                   const char *charset,
                                   const char *patientName,
                                   const char *studyDescription)
{
    dataset.clear();
    OFCHECK(dataset.putAndInsertOFStringArray(DCM_SpecificCharacterSet, charset).good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, patientName).good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDescription, studyDescription).good());
    /* this value is not read, so it should never be reported */
    OFCHECK(dataset.putAndInsertString(DCM_InstitutionName, "K\366ln").good());
}


OFTEST(dcmsr_readStudyDataAllAttributes)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DcmDataset dataset;
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDate, "20261223").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyTime, "120000").good());
    OFCHECK(dataset.putAndInsertString(DCM_ReferringPhysicianName, "Doe^Jane").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyID, "S1").good());
    OFCHECK(dataset.putAndInsertString(DCM_AccessionNumber, "A1").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDescription, "Test").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientAge, "066Y").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSize, "1.8").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientWeight, "80").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, "Doe^John").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "P1").good());
    OFCHECK(dataset.putAndInsertString(DCM_IssuerOfPatientID, "Hospital").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, "19600707").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSex, "M").good());
    /* make sure that all attributes are really read (also optional ones, where a missing value is not reported) */
    OFString value;
    DSRDocument doc;
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK_EQUAL(value, "1.2.3");
    OFCHECK(doc.getStudyDate(value).good());
    OFCHECK_EQUAL(value, "20261223");
    OFCHECK(doc.getStudyTime(value).good());
    OFCHECK_EQUAL(value, "120000");
    OFCHECK(doc.getReferringPhysicianName(value).good());
    OFCHECK_EQUAL(value, "Doe^Jane");
    OFCHECK(doc.getStudyID(value).good());
    OFCHECK_EQUAL(value, "S1");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    OFCHECK(doc.getStudyDescription(value).good());
    OFCHECK_EQUAL(value, "Test");
    OFCHECK(doc.getPatientAge(value).good());
    OFCHECK_EQUAL(value, "066Y");
    OFCHECK(doc.getPatientSize(value).good());
    OFCHECK_EQUAL(value, "1.8");
    OFCHECK(doc.getPatientWeight(value).good());
    OFCHECK_EQUAL(value, "80");
    /* the attributes of the patient module are read by both methods */
    DSRDocument doc2;
    OFCHECK(doc2.readPatientData(dataset).good());
    DSRDocument *docs[] = { &doc, &doc2 };
    for (size_t i = 0; i < 2; ++i)
    {
        OFCHECK(docs[i]->getPatientName(value).good());
        OFCHECK_EQUAL(value, "Doe^John");
        OFCHECK(docs[i]->getPatientID(value).good());
        OFCHECK_EQUAL(value, "P1");
        OFCHECK(docs[i]->getIssuerOfPatientID(value).good());
        OFCHECK_EQUAL(value, "Hospital");
        OFCHECK(docs[i]->getPatientBirthDate(value).good());
        OFCHECK_EQUAL(value, "19600707");
        OFCHECK(docs[i]->getPatientSex(value).good());
        OFCHECK_EQUAL(value, "M");
    }
}


OFTEST(dcmsr_readStudyDataWithMissingAttributes)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    OFString value, generatedUID;
    DcmDataset dataset;
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, "Doe^John").good());
    /* values that have been set before are not changed */
    DSRDocument doc;
    OFCHECK(doc.setPatientID("P1").good());
    OFCHECK(doc.setAccessionNumber("A1").good());
    OFCHECK(doc.getStudyInstanceUID(generatedUID).good());
    OFCHECK(generatedUID != "1.2.3");
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Doe^John");
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "P1");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    /* the same patient and study, i.e. further values are added */
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "P1").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, "19600707").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientWeight, "80").good());
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(dataset.findAndDeleteElement(DCM_PatientBirthDate).good());
    OFCHECK(dataset.findAndDeleteElement(DCM_PatientWeight).good());
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getPatientBirthDate(value).good());
    OFCHECK_EQUAL(value, "19600707");
    OFCHECK(doc.getPatientWeight(value).good());
    OFCHECK_EQUAL(value, "80");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    /* the same patient but a different study, i.e. only the patient data is kept */
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.4").good());
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK_EQUAL(value, "1.2.4");
    OFCHECK(doc.getPatientBirthDate(value).good());
    OFCHECK_EQUAL(value, "19600707");
    OFCHECK(doc.getPatientWeight(value).good());
    OFCHECK(value.empty());
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK(value.empty());
    /* a different patient, but only the patient data is read */
    OFCHECK(doc.setAccessionNumber("A2").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "P2").good());
    OFCHECK(dataset.putAndInsertString(DCM_IssuerOfPatientID, "Hospital 1").good());
    OFCHECK(doc.readPatientData(dataset).good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "P2");
    OFCHECK(doc.getPatientBirthDate(value).good());
    OFCHECK(value.empty());
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A2");
    /* the same Patient ID from a different issuer is also a different patient */
    OFCHECK(doc.setPatientSex("F").good());
    OFCHECK(dataset.putAndInsertString(DCM_IssuerOfPatientID, "Hospital 2").good());
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getIssuerOfPatientID(value).good());
    OFCHECK_EQUAL(value, "Hospital 2");
    OFCHECK(doc.getPatientSex(value).good());
    OFCHECK(value.empty());
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK(value.empty());
    /* the Study Instance UID is generated again for a new study */
    doc.createNewStudy();
    OFCHECK(doc.setAccessionNumber("A3").good());
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A3");
    /* the Patient ID is compared independent of the character set (this requires a conversion library) */
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        DSRDocument doc2;
        OFCHECK(doc2.setSpecificCharacterSetType(DSRTypes::CS_UTF8).good());
        OFCHECK(doc2.setPatientID("J\303\266rg").good());
        OFCHECK(doc2.setPatientSex("M").good());
        createPatientStudyData(dataset, "ISO_IR 100", "Doe^John", "Test");
        OFCHECK(dataset.putAndInsertString(DCM_PatientID, "J\366rg").good());
        OFCHECK(doc2.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK(doc2.getPatientSex(value).good());
        OFCHECK_EQUAL(value, "M");
        OFCHECK(dataset.putAndInsertString(DCM_PatientID, "J\374rg").good());
        OFCHECK(doc2.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK(doc2.getPatientSex(value).good());
        OFCHECK(value.empty());
    }
}


OFTEST(dcmsr_readStudyDataWithCharacterSet)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DcmDataset dataset;
    OFString value;
    /* the character set is taken over if there is none in the document */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "ISO_IR 100", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK_EQUAL(value, "Test");
        /* the same character set can be used again, but not a different one */
        createPatientStudyData(dataset, "ISO_IR 100", "M\374ller", "Test");
        OFCHECK(doc.readStudyData(dataset).good());
        createPatientStudyData(dataset, "ISO_IR 192", "Riesmeier^J\303\266rg", "New");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_IncompatibleCharacterSet);
        OFCHECK(doc.readPatientData(dataset) == SR_EC_IncompatibleCharacterSet);
        /* the document should not have been changed */
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "M\374ller");
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK_EQUAL(value, "Test");
        /* a different character set is no problem for ASCII characters */
        createPatientStudyData(dataset, "ISO_IR 192", "Doe^John", "New");
        OFCHECK(doc.readStudyData(dataset).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Doe^John");
    }
    /* the character set is also taken over by readPatientData() */
    {
        DSRDocument doc(DSRTypes::DT_BasicTextSR);
        DcmDataset newDataset;
        createPatientStudyData(dataset, "\\ISO 2022 IR 87", "Yamada^Tarou=\033$B;3ED\033(B", "Test");
        OFCHECK(doc.readPatientData(dataset).good());
        OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
        OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("1234", "99_TEST", "Title")).good());
        OFCHECK(doc.write(newDataset).good());
        OFCHECK(newDataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, value).good());
        OFCHECK_EQUAL(value, "\\ISO 2022 IR 87");
    }
    /* non-ASCII characters are not allowed without a character set */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_MissingCharacterSet);
        createPatientStudyData(dataset, "", "Yamada^Tarou=\033$B;3ED\033(B", "Test");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_MissingCharacterSet);
        /* the study description is only read by one of the methods */
        createPatientStudyData(dataset, "", "Doe^John", "J\366rg");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_MissingCharacterSet);
        OFCHECK(doc.readPatientData(dataset).good());
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK(value.empty());
        /* do not check the character set */
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_ignoreCharacterSet).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK_EQUAL(value, "J\366rg");
    }
    /* the tilde is a different character in "ISO_IR 13" (JIS X 0201) */
    {
        DSRDocument doc;
        OFCHECK(doc.setSpecificCharacterSet("ISO_IR 13").good());
        createPatientStudyData(dataset, "", "Doe^John", "Test");
        OFCHECK(doc.readStudyData(dataset).good());
        createPatientStudyData(dataset, "", "Doe^John", "~5");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_IncompatibleCharacterSet);
    }
    /* an empty first value has the same meaning as "ISO 2022 IR 6" (if code extensions are used) */
    {
        const char *charsets[] = { "\\ISO 2022 IR 87", "ISO 2022 IR 6\\ISO 2022 IR 87" };
        for (size_t i = 0; i < 2; ++i)
        {
            DSRDocument doc;
            OFCHECK(doc.setSpecificCharacterSet(charsets[i]).good());
            createPatientStudyData(dataset, charsets[1 - i], "Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B", "Test");
            OFCHECK(doc.readStudyData(dataset).good());
            OFCHECK(doc.getPatientName(value).good());
            OFCHECK_EQUAL(value, "Yamada^Tarou=\033$B;3ED\033(B^\033$BB@O:\033(B");
            /* the character set of the document should not have been changed */
            OFCHECK(doc.getSpecificCharacterSet(value, -1 /* all components */).good());
            OFCHECK_EQUAL(value, charsets[i]);
            /* but further character sets make a difference */
            createPatientStudyData(dataset, "ISO 2022 IR 6\\ISO 2022 IR 87\\ISO 2022 IR 159", "Yamada^Tarou=\033$B;3ED\033(B", "Test");
            OFCHECK(doc.readStudyData(dataset) == SR_EC_IncompatibleCharacterSet);
        }
    }
}


OFTEST(dcmsr_readStudyDataWithUnexpectedVR)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    OFString value;
    DcmDataset dataset;
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, "Doe^John").good());
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_PatientID, EVR_SH), "4711").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSex, "M").good());
    /* the Patient ID cannot be used, so the document is not changed */
    DSRDocument doc;
    OFCHECK(doc.setPatientID("4711").good());
    OFCHECK(doc.setPatientName("Smith").good());
    OFCHECK(doc.setAccessionNumber("A1").good());
    OFCHECK(doc.readPatientData(dataset) == EC_UnexpectedVR);
    OFCHECK(doc.readStudyData(dataset) == EC_UnexpectedVR);
    /* the same applies to values that are not encoded as a character string */
    const Uint8 bytes[] = { 0x34, 0x37, 0x31, 0x31 };
    OFCHECK(dataset.putAndInsertUint8Array(DcmTag(DCM_PatientID, EVR_OB), bytes, 4).good());
    OFCHECK(doc.readPatientData(dataset) == EC_UnexpectedVR);
    OFCHECK(doc.readStudyData(dataset) == EC_UnexpectedVR);
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "4711");
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Smith");
    OFCHECK(doc.getPatientSex(value).good());
    OFCHECK(value.empty());
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK(value != "1.2.3");
    /* if requested, only the Patient ID is ignored */
    OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_ignoreUnexpectedVR).good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "4711");
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Doe^John");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK_EQUAL(value, "1.2.3");
    /* the issuer is also needed for identifying the patient */
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(DSRDocument().readStudyData(dataset).good());
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_IssuerOfPatientID, EVR_SH), "Hospital").good());
    OFCHECK(DSRDocument().readStudyData(dataset) == EC_UnexpectedVR);
    OFCHECK(dataset.findAndDeleteElement(DCM_IssuerOfPatientID).good());
    /* an unexpected VR of other attributes is not an error */
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_PatientSex, EVR_SH), "M").good());
    OFCHECK(DSRDocument().readStudyData(dataset).good());
    /* the Study Instance UID is only relevant for the study data */
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_StudyInstanceUID, EVR_LO), "1.2.3").good());
    OFCHECK(DSRDocument().readPatientData(dataset).good());
    OFCHECK(DSRDocument().readStudyData(dataset) == EC_UnexpectedVR);
}


OFTEST(dcmsr_getStringValueWithUnexpectedVR)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    OFString value;
    DcmDataset dataset;
    /* a different VR is accepted if the value is a character string */
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_SOPInstanceUID, EVR_LO), "1.2.3").good());
    OFCHECK(DSRTypes::getStringValueFromDataset(dataset, DCM_SOPInstanceUID, value).good());
    OFCHECK_EQUAL(value, "1.2.3");
    OFCHECK(DSRTypes::getAndCheckStringValueFromDataset(dataset, DCM_SOPInstanceUID, value, "1", "1").good());
    OFCHECK_EQUAL(value, "1.2.3");
    /* but not if it would be returned in hexadecimal format */
    const DcmEVR hexVRs[] = { EVR_OB, EVR_OW, EVR_UN, EVR_UNKNOWN, EVR_UNKNOWN2B };
    for (size_t i = 0; i < sizeof(hexVRs) / sizeof(hexVRs[0]); ++i)
    {
        DcmElement *element = NULL;
        OFCHECK(DcmItem::newDicomElementWithVR(element, DcmTag(DCM_SOPInstanceUID, hexVRs[i])).good());
        if (element != NULL)
        {
            OFCHECK(element->putString("31\\2e\\32\\00").good());
            OFCHECK(dataset.insert(element, OFTrue /*replaceOld*/).good());
            value = "dummy";
            OFCHECK(DSRTypes::getStringValueFromDataset(dataset, DCM_SOPInstanceUID, value) == EC_UnexpectedVR);
            OFCHECK(value.empty());
            value = "dummy";
            OFCHECK(DSRTypes::getAndCheckStringValueFromDataset(dataset, DCM_SOPInstanceUID, value, "1", "1") == EC_UnexpectedVR);
            OFCHECK(value.empty());
        }
    }
}


OFTEST(dcmsr_readStudyDataWithInvalidCharacterSet)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DcmDataset dataset;
    OFString value;
    /* an invalid character set is always an error, even if there are only ASCII characters */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "ISO_IR 999", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_InvalidCharacterSet);
        OFCHECK(doc.readPatientData(dataset) == SR_EC_InvalidCharacterSet);
        createPatientStudyData(dataset, "ISO 2022 IR 100", "Doe^John", "Test");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_InvalidCharacterSet);
        /* the document should not have been changed */
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK(value.empty());
        /* the value "ISO_IR 6" is not a defined term but treated like an empty one */
        createPatientStudyData(dataset, "ISO_IR 6", "Doe^John", "Test");
        OFCHECK(doc.readStudyData(dataset).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
    }
    /* accept an invalid character set, which is taken over together with the values */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "ISO_IR 999", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
        OFCHECK(doc.getSpecificCharacterSet(value).good());
        OFCHECK_EQUAL(value, "ISO_IR 999");
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
        /* reading the same dataset again should also work (the character set has already been taken over) */
        OFCHECK(doc.readPatientData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
    }
    /* also accept a missing character set */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
    }
    /* but do not mix values with a different encoding (unless there are only ASCII characters) */
    {
        const size_t flags = DSRTypes::RF_acceptInvalidCharacterSet;
        DSRDocument doc;
        OFCHECK(doc.setSpecificCharacterSetType(DSRTypes::CS_Latin1).good());
        OFCHECK(doc.readStudyData(dataset, flags) == SR_EC_MissingCharacterSet);
        OFCHECK(doc.readStudyData(dataset, flags | DSRTypes::RF_convertCharacterSet) == SR_EC_MissingCharacterSet);
        createPatientStudyData(dataset, "ISO_IR 999", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset, flags) == SR_EC_InvalidCharacterSet);
        OFCHECK(doc.readStudyData(dataset, flags | DSRTypes::RF_convertCharacterSet) == SR_EC_InvalidCharacterSet);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK(value.empty());
        createPatientStudyData(dataset, "ISO_IR 999", "Doe^John", "Test");
        OFCHECK(doc.readStudyData(dataset, flags).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Doe^John");
    }
    /* check whether the values are really encoded in UTF-8 */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "ISO_IR 192", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset) == SR_EC_InvalidCharacterSet);
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_UTF8);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
        /* the character set of the document is already UTF-8, so the values should not be accepted if converted */
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet | DSRTypes::RF_convertCharacterSet) == SR_EC_InvalidCharacterSet);
        /* but reading the same dataset again should work */
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_acceptInvalidCharacterSet).good());
    }
}


// derived class that reads the specimen description in addition to the study data
class SpecimenDocument
  : public DSRDocument
{

  public:

    virtual OFCondition readStudyData(DcmItem &dataset,
                                      const size_t flags = 0)
    {
        OFCondition result = DSRDocument::readStudyData(dataset, flags);
        Attributes.clear();
        if (result.good())
            result = copyAndConvertAttributes(dataset, { DCM_SpecimenDescriptionSequence }, flags, Attributes);
        return result;
    }

    DcmDataset Attributes;
};


OFTEST(dcmsr_readStudyDataWithConversion)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DcmDataset dataset;
    OFString value;
    /* without a character set in the document, there is nothing to be converted */
    {
        DSRDocument doc;
        createPatientStudyData(dataset, "ISO_IR 100", "Riesmeier^J\366rg", "Test");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
    }
    /* all of the following requires a conversion library */
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        DSRDocument doc;
        OFCHECK(doc.setSpecificCharacterSetType(DSRTypes::CS_UTF8).good());
        createPatientStudyData(dataset, "ISO_IR 100", "Riesmeier^J\366rg", "K\366ln");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_UTF8);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\303\266rg");
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK_EQUAL(value, "K\303\266ln");
        /* the dataset should not have been changed */
        OFCHECK(dataset.findAndGetOFString(DCM_PatientName, value).good());
        OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
        OFCHECK(dataset.findAndGetOFString(DCM_SpecificCharacterSet, value).good());
        OFCHECK_EQUAL(value, "ISO_IR 100");
        /* also check the method that only reads patient data */
        createPatientStudyData(dataset, "ISO_IR 100", "M\374ller", "New");
        OFCHECK(doc.readPatientData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "M\303\274ller");
        OFCHECK(doc.getStudyDescription(value).good());
        OFCHECK_EQUAL(value, "K\303\266ln");
        /* missing character set, i.e. the encoding is unknown */
        createPatientStudyData(dataset, "", "Riesmeier^J\366rg", "New");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet) == SR_EC_MissingCharacterSet);
    }
    /* values within a sequence, which are only read by the derived class */
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        DcmItem *item = NULL;
        SpecimenDocument doc;
        OFCHECK(doc.setSpecificCharacterSetType(DSRTypes::CS_UTF8).good());
        createPatientStudyData(dataset, "ISO_IR 100", "Riesmeier^Joerg", "Test");
        OFCHECK(dataset.findOrCreateSequenceItem(DCM_SpecimenDescriptionSequence, item).good());
        OFCHECK(item->putAndInsertString(DCM_SpecimenShortDescription, "Bl\366cke").good());
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK(doc.Attributes.findAndGetOFString(DCM_SpecimenShortDescription, value, 0, OFTrue /*searchIntoSub*/).good());
        OFCHECK_EQUAL(value, "Bl\303\266cke");
        /* the conversion is needed, but has not been enabled */
        OFCHECK(doc.readStudyData(dataset) == SR_EC_IncompatibleCharacterSet);
        /* missing character set, i.e. the encoding is unknown */
        OFCHECK(dataset.findAndDeleteElement(DCM_SpecificCharacterSet).good());
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet) == SR_EC_MissingCharacterSet);
    }
    /* the conversion is not possible, so the document should not be changed */
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        DSRDocument doc;
        OFCHECK(doc.setSpecificCharacterSetType(DSRTypes::CS_Latin1).good());
        OFCHECK(doc.setPatientName("M\374ller").good());
        /* the patient name can be converted, but not the study description (Greek letter) */
        createPatientStudyData(dataset, "ISO_IR 192", "Riesmeier^J\303\266rg", "\316\261");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).bad());
        OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_Latin1);
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "M\374ller");
        OFCHECK(doc.getStudyInstanceUID(value).good());
        OFCHECK(value != "1.2.3");
        /* code extensions are not supported for the document */
        OFCHECK(doc.setSpecificCharacterSet("\\ISO 2022 IR 100").good());
        createPatientStudyData(dataset, "ISO_IR 192", "Riesmeier^J\303\266rg", "Test");
        OFCHECK(doc.readStudyData(dataset, DSRTypes::RF_convertCharacterSet).bad());
        OFCHECK(doc.getPatientName(value).good());
        OFCHECK_EQUAL(value, "M\374ller");
    }
}


OFTEST(dcmsr_readDocumentWithMissingCharacterSet)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    /* first, create a simple document and write it to a dataset */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DcmDataset dataset;
    OFString value;
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("1234", "99_TEST", "Title")).good());
    OFCHECK(doc.write(dataset).good());
    /* then add a non-ASCII character without specifying the character set */
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, "Riesmeier^J\366rg").good());
    /* it should still be possible to read such a document */
    OFCHECK(doc.read(dataset).good());
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Riesmeier^J\366rg");
}


OFTEST(dcmsr_readDocumentWithUnexpectedVR)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    /* first, create a simple document and write it to a dataset */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DcmDataset dataset;
    OFString value, studyUID;
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("1234", "99_TEST", "Title")).good());
    OFCHECK(doc.setPatientID("4711").good());
    OFCHECK(doc.setPatientName("Doe^John").good());
    OFCHECK(doc.setAccessionNumber("A1").good());
    OFCHECK(doc.getStudyInstanceUID(studyUID).good());
    OFCHECK(doc.write(dataset).good());
    /* then change the VR of the Patient ID */
    const Uint8 bytes[] = { 0x34, 0x37, 0x31, 0x31 };
    OFCHECK(dataset.putAndInsertUint8Array(DcmTag(DCM_PatientID, EVR_OB), bytes, 4).good());
    /* it should still be possible to read the document, and only this value is ignored */
    OFCHECK(doc.read(dataset).good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK(value.empty());
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Doe^John");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK_EQUAL(value, studyUID);
    /* the same applies to the Study Instance UID */
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(dataset.putAndInsertString(DcmTag(DCM_StudyInstanceUID, EVR_LO), studyUID.c_str()).good());
    OFCHECK(doc.read(dataset).good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "4711");
    OFCHECK(doc.getAccessionNumber(value).good());
    OFCHECK_EQUAL(value, "A1");
    OFCHECK(doc.getStudyInstanceUID(value).good());
    OFCHECK(value.empty());
}


/* a class that requires an additional attribute when reading the study data */
class DocumentWithRequiredComments
  : public DSRDocument
{

  public:

    virtual OFCondition readStudyData(DcmItem &dataset,
                                      const size_t flags = 0)
    {
        OFCondition result = SR_EC_MandatoryAttributeMissing;
        if (dataset.tagExistsWithValue(DCM_PatientComments))
            result = DSRDocument::readStudyData(dataset, flags);
        return result;
    }
};


OFTEST(dcmsr_readDocumentWithStudyDataError)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    /* first, create a simple document and write it to a dataset */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DcmDataset dataset;
    OFString value;
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("1234", "99_TEST", "Title")).good());
    OFCHECK(doc.setPatientName("Doe^John").good());
    OFCHECK(doc.write(dataset).good());
    /* an error that is returned by the derived class should not be ignored */
    DocumentWithRequiredComments derivedDoc;
    OFCHECK(derivedDoc.read(dataset) == SR_EC_MandatoryAttributeMissing);
    OFCHECK(!derivedDoc.isValid());
    /* check that the document can be read otherwise */
    OFCHECK(dataset.putAndInsertString(DCM_PatientComments, "Some comments").good());
    OFCHECK(derivedDoc.read(dataset).good());
    OFCHECK(derivedDoc.isValid());
    OFCHECK(derivedDoc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Doe^John");
}


OFTEST(dcmsr_changeDocumentType)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* try to change the type an the empty document */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).good());
    /* then, add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    /* and, try to change the document type again */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).good());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_ComprehensiveSR).good());
}


OFTEST(dcmsr_changeDocumentTypeWithByReferenceRelationship)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then, add some content items (incl. by-reference relationship) */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    const DSRTypes::NodeID refTarget = tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Num, DSRTypes::AM_belowCurrent);
    OFCHECK(refTarget > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID refSource = tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, refTarget);
    OFCHECK(refSource > 0);
    OFCHECK(tree.gotoRoot());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    /* and, try to change the document type */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_XRayRadiationDoseSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_Comprehensive3DSR).good());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_ComprehensiveSR).good());
}


OFTEST(dcmsr_setDocumentTree)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    OFCHECK_EQUAL(tree.countNodes(), 5);
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_ComprehensiveSR);
    /* create another SR tree (with less content items) */
    DSRDocumentTree newTree(DSRTypes::DT_EnhancedSR);
    OFCHECK(newTree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(newTree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(newTree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("1234", "99_PRV", "NOS")).good());
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    OFCHECK_EQUAL(newTree.getDocumentType(), DSRTypes::DT_EnhancedSR);
    /* and, replace the SR tree of the SR document */
    OFCHECK(doc.setTree(newTree).good());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 3);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);
}


OFTEST(dcmsr_resetFinalizedFlag)
{
    /* first, create an SR document with some content items */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    /* a new document is not finalized, and only a completed document can be finalized */
    OFCHECK(!doc.isFinalized());
    OFCHECK(doc.finalizeDocument().bad());
    OFCHECK(doc.completeDocument().good());
    OFCHECK(doc.finalizeDocument().good());
    OFCHECK(doc.isFinalized());
    /* "changing" to the same document type does not reset the flag */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).good());
    OFCHECK(doc.isFinalized());
    /* but changing to another document type does */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).good());
    OFCHECK(!doc.isFinalized());
    /* the same applies to a document type without Completion Flag */
    OFCHECK(doc.finalizeDocument().good());
    OFCHECK(doc.isFinalized());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_KeyObjectSelectionDocument).good());
    OFCHECK(!doc.isFinalized());
    OFCHECK(doc.finalizeDocument().bad());
    /* replacing the document tree also resets the flag */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).good());
    OFCHECK(doc.completeDocument().good());
    OFCHECK(doc.finalizeDocument().good());
    OFCHECK(doc.isFinalized());
    DSRDocumentTree newTree(DSRTypes::DT_BasicTextSR);
    OFCHECK(newTree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(doc.setTree(newTree).good());
    OFCHECK(!doc.isFinalized());
}


OFTEST(dcmsr_readDigitalSignatures)
{
    DCMDATA_REQUIRE_DICTIONARY();
    /* first, create an SR document with two content items */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("Some text").good());
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    /* then, add both signature sequences to the content item of the child node */
    DcmItem *contentItem = NULL;
    DcmItem *sequenceItem = NULL;
    OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, contentItem, 0).good());
    if (contentItem != NULL)
    {
        OFCHECK(contentItem->findOrCreateSequenceItem(DCM_MACParametersSequence, sequenceItem, 0).good());
        if (sequenceItem != NULL)
            OFCHECK(sequenceItem->putAndInsertUint16(DCM_MACIDNumber, 1).good());
        OFCHECK(contentItem->findOrCreateSequenceItem(DCM_DigitalSignaturesSequence, sequenceItem, 0).good());
        if (sequenceItem != NULL)
            OFCHECK(sequenceItem->putAndInsertString(DCM_DigitalSignatureUID, "1.2.3.4").good());
    }
    /* by default, the signatures are not read (and therefore not written) */
    DSRDocument doc2;
    OFCHECK(doc2.read(dataset).good());
    DSRDocumentTreeNodeCursor cursor;
    OFCHECK(doc2.getTree().getCursorToRootNode(cursor));
    OFCHECK(cursor.gotoChild() > 0);
    OFCHECK(!cursor.getNode()->isSigned());
    DcmDataset dataset2;
    OFCHECK(doc2.write(dataset2).good());
    OFCHECK(dataset2.findAndGetSequenceItem(DCM_ContentSequence, contentItem, 0).good());
    if (contentItem != NULL)
    {
        OFCHECK(!contentItem->tagExists(DCM_MACParametersSequence));
        OFCHECK(!contentItem->tagExists(DCM_DigitalSignaturesSequence));
    }
    /* but they are with the respective flag */
    DSRDocument doc3;
    OFCHECK(doc3.read(dataset, DSRTypes::RF_readDigitalSignatures).good());
    OFCHECK(doc3.getTree().getCursorToRootNode(cursor));
    OFCHECK(cursor.gotoChild() > 0);
    OFCHECK(cursor.getNode()->isSigned());
    DcmDataset dataset3;
    OFCHECK(doc3.write(dataset3).good());
    OFCHECK(dataset3.findAndGetSequenceItem(DCM_ContentSequence, contentItem, 0).good());
    if (contentItem != NULL)
    {
        OFCHECK(contentItem->tagExists(DCM_MACParametersSequence));
        OFCHECK(contentItem->tagExists(DCM_DigitalSignaturesSequence));
    }
    /* finally, remove the signatures again */
    doc3.getTree().removeSignatures();
    OFCHECK(!cursor.getNode()->isSigned());
    DcmDataset dataset4;
    OFCHECK(doc3.write(dataset4).good());
    OFCHECK(dataset4.findAndGetSequenceItem(DCM_ContentSequence, contentItem, 0).good());
    if (contentItem != NULL)
        OFCHECK(!contentItem->tagExists(DCM_DigitalSignaturesSequence));
}


OFTEST(dcmsr_writeKeyObjectSelectionWithoutEvidence)
{
    DcmDataset dataset;
    /* create a Key Object Selection Document with a reference to an image */
    DSRDocument doc(DSRTypes::DT_KeyObjectSelectionDocument);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("113000", "DCM", "Of Interest")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRCodedEntryValue()).good());
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.1")).good());
    /* the Current Requested Procedure Evidence Sequence is type 1 for this IOD */
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().isEmpty());
    OFCHECK(doc.write(dataset) == SR_EC_MandatoryAttributeMissing);
    /* now, with the required sequence */
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    dataset.clear();
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.tagExists(DCM_CurrentRequestedProcedureEvidenceSequence));
    OFCHECK(doc.read(dataset).good());
    OFCHECK_EQUAL(doc.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 1);
    /* reading a document without this sequence succeeds (with a warning) */
    OFCHECK(dataset.findAndDeleteElement(DCM_CurrentRequestedProcedureEvidenceSequence).good());
    OFCHECK(doc.read(dataset).good());
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().isEmpty());
}


OFTEST(dcmsr_writeKeyObjectSelectionWithoutIdenticalDocuments)
{
    DcmDataset dataset;
    /* create a Key Object Selection Document with references to images of two studies */
    DSRDocument doc(DSRTypes::DT_KeyObjectSelectionDocument);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("113000", "DCM", "Of Interest")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRCodedEntryValue()).good());
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRTypes::AM_afterCurrent) > 0);
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_MRImageStorage, "1.2.6.7.1")).good());
    DSRSOPInstanceReferenceList &evidence = doc.getCurrentRequestedProcedureEvidence();
    OFCHECK_EQUAL(evidence.getNumberOfStudies(), 0);
    OFCHECK(evidence.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(evidence.getNumberOfStudies(), 1);
    OFCHECK(evidence.addItem("1.2.6", "1.2.6.7", UID_MRImageStorage, "1.2.6.7.1").good());
    OFCHECK_EQUAL(evidence.getNumberOfStudies(), 2);
    /* the Identical Documents Sequence is required if instances of more than one study are referenced */
    OFCHECK(doc.getIdenticalDocuments().isEmpty());
    OFCHECK(doc.write(dataset) == SR_EC_MandatoryAttributeMissing);
    /* now, with a reference to the duplicate in the other study */
    OFCHECK(doc.getIdenticalDocuments().addItem("1.2.6", "1.2.6.8", UID_KeyObjectSelectionDocumentStorage, "1.2.6.8.1").good());
    dataset.clear();
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.tagExists(DCM_IdenticalDocumentsSequence));
    OFCHECK(doc.read(dataset).good());
    OFCHECK_EQUAL(doc.getIdenticalDocuments().getNumberOfInstances(), 1);
    /* reading a document without this sequence succeeds (with a warning) */
    OFCHECK(dataset.findAndDeleteElement(DCM_IdenticalDocumentsSequence).good());
    OFCHECK(doc.read(dataset).good());
    OFCHECK(doc.getIdenticalDocuments().isEmpty());
}


OFTEST(dcmsr_writeKeyObjectSelectionWithoutTemplateIdentification)
{
    DcmDataset dataset;
    /* create a Key Object Selection Document without template identification */
    DSRDocument doc(DSRTypes::DT_KeyObjectSelectionDocument);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("113000", "DCM", "Of Interest")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRCodedEntryValue()).good());
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.1")).good());
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    /* the Content Template Sequence is expected for this IOD, but writing succeeds (with a warning) */
    OFCHECK(!tree.hasTemplateIdentification());
    OFCHECK(doc.write(dataset).good());
    OFCHECK(!dataset.tagExists(DCM_ContentTemplateSequence));
    /* now, with the expected template identification */
    OFCHECK(tree.gotoRoot() > 0);
    OFCHECK(tree.getCurrentContentItem().setTemplateIdentification("2010", "DCMR").good());
    OFCHECK(tree.hasTemplateIdentification());
    dataset.clear();
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.tagExists(DCM_ContentTemplateSequence));
}


OFTEST(dcmsr_readCodingSchemeIdentificationWithWrongTag)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create a coding scheme identification and write it to a dataset */
    DSRCodingSchemeIdentificationList codingSchemes;
    OFCHECK(codingSchemes.addItem("99_PRV").good());
    OFCHECK(codingSchemes.setCodingSchemeName("Private Coding Scheme").good());
    OFCHECK(codingSchemes.setCodingSchemeResponsibleOrganization("OFFIS e.V.").good());
    DcmDataset dataset;
    OFCHECK(codingSchemes.write(dataset).good());
    /* then, replace the attribute by the one that older DCMTK versions erroneously used */
    DcmItem *ditem = NULL;
    OFCHECK(dataset.findAndGetSequenceItem(DCM_CodingSchemeIdentificationSequence, ditem, 0 /*first item*/).good());
    if (ditem != NULL)
    {
        OFCHECK(ditem->findAndDeleteElement(DCM_CodingSchemeResponsibleOrganization).good());
        OFCHECK(ditem->putAndInsertString(DCM_ResponsibleOrganization, "OFFIS e.V.").good());
        /* the value should be read anyway */
        DSRCodingSchemeIdentificationList newCodingSchemes;
        OFString value;
        OFCHECK(newCodingSchemes.read(dataset, 0 /*flags*/).good());
        OFCHECK(newCodingSchemes.gotoItem("99_PRV").good());
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeName(value), "Private Coding Scheme");
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeResponsibleOrganization(value), "OFFIS e.V.");
        /* but the correct attribute takes precedence */
        OFCHECK(ditem->putAndInsertString(DCM_CodingSchemeResponsibleOrganization, "DCMTK").good());
        OFCHECK(newCodingSchemes.read(dataset, 0 /*flags*/).good());
        OFCHECK(newCodingSchemes.gotoItem("99_PRV").good());
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeResponsibleOrganization(value), "DCMTK");
        /* and, the value is written to the correct attribute */
        DcmDataset newDataset;
        OFCHECK(newCodingSchemes.write(newDataset).good());
        OFCHECK(newDataset.findAndGetOFString(DCM_CodingSchemeResponsibleOrganization, value, 0 /*pos*/, OFTrue /*searchIntoSub*/).good());
        OFCHECK_EQUAL(value, "DCMTK");
        OFCHECK(newDataset.findAndGetOFString(DCM_ResponsibleOrganization, value, 0 /*pos*/, OFTrue /*searchIntoSub*/).bad());
    } else
        OFCHECK_FAIL("could not find first item of CodingSchemeIdentificationSequence in dataset");
}


OFTEST(dcmsr_getRootTemplateIdentification)
{
    /* check all document types for which a constraint checker exists */
    for (int i = OFstatic_cast(int, DSRTypes::DT_BasicTextSR); i <= OFstatic_cast(int, DSRTypes::DT_last); i++)
    {
        DSRIODConstraintChecker *checker = DSRTypes::createIODConstraintChecker(OFstatic_cast(DSRTypes::E_DocumentType, i));
        if (checker != NULL)
        {
            OFString templateIdentifier;
            OFString mappingResource;
            const OFCondition status = checker->getRootTemplateIdentification(templateIdentifier, mappingResource);
            OFCHECK(status.good());
            /* template identifier and mapping resource are either both empty or both non-empty */
            if (status == SR_EC_NoRootTemplate)
            {
                OFCHECK(templateIdentifier.empty());
                OFCHECK(mappingResource.empty());
            } else {
                OFCHECK(status == EC_Normal);
                OFCHECK(!templateIdentifier.empty());
                OFCHECK(!mappingResource.empty());
            }
            delete checker;
        }
    }
    /* check two particular document types */
    OFString templateIdentifier;
    OFString mappingResource;
    DSRIODConstraintChecker *checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_ComprehensiveSR);
    if (checker != NULL)
        OFCHECK(checker->getRootTemplateIdentification(templateIdentifier, mappingResource) == SR_EC_NoRootTemplate);
    else
        OFCHECK_FAIL("could not create constraint checker for Comprehensive SR");
    delete checker;
    checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_KeyObjectSelectionDocument);
    if (checker != NULL)
    {
        OFCHECK(checker->getRootTemplateIdentification(templateIdentifier, mappingResource) == EC_Normal);
        OFCHECK_EQUAL(templateIdentifier, "2010");
        OFCHECK_EQUAL(mappingResource, "DCMR");
    } else
        OFCHECK_FAIL("could not create constraint checker for Key Object Selection Document");
    delete checker;
}


OFTEST(dcmsr_checkRootConceptName)
{
    /* check a document type that requires a particular root concept name */
    DSRIODConstraintChecker *checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_MammographyCadSR);
    if (checker != NULL)
    {
        OFCHECK(checker->checkRootConceptName(CODE_DCM_MammographyCADReport).good());
        OFCHECK(checker->checkRootConceptName(CODE_DCM_ChestCADReport) == SR_EC_InvalidRootConceptName);
        /* the default coding scheme version is also accepted, but not any other one */
        OFCHECK(checker->checkRootConceptName(DSRCodedEntryValue("111036", "DCM", "01", "Mammography CAD Report")).good());
        OFCHECK(checker->checkRootConceptName(DSRCodedEntryValue("111036", "DCM", "02", "Mammography CAD Report")) == SR_EC_InvalidRootConceptName);
    } else
        OFCHECK_FAIL("could not create constraint checker for Mammography CAD SR");
    delete checker;
    /* check a document type that does not support a particular root concept name */
    checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_KeyObjectSelectionDocument);
    if (checker != NULL)
    {
        OFCHECK(checker->checkRootConceptName(CODE_DCM_OfInterest).good());
        OFCHECK(checker->checkRootConceptName(CODE_DCM_ManifestWithDescription) == SR_EC_UnsupportedRootConceptName);
        OFCHECK(checker->checkRootConceptName(DSRCodedEntryValue("131560", "DCM", "01", "Manifest with Description")) == SR_EC_UnsupportedRootConceptName);
    } else
        OFCHECK_FAIL("could not create constraint checker for Key Object Selection Document");
    delete checker;
}


OFTEST(dcmsr_readXMLWithEmptyPatientData)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create a document without patient data */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("121060", "DCM", "History")).good());
    /* write it to a temporary XML file (the "patient" element is empty) */
    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        STD_NAMESPACE ofstream stream(filename.c_str());
        OFCHECK(doc.writeXML(stream).good());
        stream.close();
        /* read the XML file into a new document */
        DSRDocument newDoc;
        OFCHECK(newDoc.readXML(filename).good());
        OFCHECK_EQUAL(newDoc.getDocumentType(), DSRTypes::DT_BasicTextSR);
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_readByReferenceRelationshipNotAllowed)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with a by-reference relationship:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT
     *   1.2    contains TEXT
     *   1.2.1  inferred from: by-reference to 1.1
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 1").good());
    const DSRTypes::NodeID targetID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2").good());
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, targetID) > 0);
    /* write it to a dataset and change the document type to Enhanced SR (where by-reference relationships are not allowed) */
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_EnhancedSRStorage).good());
    /* reading the invalid document fails by default */
    DSRDocument newDoc;
    OFCHECK(newDoc.read(dataset) == SR_EC_InvalidByReferenceRelationship);
    /* the invalid by-reference relationship can be skipped */
    OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
    OFCHECK_EQUAL(newDoc.getTree().countNodes(), 3);
    OFCHECK(newDoc.getTree().gotoNode("1.2.1") == 0);
    /* or the relationship content constraints can be ignored */
    OFCHECK(newDoc.read(dataset, DSRTypes::RF_ignoreRelationshipConstraints).good());
    OFCHECK_EQUAL(newDoc.getDocumentType(), DSRTypes::DT_EnhancedSR);
    OFCHECK_EQUAL(newDoc.getTree().countNodes(), 4);
    /* check that the reference has been resolved */
    DSRDocumentTree &newTree = newDoc.getTree();
    const DSRTypes::NodeID newTargetID = newTree.gotoNode("1.1");
    OFCHECK(newTargetID > 0);
    OFCHECK(newTree.gotoNode("1.2.1") > 0);
    OFCHECK_EQUAL(newTree.getCurrentContentItem().getValueType(), DSRTypes::VT_byReference);
    OFCHECK_EQUAL(newTree.getCurrentContentItem().getReferencedNodeID(), newTargetID);
    /* check that the reference is also written correctly to XML (no XML library needed for writing) */
    OFOStringStream stream;
    OFCHECK(newDoc.writeXML(stream).good());
    OFOStringStream expected;
    expected << "<reference ref=\"" << newTargetID << "\">";
    OFSTRINGSTREAM_GETOFSTRING(stream, xmlString)
    OFSTRINGSTREAM_GETOFSTRING(expected, refString)
    OFCHECK(xmlString.find(refString) != OFString_npos);
}


OFTEST(dcmsr_checkAndCollectInstances)
{
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    OFList<DSRCompositeReferenceValue> instanceList;
    OFString uid;
    /* check empty list */
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK_EQUAL_ONCE(refList.collectInstances(instanceList), 0);
    OFCHECK(instanceList.empty());
    /* add some instances to different studies and series */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2").good());
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1").good());
    OFCHECK(refList.addItem("1.2.6", "1.2.6.7", UID_MRImageStorage, "1.2.6.7.1").good());
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 4);
    /* select a particular item as the current one */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.2").good());
    /* check for existing and non-existing items */
    OFCHECK(refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK(refList.hasItem(UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1"));
    OFCHECK(refList.hasItem(UID_MRImageStorage, "1.2.6.7.1"));
    OFCHECK(!refList.hasItem(UID_MRImageStorage, "1.2.3.4.1"));
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.9"));
    OFCHECK(!refList.hasItem("", "1.2.3.4.1"));
    OFCHECK(!refList.hasItem(UID_CTImageStorage, ""));
    /* collect all instances */
    OFCHECK_EQUAL_ONCE(refList.collectInstances(instanceList), 4);
    OFCHECK_EQUAL(instanceList.size(), 4);
    OFCHECK(instanceList.front() == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK(instanceList.back() == DSRCompositeReferenceValue(UID_MRImageStorage, "1.2.6.7.1"));
    /* existing entries are not removed */
    OFCHECK_EQUAL_ONCE(refList.collectInstances(instanceList), 4);
    OFCHECK_EQUAL(instanceList.size(), 8);
    /* the current item has not been changed by the above calls */
    OFCHECK_EQUAL(refList.getSOPInstanceUID(uid), "1.2.3.4.2");
}


OFTEST(dcmsr_addAlreadyReferencedInstance)
{
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    OFString uid;
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2") == EC_Normal);
    /* adding the same instance again is successful, but nothing is added */
    OFCondition status = refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1");
    OFCHECK(status.good());
    OFCHECK(status == SR_EC_SOPInstanceAlreadyReferenced);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
    /* the already referenced instance is selected as the current one */
    OFCHECK_EQUAL(refList.getSOPInstanceUID(uid), "1.2.3.4.1");
    /* the same instance with a different SOP Class is still an error */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_MRImageStorage, "1.2.3.4.1") == SR_EC_DifferentSOPClassesForAnInstance);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
}


OFTEST(dcmsr_referenceListIndex)
{
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    OFString value;
    /* the same instance in two series is accepted (if requested) */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_CTImageStorage, "1.2.3.4.1", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 3);
    /* but not twice in the same series */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_CTImageStorage, "1.2.3.4.1") == SR_EC_SOPInstanceAlreadyReferenced);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 3);
    /* searching without series finds the first occurrence */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.4");
    OFCHECK_EQUAL(refList.getSOPInstanceUID(value), "1.2.3.4.1");
    /* searching with series finds the given occurrence */
    OFCHECK(refList.gotoItem("1.2.3", "1.2.3.5", "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.5");
    OFCHECK(refList.gotoItem("1.2.3", "1.2.3.5", "1.2.3.4.2") == SR_EC_SOPInstanceNotFound);
    /* searching for a non-existing instance moves the cursor to the end of the list */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.3") == SR_EC_SOPInstanceNotFound);
    OFCHECK_EQUAL(refList.getSOPInstanceUID(value), "");
    OFCHECK(refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK(!refList.hasItem(UID_MRImageStorage, "1.2.3.4.1"));
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.3"));
    /* after removing the first occurrence, the next one is found */
    OFCHECK(refList.removeItem("1.2.3", "1.2.3.4", "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.5");
    OFCHECK(refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    /* after removing the last occurrence, the instance is not found anymore */
    OFCHECK(refList.removeItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 1);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1") == SR_EC_SOPInstanceNotFound);
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    /* but it can be added again */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == EC_Normal);
    OFCHECK(refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
    /* the same instance with a different SOP Class in another series */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.6", UID_MRImageStorage, "1.2.3.4.1", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK(refList.hasItem(UID_MRImageStorage, "1.2.3.4.1"));
    OFCHECK(refList.gotoItem(UID_MRImageStorage, "1.2.3.4.1") == SR_EC_DifferentSOPClassesForAnInstance);
    /* the same instance in three series, removing the occurrences one by one */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.7", UID_CTImageStorage, "1.2.3.4.9") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.8", UID_CTImageStorage, "1.2.3.4.9", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.9", UID_CTImageStorage, "1.2.3.4.9", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.9").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.7");
    OFCHECK(refList.removeItem("1.2.3", "1.2.3.8", "1.2.3.4.9").good());
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.9").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.7");
    OFCHECK(refList.removeItem("1.2.3", "1.2.3.7", "1.2.3.4.9").good());
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.9").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.9");
    OFCHECK(refList.gotoItem("1.2.3", "1.2.3.8", "1.2.3.4.9") == SR_EC_SOPInstanceNotFound);
    OFCHECK(refList.removeItem(UID_CTImageStorage, "1.2.3.4.9").good());
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.9"));
    /* the first occurrence in the list is selected (not the one added first) */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.7", UID_CTImageStorage, "1.2.3.4.10") == EC_Normal);
    OFCHECK(refList.addItem("1.2.4", "1.2.4.1", UID_CTImageStorage, "1.2.3.4.11") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.8", UID_CTImageStorage, "1.2.3.4.11", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.11").good());
    OFCHECK_EQUAL(refList.getStudyInstanceUID(value), "1.2.3");
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.8");
    OFCHECK(refList.removeItem(UID_CTImageStorage, "1.2.3.4.11").good());
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.11").good());
    OFCHECK_EQUAL(refList.getStudyInstanceUID(value), "1.2.4");
    /* clearing the list also clears the index */
    refList.clear();
    OFCHECK(!refList.hasItem(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == EC_Normal);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 1);
}


OFTEST(dcmsr_addDuplicateReferences)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRSOPInstanceReferenceList duplicates(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRCodedEntryValue codeValue;
    OFString value;
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == EC_Normal);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2") == EC_Normal);
    OFCHECK(!refList.hasDuplicates());
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 0);
    /* the same instance in the same series is handled as before */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1") == SR_EC_SOPInstanceAlreadyReferenced);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_MRImageStorage, "1.2.3.4.1") == SR_EC_DifferentSOPClassesForAnInstance);
    /* the same instance in a different series is rejected by default, and nothing is added */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_CTImageStorage, "1.2.3.4.1") == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_MRImageStorage, "1.2.3.4.1") == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK(refList.addItem("1.2.9", "1.2.9.1", UID_CTImageStorage, "1.2.3.4.2") == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
    DcmItem dataset;
    DcmItem *studyItem = NULL;
    DcmSequenceOfItems *seriesSequence = NULL;
    OFCHECK(refList.write(dataset).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 0).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 1).bad());
    if (studyItem != NULL)
    {
        OFCHECK(studyItem->findAndGetSequence(DCM_ReferencedSeriesSequence, seriesSequence).good());
        if (seriesSequence != NULL)
            OFCHECK_EQUAL(seriesSequence->card(), 1);
    }
    OFCHECK(!refList.hasDuplicates());
    /* but accepted if requested (also with a different SOP Class) */
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_MRImageStorage, "1.2.3.4.1", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == EC_Normal);
    OFCHECK(refList.setRetrieveAETitle("AE1").good());
    OFCHECK(refList.setPurposeOfReference(CODE_DCM_SourceImageForSegmentation, OFFalse).good());
    OFCHECK(refList.hasDuplicates());
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 1);
    OFCHECK(refList.addItem("1.2.3", "1.2.3.6", UID_CTImageStorage, "1.2.3.4.2", OFTrue, DSRSOPInstanceReferenceList::AF_acceptSeriesInDifferentStudy) == SR_EC_SOPInstanceInDifferentSeries);
    /* the same series in a different study is rejected by default */
    OFCHECK(refList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.3") == SR_EC_SeriesInDifferentStudy);
    OFCHECK(refList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.3", OFTrue, DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries) == SR_EC_SeriesInDifferentStudy);
    OFCHECK_EQUAL(refList.getNumberOfStudies(), 1);
    /* but accepted if requested */
    OFCHECK(refList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.3", OFTrue, DSRSOPInstanceReferenceList::AF_acceptSeriesInDifferentStudy) == EC_Normal);
    OFCHECK_EQUAL(refList.getNumberOfStudies(), 2);
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 1);
    /* the same series in a different study with the same instance requires both flags */
    OFCHECK(refList.addItem("1.2.5", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2", OFTrue, DSRSOPInstanceReferenceList::AF_acceptSeriesInDifferentStudy) == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK(refList.addItem("1.2.5", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2", OFTrue, DSRSOPInstanceReferenceList::AF_acceptDuplicates) == EC_Normal);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 5);
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 2);
    /* get all duplicate references (in the order of the list) */
    OFCHECK_EQUAL(refList.getDuplicates(duplicates), 3);
    OFCHECK_EQUAL(refList.getDuplicates(refList), 0);
    OFCHECK(duplicates.gotoFirstItem().good());
    OFCHECK_EQUAL(duplicates.getStudyInstanceUID(value), "1.2.3");
    OFCHECK_EQUAL(duplicates.getSeriesInstanceUID(value), "1.2.3.5");
    OFCHECK_EQUAL(duplicates.getSOPInstanceUID(value), "1.2.3.4.1");
    OFCHECK_EQUAL(duplicates.getSOPClassUID(value), UID_MRImageStorage);
    OFCHECK_EQUAL(duplicates.getRetrieveAETitle(value), "AE1");
    OFCHECK(duplicates.getPurposeOfReference(codeValue).good());
    OFCHECK_EQUAL(codeValue.getCodeValue(), "121233");
    OFCHECK(duplicates.gotoNextItem().good());
    OFCHECK_EQUAL(duplicates.getStudyInstanceUID(value), "1.2.4");
    OFCHECK_EQUAL(duplicates.getSOPInstanceUID(value), "1.2.3.4.3");
    OFCHECK(duplicates.gotoNextItem().good());
    OFCHECK_EQUAL(duplicates.getStudyInstanceUID(value), "1.2.5");
    OFCHECK_EQUAL(duplicates.getSOPInstanceUID(value), "1.2.3.4.2");
    OFCHECK(duplicates.gotoNextItem().bad());
    /* removing duplicate references */
    OFCHECK(refList.removeItem("1.2.3", "1.2.3.5", "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 1);
    OFCHECK(refList.removeItem("1.2.5", "1.2.3.4", "1.2.3.4.2").good());
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 0);
    OFCHECK(refList.hasDuplicates());
    OFCHECK(refList.removeItem("1.2.4", "1.2.3.4", "1.2.3.4.3").good());
    OFCHECK(!refList.hasDuplicates());
    OFCHECK_EQUAL(refList.getDuplicates(duplicates), 0);
    OFCHECK(duplicates.isEmpty());
    /* the flags also work when adding an item from a dataset */
    DcmItem item;
    OFCHECK(item.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    OFCHECK(item.putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.9").good());
    OFCHECK(item.putAndInsertString(DCM_SOPClassUID, UID_CTImageStorage).good());
    OFCHECK(item.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.1").good());
    OFCHECK(refList.addItem(item) == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK(refList.addItem(item, OFTrue, DSRSOPInstanceReferenceList::AF_acceptDuplicates) == EC_Normal);
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 1);
    /* clearing the list also resets the number of duplicates */
    refList.clear();
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 0);
    OFCHECK(!refList.hasDuplicates());
}


OFTEST(dcmsr_readEmptySeries)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create reference lists with an empty series before and after a non-empty one,
       followed by an empty study (the order must not matter) */
    for (int emptyFirst = 0; emptyFirst <= 1; ++emptyFirst)
    {
        DcmItem dataset;
        DcmItem *studyItem = NULL;
        DcmItem *seriesItem = NULL;
        DcmItem *sopItem = NULL;
        OFCHECK(dataset.findOrCreateSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 0).good());
        if (studyItem != NULL)
        {
            OFCHECK(studyItem->putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
            /* empty series (without Referenced SOP Sequence) */
            OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, emptyFirst ? 0 : 1).good());
            if (seriesItem != NULL)
                OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.5").good());
            /* non-empty series */
            OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, emptyFirst ? 1 : 0).good());
            if (seriesItem != NULL)
            {
                OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.4").good());
                OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, 0).good());
                if (sopItem != NULL)
                {
                    OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, UID_CTImageStorage).good());
                    OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, "1.2.3.4.1").good());
                }
            }
        }
        /* empty study (without Referenced Series Sequence) */
        OFCHECK(dataset.findOrCreateSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 1).good());
        if (studyItem != NULL)
            OFCHECK(studyItem->putAndInsertString(DCM_StudyInstanceUID, "1.2.4").good());
        /* read the reference list from the dataset */
        DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
        OFCHECK(refList.read(dataset, "1" /*type*/, 0 /*flags*/).good());
        OFCHECK_EQUAL(refList.getNumberOfStudies(), 1);
        OFCHECK_EQUAL(refList.getNumberOfInstances(), 1);
        OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    }
}


OFTEST(dcmsr_readXMLEmptySeries)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create XML documents with an empty series before and after a non-empty one,
       followed by an empty study (the order must not matter) */
    for (int emptyFirst = 0; emptyFirst <= 1; ++emptyFirst)
    {
        OFString filename;
        if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
        {
            const char *emptySeries = "<series uid=\"1.2.3.5\">\n</series>\n";
            STD_NAMESPACE ofstream stream(filename.c_str());
            stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
                   << "<evidence type=\"Current Requested Procedure\">" << OFendl
                   << "<study uid=\"1.2.3\">" << OFendl
                   << (emptyFirst ? emptySeries : "")
                   << "<series uid=\"1.2.3.4\">" << OFendl
                   << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/></value>" << OFendl
                   << "</series>" << OFendl
                   << (emptyFirst ? "" : emptySeries)
                   << "</study>" << OFendl
                   << "<study uid=\"1.2.4\">" << OFendl
                   << "</study>" << OFendl
                   << "</evidence>" << OFendl;
            stream.close();
            DSRXMLDocument doc;
            OFCHECK(doc.read(filename, 0 /*flags*/).good());
            DSRSOPInstanceReferenceList xmlList(DCM_CurrentRequestedProcedureEvidenceSequence);
            OFCHECK(xmlList.readXML(doc, doc.getRootNode().getChild(), 0 /*flags*/).good());
            OFCHECK_EQUAL(xmlList.getNumberOfStudies(), 1);
            OFCHECK_EQUAL(xmlList.getNumberOfInstances(), 1);
            OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
            OFStandard::deleteFile(filename);
        } else
            OFCHECK_FAIL("cannot create temporary file");
    }
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_readDuplicatePurposeOfReference)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create a reference list with the same instances in more than one item of a series */
    const DSRCodedEntryValue purpose1(CODE_DCM_SourceImageForSegmentation);
    const DSRCodedEntryValue purpose2(CODE_DCM_UncompressedPredecessor);
    const char *sopClassUID[] = { UID_CTImageStorage, UID_CTImageStorage, UID_CTImageStorage, UID_CTImageStorage, UID_CTImageStorage, UID_MRImageStorage };
    const char *instanceUID[] = { "1.2.3.4.1", "1.2.3.4.1", "1.2.3.4.2", "1.2.3.4.2", "1.2.3.4.3", "1.2.3.4.3" };
    const DSRCodedEntryValue *purpose[] = { NULL, &purpose1, &purpose1, &purpose2, NULL, &purpose1 };
    DcmItem dataset;
    DcmItem *studyItem = NULL;
    DcmItem *seriesItem = NULL;
    DcmItem *sopItem = NULL;
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 0).good());
    if (studyItem != NULL)
    {
        OFCHECK(studyItem->putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
        OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 0).good());
        if (seriesItem != NULL)
        {
            OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.4").good());
            for (int i = 0; i < 6; ++i)
            {
                OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, i).good());
                if (sopItem != NULL)
                {
                    OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, sopClassUID[i]).good());
                    OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, instanceUID[i]).good());
                    if (purpose[i] != NULL)
                        OFCHECK(purpose[i]->writeSequence(*sopItem, DCM_PurposeOfReferenceCodeSequence).good());
                }
            }
        }
    }
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRCodedEntryValue codeValue;
    OFCHECK(refList.read(dataset, "1" /*type*/, 0 /*flags*/).good());
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 3);
    /* an empty purpose of reference is set from a further occurrence */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(refList.getPurposeOfReference(codeValue).good());
    OFCHECK(codeValue == purpose1);
    /* a different purpose of reference is ignored */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.2").good());
    OFCHECK(refList.getPurposeOfReference(codeValue).good());
    OFCHECK(codeValue == purpose1);
    /* a further occurrence with a different SOP Class is ignored completely */
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.3").good());
    OFCHECK(refList.getPurposeOfReference(codeValue).good());
    OFCHECK(codeValue.isEmpty());
}


OFTEST(dcmsr_readXMLDuplicatePurposeOfReference)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create an XML document with the same instances in more than one element of a series */
    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        const DSRCodedEntryValue purpose1(CODE_DCM_SourceImageForSegmentation);
        const DSRCodedEntryValue purpose2(CODE_DCM_UncompressedPredecessor);
        const char *purposeXML1 = "<purpose><value>121233</value><scheme><designator>DCM</designator></scheme>"
                                  "<meaning>Source image for segmentation</meaning></purpose>";
        const char *purposeXML2 = "<purpose><value>121320</value><scheme><designator>DCM</designator></scheme>"
                                  "<meaning>Uncompressed predecessor</meaning></purpose>";
        STD_NAMESPACE ofstream stream(filename.c_str());
        stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
               << "<evidence type=\"Current Requested Procedure\">" << OFendl
               << "<study uid=\"1.2.3\">" << OFendl
               << "<series uid=\"1.2.3.4\">" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/></value>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/>" << purposeXML1 << "</value>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.2\"/>" << purposeXML1 << "</value>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.2\"/>" << purposeXML2 << "</value>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.3\"/></value>" << OFendl
               << "<value><sopclass uid=\"" << UID_MRImageStorage << "\"/><instance uid=\"1.2.3.4.3\"/>" << purposeXML1 << "</value>" << OFendl
               << "</series>" << OFendl
               << "</study>" << OFendl
               << "</evidence>" << OFendl;
        stream.close();
        DSRXMLDocument doc;
        OFCHECK(doc.read(filename, 0 /*flags*/).good());
        DSRSOPInstanceReferenceList xmlList(DCM_CurrentRequestedProcedureEvidenceSequence);
        DSRCodedEntryValue codeValue;
        OFCHECK(xmlList.readXML(doc, doc.getRootNode().getChild(), 0 /*flags*/).good());
        OFCHECK_EQUAL(xmlList.getNumberOfInstances(), 3);
        /* an empty purpose of reference is set from a further occurrence */
        OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
        OFCHECK(xmlList.getPurposeOfReference(codeValue).good());
        OFCHECK(codeValue == purpose1);
        /* a different purpose of reference is ignored */
        OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.2").good());
        OFCHECK(xmlList.getPurposeOfReference(codeValue).good());
        OFCHECK(codeValue == purpose1);
        /* a further occurrence with a different SOP Class is ignored completely */
        OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.3").good());
        OFCHECK(xmlList.getPurposeOfReference(codeValue).good());
        OFCHECK(codeValue.isEmpty());
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


// add a SOP Instance that is referenced in two series of the same study
static void addDuplicateInstance(DSRSOPInstanceReferenceList &refList)
{
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2").good());
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_MRImageStorage, "1.2.3.4.1", OFTrue /*check*/, DSRSOPInstanceReferenceList::AF_acceptDuplicates).good());
    OFCHECK(refList.addItem("1.2.3", "1.2.3.5", UID_CTImageStorage, "1.2.3.4.3").good());
}


// add a series that is referenced in two studies (with different SOP Instances)
static void addDuplicateSeries(DSRSOPInstanceReferenceList &refList)
{
    OFCHECK(refList.addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(refList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.4", OFTrue /*check*/, DSRSOPInstanceReferenceList::AF_acceptDuplicates).good());
    OFCHECK(refList.addItem("1.2.4", "1.2.4.1", UID_CTImageStorage, "1.2.3.4.5").good());
}


// check that duplicate references have been skipped, i.e. all other instances are still there
static void checkSkippedDuplicates(DSRSOPInstanceReferenceList &refList)
{
    OFString value;
    OFCHECK_EQUAL(refList.getNumberOfStudies(), 2);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 4);
    OFCHECK(!refList.hasDuplicates());
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.4");
    OFCHECK(refList.gotoItem("1.2.3", "1.2.3.5", "1.2.3.4.3").good());
    OFCHECK(refList.gotoItem("1.2.4", "1.2.3.4", "1.2.3.4.4") == SR_EC_SOPInstanceNotFound);
    OFCHECK(refList.gotoItem("1.2.4", "1.2.4.1", "1.2.3.4.5").good());
}


// check that duplicate references have been accepted
static void checkAcceptedDuplicates(DSRSOPInstanceReferenceList &refList)
{
    OFCHECK_EQUAL(refList.getNumberOfStudies(), 2);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 6);
    OFCHECK_EQUAL(refList.getNumberOfDuplicates(), 1);
    OFCHECK(refList.hasDuplicates());
    OFCHECK(refList.gotoItem("1.2.3", "1.2.3.5", "1.2.3.4.1").good());
    OFCHECK(refList.gotoItem("1.2.4", "1.2.3.4", "1.2.3.4.4").good());
}


OFTEST(dcmsr_readDuplicateReferences)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    const size_t skipFlag = DSRTypes::RF_skipDuplicateReferences;
    const size_t acceptFlag = DSRTypes::RF_acceptDuplicateReferences;
    DSRSOPInstanceReferenceList instanceList(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRSOPInstanceReferenceList seriesList(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRSOPInstanceReferenceList bothList(DCM_CurrentRequestedProcedureEvidenceSequence);
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    addDuplicateInstance(instanceList);
    addDuplicateSeries(seriesList);
    addDuplicateInstance(bothList);
    OFCHECK(bothList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.4", OFTrue /*check*/, DSRSOPInstanceReferenceList::AF_acceptDuplicates).good());
    OFCHECK(bothList.addItem("1.2.4", "1.2.4.1", UID_CTImageStorage, "1.2.3.4.5").good());
    DcmItem instanceDataset, seriesDataset, bothDataset;
    OFCHECK(instanceList.write(instanceDataset).good());
    OFCHECK(seriesList.write(seriesDataset).good());
    OFCHECK(bothList.write(bothDataset).good());
    /* by default, reading is aborted */
    OFCHECK(refList.read(instanceDataset, "1" /*type*/, 0 /*flags*/) == SR_EC_SOPInstanceInDifferentSeries);
    refList.clear();
    OFCHECK(refList.read(seriesDataset, "1" /*type*/, 0 /*flags*/) == SR_EC_SeriesInDifferentStudy);
    refList.clear();
    /* skip duplicate references */
    OFCHECK(refList.read(bothDataset, "1" /*type*/, skipFlag).good());
    checkSkippedDuplicates(refList);
    refList.clear();
    /* accept duplicate references (also if both flags are set) */
    OFCHECK(refList.read(bothDataset, "1" /*type*/, acceptFlag).good());
    checkAcceptedDuplicates(refList);
    refList.clear();
    OFCHECK(refList.read(bothDataset, "1" /*type*/, skipFlag | acceptFlag).good());
    checkAcceptedDuplicates(refList);
    refList.clear();
    /* a series that is empty in one of the studies is not regarded as a duplicate (the order must not matter),
       also if it only contains an incomplete reference, i.e. without a SOP Instance UID */
    for (int i = 0; i < 4; ++i)
    {
        const int emptyStudy = i / 2;
        const OFBool incomplete = (i % 2 == 1);
        DcmItem dataset;
        DcmItem *studyItem = NULL;
        DcmItem *seriesItem = NULL;
        DcmItem *sopItem = NULL;
        OFCHECK(seriesList.write(dataset).good());
        OFCHECK(dataset.findAndGetSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, emptyStudy).good());
        if (studyItem != NULL)
        {
            OFCHECK(studyItem->findAndGetSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 0).good());
            if (seriesItem != NULL)
            {
                if (incomplete)
                {
                    OFCHECK(seriesItem->findAndGetSequenceItem(DCM_ReferencedSOPSequence, sopItem, 0).good());
                    if (sopItem != NULL)
                        OFCHECK(sopItem->findAndDeleteElement(DCM_ReferencedSOPInstanceUID).good());
                } else
                    OFCHECK(seriesItem->findAndDeleteElement(DCM_ReferencedSOPSequence).good());
            }
        }
        OFCHECK(refList.read(dataset, "1" /*type*/, 0 /*flags*/).good());
        OFCHECK_EQUAL(refList.getNumberOfStudies(), (emptyStudy == 0) ? 1u : 2u);
        OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
        OFCHECK(refList.gotoItem(UID_CTImageStorage, (emptyStudy == 0) ? "1.2.3.4.4" : "1.2.3.4.1").good());
        refList.clear();
    }
}


OFTEST(dcmsr_readXMLDuplicateReferences)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    const size_t skipFlag = DSRTypes::XF_skipDuplicateReferences;
    const size_t acceptFlag = DSRTypes::XF_acceptDuplicateReferences;
    /* create XML documents with an instance (0), a series (1) and both of them (2) being duplicate references */
    for (int i = 0; i < 3; ++i)
    {
        DSRSOPInstanceReferenceList xmlList(DCM_CurrentRequestedProcedureEvidenceSequence);
        if (i != 1)
            addDuplicateInstance(xmlList);
        if (i == 1)
            addDuplicateSeries(xmlList);
        else if (i == 2)
        {
            OFCHECK(xmlList.addItem("1.2.4", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.4", OFTrue /*check*/, DSRSOPInstanceReferenceList::AF_acceptDuplicates).good());
            OFCHECK(xmlList.addItem("1.2.4", "1.2.4.1", UID_CTImageStorage, "1.2.3.4.5").good());
        }
        OFString filename;
        if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
        {
            STD_NAMESPACE ofstream stream(filename.c_str());
            stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
                   << "<evidence type=\"Current Requested Procedure\">" << OFendl;
            OFCHECK(xmlList.writeXML(stream, 0 /*flags*/).good());
            stream << "</evidence>" << OFendl;
            stream.close();
            DSRXMLDocument doc;
            DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
            OFCHECK(doc.read(filename, 0 /*flags*/).good());
            const DSRXMLCursor cursor = doc.getRootNode().getChild();
            /* by default, reading is aborted */
            if (i == 0)
                OFCHECK(refList.readXML(doc, cursor, 0 /*flags*/) == SR_EC_SOPInstanceInDifferentSeries);
            else if (i == 1)
                OFCHECK(refList.readXML(doc, cursor, 0 /*flags*/) == SR_EC_SeriesInDifferentStudy);
            else {
                /* skip duplicate references */
                OFCHECK(refList.readXML(doc, cursor, skipFlag).good());
                checkSkippedDuplicates(refList);
                refList.clear();
                /* accept duplicate references (also if both flags are set) */
                OFCHECK(refList.readXML(doc, cursor, acceptFlag).good());
                checkAcceptedDuplicates(refList);
                refList.clear();
                OFCHECK(refList.readXML(doc, cursor, skipFlag | acceptFlag).good());
                checkAcceptedDuplicates(refList);
            }
            OFStandard::deleteFile(filename);
        } else
            OFCHECK_FAIL("cannot create temporary file");
    }
    /* a series that is empty in one of the studies is not regarded as a duplicate (the order must not matter),
       also if it only contains an incomplete reference, i.e. without a SOP Instance UID */
    for (int i = 0; i < 4; ++i)
    {
        const OFBool emptyFirst = (i < 2);
        const OFBool incomplete = (i % 2 == 1);
        OFString filename;
        if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
        {
            const OFString sopClass = OFString("<value><sopclass uid=\"") + UID_CTImageStorage + "\"/>";
            const OFString filledSeries = "<series uid=\"1.2.3.4\">\n" + sopClass + "<instance uid=\"1.2.3.4.1\"/></value>\n</series>\n";
            const OFString emptySeries = "<series uid=\"1.2.3.4\">\n" + (incomplete ? sopClass + "</value>\n" : OFString()) + "</series>\n";
            STD_NAMESPACE ofstream stream(filename.c_str());
            stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
                   << "<evidence type=\"Current Requested Procedure\">" << OFendl
                   << "<study uid=\"1.2.3\">" << OFendl
                   << (emptyFirst ? emptySeries : filledSeries)
                   << "</study>" << OFendl
                   << "<study uid=\"1.2.4\">" << OFendl
                   << (emptyFirst ? filledSeries : emptySeries)
                   << "</study>" << OFendl
                   << "</evidence>" << OFendl;
            stream.close();
            DSRXMLDocument doc;
            DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
            OFCHECK(doc.read(filename, 0 /*flags*/).good());
            OFCHECK(refList.readXML(doc, doc.getRootNode().getChild(), 0 /*flags*/).good());
            OFCHECK_EQUAL(refList.getNumberOfStudies(), 1);
            OFCHECK_EQUAL(refList.getNumberOfInstances(), 1);
            OFCHECK(refList.gotoItem(emptyFirst ? "1.2.4" : "1.2.3", "1.2.3.4", "1.2.3.4.1").good());
            OFStandard::deleteFile(filename);
        } else
            OFCHECK_FAIL("cannot create temporary file");
    }
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_readDocumentWithDuplicateReferences)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    /* check both types of document modules */
    const DSRTypes::E_DocumentType documentTypes[] = { DSRTypes::DT_BasicTextSR, DSRTypes::DT_KeyObjectSelectionDocument };
    for (int i = 0; i < 2; ++i)
    {
        DcmDataset dataset;
        DSRDocument doc(documentTypes[i]);
        DSRDocumentTree &tree = doc.getTree();
        OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("113000", "DCM", "Of Interest")).good());
        OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("113012", "DCM", "Key Object Description")).good());
        OFCHECK(tree.getCurrentContentItem().setStringValue("Some text").good());
        addDuplicateInstance(doc.getCurrentRequestedProcedureEvidence());
        OFCHECK(doc.write(dataset).good());
        /* by default, reading is aborted */
        OFCHECK(doc.read(dataset) == SR_EC_SOPInstanceInDifferentSeries);
        /* skip or accept duplicate references */
        OFCHECK(doc.read(dataset, DSRTypes::RF_skipDuplicateReferences).good());
        OFCHECK_EQUAL(doc.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
        OFCHECK(doc.read(dataset, DSRTypes::RF_acceptDuplicateReferences).good());
        OFCHECK_EQUAL(doc.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 4);
        /* also check another list of references (used by both modules) */
        doc.getCurrentRequestedProcedureEvidence().clear();
        OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
        addDuplicateSeries(doc.getIdenticalDocuments());
        dataset.clear();
        OFCHECK(doc.write(dataset).good());
        OFCHECK(doc.read(dataset) == SR_EC_SeriesInDifferentStudy);
        OFCHECK(doc.read(dataset, DSRTypes::RF_acceptDuplicateReferences).good());
        OFCHECK(doc.getIdenticalDocuments().hasDuplicates());
    }
}


OFTEST(dcmsr_readXMLDocumentWithDuplicateReferences)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        DSRDocument doc(DSRTypes::DT_KeyObjectSelectionDocument);
        DSRDocumentTree &tree = doc.getTree();
        OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("113000", "DCM", "Of Interest")).good());
        OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("113012", "DCM", "Key Object Description")).good());
        OFCHECK(tree.getCurrentContentItem().setStringValue("Some text").good());
        addDuplicateInstance(doc.getCurrentRequestedProcedureEvidence());
        STD_NAMESPACE ofstream stream(filename.c_str());
        OFCHECK(doc.writeXML(stream).good());
        stream.close();
        /* by default, reading is aborted */
        OFCHECK(doc.readXML(filename) == SR_EC_SOPInstanceInDifferentSeries);
        /* skip or accept duplicate references */
        OFCHECK(doc.readXML(filename, DSRTypes::XF_skipDuplicateReferences).good());
        OFCHECK_EQUAL(doc.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
        OFCHECK(doc.readXML(filename, DSRTypes::XF_acceptDuplicateReferences).good());
        OFCHECK_EQUAL(doc.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 4);
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_readSeriesInMultipleItems)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString value;
    /* create a reference list with the same series in two items of a study */
    DcmItem dataset;
    DcmItem *studyItem = NULL;
    DcmItem *seriesItem = NULL;
    DcmItem *sopItem = NULL;
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 0).good());
    if (studyItem != NULL)
    {
        OFCHECK(studyItem->putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
        /* first item: Retrieve AE Title and Storage Media File-Set ID */
        OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 0).good());
        if (seriesItem != NULL)
        {
            OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.4").good());
            OFCHECK(seriesItem->putAndInsertString(DCM_RetrieveAETitle, "AE1").good());
            OFCHECK(seriesItem->putAndInsertString(DCM_StorageMediaFileSetID, "FS1").good());
            OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, 0).good());
            if (sopItem != NULL)
            {
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, UID_CTImageStorage).good());
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, "1.2.3.4.1").good());
            }
        }
        /* second item: Retrieve URL and a different Storage Media File-Set ID */
        OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 1).good());
        if (seriesItem != NULL)
        {
            OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.4").good());
            OFCHECK(seriesItem->putAndInsertString(DCM_RetrieveURL, "http://www.example.com/").good());
            OFCHECK(seriesItem->putAndInsertString(DCM_StorageMediaFileSetID, "FS2").good());
            OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, 0).good());
            if (sopItem != NULL)
            {
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, UID_CTImageStorage).good());
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, "1.2.3.4.2").good());
            }
        }
    }
    /* read the list: both items are merged, only empty values are set */
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    OFCHECK(refList.read(dataset, "1C", 0 /*flags*/).good());
    OFCHECK_EQUAL(refList.getNumberOfStudies(), 1);
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 2);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.2").good());
    OFCHECK_EQUAL(refList.getSeriesInstanceUID(value), "1.2.3.4");
    OFCHECK_EQUAL(refList.getRetrieveAETitle(value), "AE1");
    OFCHECK_EQUAL(refList.getRetrieveURL(value), "http://www.example.com/");
    OFCHECK_EQUAL(refList.getStorageMediaFileSetID(value), "FS1");
}


OFTEST(dcmsr_readXMLSeriesInMultipleItems)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString value;
    /* create an XML document with the same series in two elements of a study */
    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        STD_NAMESPACE ofstream stream(filename.c_str());
        stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
               << "<evidence type=\"Current Requested Procedure\">" << OFendl
               << "<study uid=\"1.2.3\">" << OFendl
               << "<series uid=\"1.2.3.4\">" << OFendl
               << "<retrieve><aetitle>AE1</aetitle></retrieve>" << OFendl
               << "<fileset>FS1</fileset>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/></value>" << OFendl
               << "</series>" << OFendl
               << "<series uid=\"1.2.3.4\">" << OFendl
               << "<retrieve><url>http://www.example.com/</url></retrieve>" << OFendl
               << "<fileset>FS2</fileset>" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.2\"/></value>" << OFendl
               << "</series>" << OFendl
               << "</study>" << OFendl
               << "</evidence>" << OFendl;
        stream.close();
        DSRXMLDocument doc;
        OFCHECK(doc.read(filename, 0 /*flags*/).good());
        DSRSOPInstanceReferenceList xmlList(DCM_CurrentRequestedProcedureEvidenceSequence);
        OFCHECK(xmlList.readXML(doc, doc.getRootNode().getChild(), 0 /*flags*/).good());
        OFCHECK_EQUAL(xmlList.getNumberOfStudies(), 1);
        OFCHECK_EQUAL(xmlList.getNumberOfInstances(), 2);
        OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.2").good());
        OFCHECK_EQUAL(xmlList.getSeriesInstanceUID(value), "1.2.3.4");
        OFCHECK_EQUAL(xmlList.getRetrieveAETitle(value), "AE1");
        OFCHECK_EQUAL(xmlList.getRetrieveURL(value), "http://www.example.com/");
        OFCHECK_EQUAL(xmlList.getStorageMediaFileSetID(value), "FS1");
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_readInstanceWithDifferentSOPClass)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString value;
    /* create a reference list with the same instance twice but different SOP Classes */
    DcmItem dataset;
    DcmItem *studyItem = NULL;
    DcmItem *seriesItem = NULL;
    DcmItem *sopItem = NULL;
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_CurrentRequestedProcedureEvidenceSequence, studyItem, 0).good());
    if (studyItem != NULL)
    {
        OFCHECK(studyItem->putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
        OFCHECK(studyItem->findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 0).good());
        if (seriesItem != NULL)
        {
            OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3.4").good());
            OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, 0).good());
            if (sopItem != NULL)
            {
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, UID_CTImageStorage).good());
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, "1.2.3.4.1").good());
            }
            OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedSOPSequence, sopItem, 1).good());
            if (sopItem != NULL)
            {
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, UID_MRImageStorage).good());
                OFCHECK(sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, "1.2.3.4.1").good());
            }
        }
    }
    /* read the list: the second entry is ignored (with a warning) */
    DSRSOPInstanceReferenceList refList(DCM_CurrentRequestedProcedureEvidenceSequence);
    OFCHECK(refList.read(dataset, "1C", 0 /*flags*/).good());
    OFCHECK_EQUAL(refList.getNumberOfInstances(), 1);
    OFCHECK(refList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK_EQUAL(refList.getSOPClassUID(value), UID_CTImageStorage);
}


OFTEST(dcmsr_readXMLInstanceWithDifferentSOPClass)
{
#ifdef WITH_LIBXML
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString value;
    /* create an XML document with the same instance twice but different SOP Classes */
    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrdoc_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        STD_NAMESPACE ofstream stream(filename.c_str());
        stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << OFendl
               << "<evidence type=\"Current Requested Procedure\">" << OFendl
               << "<study uid=\"1.2.3\">" << OFendl
               << "<series uid=\"1.2.3.4\">" << OFendl
               << "<value><sopclass uid=\"" << UID_CTImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/></value>" << OFendl
               << "<value><sopclass uid=\"" << UID_MRImageStorage << "\"/><instance uid=\"1.2.3.4.1\"/></value>" << OFendl
               << "</series>" << OFendl
               << "</study>" << OFendl
               << "</evidence>" << OFendl;
        stream.close();
        DSRXMLDocument doc;
        OFCHECK(doc.read(filename, 0 /*flags*/).good());
        DSRSOPInstanceReferenceList xmlList(DCM_CurrentRequestedProcedureEvidenceSequence);
        OFCHECK(xmlList.readXML(doc, doc.getRootNode().getChild(), 0 /*flags*/).good());
        OFCHECK_EQUAL(xmlList.getNumberOfInstances(), 1);
        OFCHECK(xmlList.gotoItem(UID_CTImageStorage, "1.2.3.4.1").good());
        OFCHECK_EQUAL(xmlList.getSOPClassUID(value), UID_CTImageStorage);
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_checkEvidence)
{
    OFList<DSRCompositeReferenceValue> missingObjects;
    OFList<DSRCompositeReferenceValue> superfluousObjects;
    const DSRImageReferenceValue imageRef(UID_CTImageStorage, "1.2.3.4.1", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1");
    const DSRCompositeReferenceValue compositeRef(UID_EncapsulatedPDFStorage, "1.2.3.8.1");
    /* create a Comprehensive SR document with some references */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(doc.checkEvidence().good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRTypes::AM_belowCurrent) > 0);
    OFCHECK(tree.getCurrentContentItem().setImageReference(imageRef).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Composite) > 0);
    OFCHECK(tree.getCurrentContentItem().setCompositeReference(compositeRef).good());
    /* all referenced objects are missing in the evidence sequences */
    OFCHECK(doc.checkEvidence(&missingObjects, &superfluousObjects) == SR_EC_IncompleteEvidence);
    OFCHECK_EQUAL(missingObjects.size(), 3);
    OFCHECK(superfluousObjects.empty());
    /* add them to the evidence sequences */
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.5", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1").good());
    missingObjects.clear();
    OFCHECK(doc.checkEvidence(&missingObjects) == SR_EC_IncompleteEvidence);
    OFCHECK_EQUAL(missingObjects.size(), 1);
    OFCHECK(missingObjects.front() == compositeRef);
    /* a different SOP Class does not match */
    OFCHECK(doc.getPertinentOtherEvidence().addItem("1.2.6", "1.2.6.8", UID_EncapsulatedCDAStorage, "1.2.3.8.1").good());
    OFCHECK(doc.checkEvidence() == SR_EC_IncompleteEvidence);
    OFCHECK(doc.getPertinentOtherEvidence().gotoItem(UID_EncapsulatedCDAStorage, "1.2.3.8.1").good());
    OFCHECK(doc.getPertinentOtherEvidence().removeItem().good());
    OFCHECK(doc.getPertinentOtherEvidence().addItem("1.2.6", "1.2.6.8", UID_EncapsulatedPDFStorage, "1.2.3.8.1").good());
    OFCHECK(doc.checkEvidence().good());
    /* additional objects are allowed in the evidence sequences */
    OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2").good());
    OFCHECK(doc.checkEvidence().good());
    /* but the same object shall not be listed in both sequences */
    OFCHECK(doc.getPertinentOtherEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2").good());
    missingObjects.clear();
    superfluousObjects.clear();
    OFCHECK(doc.checkEvidence(&missingObjects, &superfluousObjects) == SR_EC_InconsistentEvidence);
    OFCHECK(missingObjects.empty());
    OFCHECK_EQUAL(superfluousObjects.size(), 1);
    OFCHECK(superfluousObjects.front() == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.2"));
    /* create a Key Object Selection Document with the same references */
    DSRDocument kos(DSRTypes::DT_KeyObjectSelectionDocument);
    DSRDocumentTree &kosTree = kos.getTree();
    OFCHECK(kosTree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(kosTree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRTypes::AM_belowCurrent) > 0);
    OFCHECK(kosTree.getCurrentContentItem().setImageReference(imageRef).good());
    OFCHECK(kosTree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Composite) > 0);
    OFCHECK(kosTree.getCurrentContentItem().setCompositeReference(compositeRef).good());
    /* the "pertinent other evidence" is not used for this document type */
    OFCHECK(kos.getPertinentOtherEvidence().addItem("1.2.6", "1.2.6.8", UID_EncapsulatedPDFStorage, "1.2.3.8.1").good());
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.1").good());
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.5", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1").good());
    missingObjects.clear();
    OFCHECK(kos.checkEvidence(&missingObjects) == SR_EC_IncompleteEvidence);
    OFCHECK_EQUAL(missingObjects.size(), 1);
    OFCHECK(missingObjects.front() == compositeRef);
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().addItem("1.2.6", "1.2.6.8", UID_EncapsulatedPDFStorage, "1.2.3.8.1").good());
    OFCHECK(kos.checkEvidence().good());
    /* no other objects shall be listed in the evidence sequence */
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().addItem("1.2.3", "1.2.3.4", UID_CTImageStorage, "1.2.3.4.2").good());
    missingObjects.clear();
    superfluousObjects.clear();
    OFCHECK(kos.checkEvidence(&missingObjects, &superfluousObjects) == SR_EC_InconsistentEvidence);
    OFCHECK(missingObjects.empty());
    OFCHECK_EQUAL(superfluousObjects.size(), 1);
    OFCHECK(superfluousObjects.front() == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.2"));
    /* if both problems occur, the first one is reported (same number of entries) */
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().gotoItem(UID_EncapsulatedPDFStorage, "1.2.3.8.1").good());
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().removeItem().good());
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
    missingObjects.clear();
    superfluousObjects.clear();
    OFCHECK(kos.checkEvidence(&missingObjects, &superfluousObjects) == SR_EC_IncompleteEvidence);
    OFCHECK_EQUAL(missingObjects.size(), 1);
    OFCHECK(missingObjects.front() == compositeRef);
    OFCHECK_EQUAL(superfluousObjects.size(), 1);
    OFCHECK(superfluousObjects.front() == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.2"));
}


OFTEST(dcmsr_checkStructuredReportSOPClasses)
{
    OFBool typeFound[DSRTypes::DT_last + 1] = { OFFalse };
    DcmUIDProperties properties;
    /* each SR storage SOP Class of the DICOM standard (incl. retired ones) known to "dcmdata" should be mapped to an SR document type, and vice versa */
    for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
    {
        const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
        const DSRTypes::E_DocumentType documentType = DSRTypes::sopClassUIDToDocumentType(sopClassUID);
        if (dcmGetPropertiesOfUID(sopClassUID, properties) && (properties.iodType == EUIT_StructuredReport) && (properties.standard == EUS_DICOM) &&
            ((properties.validity == EUV_Standard) || (properties.validity == EUV_Retired)))
        {
            OFCHECK_MSG(documentType != DSRTypes::DT_invalid, OFString("SR storage SOP Class not mapped: ") + sopClassUID);
            typeFound[documentType] = OFTrue;
        } else
            OFCHECK_MSG(documentType == DSRTypes::DT_invalid, OFString("SOP Class mapped although not an SR document: ") + sopClassUID);
    }
    /* check that all SR document types with a storage SOP Class (i.e. not Rendition Selection Document) have been found */
    for (int type = DSRTypes::DT_invalid + 1; type <= DSRTypes::DT_last; ++type)
    {
        const DSRTypes::E_DocumentType documentType = OFstatic_cast(DSRTypes::E_DocumentType, type);
        if (!dcmGetPropertiesOfUID(DSRTypes::documentTypeToSOPClassUID(documentType), properties) || (properties.subType == EUST_Storage))
            OFCHECK_MSG(typeFound[type], OFString("SR document type not found: ") + DSRTypes::documentTypeToReadableName(documentType));
    }
}
