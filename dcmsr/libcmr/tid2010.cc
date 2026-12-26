/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class TID2010_KeyObjectSelection
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/tid2010.h"
#include "dcmtk/dcmsr/cmr/logger.h"
#include "dcmtk/dcmsr/codes/dcm.h"
#include "dcmtk/dcmsr/dsrtpltn.h"
#include "dcmtk/dcmsr/dsrimgtn.h"
#include "dcmtk/dcmsr/dsrwavtn.h"
#include "dcmtk/dcmsr/dsrcomtn.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctagnam.h"
#include "dcmtk/dcmdata/dcuid.h"


// helper macros for checking the return value of API calls
#define CHECK_RESULT(call) if (result.good()) result = call
#define STORE_RESULT(call) result = call
#define GOOD_RESULT(call) if (result.good()) call
#define BAD_RESULT(call) if (result.bad()) call

// index positions in node list (makes source code more readable),
// the order of the entries has to follow the order of the rows in the template table
#define KEY_OBJECT_SELECTION          0
#define LAST_DOCUMENT_TITLE_MODIFIER  1
#define DOCUMENT_TITLE_MODIFIER_7011  2
#define DOCUMENT_TITLE_MODIFIER_7012  3
#define LAST_PROCEDURE_CODE           4
#define LANGUAGE                      5
#define LAST_OBSERVER_CONTEXT         6
#define KEY_OBJECT_DESCRIPTION        7
#define LAST_OBJECT_REFERENCE         8
#define NUMBER_OF_LIST_ENTRIES        9

// general information on TID 2010 (Key Object Selection)
#define TEMPLATE_NUMBER      "2010"
#define MAPPING_RESOURCE     "DCMR"
#define MAPPING_RESOURCE_UID UID_DICOMContentMappingResource
#define TEMPLATE_TYPE        OFFalse  /* non-extensible */
#define TEMPLATE_ORDER       OFFalse  /* non-significant */


// conditions constants
makeOFConditionConst(CMR_EC_NoKeyObjectSelection,     OFM_dcmsr_cmr, 2010, OF_error, "No Key Object Selection");
makeOFConditionConst(CMR_EC_WrongDocumentTitle,       OFM_dcmsr_cmr, 2011, OF_error, "Wrong Document Title");
makeOFConditionConst(CMR_EC_UnsupportedDocumentTitle, OFM_dcmsr_cmr, 2012, OF_error, "Unsupported Document Title");
makeOFConditionConst(CMR_EC_DuplicateObjectReference, OFM_dcmsr_cmr, 2013, OF_ok,    "Duplicate Object Reference");


// report a warning (and some details on debug level) about an invalid coded entry
static void reportInvalidCode(const DSRCodedEntryValue &codedEntry,
                              const DSRBasicCodedEntry &conceptName,
                              const char *annotationText)
{
    DCMSR_CMR_WARN("Cannot add '" << conceptName.CodeMeaning << "' content item (" << annotationText << ") ... invalid code");
    DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_CodeValue) << " is \"" << codedEntry.getCodeValue() << "\"");
    DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_CodingSchemeDesignator) << " is \"" << codedEntry.getCodingSchemeDesignator() << "\"");
    DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_CodeMeaning) << " is \"" << codedEntry.getCodeMeaning() << "\"");
}


// report a warning (and some details on debug level) about an invalid object reference
template<typename T>
static void reportInvalidReference(const T &referenceValue,
                                   const char *valueTypeName,
                                   const char *annotationText)
{
    T tempValue;
    /* check whether the SOP Class UID is the reason (using the check of the given value type) */
    if (tempValue.setSOPClassUID(referenceValue.getSOPClassUID(), OFTrue /*check*/).bad())
    {
        DCMSR_CMR_WARN("Cannot add " << valueTypeName << " content item (" << annotationText << ") ... wrong SOP Class");
        DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_ReferencedSOPClassUID) << " is \"" << referenceValue.getSOPClassUID()
            << "\", which is invalid or not allowed for this value type");
    } else {
        DCMSR_CMR_WARN("Cannot add " << valueTypeName << " content item (" << annotationText << ") ... invalid value");
        DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_ReferencedSOPClassUID) << " is \"" << referenceValue.getSOPClassUID() << "\"");
        DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_ReferencedSOPInstanceUID) << " is \"" << referenceValue.getSOPInstanceUID() << "\"");
    }
}


// check whether an identical object reference already exists (below the given node)
template<typename N, typename T>
static OFBool hasIdenticalReference(DSRDocumentTreeNodeCursor &cursor,
                                    const DSRTypes::E_ValueType valueType,
                                    const T &referenceValue)
{
    OFBool result = OFFalse;
    /* iterate over all child nodes, i.e. TID 2010 - Row 2 to 10 */
    if (cursor.gotoChild())
    {
        do {
            const DSRDocumentTreeNode *node = cursor.getNode();
            if ((node != NULL) && (node->getRelationshipType() == DSRTypes::RT_contains) && (node->getValueType() == valueType))
                result = (OFstatic_cast(const N *, node)->getValue() == referenceValue);
        } while (!result && cursor.gotoNext());
    }
    return result;
}


// report details on an identical object reference (on debug level)
template<typename T>
static void reportDuplicateReference(const T &referenceValue,
                                     const char *valueTypeName,
                                     const char *annotationText)
{
    DCMSR_CMR_DEBUG("Not adding " << valueTypeName << " content item (" << annotationText << ") ... identical reference already exists");
    DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_ReferencedSOPClassUID) << " is \"" << referenceValue.getSOPClassUID() << "\"");
    DCMSR_CMR_DEBUG("Value of " << DcmTagWithName(DCM_ReferencedSOPInstanceUID) << " is \"" << referenceValue.getSOPInstanceUID() << "\"");
}


TID2010_KeyObjectSelection::TID2010_KeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                                       const OFBool check)
  : DSRRootTemplate(DT_KeyObjectSelectionDocument, TEMPLATE_NUMBER, MAPPING_RESOURCE, MAPPING_RESOURCE_UID),
    Language(new TID1204_LanguageOfContentItemAndDescendants()),
    ObserverContext(new TID1002_ObserverContext())
{
    setExtensible(TEMPLATE_TYPE);
    setOrderSignificant(TEMPLATE_ORDER);
    /* need to store position of various content items */
    reserveEntriesInNodeList(NUMBER_OF_LIST_ENTRIES, OFTrue /*initialize*/);
    /* if specified, create an initial document */
    if (title.hasSelectedValue())
        createKeyObjectSelection(title, check);
}


void TID2010_KeyObjectSelection::clear()
{
    DSRRootTemplate::clear();
    Language->clear();
    /* forget about all further instances of TID 1002 (if any) */
    ObserverContext = DSRSharedSubTemplate(new TID1002_ObserverContext());
}


OFBool TID2010_KeyObjectSelection::isValid() const
{
    OFBool result = DSRRootTemplate::isValid() && hasObjectReferences();
    /* the document title modifier from CID 7012 is required for "Best In Set" */
    if (result && (getEntryFromNodeList(DOCUMENT_TITLE_MODIFIER_7012) == 0))
    {
        DSRDocumentTreeNodeCursor cursor(getRoot());
        if ((gotoEntryFromNodeList(cursor, KEY_OBJECT_SELECTION) > 0) && cursor.isValid())
            result = (cursor.getNode()->getConceptName() != CODE_DCM_BestInSet);
    }
    /* check included templates (if any content items are present) */
    return result &&
           (Language->isEmpty() || Language->isValid()) &&
           (ObserverContext->isEmpty() || ObserverContext->isValid());
}


OFBool TID2010_KeyObjectSelection::hasDocumentTitleModifier() const
{
    /* check for content item at TID 2010 (Key Object Selection) Row 2, 3 or 4 */
    return (getEntryFromNodeList(LAST_DOCUMENT_TITLE_MODIFIER) > 0) ||
           (getEntryFromNodeList(DOCUMENT_TITLE_MODIFIER_7011) > 0) ||
           (getEntryFromNodeList(DOCUMENT_TITLE_MODIFIER_7012) > 0);
}


OFBool TID2010_KeyObjectSelection::hasProcedureCode() const
{
    /* check for content item at TID 2010 (Key Object Selection) Row 4b */
    return (getEntryFromNodeList(LAST_PROCEDURE_CODE) > 0);
}


OFBool TID2010_KeyObjectSelection::hasKeyObjectDescription() const
{
    /* check for content item at TID 2010 (Key Object Selection) Row 7 */
    return (getEntryFromNodeList(KEY_OBJECT_DESCRIPTION) > 0);
}


OFBool TID2010_KeyObjectSelection::hasObjectReferences() const
{
    /* check for content item at TID 2010 (Key Object Selection) Row 8, 9 or 10 */
    return (getEntryFromNodeList(LAST_OBJECT_REFERENCE) > 0);
}


OFCondition TID2010_KeyObjectSelection::getDocumentTitle(DSRCodedEntryValue &titleCode)
{
    OFCondition result = EC_Normal;
    /* go to content item at TID 2010 (Key Object Selection) Row 1 */
    if (gotoEntryFromNodeList(this, KEY_OBJECT_SELECTION) > 0)
    {
        titleCode = getCurrentContentItem().getConceptName();
    } else {
        /* in case of error, clear the result variable */
        titleCode.clear();
        result = SR_EC_ContentItemNotFound;
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::createNewKeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                                                    const OFBool check)
{
    clear();
    /* TID 2010 (Key Object Selection) Row 1 ff. */
    return createKeyObjectSelection(title, check);
}


OFCondition TID2010_KeyObjectSelection::addDocumentTitleModifier(const DSRCodedEntryValue &modifier,
                                                                 const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a valid coded entry */
    if (!modifier.isEmpty())
    {
        if (!check || modifier.isValid())
        {
            /* TID 2010 (Key Object Selection) Row 2 */
            STORE_RESULT(addContentItemInTableOrder(LAST_DOCUMENT_TITLE_MODIFIER, RT_hasConceptMod, VT_Code, CODE_DCM_DocumentTitleModifier, check));
            CHECK_RESULT(getCurrentContentItem().setCodeValue(modifier, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 2"));
            /* store ID of recently added node for later use */
            GOOD_RESULT(storeEntryInNodeList(LAST_DOCUMENT_TITLE_MODIFIER, getNodeID()));
        } else {
            reportInvalidCode(modifier, CODE_DCM_DocumentTitleModifier, "TID 2010 - Row 2");
            result = SR_EC_InvalidValue;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::setDocumentTitleModifier(const CID7011_RejectedForQualityReason &modifier,
                                                                 const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a coded entry */
    if (modifier.hasSelectedValue())
    {
        DSRCodedEntryValue titleCode;
        STORE_RESULT(getDocumentTitle(titleCode));
        if (result.good())
        {
            /* check whether the document title allows for this content item */
            if ((titleCode == CODE_DCM_RejectedForQualityReasons) || (titleCode == CODE_DCM_QualityIssue))
            {
                /* TID 2010 (Key Object Selection) Row 3 */
                if (gotoEntryFromNodeList(this, DOCUMENT_TITLE_MODIFIER_7011) > 0)
                {
                    /* replace the value of the existing content item */
                    result = getCurrentContentItem().setCodeValue(modifier, check);
                } else {
                    STORE_RESULT(addContentItemInTableOrder(DOCUMENT_TITLE_MODIFIER_7011, RT_hasConceptMod, VT_Code, CODE_DCM_DocumentTitleModifier, check));
                    CHECK_RESULT(getCurrentContentItem().setCodeValue(modifier, check));
                    CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 3"));
                    /* store ID of recently added node for later use */
                    GOOD_RESULT(storeEntryInNodeList(DOCUMENT_TITLE_MODIFIER_7011, getNodeID()));
                }
            } else
                result = CMR_EC_WrongDocumentTitle;
        } else
            result = CMR_EC_NoKeyObjectSelection;
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::setDocumentTitleModifier(const CID7012_BestInSet &modifier,
                                                                 const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a coded entry */
    if (modifier.hasSelectedValue())
    {
        DSRCodedEntryValue titleCode;
        STORE_RESULT(getDocumentTitle(titleCode));
        if (result.good())
        {
            /* check whether the document title allows for this content item */
            if (titleCode == CODE_DCM_BestInSet)
            {
                /* TID 2010 (Key Object Selection) Row 4 */
                if (gotoEntryFromNodeList(this, DOCUMENT_TITLE_MODIFIER_7012) > 0)
                {
                    /* replace the value of the existing content item */
                    result = getCurrentContentItem().setCodeValue(modifier, check);
                } else {
                    STORE_RESULT(addContentItemInTableOrder(DOCUMENT_TITLE_MODIFIER_7012, RT_hasConceptMod, VT_Code, CODE_DCM_DocumentTitleModifier, check));
                    CHECK_RESULT(getCurrentContentItem().setCodeValue(modifier, check));
                    CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 4"));
                    /* store ID of recently added node for later use */
                    GOOD_RESULT(storeEntryInNodeList(DOCUMENT_TITLE_MODIFIER_7012, getNodeID()));
                }
            } else
                result = CMR_EC_WrongDocumentTitle;
        } else
            result = CMR_EC_NoKeyObjectSelection;
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addProcedureCode(const DSRCodedEntryValue &procedureCode,
                                                         const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a valid coded entry */
    if (!procedureCode.isEmpty())
    {
        if (!check || procedureCode.isValid())
        {
            /* TID 2010 (Key Object Selection) Row 4b */
            STORE_RESULT(addContentItemInTableOrder(LAST_PROCEDURE_CODE, RT_hasConceptMod, VT_Code, CODE_DCM_ProcedureCode, check));
            CHECK_RESULT(getCurrentContentItem().setCodeValue(procedureCode, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 4b"));
            /* store ID of recently added node for later use */
            GOOD_RESULT(storeEntryInNodeList(LAST_PROCEDURE_CODE, getNodeID()));
        } else {
            reportInvalidCode(procedureCode, CODE_DCM_ProcedureCode, "TID 2010 - Row 4b");
            result = SR_EC_InvalidValue;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::setLanguage(const CID5000_Language &language,
                                                    const OFBool check)
{
    OFCondition result = CMR_EC_NoKeyObjectSelection;
    /* make sure that the included template is part of the tree (i.e. the key object selection has been created) */
    if (getEntryFromNodeList(LANGUAGE) > 0)
    {
        /* TID 2010 (Key Object Selection) Row 5 */
        result = getLanguage().setLanguage(language, CID5001_Country(), check);
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addPersonObserver(const PersonObserver &observer,
                                                          const OFBool check)
{
    /* TID 2010 (Key Object Selection) Row 6, i.e. included TID 1002 */
    OFCondition result = addObserverContext();
    CHECK_RESULT(OFstatic_cast(TID1002_ObserverContext *, ObserverContext.get())->setPersonObserver(observer, check));
    return result;
}


OFCondition TID2010_KeyObjectSelection::addDeviceObserver(const DeviceObserver &observer,
                                                          const OFBool check)
{
    /* TID 2010 (Key Object Selection) Row 6, i.e. included TID 1002 */
    OFCondition result = addObserverContext();
    CHECK_RESULT(OFstatic_cast(TID1002_ObserverContext *, ObserverContext.get())->setDeviceObserver(observer, check));
    return result;
}


OFCondition TID2010_KeyObjectSelection::setKeyObjectDescription(const OFString &description,
                                                                const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a value */
    if (!description.empty())
    {
        /* TID 2010 (Key Object Selection) Row 7 */
        if (gotoEntryFromNodeList(this, KEY_OBJECT_DESCRIPTION) > 0)
        {
            /* replace the value of the existing content item */
            result = getCurrentContentItem().setStringValue(description, check);
        } else {
            STORE_RESULT(addContentItemInTableOrder(KEY_OBJECT_DESCRIPTION, RT_contains, VT_Text, CODE_DCM_KeyObjectDescription, check));
            if (result.good())
            {
                result = getCurrentContentItem().setStringValue(description, check);
                CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 7"));
                /* store ID of recently added node for later use (or remove it in case of error) */
                if (result.good())
                    storeEntryInNodeList(KEY_OBJECT_DESCRIPTION, getNodeID());
                else
                    removeCurrentContentItem();
            }
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addImageReference(const DSRImageReferenceValue &imageRef,
                                                          const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a valid reference */
    if (!imageRef.isEmpty())
    {
        DSRDocumentTreeNodeCursor cursor(getRoot());
        /* check whether an identical reference already exists */
        if ((gotoEntryFromNodeList(cursor, KEY_OBJECT_SELECTION) > 0) && hasIdenticalReference<DSRImageTreeNode>(cursor, VT_Image, imageRef))
        {
            reportDuplicateReference(imageRef, "IMAGE", "TID 2010 - Row 8");
            result = CMR_EC_DuplicateObjectReference;
        }
        else if (!check || imageRef.isValid())
        {
            /* TID 2010 (Key Object Selection) Row 8 */
            STORE_RESULT(addContentItemInTableOrder(LAST_OBJECT_REFERENCE, RT_contains, VT_Image, DSRCodedEntryValue(), check));
            CHECK_RESULT(getCurrentContentItem().setImageReference(imageRef, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 8"));
            /* store ID of recently added node for later use */
            GOOD_RESULT(storeEntryInNodeList(LAST_OBJECT_REFERENCE, getNodeID()));
        } else {
            reportInvalidReference(imageRef, "IMAGE", "TID 2010 - Row 8");
            result = SR_EC_InvalidValue;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addWaveformReference(const DSRWaveformReferenceValue &waveformRef,
                                                             const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a valid reference */
    if (!waveformRef.isEmpty())
    {
        DSRDocumentTreeNodeCursor cursor(getRoot());
        /* check whether an identical reference already exists */
        if ((gotoEntryFromNodeList(cursor, KEY_OBJECT_SELECTION) > 0) && hasIdenticalReference<DSRWaveformTreeNode>(cursor, VT_Waveform, waveformRef))
        {
            reportDuplicateReference(waveformRef, "WAVEFORM", "TID 2010 - Row 9");
            result = CMR_EC_DuplicateObjectReference;
        }
        else if (!check || waveformRef.isValid())
        {
            /* TID 2010 (Key Object Selection) Row 9 */
            STORE_RESULT(addContentItemInTableOrder(LAST_OBJECT_REFERENCE, RT_contains, VT_Waveform, DSRCodedEntryValue(), check));
            CHECK_RESULT(getCurrentContentItem().setWaveformReference(waveformRef, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 9"));
            /* store ID of recently added node for later use */
            GOOD_RESULT(storeEntryInNodeList(LAST_OBJECT_REFERENCE, getNodeID()));
        } else {
            reportInvalidReference(waveformRef, "WAVEFORM", "TID 2010 - Row 9");
            result = SR_EC_InvalidValue;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addCompositeReference(const DSRCompositeReferenceValue &compositeRef,
                                                              const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a valid reference */
    if (!compositeRef.isEmpty())
    {
        DSRDocumentTreeNodeCursor cursor(getRoot());
        /* check whether an identical reference already exists */
        if ((gotoEntryFromNodeList(cursor, KEY_OBJECT_SELECTION) > 0) && hasIdenticalReference<DSRCompositeTreeNode>(cursor, VT_Composite, compositeRef))
        {
            reportDuplicateReference(compositeRef, "COMPOSITE", "TID 2010 - Row 10");
            result = CMR_EC_DuplicateObjectReference;
        }
        else if (!check || compositeRef.isValid())
        {
            /* TID 2010 (Key Object Selection) Row 10 */
            STORE_RESULT(addContentItemInTableOrder(LAST_OBJECT_REFERENCE, RT_contains, VT_Composite, DSRCodedEntryValue(), check));
            CHECK_RESULT(getCurrentContentItem().setCompositeReference(compositeRef, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 10"));
            /* store ID of recently added node for later use */
            GOOD_RESULT(storeEntryInNodeList(LAST_OBJECT_REFERENCE, getNodeID()));
        } else {
            reportInvalidReference(compositeRef, "COMPOSITE", "TID 2010 - Row 10");
            result = SR_EC_InvalidValue;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addObjectReference(DcmItem &dataset,
                                                           const ReferencedObjectType objectType,
                                                           const OFBool check)
{
    DSRCompositeReferenceValue objectRef;
    /* get SOP Class UID and SOP Instance UID from the dataset (checked later) */
    OFCondition result = objectRef.setReference(dataset, OFFalse /*check*/);
    if (result.good())
        result = addObjectReference(objectRef, objectType, check);
    return result;
}


OFCondition TID2010_KeyObjectSelection::addObjectReference(const DSRCompositeReferenceValue &objectRef,
                                                           const ReferencedObjectType objectType,
                                                           const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that the mandatory values are non-empty (checked for validity later) */
    if (!objectRef.isEmpty())
    {
        ReferencedObjectType type = objectType;
        /* determine type of the referenced object (if needed) */
        if (type == autoDetect)
        {
            type = OtherCompositeObject;
            DcmUIDProperties properties;
            /* only use IMAGE or WAVEFORM for SOP Classes from the DICOM standard (no drafts) */
            if (dcmGetPropertiesOfUID(objectRef.getSOPClassUID().c_str(), properties) &&
                (properties.standard == EUS_DICOM) && (properties.validity != EUV_Draft))
            {
                if (properties.iodType == EUIT_Image)
                    type = ImageObject;
                else if (properties.iodType == EUIT_Waveform)
                    type = WaveformObject;
            }
        }
        /* add the reference with the appropriate value type */
        switch (type)
        {
            case ImageObject:
                result = addImageReference(DSRImageReferenceValue(objectRef.getSOPClassUID(), objectRef.getSOPInstanceUID(), OFFalse /*check*/), check);
                break;
            case WaveformObject:
                result = addWaveformReference(DSRWaveformReferenceValue(objectRef.getSOPClassUID(), objectRef.getSOPInstanceUID(), OFFalse /*check*/), check);
                break;
            default:
                result = addCompositeReference(objectRef, check);
                break;
        }
    }
    return result;
}


// protected methods

OFCondition TID2010_KeyObjectSelection::createKeyObjectSelection(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                                                 const OFBool check)
{
    OFCondition result = EC_IllegalParameter;
    /* make sure that there is a coded entry */
    if (title.hasSelectedValue())
    {
        /* the included template TID 1600 (Image Library) is not yet supported */
        if (title.getSelectedValue() == CODE_DCM_ManifestWithDescription)
            result = CMR_EC_UnsupportedDocumentTitle;
        /* reassure that the document is definitely empty */
        else if (isEmpty())
        {
            /* TID 2010 (Key Object Selection) Row 1 */
            STORE_RESULT(addContentItem(RT_isRoot, VT_Container, title, check));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 1"));
            /* store ID of root node for later use */
            GOOD_RESULT(storeEntryInNodeList(KEY_OBJECT_SELECTION, getNodeID()));
            /* TID 2010 (Key Object Selection) Row 5 */
            CHECK_RESULT(includeTemplate(Language, AM_belowCurrent, RT_hasConceptMod));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 5"));
            GOOD_RESULT(storeEntryInNodeList(LANGUAGE, getNodeID()));
            /* TID 2010 (Key Object Selection) Row 6 */
            CHECK_RESULT(includeTemplate(ObserverContext, AM_afterCurrent, RT_hasObsContext));
            CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 6"));
            GOOD_RESULT(storeEntryInNodeList(LAST_OBSERVER_CONTEXT, getNodeID()));
            /* if anything went wrong, clear the document */
            BAD_RESULT(clear());
        } else
            result = SR_EC_InvalidTemplateStructure;
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addObserverContext()
{
    OFCondition result = CMR_EC_NoKeyObjectSelection;
    /* make sure that the current instance of TID 1002 is part of the tree (i.e. the key object selection has been created) */
    if (getEntryFromNodeList(LAST_OBSERVER_CONTEXT) > 0)
    {
        result = EC_Normal;
        /* a new instance is only needed if the current one is non-empty */
        if (!ObserverContext->isEmpty())
        {
            /* create new instance of TID 1002 (Observer Context) */
            DSRSharedSubTemplate subTempl(new TID1002_ObserverContext());
            if (subTempl)
            {
                /* go to the last instance of TID 1002 */
                if (gotoEntryFromNodeList(this, LAST_OBSERVER_CONTEXT) > 0)
                {
                    /* and add the new instance after it (TID 2010 - Row 6) */
                    STORE_RESULT(includeTemplate(subTempl, AM_afterCurrent, RT_hasObsContext));
                    CHECK_RESULT(getCurrentContentItem().setAnnotationText("TID 2010 - Row 6"));
                    GOOD_RESULT(storeEntryInNodeList(LAST_OBSERVER_CONTEXT, getNodeID()));
                    /* finally, store (shared) reference to new instance */
                    GOOD_RESULT(ObserverContext = subTempl);
                } else
                    result = SR_EC_ContentItemNotFound;
            } else
                result = EC_MemoryExhausted;
        }
    }
    return result;
}


OFCondition TID2010_KeyObjectSelection::addContentItemInTableOrder(const size_t lastPos,
                                                                   const E_RelationshipType relationshipType,
                                                                   const E_ValueType valueType,
                                                                   const DSRCodedEntryValue &conceptName,
                                                                   const OFBool check)
{
    OFCondition result = CMR_EC_NoKeyObjectSelection;
    /* make sure that the document exists */
    if (getEntryFromNodeList(KEY_OBJECT_SELECTION) > 0)
    {
        E_AddMode addMode = AM_afterCurrent;
        /* go to the last existing content item of the preceding rows (excluding Row 1) */
        if (gotoLastEntryFromNodeList(this, lastPos, KEY_OBJECT_SELECTION + 1) == 0)
        {
            /* if there is none, add the new content item as the first child of the root */
            gotoEntryFromNodeList(this, KEY_OBJECT_SELECTION);
            addMode = AM_belowCurrentBeforeFirstChild;
        }
        NodeID nodeID = 0;
        STORE_RESULT(createAndAddContentItem(relationshipType, valueType, addMode, nodeID));
        if (result.good() && !conceptName.isEmpty())
        {
            /* use a more appropriate error code than the one returned */
            if (getCurrentContentItem().setConceptName(conceptName, check).bad())
            {
                removeCurrentContentItem();
                result = SR_EC_InvalidConceptName;
            }
        }
    }
    return result;
}
