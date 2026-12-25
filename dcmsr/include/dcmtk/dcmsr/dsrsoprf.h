/*
 *
 *  Copyright (C) 2002-2026, OFFIS e.V.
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
 *    classes: DSRSOPInstanceReferenceList
 *             - InstanceStruct, SeriesStruct, StudyStruct
 *
 */


#ifndef DSRSOPRF_H
#define DSRSOPRF_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrtypes.h"
#include "dcmtk/dcmsr/dsrcodvl.h"
#include "dcmtk/dcmsr/dsrcomvl.h"

#include <map>   /* for std::multimap */


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class for SOP Instance reference lists
 */
class DCMTK_DCMSR_EXPORT DSRSOPInstanceReferenceList
  : public DSRTypes
{

  public:

    /** @name addItem() flags
     *  @anchor AF_xxx
     *  These flags can be combined and passed to the addItem() methods.
     *  The "shortcut" flags can be used for common combinations.
     */
    ///@{

    /// accept a SOP Instance that is already referenced in another series (with warning)
    static const size_t AF_acceptInstanceInDifferentSeries;

    /// accept a series that is already referenced in another study (with warning)
    static const size_t AF_acceptSeriesInDifferentStudy;

    /// shortcut: accept all kinds of duplicate references (with warning)
    static const size_t AF_acceptDuplicates;

    ///@}

    /** constructor
     ** @param  sequence  DICOM tag specifying the attribute (sequence) of the reference list
     */
    DSRSOPInstanceReferenceList(const DcmTagKey &sequence);

    /** destructor
     */
    ~DSRSOPInstanceReferenceList();

    /** clear list of references
     */
    void clear();

    /** check whether list of references is empty
     ** @return OFTrue if list is empty, OFFalse otherwise
     */
    OFBool isEmpty() const;

    /** get number of studies stored in the list of references.
     *  Only studies with at least one instance are counted.
     ** @return number of studies
     */
    size_t getNumberOfStudies() const;

    /** get number of instance stored in the list of references
     ** @return number of instances
     */
    size_t getNumberOfInstances() const;

    /** collect all instances stored in the list of references.
     *  For each instance, the SOP Class UID and SOP Instance UID are added to the given
     *  list.  In contrast to the methods gotoFirstItem() and gotoNextItem(), the current
     *  item (cursor) is not changed.
     ** @param  instanceList  list to which the instances are added.  Existing entries
     *                        are not removed.
     ** @return number of instances added to the list
     */
    size_t collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const;

    /** read list of referenced SOP Instances.
     *  The hierarchical structure is automatically reorganized in a way that each study,
     *  each series (within a study) and each instance (within a series) only exist once,
     *  i.e. the structure might look different when written back to a dataset.  However,
     *  the content is identical and this way of storing information saves storage space.
     *  By default, reading is aborted if a SOP Instance is referenced in more than one
     *  series (SR_EC_SOPInstanceInDifferentSeries) or if a series is referenced in more
     *  than one study (SR_EC_SeriesInDifferentStudy).  These duplicate references can be
     *  skipped or accepted by means of the 'flags' (see RF_skipDuplicateReferences and
     *  RF_acceptDuplicateReferences).  A series without any (complete) reference to a SOP
     *  Instance is ignored, i.e. it is not regarded as a duplicate.
     ** @param  dataset  DICOM dataset from which the data should be read
     *  @param  type     type of the sequence attribute to be checked for, e.g. "1" or "1C"
     *                   (see DSRTypes::checkElementValue() for details)
     *  @param  flags    flag used to customize the reading process (see DSRTypes::RF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition read(DcmItem &dataset,
                     const OFString &type,
                     const size_t flags);

    /** write list of referenced SOP Instances.
     *  Does nothing if list is empty.
     ** @param  dataset  DICOM dataset to which the data should be written
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition write(DcmItem &dataset) const;

    /** read list of references from XML document.
     *  The hierarchical structure is automatically reorganized in a way that each study,
     *  each series (within a study) and each instance (within a series) only exist once,
     *  i.e. the structure might look different when written back to a dataset.  However,
     *  the content is identical and this way of storing information saves storage space.
     *  Duplicate references are handled in the same way as when reading from a dataset
     *  (see XF_skipDuplicateReferences and XF_acceptDuplicateReferences).
     ** @param  doc     document containing the XML file content
     *  @param  cursor  cursor pointing to the starting node
     *  @param  flags   flag used to customize the reading process (see DSRTypes::XF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition readXML(const DSRXMLDocument &doc,
                        DSRXMLCursor cursor,
                        const size_t flags);

    /** write current list of references in XML format
     ** @param  stream  output stream to which the XML data is written
     *  @param  flags   flag used to customize the output (see DSRTypes::XF_xxx)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition writeXML(STD_NAMESPACE ostream &stream,
                         const size_t flags) const;

    /** set Specific Character Set, which is used for checking the affected element values.
     *  Please note that this method does not return an error if the given 'value' is not
     *  defined by the DICOM standard or not supported by this implementation.
     ** @param  value  value to be set (single or multiple values) or "" for no value
     *  @param  check  check 'value' for conformance with VR (CS) and VM (1-n) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setSpecificCharacterSet(const OFString &value,
                                        const OFBool check = OFTrue);

    /** add the specified item to the list of references.
     *  Before adding the item, the given UID values are usually checked.  If one of the
     *  values is invalid, nothing is done but an error is returned.  If successful, the
     *  item is inserted into the hierarchical structure of studies, series and instances,
     *  if not already contained in the list. In any case, the specified item is selected
     *  as the current one.  If the SOP Instance is already contained in the list (with the
     *  same SOP Class), SR_EC_SOPInstanceAlreadyReferenced is returned, which is regarded
     *  as successful (i.e. OFCondition::good() returns true).
     *  By default, a SOP Instance that is already referenced in a different series is
     *  rejected (SR_EC_SOPInstanceInDifferentSeries), as well as a series that is already
     *  referenced in a different study (SR_EC_SeriesInDifferentStudy).  In both cases,
     *  nothing is added to the list.  These duplicate references can be accepted by means
     *  of the 'flags' (see \ref AF_xxx).  Please note that a series that is referenced in
     *  more than one study usually also contains SOP Instances that are referenced in
     *  more than one series, so AF_acceptDuplicates is needed to accept such a series.
     ** @param  studyUID     Study Instance UID of the entry to be added
     *  @param  seriesUID    Series Instance UID of the entry to be added
     *  @param  sopClassUID  SOP Class UID of the entry to be added
     *  @param  instanceUID  SOP Instance UID of the entry to be added
     *  @param  check        if enabled, check values for validity before adding them.
     *                       See checkSOPInstance() method for details.  Empty values are
     *                       never accepted.
     *  @param  flags        optional flag for accepting duplicate references
     *                       (see \ref AF_xxx)
     ** @return status, EC_Normal if successful (SR_EC_SOPInstanceAlreadyReferenced if the
     *          SOP Instance is already contained in the list), an error code otherwise
     */
    OFCondition addItem(const OFString &studyUID,
                        const OFString &seriesUID,
                        const OFString &sopClassUID,
                        const OFString &instanceUID,
                        const OFBool check = OFTrue,
                        const size_t flags = 0);

    /** add item from specified DICOM dataset to the list of references.
     *  Internally, an item representing the given dataset is inserted into the hierarchical
     *  structure of studies, series and instances, if not already contained in the list.
     *  In any case, the specified item is selected as the current one.  See addItem()
     *  above for details on the returned status.  A UID that cannot be used because of
     *  its VR (e.g. UN) is regarded as empty, see DSRTypes::getStringValueFromDataset().
     ** @param  dataset  reference to DICOM dataset from which the relevant UIDs are retrieved
     *  @param  check    if enabled, check values for validity before adding them.  See
     *                   checkSOPInstance() method for details.  An empty value is never
     *                   accepted.
     *  @param  flags    optional flag for accepting duplicate references
     *                   (see \ref AF_xxx)
     ** @return status, EC_Normal if successful (SR_EC_SOPInstanceAlreadyReferenced if the
     *          SOP Instance is already contained in the list), an error code otherwise
     */
    OFCondition addItem(DcmItem &dataset,
                        const OFBool check = OFTrue,
                        const size_t flags = 0);

    /** remove the current item from the list of referenced SOP Instances.
     *  After successful removal the cursor is set to the next valid position.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition removeItem();

    /** remove the specified item from the list of references.
     *  After successful removal the cursor is set to the next valid position.
     ** @param  sopClassUID  SOP Class UID of the item to be removed
     *  @param  instanceUID  SOP Instance UID of the item to be removed
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition removeItem(const OFString &sopClassUID,
                           const OFString &instanceUID);

    /** remove the specified item from the list of references.
     *  After successful removal the cursor is set to the next valid position.
     ** @param  studyUID     Study Instance UID of the item to be removed
     *  @param  seriesUID    Series Instance UID of the item to be removed
     *  @param  instanceUID  SOP Instance UID of the item to be removed
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition removeItem(const OFString &studyUID,
                           const OFString &seriesUID,
                           const OFString &instanceUID);

    /** check whether the specified item is stored in the list of references.
     *  In contrast to the method gotoItem(), the current item (cursor) is not changed.
     ** @param  sopClassUID  SOP Class UID of the item to be checked
     *  @param  instanceUID  SOP Instance UID of the item to be checked
     ** @return OFTrue if an item with the given SOP Class UID and SOP Instance UID is
     *          stored in the list, OFFalse otherwise (also if any of the UIDs is empty)
     */
    OFBool hasItem(const OFString &sopClassUID,
                   const OFString &instanceUID) const;

    /** check whether the list contains duplicate references, i.e.\ a SOP Instance that is
     *  referenced in more than one series or a series that is referenced in more than one
     *  study.  Such references are only added if explicitly accepted (see \ref AF_xxx).
     ** @return OFTrue if the list contains duplicate references, OFFalse otherwise
     */
    OFBool hasDuplicates() const;

    /** get number of duplicate SOP Instance references, i.e.\ the number of further
     *  occurrences of SOP Instances that are referenced in more than one series.  Series
     *  that are referenced in more than one study are not counted (unless they contain
     *  SOP Instances that are referenced in more than one series).
     ** @return number of duplicate SOP Instance references
     */
    size_t getNumberOfDuplicates() const;

    /** get all duplicate references.  The given list is cleared first.  Then, any further
     *  occurrence of a SOP Instance (after the first one in the order of the list) is
     *  added to it, as well as all instances of any further occurrence of a series.  The
     *  attributes on series level and the purpose of reference are copied as well.
     ** @param  duplicates  list where the duplicate references are added to.  Should not
     *                      be this list, since nothing is done in this case.
     ** @return number of SOP Instances added to 'duplicates'
     */
    size_t getDuplicates(DSRSOPInstanceReferenceList &duplicates) const;

    /** select the specified item as the current one
     ** @param  sopClassUID  SOP Class UID of the item to be selected
     *  @param  instanceUID  SOP Instance UID of the item to be selected
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition gotoItem(const OFString &sopClassUID,
                         const OFString &instanceUID);

    /** select the specified item as the current one
     ** @param  studyUID     Study Instance UID of the item to be selected
     *  @param  seriesUID    Series Instance UID of the item to be selected
     *  @param  instanceUID  SOP Instance UID of the item to be selected
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition gotoItem(const OFString &studyUID,
                         const OFString &seriesUID,
                         const OFString &instanceUID);

    /** select the first item in the list.
     *  That means the first instance in the first series of the first study
     *  is selected (if available).
     ** @return status, EC_Normal if successful, an error code otherwise.
     *    (e.g. if the list is empty)
     */
    OFCondition gotoFirstItem();

    /** select the next item in the list.
     *  That means the next instance in the current series, or the first instance
     *  in the next series, or the first instance in the first series of the next
     *  study is selected (if available).  The combination of this function and
     *  gotoFirstItem() allows to iterate over all referenced SOP Instances.
     ** @return status, EC_Normal if successful, an error code otherwise.
     *    (e.g. if the end of the list has been reached)
     */
    OFCondition gotoNextItem();

    /** get the Study Instance UID of the currently selected entry
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getStudyInstanceUID(OFString &stringValue) const;

    /** get the Series Instance UID of the currently selected entry
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getSeriesInstanceUID(OFString &stringValue) const;

    /** get the SOP Instance UID of the currently selected entry
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getSOPInstanceUID(OFString &stringValue) const;

    /** get the SOP Class UID of the currently selected entry
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getSOPClassUID(OFString &stringValue) const;

    /** get name associated with the SOP Class UID of the currently selected entry
     ** @param  stringValue  reference to string variable in which the result is stored
     *  @param  defaultName  string value that is returned if the SOP Class UID is unknown
     ** @return reference to the resulting string (might be empty even if 'defaultName' is
     *          non-empty, e.g. in case no entry is currently selected)
     */
    const OFString &getSOPClassName(OFString &stringValue,
                                    const OFString &defaultName = "unknown SOP Class UID") const;

    /** get the retrieve application entity title of the currently selected entry (optional).
     *  The resulting string may contain multiple values separated by a backslash ("\").
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getRetrieveAETitle(OFString &stringValue) const;

    /** get the retrieve location UID of the currently selected entry (optional)
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getRetrieveLocationUID(OFString &stringValue) const;

    /** get the retrieve URL of the currently selected entry (optional)
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getRetrieveURL(OFString &stringValue) const;

    /** get the storage media file set ID of the currently selected entry (optional)
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getStorageMediaFileSetID(OFString &stringValue) const;

    /** get the storage media file set UID of the currently selected entry (optional)
     ** @param  stringValue  reference to string variable in which the result is stored
     ** @return reference to the resulting string (might be empty)
     */
    const OFString &getStorageMediaFileSetUID(OFString &stringValue) const;

    /** get purpose of reference code of the currently selected entry (optional)
     ** @param  codeValue  variable where a copy of the code should be stored
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition getPurposeOfReference(DSRCodedEntryValue &codeValue) const;

    /** set the retrieve application entity title of the currently selected entry
     ** @param  value  string value to be set (possibly multi-valued) or "" for no value
     *  @param  check  check 'value' for conformance with VR (AE) and VM (1-n) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setRetrieveAETitle(const OFString &value,
                                   const OFBool check = OFTrue);

    /** set the retrieve location UID of the currently selected entry
     ** @param  value  string value to be set (single value only) or "" for no value
     *  @param  check  check 'value' for conformance with VR (UI) and VM (1) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setRetrieveLocationUID(const OFString &value,
                                       const OFBool check = OFTrue);

    /** set the retrieve URL of the currently selected entry
     ** @param  value  string value to be set (single value only) or "" for no value
     *  @param  check  check 'value' for conformance with VR (UR) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setRetrieveURL(const OFString &value,
                               const OFBool check = OFTrue);

    /** set the storage media file set ID of the currently selected entry
     ** @param  value  string value to be set (single value only) or "" for no value
     *  @param  check  check 'value' for conformance with VR (SH) and VM (1) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setStorageMediaFileSetID(const OFString &value,
                                         const OFBool check = OFTrue);

    /** set the storage media file set UID of the currently selected entry
     ** @param  value  string value to be set (single value only) or "" for no value
     *  @param  check  check 'value' for conformance with VR (UI) and VM (1) if enabled
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setStorageMediaFileSetUID(const OFString &value,
                                          const OFBool check = OFTrue);

    /** set purpose of reference code of the currently selected entry.
     *  Before setting the value, it is usually checked.  If the value is invalid, the
     *  current value is not replaced and remains unchanged.
     ** @param  codeValue  value to be set (optional).  Use an empty code to remove the
     *                     current value.
     *  @param  check      if enabled, check value for validity before setting it.  See
     *                     checkPurposeOfReference() method for details.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setPurposeOfReference(const DSRCodedEntryValue &codeValue,
                                      const OFBool check = OFTrue);


  protected:

    /** Handling of duplicate references when reading a list.  Either a SOP Instance is
     *  already referenced in a different series or a series in a different study.
     */
    enum DuplicateHandling
    {
        /// abort reading (with an error)
        abortReading,
        /// skip the duplicate reference (with a warning)
        skipReference,
        /// accept the duplicate reference (with a warning)
        acceptReference
    };

    /** Internal structure defining the instance list items
     */
    struct DCMTK_DCMSR_EXPORT InstanceStruct
    {
        /** constructor
         ** @param  sopClassUID  SOP Class UID
         ** @param  instanceUID  SOP Instance UID
         */
        InstanceStruct(const OFString &sopClassUID,
                       const OFString &instanceUID);

        /** clear additional information
         */
        void clear();

        /** set purpose of reference from a further occurrence of the instance.  The value
         *  is only set if the member variable is still empty.  A warning is reported if
         *  both values are non-empty and different.
         ** @param  codeValue  purpose of reference of further occurrence (might be empty)
         */
        void setPurposeOfReferenceIfEmpty(const DSRCodedEntryValue &codeValue);

        /// SOP Class UID (VR=UI, type 1)
        const OFString SOPClassUID;
        /// SOP Instance UID (VR=UI, type 1)
        const OFString InstanceUID;
        /// Purpose of Reference Code Sequence (VR=SQ, type 3).
        /// NB: According to the DICOM standard, "One or more Items are permitted in this
        ///     Sequence."  However, the current implementation only supports a single
        ///     item.  Also see documentation of DSRCodedEntryValue::readSequence().
        DSRCodedEntryValue PurposeOfReference;
    };

    // forward declarations
    struct SeriesStruct;
    struct StudyStruct;

    /** Internal structure defining an entry of the instance index, i.e.\ the position of
     *  an instance in the hierarchical list of studies, series and instances
     */
    struct IndexEntryStruct
    {
        /// study containing the instance
        StudyStruct *Study;
        /// series containing the instance
        SeriesStruct *Series;
        /// position of the instance in the list of instances of the series
        OFListIterator(InstanceStruct *) Instance;
    };

    /** Internal structure for comparing the keys of the instance index (pointers to the
     *  SOP Instance UID of an instance)
     */
    struct InstanceUIDCompareStruct
    {
        /** compare two SOP Instance UIDs
         ** @param  uid1  pointer to the first SOP Instance UID
         *  @param  uid2  pointer to the second SOP Instance UID
         ** @return OFTrue if the first UID is less than the second one, OFFalse otherwise
         */
        OFBool operator()(const OFString *uid1,
                          const OFString *uid2) const
        {
            return (*uid1 < *uid2);
        }
    };

    /** Internal structure defining the index of all instances in the list.  The index
     *  allows for searching an instance by its SOP Instance UID efficiently.  The same
     *  SOP Instance UID might appear in more than one series (which is invalid but not
     *  rejected), so the index can contain more than one entry for a SOP Instance UID,
     *  in the order in which they were added.
     */
    struct DCMTK_DCMSR_EXPORT InstanceIndexStruct
    {
        /** constructor
         */
        InstanceIndexStruct();

        /** clear the index
         */
        void clear();

        /** add an entry to the index
         ** @param  entry  entry to be added (position of a new instance in the list)
         */
        void addEntry(const IndexEntryStruct &entry);

        /** remove an entry from the index.  Since the keys of the index point to the SOP
         *  Instance UID stored in the instance structure, this method has to be called
         *  before the instance is deleted.
         ** @param  instanceUID  SOP Instance UID of the entry to be removed
         *  @param  series       series containing the instance to be removed
         */
        void removeEntry(const OFString &instanceUID,
                         const SeriesStruct *series);

        /** find the first occurrence of a SOP Instance UID in the index
         ** @param  instanceUID  SOP Instance UID of the entry to be searched for
         ** @return pointer to the entry if found, NULL otherwise
         */
        const IndexEntryStruct *findEntry(const OFString &instanceUID) const;

        /** find the occurrence of a SOP Instance UID in a particular series
         ** @param  instanceUID  SOP Instance UID of the entry to be searched for
         *  @param  series       series that should contain the instance
         ** @return pointer to the entry if found, NULL otherwise
         */
        const IndexEntryStruct *findEntry(const OFString &instanceUID,
                                          const SeriesStruct *series) const;

        /** check whether the index contains an entry with the given SOP Class and
         *  Instance UID (in any series)
         ** @param  sopClassUID  SOP Class UID of the entry to be checked
         *  @param  instanceUID  SOP Instance UID of the entry to be checked
         ** @return OFTrue if such an entry exists, OFFalse otherwise
         */
        OFBool hasEntry(const OFString &sopClassUID,
                        const OFString &instanceUID) const;

        /** check whether the index contains more than one entry for a SOP Instance UID,
         *  i.e. whether the instance appears in more than one series
         ** @param  instanceUID  SOP Instance UID to be checked
         ** @return OFTrue if there is more than one entry, OFFalse otherwise
         */
        OFBool hasMultipleEntries(const OFString &instanceUID) const;

        /// entries of the index (all occurrences of each SOP Instance UID)
        std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct> Entries;
        /// number of entries for a SOP Instance UID that has been added before
        size_t NumberOfDuplicates;
    };

    /** Internal structure defining the series list items
     */
    struct DCMTK_DCMSR_EXPORT SeriesStruct
    {
        /** constructor
         ** @param  seriesUID  Series Instance UID
         *  @param  study      study containing this series
         *  @param  index      index of all instances (to be updated when an instance is
         *                     added or removed)
         */
        SeriesStruct(const OFString &seriesUID,
                     StudyStruct &study,
                     InstanceIndexStruct &index);

        /** destructor
         */
        ~SeriesStruct();

        /** get number of instance stored in the list of instances
         ** @return number of instances
         */
        size_t getNumberOfInstances() const;

        /** collect all instances stored in the list of instances
         ** @param  instanceList  list to which the instances are added
         ** @return number of instances added to the list
         */
        size_t collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const;

        /** read instance level attributes from dataset
         ** @param  dataset  DICOM dataset from which the list should be read
         *  @param  flags    flag used to customize the reading process (see DSRTypes::RF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition read(DcmItem &dataset,
                         const size_t flags);

        /** write series and instance level attributes to dataset
         ** @param  dataset  DICOM dataset to which the list should be written
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition write(DcmItem &dataset) const;

        /** read series and instance level attributes from XML document
         ** @param  doc     document containing the XML file content
         *  @param  cursor  cursor pointing to the starting node
         *  @param  flags   flag used to customize the reading process (see DSRTypes::XF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition readXML(const DSRXMLDocument &doc,
                            DSRXMLCursor cursor,
                            const size_t flags);

        /** write series and instance level attributes in XML format
         ** @param  stream  output stream to which the XML document is written
         *  @param  flags   flag used to customize the output (see DSRTypes::XF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition writeXML(STD_NAMESPACE ostream &stream,
                             const size_t flags) const;

        /** set cursor to the specified instance (if existent)
         ** @param  instanceUID  SOP Instance UID of the entry to be searched for
         ** @return pointer to the instance structure if successful, NULL otherwise
         */
        InstanceStruct *gotoInstance(const OFString &instanceUID);

        /** create a new instance, add it to the end of the list of instances and to the
         *  index.  Finally, the new instance is selected as the current one.
         *  This method does not check whether the instance already exists.
         ** @param  sopClassUID  SOP Class UID of the instance to be added
         *  @param  instanceUID  SOP Instance UID of the instance to be added
         ** @return pointer to the new instance structure if successful, NULL otherwise
         */
        InstanceStruct *appendInstance(const OFString &sopClassUID,
                                       const OFString &instanceUID);

        /** check whether instance to be read is already referenced in a different series.
         *  If so, this is reported.  This method should only be called if the instance is
         *  not yet contained in this series.
         ** @param  sopClassUID  SOP Class UID of the instance to be checked
         *  @param  instanceUID  SOP Instance UID of the instance to be checked
         *  @param  handling     handling of duplicate references
         ** @return status, EC_Normal if the instance can be added (also if a duplicate is
         *          accepted), SR_EC_SOPInstanceInDifferentSeries otherwise
         */
        OFCondition checkInstanceForReading(const OFString &sopClassUID,
                                            const OFString &instanceUID,
                                            const DuplicateHandling handling) const;

        /** select the first item in the list.
         *  That means the first instance in the current series.
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition gotoFirstItem();

        /** select the next item in the list.
         *  That means the next instance in the current series (if available).
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition gotoNextItem();

        /** add new entry to the list of instances (if not already existent).
         *  Finally, the specified item is selected as the current one.
         ** @param  sopClassUID  SOP Class UID of the entry to be added
         *  @param  instanceUID  SOP Instance UID of the entry to be added
         ** @return status, EC_Normal if successful (SR_EC_SOPInstanceAlreadyReferenced if
         *          the instance already exists), an error code otherwise
         */
        OFCondition addItem(const OFString &sopClassUID,
                            const OFString &instanceUID);

        /** remove the current item from the list of instances.
         *  After successful removal the cursor is set to the next valid position.
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition removeItem();

        /** set the value of an attribute on series level.  If the member variable is
         *  empty, it is set to the given value.  Otherwise, a different (non-empty) value
         *  is ignored and a warning is reported, e.g. if the same series appears in more
         *  than one item.
         ** @param  member  member variable storing the value of the attribute
         *  @param  tagKey  DICOM tag of the attribute (used for the warning message)
         *  @param  value   value to be set
         */
        void setSeriesAttribute(OFString &member,
                                const DcmTagKey &tagKey,
                                const OFString &value);

        /** read the value of an attribute on series level from the dataset and set it.
         *  See setSeriesAttribute() for details.  Invalid values (e.g. violation of the
         *  VR or VM definition) are reported as a warning but set anyway.
         ** @param  dataset  DICOM dataset from which the attribute should be read
         *  @param  tagKey   DICOM tag of the attribute
         *  @param  member   member variable storing the value of the attribute
         *  @param  vm       value multiplicity of the attribute (used for checking)
         */
        void readSeriesAttribute(DcmItem &dataset,
                                 const DcmTagKey &tagKey,
                                 OFString &member,
                                 const OFString &vm);

        /// Series Instance UID (VR=UI, VM=1, type 1)
        const OFString SeriesUID;
        /// Retrieve Application Entity Title (VR=AE, VM=1-n, type 3)
        OFString RetrieveAETitle;
        /// Retrieve Location UID (VR=UI, VM=1, type 3)
        OFString RetrieveLocationUID;
        /// Retrieve URL (VR=UR, VM=1, type 3)
        OFString RetrieveURL;
        /// Storage Media File Set ID (VR=SH, VM=1, type 3)
        OFString StorageMediaFileSetID;
        /// Storage Media File Set UID (VR=UI, VM=1, type 3)
        OFString StorageMediaFileSetUID;

        /// list of referenced instances
        OFList<InstanceStruct *> InstanceList;
        /// currently selected instance (cursor)
        OFListIterator(InstanceStruct *) Iterator;

        /// study containing this series (not owned by this structure).
        /// A reference is used since the study always exists, i.e. it is never NULL.
        StudyStruct &Study;
        /// index of all instances (not owned by this structure).
        /// A reference is used since the index always exists, i.e. it is never NULL.
        InstanceIndexStruct &Index;
    };

    /** Internal structure defining the study list items
     */
    struct DCMTK_DCMSR_EXPORT StudyStruct
    {
        /** constructor
         ** @param  studyUID  Study Instance UID
         *  @param  list      list of references containing this study
         *  @param  index     index of all instances (passed to the series of this study)
         */
        StudyStruct(const OFString &studyUID,
                    const DSRSOPInstanceReferenceList &list,
                    InstanceIndexStruct &index);

        /** destructor
         */
        ~StudyStruct();

        /** get number of instance stored in the list of series
         ** @return number of instances
         */
        size_t getNumberOfInstances() const;

        /** collect all instances stored in the list of series
         ** @param  instanceList  list to which the instances are added
         ** @return number of instances added to the list
         */
        size_t collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const;

        /** read series and instance level from dataset
         ** @param  dataset  DICOM dataset from which the list should be read
         *  @param  flags    flag used to customize the reading process (see DSRTypes::RF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition read(DcmItem &dataset,
                         const size_t flags);

        /** write study, series and instance level attributes to dataset
         ** @param  dataset  DICOM dataset to which the list should be written
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition write(DcmItem &dataset) const;

        /** read study, series and instance level attributes from XML document
         ** @param  doc     document containing the XML file content
         *  @param  cursor  cursor pointing to the starting node
         *  @param  flags   flag used to customize the reading process (see DSRTypes::XF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition readXML(const DSRXMLDocument &doc,
                            DSRXMLCursor cursor,
                            const size_t flags);

        /** write study, series and instance level attributes in XML format
         ** @param  stream  output stream to which the XML document is written
         *  @param  flags   flag used to customize the output (see DSRTypes::XF_xxx)
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition writeXML(STD_NAMESPACE ostream &stream,
                             const size_t flags) const;

        /** set cursor to the specified series entry (if existent)
         ** @param  seriesUID  Series Instance UID of the entry to be searched for
         ** @return pointer to the series structure if successful, NULL otherwise
         */
        SeriesStruct *gotoSeries(const OFString &seriesUID);

        /** create a new series and add it to the end of the list of series.  Finally, the
         *  new series is selected as the current one.  This method does not check whether
         *  the series already exists.
         ** @param  seriesUID  Series Instance UID of the series to be added
         ** @return pointer to the new series structure if successful, NULL otherwise
         */
        SeriesStruct *appendSeries(const OFString &seriesUID);

        /** check whether the specified series is contained in the list of series.
         *  In contrast to gotoSeries(), the current series (cursor) is not changed.
         *  Empty series are ignored (they only exist temporarily when reading a list).
         ** @param  seriesUID  Series Instance UID of the series to be checked
         ** @return OFTrue if the series is contained in the list, OFFalse otherwise
         */
        OFBool hasSeries(const OFString &seriesUID) const;

        /** check whether series to be read is already referenced in a different study.
         *  If so, this is reported.  This method should only be called if the first instance
         *  is to be added to this series, since an empty series is not a duplicate.
         ** @param  seriesUID  Series Instance UID of the series to be checked
         *  @param  handling   handling of duplicate references
         ** @return status, EC_Normal if the series can be added (also if a duplicate is
         *          accepted), SR_EC_SeriesInDifferentStudy otherwise
         */
        OFCondition checkSeriesForReading(const OFString &seriesUID,
                                          const DuplicateHandling handling) const;

        /** select the first item in the list.
         *  That means the first instance in the first series of the current study.
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition gotoFirstItem();

        /** select the next item in the list.
         *  That means the next instance in the current series, or the first instance
         *  in the next series (if available).
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition gotoNextItem();

        /** remove the current item from the list of series and instances.
         *  After successful removal the cursors are set to the next valid position.
         ** @return status, EC_Normal if successful, an error code otherwise
         */
        OFCondition removeItem();

        /** remove empty/incomplete items from the list.
         *  (e.g. series with no instances)
         *  Please note that this function modifies the value of 'Iterator'.
         */
        void removeIncompleteItems();

        /// Study Instance UID (VR=UI, type 1)
        const OFString StudyUID;

        /// list of referenced series
        OFList<SeriesStruct *> SeriesList;
        /// currently selected series (cursor)
        OFListIterator(SeriesStruct *) Iterator;

        /// list of references containing this study (not owned by this structure).
        /// A reference is used since the list always exists, i.e. it is never NULL.
        const DSRSOPInstanceReferenceList &List;
        /// index of all instances (not owned by this structure).
        /// A reference is used since the index always exists, i.e. it is never NULL.
        InstanceIndexStruct &Index;
    };

    /** set cursor to the specified study entry (if existent)
     ** @param  studyUID  Study Instance UID of the entry to be searched for
     ** @return pointer to the study structure if successful, NULL otherwise
     */
    StudyStruct *gotoStudy(const OFString &studyUID);

    /** search for a different study that contains the specified series.
     *  In contrast to gotoStudy(), the current study (cursor) is not changed.
     ** @param  study      study to be excluded from the search (might be NULL)
     *  @param  seriesUID  Series Instance UID of the series to be searched for
     ** @return pointer to the first other study with this series, NULL if there is none
     */
    const StudyStruct *findDifferentStudy(const StudyStruct *study,
                                          const OFString &seriesUID) const;

    /** check whether adding the specified item would result in a duplicate reference,
     *  i.e.\ a SOP Instance that is referenced in more than one series or a series that
     *  is referenced in more than one study.  Depending on the 'flags', a warning is
     *  reported and the duplicate reference is accepted, or an error is returned.
     ** @param  study        study where the item would be added (NULL if not existent)
     *  @param  series       series where the item would be added (NULL if not existent)
     *  @param  seriesUID    Series Instance UID of the entry to be checked
     *  @param  sopClassUID  SOP Class UID of the entry to be checked
     *  @param  instanceUID  SOP Instance UID of the entry to be checked
     *  @param  flags        flag for accepting duplicate references (see \ref AF_xxx)
     ** @return status, EC_Normal if the item can be added, an error code otherwise
     */
    OFCondition checkDuplicateReference(const StudyStruct *study,
                                        const SeriesStruct *series,
                                        const OFString &seriesUID,
                                        const OFString &sopClassUID,
                                        const OFString &instanceUID,
                                        const size_t flags) const;

    /** determine the handling of duplicate references from the given flags
     ** @param  flags       flags passed to the read() or readXML() method
     *  @param  skipFlag    flag used for skipping duplicate references
     *  @param  acceptFlag  flag used for accepting duplicate references (has precedence)
     ** @return handling of duplicate references
     */
    static DuplicateHandling getDuplicateHandling(const size_t flags,
                                                  const size_t skipFlag,
                                                  const size_t acceptFlag);

    /** report a duplicate reference that has been detected when reading a list
     ** @param  message   message describing the duplicate reference
     *  @param  handling  handling of duplicate references, determines the logging level
     */
    static void reportDuplicateForReading(const OFString &message,
                                          const DuplicateHandling handling);

    /** insert the specified item into the hierarchical structure of studies, series and
     *  instances (if not already contained in the list) and select it as the current one.
     *  The study and series have to be searched by the caller (e.g. using gotoStudy() and
     *  StudyStruct::gotoSeries()), so that each level is only searched once.  A missing
     *  study or series is created.  The given values are neither checked for validity nor
     *  for duplicate references (see checkDuplicateReference()).
     ** @param  study        study of this list where the item is inserted, or NULL if the
     *                       study does not exist yet (then, 'series' has to be NULL too)
     *  @param  series       series of 'study' where the item is inserted, or NULL if the
     *                       series does not exist yet
     *  @param  studyUID     Study Instance UID of the entry to be inserted
     *  @param  seriesUID    Series Instance UID of the entry to be inserted
     *  @param  sopClassUID  SOP Class UID of the entry to be inserted
     *  @param  instanceUID  SOP Instance UID of the entry to be inserted
     ** @return status, EC_Normal if successful (SR_EC_SOPInstanceAlreadyReferenced if the
     *          SOP Instance is already contained in the series), an error code otherwise
     */
    OFCondition insertItem(StudyStruct *study,
                           SeriesStruct *series,
                           const OFString &studyUID,
                           const OFString &seriesUID,
                           const OFString &sopClassUID,
                           const OFString &instanceUID);

    /** get pointer to currently selected study structure (if any)
     ** @return pointer to the study structure if successful, NULL otherwise
     */
    StudyStruct *getCurrentStudy() const;

    /** get pointer to currently selected series structure (if any)
     ** @return pointer to the series structure if successful, NULL otherwise
     */
    SeriesStruct *getCurrentSeries() const;

    /** get pointer to currently selected instance structure (if any)
     ** @return pointer to the instance structure if successful, NULL otherwise
     */
    InstanceStruct *getCurrentInstance() const;

    /** remove empty/incomplete items from the list.
     *  (e.g. series with no instances or studies with no series)
     *  Please note that this function modifies the value of 'Iterator'.
     */
    void removeIncompleteItems();

    /** check the four specified UID values for validity.
     *  Currently, the only checks performed are that the strings are non-empty and that
     *  the given values conform to the corresponding VR (UI) and VM (1).
     ** @param  studyUID     Study Instance UID to be checked
     *  @param  seriesUID    Series Instance UID to be checked
     *  @param  sopClassUID  SOP Class UID to be checked
     *  @param  instanceUID  SOP Instance UID to be checked
     ** @return status, EC_Normal if all values are valid, an error code otherwise
     */
    OFCondition checkSOPInstance(const OFString &studyUID,
                                 const OFString &seriesUID,
                                 const OFString &sopClassUID,
                                 const OFString &instanceUID) const;

    /** check the specified purpose of reference code for validity.
     *  Internally, the method DSRCodedEntryValue::checkCurrentValue()
     *  is used for this purpose (if the code is not empty).
     ** @param  purposeOfReference  purpose of reference code to be checked
     ** @return status, EC_Normal if code is valid, an error code otherwise
     */
    OFCondition checkPurposeOfReference(const DSRCodedEntryValue &purposeOfReference) const;


  private:

    /// DICOM tag specifying the attribute (sequence) of the reference list
    const DcmTagKey SequenceTag;

    /// list of studies
    OFList<StudyStruct *> StudyList;
    /// internal cursor to current (selected) list item
    OFListIterator(StudyStruct *) Iterator;
    /// index of all instances in the list (for searching by SOP Instance UID)
    InstanceIndexStruct Index;
    /// Specific Character Set used for checking purposes
    OFString SpecificCharacterSet;

    // default constructor - not implemented!
    DSRSOPInstanceReferenceList();
    // copy constructor - not implemented!
    DSRSOPInstanceReferenceList(const DSRSOPInstanceReferenceList &);
    // assignment operator - not implemented!
    DSRSOPInstanceReferenceList &operator=(const DSRSOPInstanceReferenceList &);
};


#endif
