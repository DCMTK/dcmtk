/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class TID1001_ObservationContext
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/tid1001.h"

#include "dcmtk/dcmdata/dcuid.h"


// helper macros for checking the return value of API calls
#define CHECK_RESULT(call) if (result.good()) result = call
#define STORE_RESULT(call) result = call
#define GOOD_RESULT(call) if (result.good()) call

// index positions in node list (makes source code more readable)
#define LAST_OBSERVER_CONTEXT  0
#define NUMBER_OF_LIST_ENTRIES 1

// general information on TID 1001 (Observation Context)
#define TEMPLATE_NUMBER      "1001"
#define MAPPING_RESOURCE     "DCMR"
#define MAPPING_RESOURCE_UID UID_DICOMContentMappingResource
#define TEMPLATE_TYPE        OFFalse  /* non-extensible, but included templates are */
#define TEMPLATE_ORDER       OFTrue   /* significant */


TID1001_ObservationContext::TID1001_ObservationContext()
  : DSRSubTemplate(TEMPLATE_NUMBER, MAPPING_RESOURCE, MAPPING_RESOURCE_UID),
    ObserverContext(new TID1002_ObserverContext())
{
    setExtensible(TEMPLATE_TYPE);
    setOrderSignificant(TEMPLATE_ORDER);
    /* need to store position of various content items */
    reserveEntriesInNodeList(NUMBER_OF_LIST_ENTRIES);
}


void TID1001_ObservationContext::clear()
{
    DSRSubTemplate::clear();
    ObserverContext->clear();
}


OFBool TID1001_ObservationContext::isValid() const
{
    /* check whether base class is valid, at least one observer has been added and the
     * current instance of TID 1002 is either empty or valid */
    return DSRSubTemplate::isValid() &&
           (countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/) > 0) &&
           (ObserverContext->isEmpty() || ObserverContext->isValid());
}


OFCondition TID1001_ObservationContext::addObserverContext(const OFBool checkEmpty)
{
    OFCondition result = EC_Normal;
    /* check whether the current instance of TID 1002 is already part of the tree */
    if (getEntryFromNodeList(LAST_OBSERVER_CONTEXT) == 0)
    {
        /* order is significant, so make sure that TID 1002 is the first content item */
        if (isEmpty())
        {
            STORE_RESULT(includeTemplate(ObserverContext, AM_afterCurrent, RT_hasObsContext));
        } else {
            gotoRoot();
            STORE_RESULT(includeTemplate(ObserverContext, AM_beforeCurrent, RT_hasObsContext));
        }
        CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 1001 - Row 1"));
        GOOD_RESULT(storeEntryInNodeList(LAST_OBSERVER_CONTEXT, getNodeID()));
    }
    /* check whether the current instance of TID 1002 is non-empty (if needed) */
    else if (!checkEmpty || !ObserverContext->isEmpty())
    {
        /* create new instance of TID 1002 (Observer Context) */
        DSRSharedSubTemplate subTempl(new TID1002_ObserverContext());
        if (subTempl)
        {
            /* order is significant, so go to the last instance of TID 1002 */
            gotoEntryFromNodeList(this, LAST_OBSERVER_CONTEXT);
            /* and add the new instance after it (TID 1001 - Row 1) */
            STORE_RESULT(includeTemplate(subTempl, AM_afterCurrent, RT_hasObsContext));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 1001 - Row 1"));
            GOOD_RESULT(storeEntryInNodeList(LAST_OBSERVER_CONTEXT, getNodeID()));
            /* finally, store (shared) reference to new instance */
            GOOD_RESULT(ObserverContext = subTempl);
        } else
            result = EC_MemoryExhausted;
    }
    return result;
}


OFCondition TID1001_ObservationContext::addPersonObserver(const OFString &personName,
                                                          const OFString &organizationName,
                                                          const CID7452_OrganizationalRole &organizationRole,
                                                          const CID7453_PerformingRole &procedureRole,
                                                          const OFBool check)
{
    OFCondition result;
    PersonObserver observer(personName);
    STORE_RESULT(observer.setOrganizationName(organizationName, check));
    CHECK_RESULT(observer.setOrganizationRole(organizationRole, check));
    CHECK_RESULT(observer.setProcedureRole(procedureRole, check));
    CHECK_RESULT(addPersonObserver(observer, check));
    return result;
}


OFCondition TID1001_ObservationContext::addPersonObserver(const PersonObserver &observer,
                                                          const OFBool check)
{
    /* TID 1001 (Observation Context) Row 1, i.e. included TID 1002 */
    OFCondition result = addObserverContext();
    /* make sure that a previously set observer is not replaced */
    if (result.good() && !ObserverContext->isEmpty())
        result = addObserverContext();
    CHECK_RESULT(getObserverContext().setPersonObserver(observer, check));
    return result;
}


OFCondition TID1001_ObservationContext::addDeviceObserver(const OFString &deviceUID,
                                                          const OFString &deviceName,
                                                          const OFString &manufacturer,
                                                          const OFString &modelName,
                                                          const OFString &serialNumber,
                                                          const OFString &physicalLocation,
                                                          const OFList<CID7445_DeviceParticipatingRole> &procedureRoles,
                                                          const OFString &stationAEtitle,
                                                          const OFBool check)
{
    OFCondition result;
    DeviceObserver observer(deviceUID);
    STORE_RESULT(observer.setDeviceName(deviceName, check));
    CHECK_RESULT(observer.setManufacturer(manufacturer, check));
    CHECK_RESULT(observer.setModelName(modelName, check));
    CHECK_RESULT(observer.setSerialNumber(serialNumber, check));
    CHECK_RESULT(observer.setPhysicalLocation(physicalLocation, check));
    OFListConstIterator(CID7445_DeviceParticipatingRole) iter = procedureRoles.begin();
    const OFListConstIterator(CID7445_DeviceParticipatingRole) last = procedureRoles.end();
    while ((iter != last) && result.good())
    {
        STORE_RESULT(observer.addProcedureRole(*iter, check));
        ++iter;
    }
    CHECK_RESULT(observer.setStationAETitle(stationAEtitle, check));
    CHECK_RESULT(addDeviceObserver(observer, check));
    return result;
}


OFCondition TID1001_ObservationContext::addDeviceObserver(const DeviceObserver &observer,
                                                          const OFBool check)
{
    /* TID 1001 (Observation Context) Row 1, i.e. included TID 1002 */
    OFCondition result = addObserverContext();
    /* make sure that a previously set observer is not replaced */
    if (result.good() && !ObserverContext->isEmpty())
        result = addObserverContext();
    CHECK_RESULT(getObserverContext().setDeviceObserver(observer, check));
    return result;
}


OFCondition TID1001_ObservationContext::addProcedureContext()
{
    /* tbd: not yet implemented */
    return EC_NotYetImplemented;
}


OFCondition TID1001_ObservationContext::addSubjectContext()
{
    /* tbd: not yet implemented */
    return EC_NotYetImplemented;
}
