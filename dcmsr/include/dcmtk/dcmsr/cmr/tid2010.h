/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class TID2010_KeyObjectSelection
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_TID2010_H
#define CMR_TID2010_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrrtpl.h"
#include "dcmtk/dcmsr/dsrstpl.h"
#include "dcmtk/dcmsr/dsrimgvl.h"
#include "dcmtk/dcmsr/dsrwavvl.h"
#include "dcmtk/dcmsr/dsrcomvl.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/tid1002.h"
#include "dcmtk/dcmsr/cmr/tid1204.h"
#include "dcmtk/dcmsr/cmr/cid7010.h"
#include "dcmtk/dcmsr/cmr/cid7011.h"
#include "dcmtk/dcmsr/cmr/cid7012.h"


// include this file in doxygen documentation

/** @file tid2010.h
 *  @brief definitions for class TID2010_KeyObjectSelection and related error constants
 */


/*------------------------*
 *  constant definitions  *
 *------------------------*/

/** @name specific error conditions for TID 2010 in module dcmsr/cmr
 */
///@{

/// error: there is no key object selection document to add content items to
extern DCMTK_CMR_EXPORT const OFConditionConst CMR_EC_NoKeyObjectSelection;
/// error: the document title does not allow for the content item to be added
extern DCMTK_CMR_EXPORT const OFConditionConst CMR_EC_WrongDocumentTitle;
/// error: the document title is not (yet) supported by this implementation
extern DCMTK_CMR_EXPORT const OFConditionConst CMR_EC_UnsupportedDocumentTitle;
/// normal: an identical object reference already exists, i.e. nothing has been added
extern DCMTK_CMR_EXPORT const OFConditionConst CMR_EC_DuplicateObjectReference;

///@}


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Template:
 *  TID 2010 - Key Object Selection (and included templates 1204, 1002).
 *  All added content items are annotated with a text in the format "TID 2010 - Row [n]".
 *  The content items are always added in the order of the template table (although
 *  the order is non-significant), i.e. Row 1 to 10, independent of the order of the
 *  method calls.  However, the order of the object references (Row 8 to 10) is
 *  retained.
 ** @note Please note that the included template TID 1600 (Row 11) is not yet supported.
 *        Therefore, the document title (131560, DCM, "Manifest with Description"),
 *        which requires this template, is rejected (CMR_EC_UnsupportedDocumentTitle).
 *        Also see the notes on the included template TID 1002 (Observer Context).
 */
class DCMTK_CMR_EXPORT TID2010_KeyObjectSelection
  : public DSRRootTemplate
{

  public:

    /// type used for storing the identifying attributes of a person observer
    typedef TID1002_ObserverContext::PersonObserver PersonObserver;

    /// type used for storing the identifying attributes of a device observer
    typedef TID1002_ObserverContext::DeviceObserver DeviceObserver;

    /** types of referenced objects (used for addObjectReference())
     */
    enum ReferencedObjectType
    {
        /// determine type of referenced object automatically (from SOP Class UID)
        autoDetect,
        /// image object, i.e. add an IMAGE content item (Row 8)
        ImageObject,
        /// waveform object, i.e. add a WAVEFORM content item (Row 9)
        WaveformObject,
        /// any other composite object, i.e. add a COMPOSITE content item (Row 10)
        OtherCompositeObject
    };

    /** (default) constructor.
     *  Also creates an initial, almost empty key object selection document by calling
     *  createNewKeyObjectSelection(), but only if a non-empty and supported 'title' is
     *  passed.  Otherwise, e.g. for the document title (131560, DCM, "Manifest with
     *  Description"), the document remains empty.  In this case, please call
     *  createNewKeyObjectSelection() in order to get the reason for the failure.
     ** @param  title  optional document title to be set (from CID 7010 - Key Object
     *                 Selection Document Title), i.e. the concept name of the root node
     *  @param  check  if enabled, check value for validity before setting it
     */
    TID2010_KeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title = CID7010_KeyObjectSelectionDocumentTitle(),
                               const OFBool check = OFTrue);

    /** clear internal member variables.
     *  Also see notes on the clear() method of the base class.
     */
    virtual void clear();

    /** check whether the current internal state is valid.
     *  That means, check whether the base class is valid, whether hasObjectReferences()
     *  returns true and, if the document title is (113013, DCM, "Best In Set"), whether
     *  the document title modifier from CID 7012 (Row 4) is present.  In addition, each
     *  of the included templates TID 1204 and 1002 should either be empty or valid.
     *  The document title modifier from CID 7011 (Row 3) is optional and, therefore, not
     *  checked.  It can only be set if the document title allows for it (see
     *  setDocumentTitleModifier()).
     ** @return OFTrue if valid, OFFalse otherwise
     */
    virtual OFBool isValid() const;

    /** check whether there are any 'Document Title Modifier' content items (TID 2010 -
     *  Row 2, 3 or 4) in this document.  These content items are optional or conditional,
     *  i.e. might be absent.
     ** @return OFTrue if at least one document title modifier is present, OFFalse
     *          otherwise
     */
    OFBool hasDocumentTitleModifier() const;

    /** check whether there are any 'Procedure Code' content items (TID 2010 - Row 4b)
     *  in this document.  This content item is optional, i.e. might be absent.
     ** @return OFTrue if at least one procedure code is present, OFFalse otherwise
     */
    OFBool hasProcedureCode() const;

    /** check whether there is a 'Key Object Description' content item (TID 2010 -
     *  Row 7) in this document.  This content item is optional, i.e. might be absent.
     ** @return OFTrue if the key object description is present, OFFalse otherwise
     */
    OFBool hasKeyObjectDescription() const;

    /** check whether there is at least one reference to an image, waveform or other
     *  composite object (TID 2010 - Row 8, 9 or 10) in this document.  At least one of
     *  these content items is required.
     ** @return OFTrue if at least one object reference is present, OFFalse otherwise
     */
    OFBool hasObjectReferences() const;

    /** get language of this document as defined by TID 1204 (Language of Content Item
     *  and Descendants).  This included template is optional, i.e. might be empty and,
     *  therefore, does not contribute any content items to the tree.
     ** @return reference to internally managed SR template
     */
    inline TID1204_LanguageOfContentItemAndDescendants &getLanguage() const
    {
        return *OFstatic_cast(TID1204_LanguageOfContentItemAndDescendants *, Language.get());
    }

    /** get document title of this document, i.e.\ the concept name of the root node
     ** @param  titleCode  coded entry that specifies the document title of this document
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition getDocumentTitle(DSRCodedEntryValue &titleCode);

    /** create a new key object selection document.
     *  Clear the document and create the mandatory and other supported content items of
     *  this template, i.e. TID 2010 - Row 1, 5 and 6.  The included templates (Row 5
     *  and 6) are still empty and, therefore, do not contribute any content items to
     *  the tree.  The document title (131560, DCM, "Manifest with Description") is not
     *  yet supported and, therefore, rejected.
     ** @param  title  document title to be set (from CID 7010 - Key Object Selection
     *                 Document Title), i.e. the concept name of the root node
     *  @param  check  if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition createNewKeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                            const OFBool check = OFTrue);

    /** add a document title modifier without any value set constraint (TID 2010 -
     *  Row 2).  This method can be called repeatedly, i.e. any number of these
     *  content items can be added.
     ** @param  modifier  coded entry that further specifies the document title
     *  @param  check     if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addDocumentTitleModifier(const DSRCodedEntryValue &modifier,
                                         const OFBool check = OFTrue);

    /** set the document title modifier for a document about images that are rejected
     *  for quality reasons or have quality issues (TID 2010 - Row 3).  This is only
     *  possible if the document title is (113001, DCM, "Rejected for Quality Reasons")
     *  or (113010, DCM, "Quality Issue").  If the content item already exists, its value
     *  is replaced.
     ** @param  modifier  coded entry that specifies the reason for rejection (from
     *                    CID 7011 - Rejected for Quality Reason)
     *  @param  check     if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setDocumentTitleModifier(const CID7011_RejectedForQualityReason &modifier,
                                         const OFBool check = OFTrue);

    /** set the document title modifier for a "Best In Set" document (TID 2010 - Row 4).
     *  This is only possible if the document title is (113013, DCM, "Best In Set").
     *  If the content item already exists, its value is replaced.
     ** @param  modifier  coded entry that specifies the set the selected objects are the
     *                    best of (from CID 7012 - Best in Set)
     *  @param  check     if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setDocumentTitleModifier(const CID7012_BestInSet &modifier,
                                         const OFBool check = OFTrue);

    /** add a procedure code (scheduled and/or performed) associated with the referenced
     *  objects (TID 2010 - Row 4b).  This method can be called repeatedly, i.e. any
     *  number of these content items can be added.
     ** @param  procedureCode  coded entry that specifies the procedure
     *  @param  check          if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addProcedureCode(const DSRCodedEntryValue &procedureCode,
                                 const OFBool check = OFTrue);

    /** set language of this document as defined by TID 1204 (Language of Content Item
     *  and Descendants), i.e.\ TID 2010 - Row 5.
     *  The optional country of language (TID 1204 - Row 2) is not supported, since a
     *  CODE content item cannot have a concept modifier in a Key Object Selection
     *  Document (see DICOM PS3.3 Table A.35.4-2).  Instead, a language code that
     *  includes the country can be used (e.g. "en-US").
     ** @param  language  language of the document, being a language that is primarily
     *                    used for human communication (from CID 5000 - Language)
     *  @param  check     if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setLanguage(const CID5000_Language &language,
                            const OFBool check = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being
     *  "Person", i.e.\ TID 2010 - Row 6.  This also includes the content items from
     *  TID 1003 (Person Observer Identifying Attributes).  Each observer is described by
     *  a separate instance of TID 1002, i.e. a previously added observer is never
     *  replaced.  The order of the calls of addPersonObserver() and addDeviceObserver()
     *  is retained.
     ** @param  observer  identifying attributes of the person observer, i.e. of the
     *                    human observer that created the key object selection
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addPersonObserver(const PersonObserver &observer,
                                  const OFBool check = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being
     *  "Device", i.e.\ TID 2010 - Row 6.  This also includes the content items from
     *  TID 1004 (Device Observer Identifying Attributes).  Each observer is described by
     *  a separate instance of TID 1002, i.e. a previously added observer is never
     *  replaced.  The order of the calls of addPersonObserver() and addDeviceObserver()
     *  is retained.
     ** @param  observer  identifying attributes of the device observer, i.e. of the
     *                    automated device that created the key object selection
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addDeviceObserver(const DeviceObserver &observer,
                                  const OFBool check = OFTrue);

    /** set the description of the selected objects (TID 2010 - Row 7).
     *  If the content item already exists, its value is replaced.
     ** @param  description  free form text that describes the selected objects
     *                       (VR=UT, mandatory)
     *  @param  check        if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setKeyObjectDescription(const OFString &description,
                                        const OFBool check = OFTrue);

    /** add a reference to an image object (TID 2010 - Row 8).
     *  The content item is added after the last object reference (if any), so the order
     *  of the calls of addXXXReference() is retained.  A concept name is not set, since
     *  the DICOM standard states: "Purpose of reference shall not be present."
     *  If an identical reference exists (see DSRImageReferenceValue::isEqual()), nothing
     *  is added and CMR_EC_DuplicateObjectReference is returned, which is regarded as
     *  successful (i.e. OFCondition::good() returns true).
     ** @param  imageRef  reference to the image object to be added
     *  @param  check     if enabled, check value for validity before setting it.
     *                    This includes a check of the SOP Class UID (see
     *                    DSRImageReferenceValue::checkSOPClassUID()).
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addImageReference(const DSRImageReferenceValue &imageRef,
                                  const OFBool check = OFTrue);

    /** add a reference to a waveform object (TID 2010 - Row 9).
     *  The content item is added after the last object reference (if any), so the order
     *  of the calls of addXXXReference() is retained.  A concept name is not set, since
     *  the DICOM standard states: "Purpose of reference shall not be present."
     *  If an identical reference exists (see DSRWaveformReferenceValue::isEqual()),
     *  nothing is added and CMR_EC_DuplicateObjectReference is returned, which is
     *  regarded as successful (i.e. OFCondition::good() returns true).
     ** @param  waveformRef  reference to the waveform object to be added
     *  @param  check        if enabled, check value for validity before setting it.
     *                       This includes a check of the SOP Class UID (see
     *                       DSRWaveformReferenceValue::checkSOPClassUID()).
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addWaveformReference(const DSRWaveformReferenceValue &waveformRef,
                                     const OFBool check = OFTrue);

    /** add a reference to a composite object (TID 2010 - Row 10).
     *  The content item is added after the last object reference (if any), so the order
     *  of the calls of addXXXReference() is retained.  A concept name is not set, since
     *  the DICOM standard states: "Purpose of reference shall not be present."
     *  If an identical reference exists (see DSRCompositeReferenceValue::isEqual()),
     *  nothing is added and CMR_EC_DuplicateObjectReference is returned, which is
     *  regarded as successful (i.e. OFCondition::good() returns true).
     ** @param  compositeRef  reference to the composite object to be added
     *  @param  check         if enabled, check value for validity before setting it.
     *                        Please note that only the syntax of the UIDs is checked.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addCompositeReference(const DSRCompositeReferenceValue &compositeRef,
                                      const OFBool check = OFTrue);

    /** add a reference to an image, waveform or other composite object (TID 2010 -
     *  Row 8, 9 or 10).
     *  The SOP Class UID and SOP Instance UID are copied from the given dataset, i.e.
     *  the entire object is referenced (no frames, segments or channels).  By default,
     *  the type of the object is determined from the IOD type of the SOP Class (see
     *  dcmGetPropertiesOfUID()), i.e. IMAGE for an image, WAVEFORM for a waveform, and
     *  COMPOSITE for any other or unknown SOP Class.  IMAGE and WAVEFORM are only used
     *  for SOP Classes that are defined in the DICOM standard (excluding draft ones),
     *  so the automatically determined type always passes the checks of
     *  DSRImageReferenceValue and DSRWaveformReferenceValue.  For SOP Classes that are
     *  not known to DCMTK (e.g. private or new ones), the type can also be specified.
     *  Otherwise, this method works like addImageReference(), addWaveformReference()
     *  and addCompositeReference(), e.g. regarding an identical reference that already
     *  exists (CMR_EC_DuplicateObjectReference).  Please note that only content items of
     *  the same value type are compared, i.e. a reference to the same object with a
     *  different value type (e.g. COMPOSITE instead of IMAGE) is still added.
     ** @param  dataset     reference to DICOM dataset of the object to be added
     *  @param  objectType  type of the object to be added.  By default, it is
     *                      determined from the SOP Class UID.
     *  @param  check       if enabled, check values for validity before setting them.
     *                      Please note that the check for an image or waveform object
     *                      fails for a SOP Class that is unknown to DCMTK.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addObjectReference(DcmItem &dataset,
                                   const ReferencedObjectType objectType = autoDetect,
                                   const OFBool check = OFTrue);

    /** add a reference to an image, waveform or other composite object (TID 2010 -
     *  Row 8, 9 or 10).
     *  This method works like the previous one, but the SOP Class UID and SOP Instance
     *  UID are not read from a dataset.
     ** @param  objectRef   reference to the object to be added
     *  @param  objectType  type of the object to be added.  By default, it is
     *                      determined from the SOP Class UID.
     *  @param  check       if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addObjectReference(const DSRCompositeReferenceValue &objectRef,
                                   const ReferencedObjectType objectType = autoDetect,
                                   const OFBool check = OFTrue);


  protected:

    /** create the mandatory and other supported content items of this template,
     *  i.e.\ TID 2010 - Row 1, 5 and 6.  The tree has to be empty, otherwise
     *  SR_EC_InvalidTemplateStructure is returned.
     ** @param  title  coded entry that specifies the document title to be set
     *  @param  check  if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition createKeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                         const OFBool check);

    /** add a new instance of TID 1002 (Observer Context) as an included template to
     *  this template (TID 2010 - Row 6), but only if the current instance is not empty,
     *  i.e.\ already describes an observer.  The new instance is added after the last
     *  one and becomes the current instance.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addObserverContext();

    /** add a content item after the last existing content item of the preceding rows,
     *  i.e.\ in the order of the template table.  If there is no such content item, the
     *  new one is added as the first child of the root node.
     ** @param  lastPos           index of the node list entry for the row of the new
     *                            content item (or the last of a group of rows)
     *  @param  relationshipType  relationship type of the content item to be added
     *  @param  valueType         value type of the content item to be added
     *  @param  conceptName       concept name of the content item to be added (might be
     *                            empty)
     *  @param  check             if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addContentItemInTableOrder(const size_t lastPos,
                                           const E_RelationshipType relationshipType,
                                           const E_ValueType valueType,
                                           const DSRCodedEntryValue &conceptName,
                                           const OFBool check);


  private:

    // shared pointer to included template "Language of Content Item and Descendants" (TID 1204)
    DSRSharedSubTemplate Language;
    // shared pointer to included template "Observer Context" (TID 1002), current instance
    DSRSharedSubTemplate ObserverContext;

 // --- declaration of copy constructor and assignment operator

    TID2010_KeyObjectSelection(const TID2010_KeyObjectSelection &);
    TID2010_KeyObjectSelection &operator=(const TID2010_KeyObjectSelection &);
};


/*--------------------*
 *  type definitions  *
 *--------------------*/

// define short names for the SR template classes
typedef TID2010_KeyObjectSelection CMR_TID2010;


#endif
