/*
 *
 *  Copyright (C) 2012-2026, OFFIS e.V.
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
 *  Purpose: main test program
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/oftest.h"

OFTEST_REGISTER(dcmsr_addItems);
OFTEST_REGISTER(dcmsr_getItems);
OFTEST_REGISTER(dcmsr_putStringRange);
OFTEST_REGISTER(dcmsr_addTreeNode_1);
OFTEST_REGISTER(dcmsr_addTreeNode_2);
OFTEST_REGISTER(dcmsr_addTreeNode_3);
OFTEST_REGISTER(dcmsr_addTreeNode_4);
OFTEST_REGISTER(dcmsr_addTreeNode_5);
OFTEST_REGISTER(dcmsr_addTreeNode_6);
OFTEST_REGISTER(dcmsr_replaceTreeNode);
OFTEST_REGISTER(dcmsr_getPosition);
OFTEST_REGISTER(dcmsr_positionCounter);
OFTEST_REGISTER(dcmsr_countChildNodes);
OFTEST_REGISTER(dcmsr_treeWithoutRoot);
OFTEST_REGISTER(dcmsr_copyTree);
OFTEST_REGISTER(dcmsr_assignTree);
OFTEST_REGISTER(dcmsr_cloneSubTree_1);
OFTEST_REGISTER(dcmsr_cloneSubTree_2);
OFTEST_REGISTER(dcmsr_extractSubTree);
OFTEST_REGISTER(dcmsr_gotoParentUntilRoot);
OFTEST_REGISTER(dcmsr_gotoAnnotatedTreeNode);
OFTEST_REGISTER(dcmsr_removeTreeNode);
OFTEST_REGISTER(dcmsr_extractTreeNode);
OFTEST_REGISTER(dcmsr_replaceTreeNodeWithSubTree);
OFTEST_REGISTER(dcmsr_navigateTreeNodes);
OFTEST_REGISTER(dcmsr_gotoFirstAndLastNode);
OFTEST_REGISTER(dcmsr_invalidTreeNodeOperations);
OFTEST_REGISTER(dcmsr_annotateTreeNode);
OFTEST_REGISTER(dcmsr_createTreeNodesInThreads);
OFTEST_REGISTER(dcmsr_treeNodeCounterOverflow);
OFTEST_REGISTER(dcmsr_parentNodeOfTreeNodes);
OFTEST_REGISTER(dcmsr_modifyTreeWithPartialCursor);
OFTEST_REGISTER(dcmsr_childNodesOfTreeNodes);
OFTEST_REGISTER(dcmsr_addNodeWithoutLastChild);
OFTEST_REGISTER(dcmsr_addContentItem_1);
OFTEST_REGISTER(dcmsr_addContentItem_2);
OFTEST_REGISTER(dcmsr_unknownValueType);
OFTEST_REGISTER(dcmsr_readInternalValueTypes);
OFTEST_REGISTER(dcmsr_addContentItem_3);
OFTEST_REGISTER(dcmsr_addContentItem_4);
OFTEST_REGISTER(dcmsr_includeTemplateAfterOverflow);
OFTEST_REGISTER(dcmsr_readDocTreeAfterOverflow);
OFTEST_REGISTER(dcmsr_childNodesAfterReading);
OFTEST_REGISTER(dcmsr_readInvalidByReferenceRelationship);
OFTEST_REGISTER(dcmsr_readContentItemBeforeChildNodes);
OFTEST_REGISTER(dcmsr_readAndSkipInvalidContentItems);
OFTEST_REGISTER(dcmsr_skipContentItemAfterOverflow);
OFTEST_REGISTER(dcmsr_copyContentItem);
OFTEST_REGISTER(dcmsr_contentItemFlags);
OFTEST_REGISTER(dcmsr_getCurrentNode);
OFTEST_REGISTER(dcmsr_compareNodes);
OFTEST_REGISTER(dcmsr_printObservationUID);
OFTEST_REGISTER(dcmsr_gotoNodeByValue);
OFTEST_REGISTER(dcmsr_gotoMatchingNode);
OFTEST_REGISTER(dcmsr_gotoNamedNode);
OFTEST_REGISTER(dcmsr_gotoNamedChildNode);
OFTEST_REGISTER(dcmsr_gotoNamedNodeInSubTree);
OFTEST_REGISTER(dcmsr_gotoAnnotatedNode);
OFTEST_REGISTER(dcmsr_createDocSubTree);
OFTEST_REGISTER(dcmsr_copyDocSubTree);
OFTEST_REGISTER(dcmsr_copyDocSubTreeWithByReference);
OFTEST_REGISTER(dcmsr_cloneDocSubTree);
OFTEST_REGISTER(dcmsr_insertDocSubTree_1);
OFTEST_REGISTER(dcmsr_insertDocSubTree_2);
OFTEST_REGISTER(dcmsr_insertDocSubTree_3);
OFTEST_REGISTER(dcmsr_removeDocSubTree);
OFTEST_REGISTER(dcmsr_extractDocSubTree_1);
OFTEST_REGISTER(dcmsr_extractDocSubTree_2);
OFTEST_REGISTER(dcmsr_extractAndInsertDocSubTree_1);
OFTEST_REGISTER(dcmsr_extractAndInsertDocSubTree_2);
OFTEST_REGISTER(dcmsr_setAndGetPatientData);
OFTEST_REGISTER(dcmsr_setSpecificCharacterSet);
OFTEST_REGISTER(dcmsr_changeDocumentType_1);
OFTEST_REGISTER(dcmsr_changeDocumentType_2);
OFTEST_REGISTER(dcmsr_setDocumentTree);
OFTEST_REGISTER(dcmsr_readCodingSchemeIdentificationWithWrongTag);
OFTEST_REGISTER(dcmsr_getRootTemplateIdentification);
OFTEST_REGISTER(dcmsr_checkRootConceptName);
OFTEST_REGISTER(dcmsr_readXMLWithEmptyPatientData);
OFTEST_REGISTER(dcmsr_readByReferenceRelationshipNotAllowed);
OFTEST_REGISTER(dcmsr_checkAndCollectInstances);
OFTEST_REGISTER(dcmsr_checkEvidence);
OFTEST_REGISTER(dcmsr_rootTemplate);
OFTEST_REGISTER(dcmsr_subTemplate_1);
OFTEST_REGISTER(dcmsr_subTemplate_2);
OFTEST_REGISTER(dcmsr_subTemplate_3);
OFTEST_REGISTER(dcmsr_createExpandedTree);
OFTEST_REGISTER(dcmsr_createExpandedTreeWithNestedTemplates);
OFTEST_REGISTER(dcmsr_collectReferencedCompositeObjects);
OFTEST_REGISTER(dcmsr_templateWithByReferenceRelationship_1);
OFTEST_REGISTER(dcmsr_templateWithByReferenceRelationship_2);
OFTEST_REGISTER(dcmsr_templateWithByReferenceRelationship_3);
OFTEST_REGISTER(dcmsr_countChildNodesInTemplates);
OFTEST_REGISTER(dcmsr_validCompleteOrEmptyCode);
OFTEST_REGISTER(dcmsr_setCodeValueType);
OFTEST_REGISTER(dcmsr_determineCodeValueType);
OFTEST_REGISTER(dcmsr_writeCodeSequence);
OFTEST_REGISTER(dcmsr_compareCodedEntry);
OFTEST_REGISTER(dcmsr_hasCodingScheme);
OFTEST_REGISTER(dcmsr_getDefaultCodingSchemeVersion);
OFTEST_REGISTER(dcmsr_useBasicCodedEntry);
OFTEST_REGISTER(dcmsr_createMonochromeIconImage);
OFTEST_REGISTER(dcmsr_createColorIconImage);
OFTEST_REGISTER(dcmsr_setNumericMeasurementValue);
OFTEST_REGISTER(dcmsr_emptyMeasurementValueSequence);
OFTEST_REGISTER(dcmsr_setAndGetFloatingPointRepresentation);
OFTEST_REGISTER(dcmsr_setAndGetRationalRepresentation);
OFTEST_REGISTER(dcmsr_findCodedEntryWithDuplicates);
OFTEST_REGISTER(dcmsr_findCodedEntryInCodingSchemes);
OFTEST_REGISTER(dcmsr_getCodedEntryWithLongCodeValue);
OFTEST_REGISTER(dcmsr_getCodedEntryOfLanguage);
OFTEST_REGISTER(dcmsr_CID29e_AcquisitionModality);
OFTEST_REGISTER(dcmsr_CID42_NumericValueQualifier);
OFTEST_REGISTER(dcmsr_CID244e_Laterality);
OFTEST_REGISTER(dcmsr_CID4031e_CommonAnatomicRegion);
OFTEST_REGISTER(dcmsr_CID7445_DeviceParticipatingRole);
OFTEST_REGISTER(dcmsr_CID10013e_CTAcquisitionType);
OFTEST_REGISTER(dcmsr_CID10033e_CTReconstructionAlgorithm);
OFTEST_REGISTER(dcmsr_TID1001_ObservationContext);
OFTEST_REGISTER(dcmsr_TID1002_ObserverContext);
OFTEST_REGISTER(dcmsr_TID1003_PersonObserverValue);
OFTEST_REGISTER(dcmsr_TID1004_DeviceObserverValue);
OFTEST_REGISTER(dcmsr_TID1204_LanguageOfContentItemAndDescendants);
OFTEST_REGISTER(dcmsr_TID1411_VolumetricROIMeasurements);
OFTEST_REGISTER(dcmsr_TID1500_MeasurementReport);
OFTEST_REGISTER(dcmsr_TID1500_MeasurementReport_minimal);
OFTEST_REGISTER(dcmsr_TID1501_MeasurementGroup);
OFTEST_REGISTER(dcmsr_TID1600_ImageLibrary);
OFTEST_REGISTER(dcmsr_CMR_SRNumericMeasurementValue);
OFTEST_REGISTER(dcmsr_CMR_SRNumericMeasurementValueWithUnits_baselineGroup);
OFTEST_REGISTER(dcmsr_CMR_SRNumericMeasurementValueWithUnits_definedGroup);
OFTEST_REGISTER(dcmsr_getFullNodePath);
OFTEST_MAIN("dcmsr")
