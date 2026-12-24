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


#ifndef DSRCONCK_H
#define DSRCONCK_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdoc.h"

#include "dcmtk/ofstd/ofmem.h"



// include this file in doxygen documentation

/** @file dsrconck.h
 *  @brief definitions for classes DSRConsistencyChecker and
 *         DSRSingleStudyConsistencyChecker
 */


/*----------------------*
 *  class declarations  *
 *----------------------*/

/** Class for checking the consistency of an SR document and a DICOM dataset.
 *  This is e.g. needed before an object is referenced in an SR document.  The patient
 *  and study data of the document has to be set before, either with the respective
 *  setXXX() methods or from a dataset with DSRDocument::readStudyData().  Neither the
 *  document nor the dataset is changed by the checks.  Since some values of the objects
 *  that have been added are remembered (see registerObject()), an instance of this class
 *  should only be used for a single document.
 *
 *  If the dataset is rejected, the reason is only reported as a warning if it cannot be
 *  derived from the returned status, i.e. for SR_EC_CannotCheckPatientIdentity.
 *  Otherwise, details are only reported as a debug message.
 *
 *  The default checks can be replaced by deriving a class and overriding one or more of
 *  the virtual methods.  Some \ref dcmsr_cmr_examples_consistency "examples" can be
 *  found in the documentation of the \ref dcmsr_cmr "submodule cmr".
 */
class DCMTK_DCMSR_EXPORT DSRConsistencyChecker
{

  public:

    /** default constructor
     */
    DSRConsistencyChecker();

    /** destructor
     */
    virtual ~DSRConsistencyChecker();

    /** clear all values that have been remembered by registerObject().
     *  This is needed before the instance is used for a new document.
     */
    virtual void clear();

    /** remember values of an object that has been added to the document.
     *  These values are used for checking further objects.  By default, this is only the
     *  first available Issuer of Patient ID, since this attribute is optional and might,
     *  therefore, be missing in the document.  This method should not be called for an
     *  object that has been rejected.
     ** @param  dataset  reference to DICOM dataset of the object
     */
    virtual void registerObject(DcmItem &dataset);

    /** perform all checks that are provided by this class.
     *  The methods checkPatientIdentity(), checkPatientData() and checkStudyData() are
     *  called in this order until the first one fails.
     ** @param  document  SR document with the patient and study data to be compared with
     *  @param  dataset   reference to DICOM dataset to be checked
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition checkConsistency(const DSRDocument &document,
                                         DcmItem &dataset);

    /** check whether the dataset belongs to the same patient as the document.
     *  By default, the Patient ID and the Issuer of Patient ID are compared.  If the
     *  Patient ID is only missing in the document, the check fails, since the patient of
     *  the dataset would be unknown in the document.  If it is only missing in the
     *  dataset, a warning is reported.  If the Issuer of Patient ID is missing in the
     *  document, the one remembered by registerObject() is used (if any).  Apart from
     *  that, a missing issuer is not regarded as a difference.
     *  The values are compared as text, i.e. the document and the dataset may use
     *  different character sets (see DcmSpecificCharacterSet::compareStrings()).
     ** @param  document  SR document with the patient data to be compared with
     *  @param  dataset   reference to DICOM dataset to be checked
     ** @return status, EC_Normal if there is no difference, SR_EC_DifferentPatient if at
     *          least one of the values is different, SR_EC_CannotCheckPatientIdentity if
     *          the values cannot be compared, e.g. because of a missing Patient ID in the
     *          document, a missing character set or a wrong VR in the dataset (such as UN)
     */
    virtual OFCondition checkPatientIdentity(const DSRDocument &document,
                                             DcmItem &dataset);

    /** check whether further patient attributes are the same in the document and dataset.
     *  By default, the Patient's Name, Birth Date and Sex are compared.  Differences are
     *  only reported as a warning (without the values).  A missing value is not regarded
     *  as a difference, and neither is a value that cannot be compared.
     ** @param  document  SR document with the patient data to be compared with
     *  @param  dataset   reference to DICOM dataset to be checked
     ** @return status, always EC_Normal by default
     */
    virtual OFCondition checkPatientData(const DSRDocument &document,
                                         DcmItem &dataset);

    /** check whether the study attributes are the same in the document and dataset.
     *  By default, the attributes read by DSRDocument::readStudyData() are compared, but
     *  only if the Study Instance UID is the same.  Differences are reported in the same
     *  way as by checkPatientData().  The format of a time or decimal value is not
     *  relevant, e.g. "1200" and "120000.00" are regarded as the same time.
     *  A dataset of a different study is accepted, since a document may reference objects
     *  of multiple studies.  If this is not desired, the derived class
     *  DSRSingleStudyConsistencyChecker can be used.
     *  @note Study Date and Time are compared as specified, i.e. a different Timezone
     *        Offset From UTC in the document and dataset is not taken into account.
     ** @param  document  SR document with the study data to be compared with
     *  @param  dataset   reference to DICOM dataset to be checked
     ** @return status, always EC_Normal by default
     */
    virtual OFCondition checkStudyData(const DSRDocument &document,
                                       DcmItem &dataset);


  protected:

    /** get name of the document that is used in log messages.
     *  This method can be overridden in order to report e.g. a filename.  The name is
     *  used as is, i.e. any quotation marks have to be included.
     ** @return name of the document ("document" by default)
     */
    virtual OFString getDocumentName() const;

    /** get name of the given dataset that is used in log messages.
     *  This method can be overridden in order to report e.g. a filename.  The name is
     *  used as is, i.e. any quotation marks have to be included.
     ** @param  dataset  reference to DICOM dataset for which the name is requested
     ** @return name of the dataset ("SOP Instance" with its UID by default)
     */
    virtual OFString getDatasetName(DcmItem &dataset) const;


  private:

    /// first Issuer of Patient ID of the objects that have been added (if any)
    OFString IssuerOfPatientID;
    /// Specific Character Set of the object with this Issuer of Patient ID
    OFString IssuerCharacterSet;
    /// name of the object with this Issuer of Patient ID (see getDatasetName())
    OFString IssuerDatasetName;

 // --- declaration of copy constructor and assignment operator ---

    DSRConsistencyChecker(const DSRConsistencyChecker &);
    DSRConsistencyChecker &operator=(const DSRConsistencyChecker &);
};


/** Class for checking the consistency of an SR document and a DICOM dataset, where both
 *  have to belong to the same study.
 *  In contrast to the base class, a dataset of a different study is rejected.  This is
 *  e.g. useful for a Key Object Selection Document, since references to objects of
 *  multiple studies would require identical documents in all of these studies.
 *  The study data of the document has to be set before, e.g. with
 *  DSRDocument::readStudyData().  Otherwise, all datasets are rejected, since a new
 *  document always belongs to a new study.
 */
class DCMTK_DCMSR_EXPORT DSRSingleStudyConsistencyChecker
  : public DSRConsistencyChecker
{

  public:

    /** default constructor
     */
    DSRSingleStudyConsistencyChecker();

    /** destructor
     */
    virtual ~DSRSingleStudyConsistencyChecker();

    /** check whether the dataset belongs to the same study as the document.
     *  If the Study Instance UID is the same, the other study attributes are also compared
     *  (see DSRConsistencyChecker::checkStudyData()).  Otherwise, the check fails.  This
     *  also applies if the Study Instance UID is missing in the dataset.
     ** @param  document  SR document with the study data to be compared with
     *  @param  dataset   reference to DICOM dataset to be checked
     ** @return status, EC_Normal if the study is the same, SR_EC_DifferentStudy otherwise
     */
    virtual OFCondition checkStudyData(const DSRDocument &document,
                                       DcmItem &dataset);

  private:

 // --- declaration of copy constructor and assignment operator ---

    DSRSingleStudyConsistencyChecker(const DSRSingleStudyConsistencyChecker &);
    DSRSingleStudyConsistencyChecker &operator=(const DSRSingleStudyConsistencyChecker &);
};


/*-------------------*
 *  type definition  *
 *-------------------*/

/** Unique pointer to an instance of a consistency checker, e.g.\ of a derived class.
 *  The instance is deleted automatically when it is no longer used.
 */
typedef OFunique_ptr<DSRConsistencyChecker> DSRUniqueConsistencyChecker;


#endif
