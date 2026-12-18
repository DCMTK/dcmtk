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
 *    classes: DSRBaseIOD
 *
 */


#ifndef DSRBIOD_H
#define DSRBIOD_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdoc.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Base class for SR IOD classes.
 *  This class cannot be instantiated directly, since its constructor is protected.
 *  A derived class manages an instance of a particular SR IOD (DICOM PS 3.3, Section
 *  A.35), e.g. the "Key Object Selection Document IOD".  This base class provides the
 *  methods of DSRDocument that are applicable to all SR IODs, i.e. for the modules
 *  and attributes they have in common: Patient, Patient Study, General Study, General
 *  Equipment and SOP Common Module, SR Document Series or Key Object Document Series
 *  Module, and the common part of the SR Document General or Key Object Document
 *  Module.  Further methods are provided by the derived classes, e.g. for the content
 *  of the document.
 *
 *  Please note that some of these attributes are defined differently for the various
 *  IODs, e.g. the type of the Current Requested Procedure Evidence Sequence.  The
 *  IOD-specific rules are applied by DSRDocument based on the document type, but they
 *  are only described in the documentation of the derived classes.
 *
 *  The class DSRDocument is inherited as "protected", i.e. its methods that are not
 *  applicable to all SR IODs are not accessible from outside.  If needed, they can be
 *  made accessible by a derived class with a using declaration.
 *
 *  The document tree is only accessible read-only (see getDocumentTree()), since a
 *  derived class might create it from another source, e.g. from the content of a root
 *  template.  Before the document tree is accessed, a derived class can update it by
 *  overriding updateDocumentTree().
 */
class DCMTK_DCMSR_EXPORT DSRBaseIOD
  : protected DSRDocument
{

  public:

    /** destructor
     */
    virtual ~DSRBaseIOD();

    /// @name general
    ///@{

    /** check whether the current internal state is valid.
     *  The document tree is updated first (see updateDocumentTree()), i.e. the same
     *  document is checked that would also be written.  If the update fails, the document
     *  is regarded as invalid.  See DSRDocument::isValid() for details.
     ** @return OFTrue if valid, OFFalse otherwise
     */
    virtual OFBool isValid();

    /** get read-only access to the document tree.
     *  The document tree is updated first (see updateDocumentTree()).  If this fails, the
     *  previous document tree is returned (errors are reported by updateDocumentTree()).
     *  This method is not "const" because of the update.  Please note that most methods
     *  for navigating through the tree are not "const".  For this purpose, a copy of the
     *  document tree can be created, e.g. with the copy constructor of DSRDocumentTree or
     *  with DSRDocument::setTree() of another SR document.
     ** @return const reference to the document tree
     */
    const DSRDocumentTree &getDocumentTree();

    /** get read-only access to the underlying SR document.
     *  This can be used for passing the document to functions that expect an instance of
     *  DSRDocument.  The document tree is updated first (see getDocumentTree()), so this
     *  method is not "const" either.
     ** @return const reference to the SR document
     */
    const DSRDocument &getDocument();

    using DSRDocument::getDocumentType;
    ///@}

    /// @name SOP Common Module and instance-related attributes
    ///@{

    /** get Specific Character Set (0008,0005).
     *  See DSRDocument::getSpecificCharacterSet() for details.
     ** @param  value  reference to variable in which the value should be stored
     *  @param  pos    index of the value to get (0..vm-1), -1 for all components
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition getSpecificCharacterSet(OFString &value,
                                                const signed long pos = 0) const;

    // (no using declaration for getSpecificCharacterSet(), since it would also make the
    // protected variant of the base class public)
    using DSRDocument::getSpecificCharacterSetType;
    using DSRDocument::setSpecificCharacterSet;
    using DSRDocument::setSpecificCharacterSetType;
    using DSRDocument::createNewSOPInstance;
    using DSRDocument::getSOPClassUID;
    using DSRDocument::getSOPInstanceUID;
    using DSRDocument::getInstanceCreationDate;
    using DSRDocument::getInstanceCreationTime;
    using DSRDocument::getInstanceCreatorUID;
    using DSRDocument::getTimezoneOffsetFromUTC;
    using DSRDocument::setTimezoneOffsetFromUTC;
    using DSRDocument::getCodingSchemeIdentification;
    ///@}

    /// @name Patient Module and Patient Study Module
    ///@{
    using DSRDocument::readPatientData;
    using DSRDocument::getPatientName;
    using DSRDocument::setPatientName;
    using DSRDocument::getPatientBirthDate;
    using DSRDocument::setPatientBirthDate;
    using DSRDocument::getPatientSex;
    using DSRDocument::setPatientSex;
    using DSRDocument::getPatientID;
    using DSRDocument::setPatientID;
    using DSRDocument::getIssuerOfPatientID;
    using DSRDocument::setIssuerOfPatientID;
    using DSRDocument::getPatientAge;
    using DSRDocument::setPatientAge;
    using DSRDocument::getPatientSize;
    using DSRDocument::setPatientSize;
    using DSRDocument::getPatientWeight;
    using DSRDocument::setPatientWeight;
    ///@}

    /// @name General Study Module
    ///@{
    using DSRDocument::readStudyData;
    using DSRDocument::createNewStudy;
    using DSRDocument::getStudyInstanceUID;
    using DSRDocument::getStudyDate;
    using DSRDocument::setStudyDate;
    using DSRDocument::getStudyTime;
    using DSRDocument::setStudyTime;
    using DSRDocument::getReferringPhysicianName;
    using DSRDocument::setReferringPhysicianName;
    using DSRDocument::getStudyID;
    using DSRDocument::setStudyID;
    using DSRDocument::getAccessionNumber;
    using DSRDocument::setAccessionNumber;
    using DSRDocument::getStudyDescription;
    using DSRDocument::setStudyDescription;
    ///@}

    /// @name General Equipment Module
    ///@{
    using DSRDocument::getManufacturer;
    using DSRDocument::setManufacturer;
    using DSRDocument::getManufacturerModelName;
    using DSRDocument::setManufacturerModelName;
    using DSRDocument::getDeviceSerialNumber;
    using DSRDocument::setDeviceSerialNumber;
    using DSRDocument::getSoftwareVersions;
    using DSRDocument::setSoftwareVersions;
    ///@}

    /// @name SR Document Series Module or Key Object Document Series Module
    ///@{
    using DSRDocument::createNewSeries;
    using DSRDocument::createNewSeriesInStudy;
    using DSRDocument::getModality;
    using DSRDocument::getSeriesInstanceUID;
    using DSRDocument::getSeriesNumber;
    using DSRDocument::setSeriesNumber;
    using DSRDocument::getSeriesDate;
    using DSRDocument::setSeriesDate;
    using DSRDocument::getSeriesTime;
    using DSRDocument::setSeriesTime;
    using DSRDocument::getProtocolName;
    using DSRDocument::setProtocolName;
    using DSRDocument::getSeriesDescription;
    using DSRDocument::setSeriesDescription;
    ///@}

    /// @name SR Document General Module or Key Object Document Module (common attributes)
    ///@{

    /** check whether the evidence sequences are complete and consistent.
     *  The document tree is updated first (see getDocumentTree()), so this method is not
     *  "const", unlike DSRDocument::checkEvidence().  See there for details on the
     *  parameters and the checks.
     ** @param  missingObjects      optional pointer to a list to which the referenced
     *                              objects are added that are missing in the evidence
     *                              sequence(s)
     *  @param  superfluousObjects  optional pointer to a list to which the objects are
     *                              added that are listed in the evidence sequence(s),
     *                              although they should not
     ** @return status, EC_Normal if the evidence sequences are complete and consistent,
     *          SR_EC_IncompleteEvidence or SR_EC_InconsistentEvidence otherwise
     */
    OFCondition checkEvidence(OFList<DSRCompositeReferenceValue> *missingObjects = NULL,
                              OFList<DSRCompositeReferenceValue> *superfluousObjects = NULL);

    using DSRDocument::getInstanceNumber;
    using DSRDocument::setInstanceNumber;
    using DSRDocument::getContentDate;
    using DSRDocument::setContentDate;
    using DSRDocument::getContentTime;
    using DSRDocument::setContentTime;
    using DSRDocument::getCurrentRequestedProcedureEvidence;
    using DSRDocument::getIdenticalDocuments;
    ///@}



  protected:

    /** constructor.
     *  Creates an empty document of the given type.
     ** @param  documentType  type of the SR document (see DSRTypes::E_DocumentType)
     */
    DSRBaseIOD(const E_DocumentType documentType);

    /** update the document tree.
     *  This method is called before the document tree is accessed, e.g. by
     *  getDocumentTree(), getDocument(), checkEvidence() and isValid().  A derived class
     *  can override it, e.g. for transferring the content of a root template to the
     *  document tree.  Errors should be reported to the logger by the derived class.
     *  This implementation does nothing.
     *  @note Within this class and derived classes, the document tree should be accessed
     *        with DSRDocument::getTree() in order to avoid an unintended update.
     ** @return status, EC_Normal if successful (or if there is nothing to do), an error
     *          code otherwise
     */
    virtual OFCondition updateDocumentTree();


  private:

 // --- declaration of copy constructor and assignment operator ---

    DSRBaseIOD(const DSRBaseIOD &);
    DSRBaseIOD &operator=(const DSRBaseIOD &);
};


#endif
