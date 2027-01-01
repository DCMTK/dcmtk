/*
 *
 *  Copyright (C) 2026-2027, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class DSRKeyObjectSelectionDocumentIOD
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_IODKOS_H
#define CMR_IODKOS_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrbiod.h"
#include "dcmtk/dcmsr/dsrconck.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/ioddef.h"
#include "dcmtk/dcmsr/cmr/tid2010.h"


// include this file in doxygen documentation

/** @file iodkos.h
 *  @brief definitions for class DSRKeyObjectSelectionDocumentIOD
 */


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class managing a Key Object Selection Document (KOS), i.e. an instance of the
 *  "Key Object Selection Document IOD" (DICOM PS 3.3, Section A.35.4).
 *  The content of the document is based on the root template TID 2010 (Key Object
 *  Selection), which is managed by an instance of class TID2010_KeyObjectSelection.
 *  This class is part of the submodule "cmr", because it requires the template and
 *  context group classes from there.  In contrast to class DSRDocument, it only
 *  provides methods that are applicable to this IOD (see base class DSRBaseIOD).
 *
 *  <b>Template content vs. document tree:</b>
 *  The content of a new document is created with the methods of this class, e.g.
 *  createNewDocument() and addObjectReference(), or with the methods of the template
 *  class, which is accessible with getTemplateContent().  The template content is
 *  transferred automatically to the document tree when needed, e.g. before the document
 *  is written or the document tree is accessed (see isSynchronized()).  The document tree
 *  contains the expanded content items of all included templates and is only accessible
 *  read-only (see getDocumentTree()).  After reading a document, the template content is
 *  empty (reading the template structure from an existing document is not yet supported),
 *  i.e. the content is only accessible via the document tree.  In order to modify the
 *  document tree directly, e.g. for adding content items that are not supported by the
 *  template class, it can be copied to an instance of class DSRDocument:
 *  \code
 *  DSRDocument doc;
 *  doc.setTree(kos.getDocumentTree());
 *  \endcode
 *  Please note that the other attributes, e.g. for patient, study and series as well as
 *  the Current Requested Procedure Evidence Sequence, are not copied this way.
 *
 *  <b>Evidence:</b>
 *  All composite objects referenced in the content of the document have to be listed in
 *  the Current Requested Procedure Evidence Sequence (and no other ones).  This is done
 *  automatically by addObjectReference(), but not by the methods of the template class,
 *  which do not know the Study and Series Instance UID of the referenced objects.
 *  write() checks the evidence and fails if it is incomplete or inconsistent (see
 *  checkEvidence()).
 *
 *  <b>Consistency checks:</b>
 *  All referenced objects have to belong to the patient of the document.  This is checked
 *  by addObjectReference(), so the patient and study data has to be set before, either
 *  with readStudyData() or with the respective setXXX() methods.  Otherwise, an object
 *  with a Patient ID is rejected.  Also, a warning is reported if other patient or study
 *  attributes are different.  These checks can be replaced or disabled (see
 *  setConsistencyChecker() and disableConsistencyChecker()).
 *  The referenced objects may belong to different studies.  However, in this case, the
 *  Identical Documents Sequence has to be filled (see getIdenticalDocuments()), since the
 *  document has to be duplicated for each of these studies.  Otherwise, write() fails.
 *
 *  Example (most error handling code has been omitted for better readability, also
 *  see this \ref dcmsr_kos_create "example" in the documentation of the
 *  \ref dcmsr_cmr "submodule cmr"):
 *  \code
 *  DSRKeyObjectSelectionDocumentIOD kos;
 *  kos.createNewDocument(CID7010_KeyObjectSelectionDocumentTitle::OfInterest);
 *  kos.readStudyData(imageDataset);   // patient and study of the referenced image
 *  kos.addObjectReference(imageDataset);
 *  kos.getTemplateContent().setKeyObjectDescription("Some description");
 *  kos.write(dataset);
 *  \endcode
 */
class DCMTK_CMR_EXPORT DSRKeyObjectSelectionDocumentIOD
  : public DSRBaseIOD
{

  public:

    /** default constructor.
     *  Creates an empty Key Object Selection Document.  Afterwards, either a new document
     *  can be created with createNewDocument() or an existing one can be read with read()
     *  or readXML().
     */
    DSRKeyObjectSelectionDocumentIOD();

    /** destructor
     */
    virtual ~DSRKeyObjectSelectionDocumentIOD();

    /** clear the document and the template content
     */
    virtual void clear();

    /** check whether the current internal state is valid.
     *  The template content is transferred to the document tree first (if needed), and
     *  the document is checked (see DSRBaseIOD::isValid()).  If the template content is
     *  not empty (see hasTemplateContent()), it is also checked, since the document tree
     *  does not cover the constraints of the template (see
     *  TID2010_KeyObjectSelection::isValid()).
     ** @return OFTrue if valid, OFFalse otherwise
     */
    virtual OFBool isValid();

    /** check whether the template content and the document tree are synchronized.
     *  This is the case if the template content has been transferred to the document tree
     *  and has not been modified (or accessed) since then.  Please note that the transfer
     *  happens automatically when needed, e.g. when accessing or writing the document
     *  tree.  After reading a document, the template content is empty, i.e. the template
     *  content and the document tree are not synchronized.
     ** @return OFTrue if synchronized, OFFalse otherwise
     */
    OFBool isSynchronized() const;

    /** check whether the template content (TID 2010) is not empty.
     *  This is the case after a new document has been created (see createNewDocument()),
     *  but not after a document has been read (see read()).  In contrast to
     *  getTemplateContent(), this method does not regard the template content as
     *  modified.
     ** @return OFTrue if the template content is not empty, OFFalse otherwise
     */
    OFBool hasTemplateContent() const;

    // --- document management ---

    /** create a new document with the given title.
     *  The current document is cleared and a new SOP Instance is created (see
     *  DSRDocument::createNewDocument()).  Also, the template content is cleared and
     *  the root CONTAINER with the given title is created (TID 2010 - Row 1).  The
     *  patient and study data can be set afterwards, e.g. with readStudyData() and
     *  createNewSeriesInStudy().
     ** @param  title  document title (from CID 7010 - Key Object Selection Document
     *                 Title), i.e. the concept name of the root node
     *  @param  check  if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition createNewDocument(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                          const OFBool check = OFTrue);

    /** read Key Object Selection Document from DICOM dataset.
     *  The document type has to be "Key Object Selection Document", otherwise an error is
     *  returned (SR_IOD_EC_WrongDocumentType, the type of the document is reported to the
     *  logger).  In this case, the document is cleared.  The template content is cleared
     *  in any case, i.e. the content is only accessible via the document tree.  A warning
     *  is reported if the document title is not contained in CID 7010 (Key Object
     *  Selection Document Title).  See DSRDocument::read() for details on the parameters.
     ** @param  dataset  reference to DICOM dataset from which the document is read
     *  @param  flags    optional flag used to customize the reading process (see
     *                   DSRTypes::RF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition read(DcmItem &dataset,
                             const size_t flags = 0);

    /** read Key Object Selection Document from XML file.
     *  Same restrictions as for read().  See DSRDocument::readXML() for details.
     ** @param  filename  name of the XML file from which the document is read
     *  @param  flags     optional flag used to customize the reading process (see
     *                    DSRTypes::XF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition readXML(const OFString &filename,
                                const size_t flags = 0);

    /** write Key Object Selection Document to DICOM dataset.
     *  The template content is transferred to the document tree first (if needed).  Then,
     *  the evidence is checked (see checkEvidence()), i.e. the document is only written
     *  if all referenced objects (and no others) are listed in the Current Requested
     *  Procedure Evidence Sequence.  See DSRDocument::write() for details on the
     *  parameters.
     ** @param  dataset      reference to DICOM dataset to which the document is written
     *  @param  markedItems  optional stack where pointers to all 'marked' content items
     *                       (DICOM datasets/items) are added to
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition write(DcmItem &dataset,
                              DcmStack *markedItems = NULL);

    /** write Key Object Selection Document in XML format.
     *  The template content is transferred to the document tree first (if needed).  Since
     *  the document tree contains the expanded content items of all included templates,
     *  the flags for included template nodes have no effect (e.g.
     *  DSRTypes::XF_addCommentsForIncludedTemplate).  See DSRDocument::writeXML() for
     *  details.
     ** @param  stream  output stream to which the XML document is written
     *  @param  flags   optional flag used to customize the output (see DSRTypes::XF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition writeXML(STD_NAMESPACE ostream &stream,
                                 const size_t flags = 0);

    /** print current document to specified output stream.
     *  The template content is transferred to the document tree first (if needed).  Since
     *  the document tree contains the expanded content items of all included templates,
     *  the flags for included template nodes have no effect (e.g.
     *  DSRTypes::PF_hideIncludedTemplateNodes).  See DSRDocument::print() for details.
     ** @param  stream  output stream
     *  @param  flags   optional flag used to customize the output (see DSRTypes::PF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition print(STD_NAMESPACE ostream &stream,
                              const size_t flags = 0);

    /** render current document in HTML/XHTML format.
     *  The template content is transferred to the document tree first (if needed).
     *  See DSRDocument::renderHTML() for details.
     ** @param  stream      output stream to which the HTML/XHTML document is written
     *  @param  flags       optional flag used to customize the output (see
     *                      DSRTypes::HF_xxx)
     *  @param  styleSheet  optional filename/URL of a Cascading Style Sheet (CSS)
     *  @param  urlPrefix   optional URL prefix for referenced objects
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition renderHTML(STD_NAMESPACE ostream &stream,
                                   const size_t flags = 0,
                                   const char *styleSheet = NULL,
                                   const char *urlPrefix = NULL);

    // --- content ---

    /** add a reference to an image, waveform or other composite object.
     *  The reference is added to the template content (TID 2010 - Row 8, 9 or 10,
     *  see TID2010_KeyObjectSelection::addObjectReference()) and, with the Study,
     *  Series, SOP Class and SOP Instance UID from the given dataset, to the Current
     *  Requested Procedure Evidence Sequence.  Before that, the consistency of the
     *  dataset and this document is checked (see setConsistencyChecker()).  Nothing is
     *  added if one of the steps fails, e.g. if the object belongs to a different
     *  patient, if it is already referenced in a different series or if one of its UIDs
     *  cannot be used because of its VR (see DSRSOPInstanceReferenceList::addItem() for
     *  details).  If an identical reference already exists in the template content,
     *  CMR_EC_DuplicateObjectReference is returned, which is regarded as successful
     *  (i.e. OFCondition::good() returns true).
     ** @param  dataset     reference to DICOM dataset of the object to be added
     *  @param  objectType  type of the object to be added (default: determined
     *                      automatically from the SOP Class UID)
     *  @param  check       if enabled, check values for validity before adding them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition addObjectReference(DcmItem &dataset,
                                           const TID2010_KeyObjectSelection::ReferencedObjectType objectType = TID2010_KeyObjectSelection::autoDetect,
                                           const OFBool check = OFTrue);

    /** set the checker that is used by addObjectReference().
     *  By default, an instance of DSRConsistencyChecker is used.  It can be replaced by
     *  an instance of a derived class, e.g. DSRSingleStudyConsistencyChecker if only
     *  objects of a single study should be accepted, or a user-defined class if the
     *  patient should be identified by other attributes.  This setting is not changed by
     *  clear(), i.e. it is sufficient to call this method once.  It should be called
     *  before the first object is added, since a new checker does not know the objects
     *  that have already been added (see DSRConsistencyChecker::registerObject()).
     *
     *  This class takes over the ownership of the checker, i.e. the caller cannot access
     *  it afterwards.  In order to get any results from the checker, e.g. the number of
     *  rejected objects, a reference to a variable of the caller can be passed to the
     *  constructor of the derived class (see this \ref dcmsr_kos_consistency_count
     *  "example").  This variable has to exist as long as the checker is used.  OFmove()
     *  is needed if the pointer is stored in a variable (as in this example), but not if
     *  it is created directly in the method call.
     ** @param  checker  unique pointer to the checker to be used.  An empty pointer has
     *                   the same effect as disableConsistencyChecker().
     */
    void setConsistencyChecker(DSRUniqueConsistencyChecker checker);

    /** restore the default checker, i.e.\ an instance of DSRConsistencyChecker.
     *  This replaces a checker that has been set with setConsistencyChecker(), and also
     *  enables the checks again after calling disableConsistencyChecker().
     */
    void restoreDefaultConsistencyChecker();

    /** disable the checker, i.e.\ addObjectReference() does not check the consistency.
     *  This setting is not changed by clear().  The checks can be enabled again with
     *  restoreDefaultConsistencyChecker() or setConsistencyChecker().
     */
    void disableConsistencyChecker();

    /** get access to the template content (TID 2010).
     *  This allows for using all methods of the template class, e.g. for setting the
     *  key object description or adding an observer.  Since any modification is
     *  possible this way, the template content is regarded as modified, even if it is
     *  only read (see isSynchronized()).  Please note that references to objects
     *  added this way have to be added to the evidence manually (see
     *  addObjectReference()).
     ** @return reference to the template content
     */
    TID2010_KeyObjectSelection &getTemplateContent();

    // further methods, e.g. for patient and study data, see base class DSRBaseIOD


  protected:

    /** transfer the template content (TID 2010) to the document tree.
     *  This is only done if the template content has been modified (see
     *  getTemplateContent()) and is not empty (see hasTemplateContent()), e.g. not after
     *  a document has been read.  The method is called automatically when needed, e.g.
     *  before the document is written or the document tree is accessed (see
     *  DSRBaseIOD::updateDocumentTree()).
     ** @return status, EC_Normal if successful (or if there is nothing to do), an error
     *          code otherwise
     */
    virtual OFCondition updateDocumentTree();

    /** check the given document title, i.e. the concept name of the root node.
     *  The document title should be contained in CID 7010 (Key Object Selection
     *  Document Title).  Since this context group is extensible, other codes are not
     *  regarded as invalid but as unsupported.
     ** @param  documentTitle   document title to be checked
     *  @param  reportWarnings  if enabled, report a warning message on each deviation
     *                          from an expected value to the logger
     ** @return status, EC_Normal if contained in CID 7010,
     *          SR_EC_UnsupportedRootConceptName otherwise
     */
    virtual OFCondition checkDocumentTitle(const DSRCodedEntryValue &documentTitle,
                                           const OFBool reportWarnings = OFFalse) const;


  private:

    /// not applicable to this IOD, use createNewDocument() with a title instead
    /// (declared here in order to avoid that the base class methods are hidden)
    using DSRDocument::createNewDocument;

    /** check the document title of the document tree, i.e.\ the concept name of the
     *  root node, and report a warning if it is not contained in CID 7010 (see
     *  checkDocumentTitle())
     */
    void checkDocumentTitleOfDocumentTree();

    /// status of the template content (in relation to the document tree)
    enum ContentStatus
    {
        /// no template content, e.g. after reading a document
        empty,
        /// template content has been modified (or accessed) since the last transfer
        modified,
        /// template content and document tree are synchronized
        synchronized
    };

    /// content of the document based on template TID 2010 (Key Object Selection)
    TID2010_KeyObjectSelection TemplateContent;
    /// status of the template content
    ContentStatus TemplateContentStatus;
    /// checker used when adding an object reference (might be empty)
    DSRUniqueConsistencyChecker ConsistencyChecker;

 // --- declaration of copy constructor and assignment operator ---

    DSRKeyObjectSelectionDocumentIOD(const DSRKeyObjectSelectionDocumentIOD &);
    DSRKeyObjectSelectionDocumentIOD &operator=(const DSRKeyObjectSelectionDocumentIOD &);
};


#endif
