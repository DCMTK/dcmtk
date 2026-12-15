/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class TID1004_DeviceObserverIdentifyingAttributes_Value
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/tid1004.h"
#include "dcmtk/dcmsr/codes/dcm.h"

#include "dcmtk/dcmdata/dcvrut.h"


// helper macros for checking the return value of API calls
#define CHECK_RESULT(call) if (result.good()) result = call
#define STORE_RESULT(call) result = call


// helper function for checking the value of a TEXT content item (if not empty)
static OFCondition checkTextValue(const OFString &textValue,
                                  const OFBool check)
{
    OFCondition result = EC_Normal;
    /* an empty value is used to reset the attribute */
    if (check && !textValue.empty())
    {
        /* same check as for a TEXT content item (character set is unknown) */
        result = DcmUnlimitedText::checkStringValue(textValue, "UNKNOWN");
    }
    return result;
}


TID1004_DeviceObserverIdentifyingAttributes_Value::TID1004_DeviceObserverIdentifyingAttributes_Value(const OFString &deviceUID)
  : DeviceUID(deviceUID),
    DeviceName(),
    Manufacturer(),
    ModelName(),
    SerialNumber(),
    PhysicalLocation(),
    ProcedureRoles(),
    StationAETitle()
{
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setDeviceName(const OFString &deviceName,
                                                                             const OFBool check)
{
    const OFCondition result = checkTextValue(deviceName, check);
    if (result.good())
        DeviceName = deviceName;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setManufacturer(const OFString &manufacturer,
                                                                               const OFBool check)
{
    const OFCondition result = checkTextValue(manufacturer, check);
    if (result.good())
        Manufacturer = manufacturer;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setModelName(const OFString &modelName,
                                                                            const OFBool check)
{
    const OFCondition result = checkTextValue(modelName, check);
    if (result.good())
        ModelName = modelName;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setSerialNumber(const OFString &serialNumber,
                                                                               const OFBool check)
{
    const OFCondition result = checkTextValue(serialNumber, check);
    if (result.good())
        SerialNumber = serialNumber;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setPhysicalLocation(const OFString &physicalLocation,
                                                                                   const OFBool check)
{
    const OFCondition result = checkTextValue(physicalLocation, check);
    if (result.good())
        PhysicalLocation = physicalLocation;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::addProcedureRole(const CID7445_DeviceParticipatingRole &procedureRole,
                                                                                const OFBool check)
{
    OFCondition result = SR_EC_InvalidValue;
    /* the role is mandatory for this content item */
    if (procedureRole.hasSelectedValue())
    {
        /* check selected coded entry (if enabled) */
        result = check ? procedureRole.checkSelectedValue() : EC_Normal;
        if (result.good())
            ProcedureRoles.push_back(procedureRole.getSelectedValue());
    }
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::setStationAETitle(const OFString &stationAETitle,
                                                                                 const OFBool check)
{
    const OFCondition result = checkTextValue(stationAETitle, check);
    if (result.good())
        StationAETitle = stationAETitle;
    return result;
}


OFCondition TID1004_DeviceObserverIdentifyingAttributes_Value::addContentItems(DSRDocumentSubTree &subTree,
                                                                               const OFBool check) const
{
    OFCondition result;
    /* TID 1004 (Device Observer Identifying Attributes) Row 1 */
    STORE_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_UIDRef, CODE_DCM_DeviceObserverUID));
    CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(DeviceUID, check));
    CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 1"));
    /* TID 1004 (Device Observer Identifying Attributes) Row 2 */
    if (!DeviceName.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_DeviceObserverName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(DeviceName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 2"));
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 3 */
    if (!Manufacturer.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_DeviceObserverManufacturer, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(Manufacturer, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 3"));
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 4 */
    if (!ModelName.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_DeviceObserverModelName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(ModelName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 4"));
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 5 */
    if (!SerialNumber.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_DeviceObserverSerialNumber, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(SerialNumber, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 5"));
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 6 */
    if (!PhysicalLocation.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_DeviceObserverPhysicalLocationDuringObservation, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(PhysicalLocation, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 6"));
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 7 */
    OFListConstIterator(DSRCodedEntryValue) iter = ProcedureRoles.begin();
    const OFListConstIterator(DSRCodedEntryValue) last = ProcedureRoles.end();
    /* iterate over all list entries */
    while ((iter != last) && result.good())
    {
        STORE_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Code, CODE_DCM_DeviceRoleInProcedure, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setCodeValue(*iter, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 7"));
        ++iter;
    }
    /* TID 1004 (Device Observer Identifying Attributes) Row 8 */
    if (!StationAETitle.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_StationAETitle, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(StationAETitle, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1004 - Row 8"));
    }
    return result;
}
