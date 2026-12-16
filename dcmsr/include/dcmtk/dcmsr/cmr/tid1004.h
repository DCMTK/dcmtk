/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class TID1004_DeviceObserverIdentifyingAttributes_Value
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_TID1004_H
#define CMR_TID1004_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdocst.h"
#include "dcmtk/dcmsr/dsrcodvl.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/cid7445.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of the values of the DCMR Template:
 *  TID 1004 - Device Observer Identifying Attributes.
 *  In contrast to other classes implementing a template, this class does not manage a
 *  document subtree but only stores the values of the content items, which are added to
 *  the subtree of another template (e.g. TID 1002 - Observer Context) by calling
 *  addContentItems().  All added content items are annotated with a text in the format
 *  "TID 1004 - Row [n]".
 *  The values passed to the setter methods are checked (if enabled) and again when the
 *  content items are created.  An empty value resets the respective attribute.
 ** @note Please note that the optional content items TID 1004 - Row 9 (Device Observer
 *        Manufacturer Class UID) and Row 10 to 12 (Unique Device Identifiers) are not
 *        yet supported.
 */
class DCMTK_CMR_EXPORT TID1004_DeviceObserverIdentifyingAttributes_Value
{

  public:

    /** constructor
     ** @param  deviceUID  unique identifier of the automated device that created the
     *                     observations (VR=UI, mandatory, TID 1004 - Row 1).  The value
     *                     is only checked when the content items are created.
     */
    explicit TID1004_DeviceObserverIdentifyingAttributes_Value(const OFString &deviceUID);

    /** get unique identifier of the device (TID 1004 - Row 1)
     ** @return unique identifier of the device
     */
    inline const OFString &getDeviceUID() const
    {
        return DeviceUID;
    }

    /** get name of the device (TID 1004 - Row 2)
     ** @return name of the device (empty if not set)
     */
    inline const OFString &getDeviceName() const
    {
        return DeviceName;
    }

    /** get manufacturer of the device (TID 1004 - Row 3)
     ** @return manufacturer of the device (empty if not set)
     */
    inline const OFString &getManufacturer() const
    {
        return Manufacturer;
    }

    /** get model name of the device (TID 1004 - Row 4)
     ** @return model name of the device (empty if not set)
     */
    inline const OFString &getModelName() const
    {
        return ModelName;
    }

    /** get serial number of the device (TID 1004 - Row 5)
     ** @return serial number of the device (empty if not set)
     */
    inline const OFString &getSerialNumber() const
    {
        return SerialNumber;
    }

    /** get physical location of the device (TID 1004 - Row 6)
     ** @return physical location of the device (empty if not set)
     */
    inline const OFString &getPhysicalLocation() const
    {
        return PhysicalLocation;
    }

    /** get roles of the device in the procedure (TID 1004 - Row 7)
     ** @return roles of the device in the procedure (empty if not set)
     */
    inline const OFList<DSRCodedEntryValue> &getProcedureRoles() const
    {
        return ProcedureRoles;
    }

    /** get AE title of the device (TID 1004 - Row 8)
     ** @return AE title of the device (empty if not set)
     */
    inline const OFString &getStationAETitle() const
    {
        return StationAETitle;
    }

    /** set institution-provided identifier of the device (TID 1004 - Row 2)
     ** @param  deviceName  name of the device (VR=UT, might be empty)
     *  @param  check       if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setDeviceName(const OFString &deviceName,
                              const OFBool check = OFTrue);

    /** set manufacturer of the device (TID 1004 - Row 3)
     ** @param  manufacturer  manufacturer of the device (VR=UT, might be empty)
     *  @param  check         if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setManufacturer(const OFString &manufacturer,
                                const OFBool check = OFTrue);

    /** set manufacturer-provided model name of the device (TID 1004 - Row 4)
     ** @param  modelName  model name of the device (VR=UT, might be empty)
     *  @param  check      if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setModelName(const OFString &modelName,
                             const OFBool check = OFTrue);

    /** set manufacturer-provided serial number of the device (TID 1004 - Row 5)
     ** @param  serialNumber  serial number of the device (VR=UT, might be empty)
     *  @param  check         if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setSerialNumber(const OFString &serialNumber,
                                const OFBool check = OFTrue);

    /** set location of the device whilst the observations were being made
     *  (TID 1004 - Row 6)
     ** @param  physicalLocation  physical location of the device (VR=UT, might be empty)
     *  @param  check             if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setPhysicalLocation(const OFString &physicalLocation,
                                    const OFBool check = OFTrue);

    /** add a role played by the device in the procedure (TID 1004 - Row 7).
     *  This method can be called multiple times in order to add further roles.
     ** @param  procedureRole  role of the device in the procedure (mandatory)
     *  @param  check          if enabled, check value for validity before adding it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addProcedureRole(const CID7445_DeviceParticipatingRole &procedureRole,
                                 const OFBool check = OFTrue);

    /** set application entity title of the device (TID 1004 - Row 8)
     ** @param  stationAETitle  AE title of the device (VR=UT, might be empty)
     *  @param  check           if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setStationAETitle(const OFString &stationAETitle,
                                  const OFBool check = OFTrue);

    /** add content items for the stored values to the given subtree.
     *  The content items are added with relationship type "HAS OBS CONTEXT" after the
     *  current content item of the subtree, i.e. on the same level (or as the first one
     *  if the subtree is empty).  This means, they are only appended to the end if the
     *  current content item is the last one on its level.  Content items are only added
     *  for non-empty values.  Afterwards, the cursor points to the last added content
     *  item.  In case of error, the content items that have already been added are not
     *  removed, so it is recommended to pass a new, empty subtree.
     ** @param  subTree  subtree to which the content items are added
     *  @param  check    if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addContentItems(DSRDocumentSubTree &subTree,
                                const OFBool check = OFTrue) const;


  private:

    /// unique identifier of the device (TID 1004 - Row 1)
    OFString DeviceUID;
    /// name of the device (TID 1004 - Row 2)
    OFString DeviceName;
    /// manufacturer of the device (TID 1004 - Row 3)
    OFString Manufacturer;
    /// model name of the device (TID 1004 - Row 4)
    OFString ModelName;
    /// serial number of the device (TID 1004 - Row 5)
    OFString SerialNumber;
    /// physical location of the device (TID 1004 - Row 6)
    OFString PhysicalLocation;
    /// roles of the device in the procedure (TID 1004 - Row 7)
    OFList<DSRCodedEntryValue> ProcedureRoles;
    /// AE title of the device (TID 1004 - Row 8)
    OFString StationAETitle;
};


/*-------------------*
 *  type definition  *
 *-------------------*/

// define short name for the SR template value class
typedef TID1004_DeviceObserverIdentifyingAttributes_Value CMR_TID1004_Value;


#endif
