/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class TID1002_ObserverContext
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/tid1002.h"
#include "dcmtk/dcmsr/codes/dcm.h"

#include "dcmtk/dcmdata/dcuid.h"


// helper macros for checking the return value of API calls
#define CHECK_RESULT(call) if (result.good()) result = call
#define STORE_RESULT(call) result = call

// index positions in node list (makes source code more readable)
#define PERSON_OBSERVER        0
#define DEVICE_OBSERVER        1
#define NUMBER_OF_LIST_ENTRIES 2

// general information on TID 1002 (Observer Context)
#define TEMPLATE_NUMBER      "1002"
#define MAPPING_RESOURCE     "DCMR"
#define MAPPING_RESOURCE_UID UID_DICOMContentMappingResource
#define TEMPLATE_TYPE        OFFalse  /* non-extensible */
#define TEMPLATE_ORDER       OFTrue   /* significant */


TID1002_ObserverContext::TID1002_ObserverContext()
  : DSRSubTemplate(TEMPLATE_NUMBER, MAPPING_RESOURCE, MAPPING_RESOURCE_UID)
{
    setExtensible(TEMPLATE_TYPE);
    setOrderSignificant(TEMPLATE_ORDER);
    /* need to store position of various content items */
    reserveEntriesInNodeList(NUMBER_OF_LIST_ENTRIES);
}


OFBool TID1002_ObserverContext::isPersonObserver() const
{
    /* check for content items at TID 1002 (Observer Context) Row 1 and 2 */
    return (getEntryFromNodeList(PERSON_OBSERVER) > 0);
}


OFBool TID1002_ObserverContext::isDeviceObserver() const
{
    /* check for content items at TID 1002 (Observer Context) Row 1 and 3 */
    return (getEntryFromNodeList(DEVICE_OBSERVER) > 0);
}


OFCondition TID1002_ObserverContext::setPersonObserver(const PersonObserver &observer,
                                                       const OFBool check)
{
    OFCondition result = EC_MemoryExhausted;
    /* create a new subtree in order to "rollback" in case of error */
    DSRDocumentSubTree *subTree = new DSRDocumentSubTree;
    if (subTree != NULL)
    {
        /* TID 1002 (Observer Context) Row 1 */
        STORE_RESULT(subTree->addContentItem(RT_hasObsContext, VT_Code, CODE_DCM_ObserverType, check));
        CHECK_RESULT(subTree->getCurrentContentItem().setCodeValue(CODE_DCM_Person, check));
        CHECK_RESULT(subTree->getCurrentContentItem().setAnnotationText("TID 1002 - Row 1"));
        /* TID 1002 (Observer Context) Row 2, i.e. included TID 1003 */
        CHECK_RESULT(observer.addContentItems(*subTree, check));
        /* if everything was OK, replace the content of this template by the new subtree */
        if (result.good())
            result = replaceObserver(subTree, PERSON_OBSERVER);
        else
            delete subTree;
    }
    return result;
}


OFCondition TID1002_ObserverContext::setDeviceObserver(const DeviceObserver &observer,
                                                       const OFBool check)
{
    OFCondition result = EC_MemoryExhausted;
    /* create a new subtree in order to "rollback" in case of error */
    DSRDocumentSubTree *subTree = new DSRDocumentSubTree;
    if (subTree != NULL)
    {
        /* TID 1002 (Observer Context) Row 1 */
        STORE_RESULT(subTree->addContentItem(RT_hasObsContext, VT_Code, CODE_DCM_ObserverType, check));
        CHECK_RESULT(subTree->getCurrentContentItem().setCodeValue(CODE_DCM_Device, check));
        CHECK_RESULT(subTree->getCurrentContentItem().setAnnotationText("TID 1002 - Row 1"));
        /* TID 1002 (Observer Context) Row 3, i.e. included TID 1004 */
        CHECK_RESULT(observer.addContentItems(*subTree, check));
        /* if everything was OK, replace the content of this template by the new subtree */
        if (result.good())
            result = replaceObserver(subTree, DEVICE_OBSERVER);
        else
            delete subTree;
    }
    return result;
}


// protected methods

OFCondition TID1002_ObserverContext::replaceObserver(DSRDocumentSubTree *subTree,
                                                     const size_t listEntry)
{
    OFCondition result = EC_IllegalParameter;
    if (subTree != NULL)
    {
        /* remember ID of the first content item (Row 1) */
        const NodeID firstNode = (subTree->gotoRoot() > 0) ? subTree->getNodeID() : 0;
        /* remove any previously set observer */
        clear();
        /* insert new subtree into the (empty) template */
        result = insertSubTree(subTree, AM_afterCurrent);
        /* store ID of the first content item, which also identifies the observer type */
        if (result.good())
            storeEntryInNodeList(listEntry, firstNode);
        else
            delete subTree;
    }
    return result;
}
