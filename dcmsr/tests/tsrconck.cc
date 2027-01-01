/*
 *
 *  Copyright (C) 2026-2027, J. Riesmeier, Oldenburg, Germany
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
 *    test program for class DSRConsistencyChecker and derived classes
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofmap.h"
#include "dcmtk/oflog/spi/logevent.h"

#include "dcmtk/dcmsr/dsrconck.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */


// create a dataset with some attributes that identify the patient
static void createPatientDataset(DcmDataset &dataset,
                                 const char *charset,
                                 const char *patientID,
                                 const char *issuerOfPatientID,
                                 const char *patientName = "Doe^John",
                                 const char *patientBirthDate = "19700101")
{
    dataset.clear();
    OFCHECK(dataset.putAndInsertString(DCM_SpecificCharacterSet, charset).good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, patientName).good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, patientID).good());
    OFCHECK(dataset.putAndInsertString(DCM_IssuerOfPatientID, issuerOfPatientID).good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, patientBirthDate).good());
}


// insert an element with a VR that differs from the one in the data dictionary
static OFCondition insertStringWithVR(DcmDataset &dataset,
                                      const DcmTagKey &tagKey,
                                      const DcmEVR evr,
                                      const char *value)
{
    DcmElement *element = NULL;
    OFCondition result = DcmItem::newDicomElementWithVR(element, DcmTag(tagKey, evr));
    if (result.good())
    {
        /* the value of a UN element is stored as a sequence of bytes */
        if (evr == EVR_UN)
            result = element->putUint8Array(OFreinterpret_cast(const Uint8 *, value), OFstatic_cast(unsigned long, strlen(value)));
        else
            result = element->putString(value);
    }
    if (result.good())
        result = dataset.insert(element, OFTrue /*replaceOld*/);
    if (result.bad())
        delete element;
    return result;
}


OFTEST(dcmsr_checkPatientIdentity)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DSRConsistencyChecker checker;
    DSRDocument doc;
    DcmDataset dataset;
    /* the check fails if the patient is only unknown in the document */
    createPatientDataset(dataset, "", "", "");
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    createPatientDataset(dataset, "", "4711", "Hospital A");
    OFCHECK(checker.checkPatientIdentity(doc, dataset) == SR_EC_CannotCheckPatientIdentity);
    OFCHECK(doc.readPatientData(dataset).good());
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    /* other attributes are not relevant */
    createPatientDataset(dataset, "", "4711", "Hospital A", "Doe^Jane", "19800101");
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    OFCHECK(checker.checkConsistency(doc, dataset).good());
    /* different values */
    createPatientDataset(dataset, "", "4712", "Hospital A");
    OFCHECK(checker.checkPatientIdentity(doc, dataset) == SR_EC_DifferentPatient);
    OFCHECK(checker.checkConsistency(doc, dataset) == SR_EC_DifferentPatient);
    createPatientDataset(dataset, "", "4711", "Hospital B");
    OFCHECK(checker.checkPatientIdentity(doc, dataset) == SR_EC_DifferentPatient);
    /* padding is not relevant */
    createPatientDataset(dataset, "", " 4711 ", "Hospital A ");
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    /* a value that is missing in the dataset is not regarded as a difference */
    createPatientDataset(dataset, "", "4711", "");
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    createPatientDataset(dataset, "", "", "Hospital A");
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    dataset.clear();
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    /* the values are compared as text, i.e. independent of the character set */
    DSRDocument doc2;
    createPatientDataset(dataset, "ISO_IR 100", "4711", "K\366ln");
    OFCHECK(doc2.readPatientData(dataset).good());
    OFCHECK(checker.checkPatientIdentity(doc2, dataset).good());
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        createPatientDataset(dataset, "ISO_IR 192", "4711", "K\303\266ln");
        OFCHECK(checker.checkPatientIdentity(doc2, dataset).good());
        createPatientDataset(dataset, "ISO_IR 192", "4711", "K\303\274ln");
        OFCHECK(checker.checkPatientIdentity(doc2, dataset) == SR_EC_DifferentPatient);
    }
    /* the values cannot be compared if the character set is missing */
    createPatientDataset(dataset, "", "4711", "K\374ln");
    OFCHECK(checker.checkPatientIdentity(doc2, dataset) == SR_EC_CannotCheckPatientIdentity);
    /* a wrong VR is accepted if the value is a character string */
    createPatientDataset(dataset, "", "4711", "Hospital A");
    OFCHECK(insertStringWithVR(dataset, DCM_PatientID, EVR_SH, "4711").good());
    OFCHECK(checker.checkPatientIdentity(doc, dataset).good());
    OFCHECK(insertStringWithVR(dataset, DCM_PatientID, EVR_SH, "4712").good());
    OFCHECK(checker.checkPatientIdentity(doc, dataset) == SR_EC_DifferentPatient);
    /* otherwise, the values cannot be compared (even if they are the same) */
    OFCHECK(insertStringWithVR(dataset, DCM_PatientID, EVR_UN, "4711").good());
    OFCHECK(checker.checkPatientIdentity(doc, dataset) == SR_EC_CannotCheckPatientIdentity);
    /* this also applies if there is no value in the document */
    DSRDocument doc3;
    OFCHECK(checker.checkPatientIdentity(doc3, dataset) == SR_EC_CannotCheckPatientIdentity);
}


OFTEST(dcmsr_checkIssuerOfRegisteredObject)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DSRConsistencyChecker checker;
    DSRDocument doc;
    DcmDataset datasetA, datasetB;
    createPatientDataset(datasetA, "", "4711", "Hospital A");
    createPatientDataset(datasetB, "", "4711", "Hospital B");
    /* there is no issuer in the document */
    OFCHECK(doc.setPatientID("4711").good());
    OFCHECK(checker.checkPatientIdentity(doc, datasetA).good());
    OFCHECK(checker.checkPatientIdentity(doc, datasetB).good());
    /* so use the first one of the registered objects */
    checker.registerObject(datasetA);
    checker.registerObject(datasetB);
    OFCHECK(checker.checkPatientIdentity(doc, datasetA).good());
    OFCHECK(checker.checkPatientIdentity(doc, datasetB) == SR_EC_DifferentPatient);
    /* the issuer from the document has a higher priority */
    OFCHECK(doc.setIssuerOfPatientID("Hospital B").good());
    OFCHECK(checker.checkPatientIdentity(doc, datasetA) == SR_EC_DifferentPatient);
    OFCHECK(checker.checkPatientIdentity(doc, datasetB).good());
    /* forget all registered objects */
    OFCHECK(doc.setIssuerOfPatientID("").good());
    checker.clear();
    OFCHECK(checker.checkPatientIdentity(doc, datasetB).good());
}


// appender that stores the last message
class LastMessageAppender
  : public dcmtk::log4cplus::Appender
{

  public:

    virtual ~LastMessageAppender() { destructorImpl(); }

    virtual void close() {}

    /* return the last message and clear it afterwards */
    OFString getMessage()
    {
        const OFString result = Message;
        Message.clear();
        return result;
    }

  protected:

    virtual void append(const dcmtk::log4cplus::spi::InternalLoggingEvent &event)
    {
        Message = event.getMessage();
    }

  private:

    OFString Message;
};


OFTEST(dcmsr_checkPatientAndStudyData)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DSRConsistencyChecker checker;
    DSRDocument doc;
    DcmDataset dataset;
    createPatientDataset(dataset, "", "4711", "Hospital A");
    OFCHECK(dataset.putAndInsertString(DCM_SOPInstanceUID, "1.2.3").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSex, "M").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientAge, "056Y").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSize, "1.80").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientWeight, "70").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3.4").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDate, "20261224").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyTime, "120000").good());
    OFCHECK(dataset.putAndInsertString(DCM_ReferringPhysicianName, "Doe^Jane").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyID, "5678").good());
    OFCHECK(dataset.putAndInsertString(DCM_AccessionNumber, "1234").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDescription, "Some study").good());
    OFCHECK(doc.readStudyData(dataset).good());
    /* capture all warnings that are reported by this module */
    OFLogger logger = OFLog::getLogger("dcmtk.dcmsr");
    const OFLogger::LogLevel oldLevel = OFstatic_cast(OFLogger::LogLevel, logger.getLogLevel());
    const OFBool oldAdditivity = logger.getAdditivity();
    LastMessageAppender *appender = new LastMessageAppender();
    dcmtk::log4cplus::SharedAppenderPtr appenderPtr(appender);
    logger.addAppender(appenderPtr);
    logger.setAdditivity(false);
    logger.setLogLevel(OFLogger::WARN_LOG_LEVEL);
    /* there is no difference */
    OFCHECK(checker.checkConsistency(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    /* neither the format or VR of a value nor a missing value is relevant */
    OFCHECK(insertStringWithVR(dataset, DCM_StudyTime, EVR_LO, "1200").good());
    OFCHECK(insertStringWithVR(dataset, DCM_PatientWeight, EVR_LO, "70.00").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSex, "").good());
    OFCHECK(dataset.findAndDeleteElement(DCM_AccessionNumber).good());
    OFCHECK(dataset.findAndDeleteElement(DCM_StudyID).good());
    OFCHECK(checker.checkConsistency(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    /* different patient attributes */
    const OFString prefix = "SOP Instance \"1.2.3\" differs from document in value of ";
    OFCHECK(dataset.putAndInsertString(DCM_PatientName, "Doe^Jim").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSex, "O").good());
    OFCHECK(checker.checkPatientData(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), prefix + "PatientName (0010,0010), PatientSex (0010,0040)");
    /* different study attributes */
    OFCHECK(dataset.putAndInsertString(DCM_StudyDate, "20261225").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyTime, "120001").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientWeight, "71").good());
    OFCHECK(checker.checkStudyData(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), prefix + "StudyDate (0008,0020), StudyTime (0008,0030), PatientWeight (0010,1030)");
    /* change all attributes that are read by the document */
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, "19800101").good());
    OFCHECK(dataset.putAndInsertString(DCM_ReferringPhysicianName, "Doe^Jack").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyID, "8765").good());
    OFCHECK(dataset.putAndInsertString(DCM_AccessionNumber, "4321").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyDescription, "Other study").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientAge, "046Y").good());
    OFCHECK(dataset.putAndInsertString(DCM_PatientSize, "1.90").good());
    OFCHECK(checker.checkPatientData(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), prefix + "PatientName (0010,0010), PatientBirthDate (0010,0030), PatientSex (0010,0040)");
    OFCHECK(checker.checkStudyData(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), prefix + "StudyDate (0008,0020), StudyTime (0008,0030), ReferringPhysicianName (0008,0090), StudyID (0020,0010), AccessionNumber (0008,0050), StudyDescription (0008,1030), PatientAge (0010,1010), PatientSize (0010,1020), PatientWeight (0010,1030)");
    /* the attributes are not compared for different studies */
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3.5").good());
    OFCHECK(checker.checkStudyData(doc, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    /* the values are compared as text, i.e. independent of the character set */
    DSRDocument doc2;
    createPatientDataset(dataset, "ISO_IR 100", "4711", "Hospital A", "M\374ller^J\366rg");
    OFCHECK(doc2.readPatientData(dataset).good());
    /* ignore the warning on the missing patient's sex */
    appender->getMessage();
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        createPatientDataset(dataset, "ISO_IR 192", "4711", "Hospital A", "M\303\274ller^J\303\266rg");
        OFCHECK(checker.checkPatientData(doc2, dataset).good());
        OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    }
    /* with code extensions, the delimiters of a person name are relevant */
    DSRDocument doc3;
    const char *charset = "ISO 2022 IR 100\\ISO 2022 IR 144";
    createPatientDataset(dataset, charset, "4711", "Hospital A", "\033-L\320^\374");
    OFCHECK(doc3.readPatientData(dataset).good());
    appender->getMessage();
    if (DcmSpecificCharacterSet::isSupportedCharacterSet(charset))
    {
        createPatientDataset(dataset, "ISO_IR 192", "4711", "Hospital A", "\320\260^\303\274");
        OFCHECK(checker.checkPatientData(doc3, dataset).good());
        OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    }
    /* values that cannot be compared are not reported */
    createPatientDataset(dataset, "", "4711", "Hospital A", "M\366ller^J\366rg");
    OFCHECK(checker.checkPatientData(doc2, dataset).good());
    OFCHECK_EQUAL_ONCE(appender->getMessage(), "");
    /* restore the previous settings */
    logger.removeAppender(appenderPtr);
    logger.setAdditivity(oldAdditivity);
    logger.setLogLevel(oldLevel);
}


OFTEST(dcmsr_checkSingleStudy)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DSRDocument doc;
    DcmDataset dataset;
    DSRSingleStudyConsistencyChecker checker;
    createPatientDataset(dataset, "", "4711", "Hospital A");
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.3").good());
    /* the study data of the document has not been set yet */
    OFCHECK(doc.readPatientData(dataset).good());
    OFCHECK(checker.checkConsistency(doc, dataset) == SR_EC_DifferentStudy);
    OFCHECK(doc.readStudyData(dataset).good());
    OFCHECK(checker.checkConsistency(doc, dataset).good());
    /* different values of the other study attributes are only reported */
    OFCHECK(doc.setStudyID("1").good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyID, "2").good());
    OFCHECK(checker.checkConsistency(doc, dataset).good());
    /* a different study is only accepted by the default checker */
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, "1.2.4").good());
    OFCHECK(checker.checkStudyData(doc, dataset) == SR_EC_DifferentStudy);
    OFCHECK(checker.checkConsistency(doc, dataset) == SR_EC_DifferentStudy);
    OFCHECK(DSRConsistencyChecker().checkConsistency(doc, dataset).good());
    /* the patient is checked first */
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "4712").good());
    OFCHECK(checker.checkConsistency(doc, dataset) == SR_EC_DifferentPatient);
    /* a missing Study Instance UID is also rejected */
    OFCHECK(dataset.findAndDeleteElement(DCM_StudyInstanceUID).good());
    OFCHECK(checker.checkStudyData(doc, dataset) == SR_EC_DifferentStudy);
}


// compare the name and birth date of the patient instead of the Patient ID
// (the marked part of the source code is used in the documentation, see kos.dox)
//! [name and birth date checker]
class NameAndBirthDateChecker
  : public DSRConsistencyChecker
{

  public:

    /* replace the default check, which compares the Patient ID */
    virtual OFCondition checkPatientIdentity(const DSRDocument &document,
                                             DcmItem &dataset)
    {
        /* get the values from the document (incl. the character set of the name) */
        OFString name1, date1, charset1;
        document.getPatientName(name1);
        document.getPatientBirthDate(date1);
        document.getSpecificCharacterSet(charset1, -1);
        /* get the same values from the dataset of the object to be added */
        OFString name2, date2, charset2;
        dataset.findAndGetOFString(DCM_PatientName, name2);
        dataset.findAndGetOFString(DCM_PatientBirthDate, date2);
        dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, charset2);
        /* compare the names as text, since the character sets might be different */
        /* NB: values that are missing in both are regarded as the same */
        OFBool sameName;
        OFCondition result = DcmSpecificCharacterSet::compareStrings(name1, charset1, name2, charset2, sameName, "^=");
        /* the object is rejected if any error code is returned */
        if (result.good() && (!sameName || (date1 != date2)))
            result = SR_EC_DifferentPatient;
        return result;
    }
};
//! [name and birth date checker]


// simple patient index that maps the Patient ID to a unique identifier
typedef OFMap<OFString, OFString> PatientIndex;


// use the default check first and then search for different IDs in the patient index
class PatientIndexChecker
  : public DSRConsistencyChecker
{

  public:

    PatientIndexChecker(PatientIndex &index)
      : Index(index)
    {
    }

    virtual OFCondition checkPatientIdentity(const DSRDocument &document,
                                             DcmItem &dataset)
    {
        OFCondition result = DSRConsistencyChecker::checkPatientIdentity(document, dataset);
        if (result == SR_EC_DifferentPatient)
        {
            OFString patientID1, patientID2;
            document.getPatientID(patientID1);
            dataset.findAndGetOFString(DCM_PatientID, patientID2);
            if (Index[patientID1] == Index[patientID2])
                result = EC_Normal;
        }
        return result;
    }

  private:

    PatientIndex &Index;
};


OFTEST(dcmsr_replaceConsistencyCheck)
{
    /* make sure data dictionary is loaded */
    DCMDATA_REQUIRE_DICTIONARY();
    DSRDocument doc;
    DcmDataset dataset;
    createPatientDataset(dataset, "", "4711", "Hospital A");
    OFCHECK(doc.readPatientData(dataset).good());
    /* use other attributes for identifying the patient */
    DSRUniqueConsistencyChecker checker(new NameAndBirthDateChecker());
    createPatientDataset(dataset, "", "4712", "Hospital B");
    OFCHECK(checker->checkConsistency(doc, dataset).good());
    createPatientDataset(dataset, "", "4711", "Hospital A", "Doe^Jane");
    OFCHECK(checker->checkConsistency(doc, dataset) == SR_EC_DifferentPatient);
    createPatientDataset(dataset, "", "4711", "Hospital A", "Doe^John", "19800101");
    OFCHECK(checker->checkConsistency(doc, dataset) == SR_EC_DifferentPatient);
    /* use a patient index */
    PatientIndex index;
    index["4711"] = "Patient 1";
    index["4712"] = "Patient 1";
    index["4713"] = "Patient 2";
    checker.reset(new PatientIndexChecker(index));
    createPatientDataset(dataset, "", "4712", "Hospital A");
    OFCHECK(checker->checkConsistency(doc, dataset).good());
    createPatientDataset(dataset, "", "4713", "Hospital A");
    OFCHECK(checker->checkConsistency(doc, dataset) == SR_EC_DifferentPatient);
}
