/*
 *
 *  Copyright (C) 2014-2026, J. Riesmeier, Oldenburg, Germany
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
 *    test program for classes DSRDocumentTree, DSRDocumentSubTree, DSRDocumentTreeNode
 *    and DSRContentItem
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsrdncsr.h"
#include "dcmtk/dcmsr/dsrtpltn.h"
#include "dcmtk/dcmsr/dsrreftn.h"
#include "dcmtk/dcmsr/dsrimgtn.h"
#include "dcmtk/dcmsr/dsrnumtn.h"
#include "dcmtk/dcmsr/dsrtextn.h"
#include "dcmtk/dcmsr/dsrstpl.h"
#include "dcmtk/dcmsr/dsrunktn.h"

#include "dcmtk/dcmdata/dcbytstr.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/ofstd/oflimits.h"
#include "dcmtk/ofstd/ofstream.h"

#include "tsrhelp.h"


OFTEST(dcmsr_addContentItem)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.hasConstraintChecker());
    /* then, try to add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    /* add content item with given pointer */
    DSRNumTreeNode *numNode = new DSRNumTreeNode(DSRTypes::RT_contains);
    OFCHECK(tree.addContentItem(numNode, DSRTypes::AM_belowCurrent).good());
    if (numNode != NULL)
    {
        OFCHECK(numNode->getRelationshipType() == DSRTypes::RT_contains);
        OFCHECK(numNode->getValueType() == DSRTypes::VT_Num);
        OFCHECK(numNode->setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
        OFCHECK(numNode->setValue("1.5", DSRCodedEntryValue("cm", "UCUM", "centimeter")).good());
        OFCHECK(numNode->setRationalRepresentation(3, 2).good());
        OFCHECK(numNode->setFloatingPointRepresentation(1.5).good());
        /* the following code usually implies "Measurement not available", but this is only a test */
        OFCHECK(numNode->setNumericValueQualifier(DSRCodedEntryValue("114006", "DCM", "Measurement failure")).good());
    } else
        OFCHECK_FAIL("could not create new NUM content item");
    /* try to add content items that should fail */
    OFCHECK(tree.addContentItem(NULL).bad());
    OFCHECK(tree.addContentItem(DSRTypes::createDocumentTreeNode(DSRTypes::RT_hasProperties, DSRTypes::VT_Text), DSRTypes::AM_afterCurrent, OFTrue /*deleteIfFail*/).bad());
    OFCHECK(tree.addContentItem(DSRTypes::RT_unknown, DSRTypes::VT_Text) == 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) == 0);
    /* NB: this test does not always delete allocated memory (if adding a node fails) */
}


OFTEST(dcmsr_addInvalidContentItem)
{
    /* first, create an empty document subtree */
    DSRDocumentSubTree tree;
    OFCHECK(!tree.hasConstraintChecker());
    /* then, try to add some invalid content items */
    OFCHECK(tree.addContentItem(DSRTypes::createDocumentTreeNode(DSRTypes::RT_hasProperties, DSRTypes::VT_byReference), DSRTypes::AM_afterCurrent, OFTrue /*deleteIfFail*/).bad());
    OFCHECK(tree.addContentItem(new DSRIncludedTemplateTreeNode(DSRSharedSubTemplate(NULL), DSRTypes::RT_contains), DSRTypes::AM_afterCurrent, OFTrue /*deleteIfFail*/).bad());
}


OFTEST(dcmsr_unknownValueType)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* the unknown value type has an internal defined term */
    OFCHECK(DSRTypes::definedTermToValueType("") == DSRTypes::VT_invalid);
    OFCHECK_EQUAL(OFString(DSRTypes::valueTypeToDefinedTerm(DSRTypes::VT_unknown)), "(unknown)");
    OFCHECK_EQUAL(OFString(DSRTypes::valueTypeToReadableName(DSRTypes::VT_unknown)), "unknown value type");
    /* create a content item with an unknown value type */
    DSRDocumentTreeNode *node = DSRTypes::createDocumentTreeNode(DSRTypes::RT_contains, DSRTypes::VT_unknown);
    if (node != NULL)
    {
        OFCHECK(node->getValueType() == DSRTypes::VT_unknown);
        OFCHECK(node->getRelationshipType() == DSRTypes::RT_contains);
        /* such a content item is never valid */
        OFCHECK(!node->isValid());
        OFCHECK(!node->hasValidValue());
        /* it can be printed */
        OFCHECK(node->setConceptName(DSRCodedEntryValue("121071", "DCM", "Finding")).good());
        OFOStringStream printStream;
        OFCHECK(node->print(printStream, 0 /*flags*/).good());
        OFSTRINGSTREAM_GETOFSTRING(printStream, printString)
        OFCHECK_EQUAL(printString, "contains (unknown):(,,\"Finding\")");
        /* but it cannot be written in XML format */
        OFOStringStream xmlStream;
        OFCHECK(node->writeXML(xmlStream, 0 /*flags*/) == SR_EC_UnknownValueType);
        OFSTRINGSTREAM_GETOFSTRING(xmlStream, xmlString)
        OFCHECK(xmlString.empty());
        /* but it can be cloned and compared */
        DSRDocumentTreeNode *newNode = node->clone();
        if (newNode != NULL)
        {
            OFCHECK(newNode->getValueType() == DSRTypes::VT_unknown);
            OFCHECK(*node == *newNode);
            delete newNode;
        } else
            OFCHECK_FAIL("could not clone content item with unknown value type");
        delete node;
    } else
        OFCHECK_FAIL("could not create content item with unknown value type");
    /* it cannot be added to a document tree with relationship content constraints */
    DSRDocumentTree tree(DSRTypes::DT_ComprehensiveSR);
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_unknown, DSRTypes::AM_belowCurrent) == 0);
    OFCHECK_EQUAL(tree.countNodes(), 1);
    /* but it can be added to a document subtree without constraint checker */
    DSRDocumentSubTree subTree;
    OFCHECK(subTree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(subTree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_unknown, DSRTypes::AM_belowCurrent) > 0);
    OFCHECK_EQUAL(subTree.countNodes(), 2);
    /* however, this subtree cannot be written in XML format */
    OFOStringStream xmlStream;
    OFCHECK(subTree.writeXML(xmlStream, 0 /*flags*/) == SR_EC_UnknownValueType);
    /* finally, the internal defined term is not accepted when reading a dataset */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(doc.getTree().addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")).good());
    OFCHECK(doc.getTree().getCurrentContentItem().setStringValue("text").good());
    DcmDataset dataset;
    DcmItem *ditem = NULL;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, ditem, 0 /*first item*/).good());
    if (ditem != NULL)
    {
        DSRDocument newDoc;
        OFCHECK(ditem->putAndInsertString(DCM_ValueType, "(unknown)").good());
        /* usually, the value is already rejected by the VR checker */
        OFCHECK(newDoc.read(dataset) == SR_EC_InvalidValue);
        /* but this check can be disabled */
        dcmEnableVRCheckerForStringValues.set(OFFalse);
        OFCHECK(newDoc.read(dataset) == SR_EC_UnknownValueType);
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_ignoreRelationshipConstraints) == SR_EC_UnknownValueType);
        dcmEnableVRCheckerForStringValues.set(OFTrue);
    } else
        OFCHECK_FAIL("could not find first item of ContentSequence in dataset");
}


OFTEST(dcmsr_readInternalValueTypes)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* check which value types are internal ones */
    OFCHECK(DSRTypes::isInternalValueType(DSRTypes::VT_invalid));
    OFCHECK(DSRTypes::isInternalValueType(DSRTypes::VT_unknown));
    OFCHECK(DSRTypes::isInternalValueType(DSRTypes::VT_byReference));
    OFCHECK(DSRTypes::isInternalValueType(DSRTypes::VT_includedTemplate));
    OFCHECK(!DSRTypes::isInternalValueType(DSRTypes::VT_Text));
    OFCHECK(!DSRTypes::isInternalValueType(DSRTypes::VT_Container));
    /* first, create a simple SR document and write it to a dataset */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(doc.getTree().addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")).good());
    OFCHECK(doc.getTree().getCurrentContentItem().setStringValue("text").good());
    DcmDataset dataset;
    DcmItem *ditem = NULL;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, ditem, 0 /*first item*/).good());
    if (ditem != NULL)
    {
        DSRDocument newDoc;
        /* the defined terms of the internal value types are not accepted when reading a dataset
         * (see dcmsr_unknownValueType for the internal type for unknown value types) */
        const char *definedTerms[] = { "(by-reference)", "(incl-template)" };
        for (size_t i = 0; i < 2; ++i)
        {
            OFCHECK(ditem->putAndInsertString(DCM_ValueType, definedTerms[i]).good());
            /* usually, the value is already rejected by the VR checker */
            OFCHECK(newDoc.read(dataset) == SR_EC_InvalidValue);
            /* but this check can be disabled */
            dcmEnableVRCheckerForStringValues.set(OFFalse);
            OFCHECK(newDoc.read(dataset) == SR_EC_UnknownValueType);
            OFCHECK(newDoc.read(dataset, DSRTypes::RF_ignoreRelationshipConstraints) == SR_EC_UnknownValueType);
            dcmEnableVRCheckerForStringValues.set(OFTrue);
        }
    } else
        OFCHECK_FAIL("could not find first item of ContentSequence in dataset");
}


OFTEST(dcmsr_addByReferenceRelationshipWithLoop)
{
    /* first, create an empty document subtree */
    DSRDocumentSubTree tree;
    OFCHECK(!tree.hasConstraintChecker());
    /* then, try to add some content items:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT  (refTarget)
     *   1.1.1  has properties CODE
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    const DSRTypes::NodeID refTarget = tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent);
    OFCHECK(refTarget > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent) > 0);
    /* creating a loop (reference to ancestor) should fail */
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, refTarget) == 0);
    /* the same applies to a reference to the content item itself */
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, tree.getNodeID()) == 0);
    OFCHECK_EQUAL(tree.countNodes(), 3);
}


// helper class providing access to protected methods of the class DSRTreeNode
class DocumentTreeNodeCounter
  : public DSRTreeNode
{
  public:
    static OFBool setNextNodeID(const NodeID nodeID)
    {
        return DSRTreeNode::setNextNodeID(nodeID);
    }
};


OFTEST(dcmsr_addContentItemWithoutUniqueNodeID)
{
    /* first, create an empty document subtree */
    DSRDocumentSubTree tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* set the tree node counter to its last valid value */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(OFnumeric_limits<DSRTypes::NodeID>::max() - 1));
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    /* no more identifiers can be created, so adding content items should fail */
    DSRDocumentTreeNode *node = new DSRTextTreeNode(DSRTypes::RT_contains);
    OFCHECK(tree.addContentItem(node, DSRTypes::AM_belowCurrent, OFTrue /*deleteIfFail*/) == SR_EC_CannotCreateUniqueNodeID);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent) == 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")) == SR_EC_CannotCreateUniqueNodeID);
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")) == SR_EC_CannotCreateUniqueNodeID);
    /* other reasons are still reported as before */
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_invalid, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")) == SR_EC_CannotAddContentItem);
    OFCHECK_EQUAL(tree.countNodes(), 1);
    /* restore the tree node counter, so content items can be added again:
     *   1    CONTAINER (root)
     *   1.1  contains TEXT  (nodeID)
     */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(nodeID));
    OFCHECK_EQUAL_ONCE(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent), nodeID);
    OFCHECK_EQUAL(tree.countNodes(), 2);
}


// helper class providing access to protected methods of the class DSRDocumentSubTree
class DocumentSubTreeWithTemplate
  : public DSRDocumentSubTree
{
  public:
    OFCondition addTemplate(const DSRSharedSubTemplate &subTemplate)
    {
        return includeTemplate(subTemplate);
    }
};


OFTEST(dcmsr_includeTemplateAfterOverflow)
{
    /* first, create an empty document subtree and a template */
    DocumentSubTreeWithTemplate tree;
    DSRSharedSubTemplate subTemplate(new DSRSubTemplate("1234", "99TEST"));
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* no more identifiers can be created, so including the template should fail */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(OFnumeric_limits<DSRTypes::NodeID>::max()));
    OFCHECK(tree.addTemplate(subTemplate) == SR_EC_CannotCreateUniqueNodeID);
    OFCHECK(tree.isEmpty());
    /* restore the tree node counter, so the template can be included again */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(nodeID));
    OFCHECK(tree.addTemplate(subTemplate).good());
    OFCHECK_EQUAL(tree.countNodes(), 1);
}


OFTEST(dcmsr_readDocTreeAfterOverflow)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with two content items:
     *   1    CONTAINER (root)
     *   1.1  contains TEXT "Finding"
     */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("121071", "DCM", "Finding")).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("some text").good());
    /* and write it to a dataset */
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    DSRDocument newDoc;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* no more identifiers can be created, so reading the root content item should fail */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(OFnumeric_limits<DSRTypes::NodeID>::max()));
    OFCHECK(newDoc.read(dataset) == SR_EC_CannotCreateUniqueNodeID);
    OFCHECK(newDoc.getTree().isEmpty());
    /* only one more identifier can be created, so reading the child content item fails */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(OFnumeric_limits<DSRTypes::NodeID>::max() - 1));
    OFCHECK(newDoc.read(dataset) == SR_EC_CannotCreateUniqueNodeID);
    /* restore the tree node counter, so the document can be read again */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(nodeID));
    OFCHECK(newDoc.read(dataset).good());
    OFCHECK_EQUAL(newDoc.getTree().countNodes(), 2);
    OFCHECK(checkParentNodes(newDoc.getTree()));
    OFCHECK(checkChildNodes(newDoc.getTree()));
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(doc.getTree()));
    OFCHECK(checkChildNodes(doc.getTree()));
    OFCHECK(checkParentNodes(newDoc.getTree()));
    OFCHECK(checkChildNodes(newDoc.getTree()));
}


OFTEST(dcmsr_childNodesAfterReading)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with some content items:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT
     *   1.2    contains CONTAINER
     *   1.2.1  contains TEXT
     *   1.2.2  contains TEXT
     *   1.2.3  contains TEXT
     *   1.3    contains TEXT
     */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue containerCode("121070", "DCM", "Findings");
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, containerCode).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 1").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Container, containerCode).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 3").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 4").good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 5").good());
    OFCHECK_EQUAL(tree.countNodes(), 7);
    /* write it to a dataset and read it again */
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    DSRDocument newDoc;
    OFCHECK(newDoc.read(dataset).good());
    DSRDocumentTree &newTree = newDoc.getTree();
    OFCHECK_EQUAL(newTree.countNodes(), 7);
    /* check last child node and number of child nodes of the read nodes */
    DSRDocumentTreeNodeCursor cursor;
    OFCHECK(newTree.getCursorToRootNode(cursor));
    const DSRDocumentTreeNode *root = cursor.getNode();
    if (root != NULL)
    {
        OFCHECK_EQUAL(root->getChildCount(), 3);
        OFCHECK(cursor.gotoChild() > 0);
        OFCHECK(cursor.gotoNext() > 0);
        const DSRDocumentTreeNode *container = cursor.getNode();
        if (container != NULL)
        {
            OFCHECK_EQUAL(container->getChildCount(), 3);
            OFCHECK(cursor.gotoNext() > 0);
            OFCHECK(root->getLast() == cursor.getNode());
            OFCHECK(cursor.gotoPrevious() > 0);
            OFCHECK(cursor.gotoChild() > 0);
            OFCHECK(cursor.gotoLast() > 0);
            OFCHECK(container->getLast() == cursor.getNode());
        } else
            OFCHECK_FAIL("could not get second child node of root node");
        OFCHECK(checkParentNodes(newTree));
        OFCHECK(checkChildNodes(newTree));
        /* add a child node to the read root node, i.e. after its last child node */
        OFString posString;
        OFCHECK(newTree.gotoRoot() > 0);
        OFCHECK(newTree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
        OFCHECK_EQUAL(newTree.getPosition(posString), "1.4");
        OFCHECK_EQUAL(root->getChildCount(), 4);
        OFCHECK(checkParentNodes(newTree));
        OFCHECK(checkChildNodes(newTree));
    } else
        OFCHECK_FAIL("could not get root node of read document");
}


OFTEST(dcmsr_readInvalidByReferenceRelationship)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with a by-reference relationship:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT
     *   1.2    contains TEXT
     *   1.2.1  inferred from: by-reference to 1.1
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue containerCode("121070", "DCM", "Findings");
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, containerCode).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 1").good());
    const DSRTypes::NodeID targetID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2").good());
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, targetID) > 0);
    /* write it to a dataset and check the encoded reference */
    DcmDataset dataset;
    DcmElement *delem = NULL;
    OFString value;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.findAndGetElement(DCM_ReferencedContentItemIdentifier, delem, OFTrue /*searchIntoSub*/).good());
    if (delem != NULL)
    {
        OFCHECK(delem->getOFStringArray(value).good());
        OFCHECK_EQUAL(value, "1\\1");
        DSRDocument newDoc;
        OFCHECK(newDoc.read(dataset).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 4);
        /* the ordinal positions start from 1 */
        OFCHECK(delem->putString("1\\0").good());
        OFCHECK(newDoc.read(dataset) == SR_EC_InvalidValue);
        /* the first value denotes the root content item */
        OFCHECK(delem->putString("2\\1").good());
        OFCHECK(newDoc.read(dataset) == SR_EC_InvalidValue);
        /* the invalid value can be accepted (but the by-reference relationship is still invalid) */
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_acceptInvalidContentItemValue).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 4);
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_ignoreContentItemErrors).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 4);
        DcmDataset newDataset;
        OFCHECK(newDoc.write(newDataset).bad());
        /* reading can continue (the invalid by-reference relationship is removed) */
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 3);
        OFCHECK(newDoc.getTree().gotoNode("1.2.1") == 0);
        newDataset.clear();
        OFCHECK(newDoc.write(newDataset).good());
    } else
        OFCHECK_FAIL("could not find ReferencedContentItemIdentifier in dataset");
}


OFTEST(dcmsr_readContentItemBeforeChildNodes)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with a nested content item:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT (made invalid below)
     *   1.1.1  inferred from TEXT (also made invalid below)
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("parent").good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_inferredFrom, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("child").good());
    /* write it to a dataset and make both content items invalid */
    DcmDataset dataset;
    DcmItem *ditem = NULL;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, ditem, 0 /*first item*/).good());
    if (ditem != NULL)
    {
        OFCHECK(ditem->findAndDeleteElement(DCM_TextValue).good());
        OFCHECK(ditem->findAndGetSequenceItem(DCM_ContentSequence, ditem, 0 /*first item*/).good());
        if (ditem != NULL)
            OFCHECK(ditem->putAndInsertString(DCM_ValueType, "UNKNOWN").good());
        /* the content item itself is read before its child nodes, i.e. its error is reported */
        DSRDocument newDoc;
        OFCHECK(newDoc.read(dataset) == EC_TagNotFound);
        /* the child nodes are only read if the content item is valid (or errors are ignored) */
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_ignoreContentItemErrors) == SR_EC_UnknownValueType);
    } else
        OFCHECK_FAIL("could not find first item of ContentSequence in dataset");
}


OFTEST(dcmsr_readAndSkipInvalidContentItems)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with by-reference relationships:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT
     *   1.1.1  inferred from: by-reference to 1.3
     *   1.1.2  inferred from: by-reference to 1.2.1
     *   1.1.3  inferred from: by-reference to 1.2
     *   1.2    contains TEXT (made invalid below)
     *   1.2.1  inferred from TEXT
     *   1.3    contains TEXT
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue containerCode("121070", "DCM", "Findings");
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, containerCode).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 1").good());
    const DSRTypes::NodeID sourceID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2").good());
    const DSRTypes::NodeID invalidID = tree.getNodeID();
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_inferredFrom, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2.1").good());
    const DSRTypes::NodeID removedID = tree.getNodeID();
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 3").good());
    const DSRTypes::NodeID targetID = tree.getNodeID();
    OFCHECK(tree.gotoNode(sourceID) > 0);
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, targetID) > 0);
    OFCHECK(tree.gotoNode(sourceID) > 0);
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, removedID) > 0);
    OFCHECK(tree.gotoNode(sourceID) > 0);
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, invalidID) > 0);
    OFCHECK_EQUAL(tree.countNodes(), 8);
    /* write it to a dataset and make the content item "1.2" invalid */
    DcmDataset dataset;
    DcmItem *ditem = NULL;
    OFCHECK(doc.write(dataset).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, ditem, 1 /*second item*/).good());
    if (ditem != NULL)
    {
        DSRDocument newDoc;
        const DSRDocumentTreeNode *node = NULL;
        /* first, with an unknown value type, i.e. no content item can be created */
        OFCHECK(ditem->putAndInsertString(DCM_ValueType, "UNKNOWN").good());
        OFCHECK(newDoc.read(dataset) == SR_EC_UnknownValueType);
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 6);
        OFCHECK(checkParentNodes(newDoc.getTree()));
        OFCHECK(checkChildNodes(newDoc.getTree()));
        OFCHECK(newDoc.getTree().gotoNode("1.2") > 0);
        OFCHECK_EQUAL(newDoc.getTree().getCurrentContentItem().getStringValue(), "text 3");
        OFCHECK(newDoc.getTree().gotoNode("1.3") == 0);
        /* the reference to the former content item "1.3" is updated */
        OFCHECK(newDoc.getTree().gotoNode("1.1.1") > 0);
        node = newDoc.getTree().getCurrentNode();
        if ((node != NULL) && (node->getValueType() == DSRTypes::VT_byReference))
            OFCHECK_EQUAL(OFstatic_cast(const DSRByReferenceTreeNode *, node)->getReferencedContentItem(), "1.2");
        else
            OFCHECK_FAIL("content item \"1.1.1\" is not a by-reference relationship");
        /* the references to the removed content items "1.2.1" and "1.2" are invalid */
        OFCHECK(newDoc.getTree().gotoNode("1.1.2") > 0);
        OFCHECK(!newDoc.getTree().getCurrentContentItem().isValid());
        OFCHECK(newDoc.getTree().gotoNode("1.1.3") > 0);
        OFCHECK(!newDoc.getTree().getCurrentContentItem().isValid());
        /* the former content item "1.3" is still a reference target */
        OFCHECK(newDoc.getTree().gotoNode("1.2") > 0);
        node = newDoc.getTree().getCurrentNode();
        if (node != NULL)
            OFCHECK(node->isReferenceTarget());
        else
            OFCHECK_FAIL("could not get content item \"1.2\"");
        DcmDataset newDataset;
        OFCHECK(newDoc.write(newDataset).bad());
        /* then, with a missing text value, i.e. the content item is created but invalid
         * (its child content items are not read at all) */
        OFCHECK(ditem->putAndInsertString(DCM_ValueType, "TEXT").good());
        OFCHECK(ditem->findAndDeleteElement(DCM_TextValue).good());
        OFCHECK(newDoc.read(dataset).bad());
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 6);
        OFCHECK(checkParentNodes(newDoc.getTree()));
        OFCHECK(checkChildNodes(newDoc.getTree()));
        OFCHECK(newDoc.getTree().gotoNode("1.1.2") > 0);
        OFCHECK(!newDoc.getTree().getCurrentContentItem().isValid());
        OFCHECK(newDoc.getTree().gotoNode("1.1.3") > 0);
        OFCHECK(!newDoc.getTree().getCurrentContentItem().isValid());
        OFCHECK(newDoc.getTree().gotoNode("1.2") > 0);
        node = newDoc.getTree().getCurrentNode();
        if (node != NULL)
            OFCHECK(node->isReferenceTarget());
        else
            OFCHECK_FAIL("could not get content item \"1.2\"");
        /* finally, without the references to the removed content items */
        OFCHECK(dataset.findAndGetSequenceItem(DCM_ContentSequence, ditem, 0 /*first item*/).good());
        if (ditem != NULL)
        {
            OFCHECK(ditem->findAndDeleteSequenceItem(DCM_ContentSequence, 2 /*third item*/).good());
            OFCHECK(ditem->findAndDeleteSequenceItem(DCM_ContentSequence, 1 /*second item*/).good());
        }
        OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
        OFCHECK_EQUAL(newDoc.getTree().countNodes(), 4);
        OFCHECK(checkParentNodes(newDoc.getTree()));
        OFCHECK(checkChildNodes(newDoc.getTree()));
        newDataset.clear();
        OFCHECK(newDoc.write(newDataset).good());
        /* check the encoded reference to the former content item "1.3" */
        DcmElement *delem = NULL;
        OFString value;
        OFCHECK(newDataset.findAndGetElement(DCM_ReferencedContentItemIdentifier, delem, OFTrue /*searchIntoSub*/).good());
        if (delem != NULL)
        {
            OFCHECK(delem->getOFStringArray(value).good());
            OFCHECK_EQUAL(value, "1\\2");
        }
    } else
        OFCHECK_FAIL("could not find second item of ContentSequence in dataset");
}


OFTEST(dcmsr_skipContentItemAfterOverflow)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, create an SR document with a by-reference relationship:
     *   1        CONTAINER (root)
     *   1.1      contains TEXT
     *   1.2      contains TEXT
     *   1.2.1    inferred from: by-reference to 1.1
     *   1.2.2    inferred from TEXT
     *   1.2.2.1  inferred from TEXT
     *   1.2.3    inferred from TEXT
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    const DSRCodedEntryValue textCode("121071", "DCM", "Finding");
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 1").good());
    const DSRTypes::NodeID targetID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2").good());
    const DSRTypes::NodeID sourceID = tree.getNodeID();
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, targetID) > 0);
    OFCHECK(tree.gotoNode(sourceID) > 0);
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_inferredFrom, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2.2").good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_inferredFrom, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2.2.1").good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_inferredFrom, DSRTypes::VT_Text, textCode).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("text 2.3").good());
    OFCHECK_EQUAL(tree.countNodes(), 7);
    /* and write it to a dataset */
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    DSRDocument newDoc;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* only six more identifiers can be created, so reading the last content item fails, and also
     * adding a placeholder for it, i.e. the content item "1.2" is skipped after some of its child
     * nodes (incl. a grandchild) have been read */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(OFnumeric_limits<DSRTypes::NodeID>::max() - 6));
    OFCHECK(newDoc.read(dataset, DSRTypes::RF_skipInvalidContentItems).good());
    /* restore the tree node counter */
    OFCHECK(DocumentTreeNodeCounter::setNextNodeID(nodeID));
    OFCHECK_EQUAL(newDoc.getTree().countNodes(), 2);
    OFCHECK(checkParentNodes(newDoc.getTree()));
    OFCHECK(checkChildNodes(newDoc.getTree()));
    /* the content item "1.1" is no longer the target of a by-reference relationship */
    OFCHECK(newDoc.getTree().gotoNode("1.1") > 0);
    const DSRDocumentTreeNode *node = newDoc.getTree().getCurrentNode();
    if (node != NULL)
        OFCHECK(!node->isReferenceTarget());
    else
        OFCHECK_FAIL("could not get content item \"1.1\"");
}


OFTEST(dcmsr_copyContentItem)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.hasConstraintChecker());
    /* then add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.getCurrentContentItem().setStringValue("Sample text").good());
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    /* create a copy of the current content item */
    DSRContentItem item(tree.getCurrentContentItem());
    OFCHECK_EQUAL(item.getValueType(), DSRTypes::VT_Num);
    OFCHECK_EQUAL(item.getRelationshipType(), DSRTypes::RT_contains);
    /* also check the comparison operator */
    OFCHECK(item == tree.getCurrentContentItem());
    OFCHECK(item.setNumericValue(DSRNumericMeasurementValue("1.5", DSRCodedEntryValue("cm", "UCUM", "centimeter"))).good());
    OFCHECK(item != tree.getCurrentContentItem());
    /* clone the previous content item */
    OFCHECK(tree.gotoPrevious() > 0);
    DSRDocumentTreeNode *treeNode = tree.cloneCurrentTreeNode();
    if (treeNode != NULL)
    {
        /* and check some details */
        if (treeNode->getValueType() == DSRTypes::VT_Text)
        {
            DSRTextTreeNode *textNode = OFstatic_cast(DSRTextTreeNode *, treeNode);
            OFCHECK_EQUAL(textNode->getValue(), "Sample text");
        } else
            OFCHECK_FAIL("clone of TEXT content item has wrong value type");
        OFCHECK_EQUAL(treeNode->getRelationshipType(), DSRTypes::RT_contains);
        OFCHECK_EQUAL(treeNode->getConceptName().getCodeMeaning(), "Summary");
        delete treeNode;
    } else
        OFCHECK_FAIL("could not create clone of TEXT content item");
}


OFTEST(dcmsr_contentItemFlags)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* first, check the flags of a single content item */
    DSRTextTreeNode node(DSRTypes::RT_contains);
    OFCHECK(!node.isMarked());
    OFCHECK(!node.isReferenceTarget());
    node.setMark(OFTrue);
    OFCHECK(node.isMarked());
    OFCHECK(!node.isReferenceTarget());
    node.setReferenceTarget();
    OFCHECK(node.isMarked());
    OFCHECK(node.isReferenceTarget());
    node.setMark(OFFalse);
    OFCHECK(!node.isMarked());
    OFCHECK(node.isReferenceTarget());
    node.setMark(OFTrue);
    /* the copy constructor only copies the mark */
    DSRTextTreeNode copy(node);
    OFCHECK(copy.isMarked());
    OFCHECK(!copy.isReferenceTarget());
    /* clearing the content item resets all flags */
    node.clear();
    OFCHECK(!node.isMarked());
    OFCHECK(!node.isReferenceTarget());
    /* then, check the flags of the content items in a document:
     *   1      CONTAINER (root)
     *   1.1    contains TEXT
     *   1.2    contains TEXT (marked)
     *   1.2.1  inferred from 1.1
     */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121070", "DCM", "Findings")).good());
    const DSRTypes::NodeID nodeID = tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent);
    OFCHECK(nodeID > 0);
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121071", "DCM", "Finding")).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("first").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_afterCurrent) > 0);
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121071", "DCM", "Finding")).good());
    OFCHECK(tree.getCurrentContentItem().setStringValue("second").good());
    OFCHECK(tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, nodeID) > 0);
    tree.getCurrentContentItem().setMark(OFTrue);
    /* only the marked content item is added to the stack */
    DcmDataset dataset;
    DcmStack stack;
    OFCHECK(doc.write(dataset, &stack).good());
    OFCHECK_EQUAL(stack.card(), 1);
    /* and the target of the by-reference relationship is known */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID), nodeID);
    const DSRDocumentTreeNode *treeNode = tree.getCurrentNode();
    if (treeNode != NULL)
    {
        OFCHECK(treeNode->isReferenceTarget());
        OFCHECK(!treeNode->isMarked());
    } else
        OFCHECK_FAIL("could not find target of by-reference relationship");
    /* finally, unmark all content items */
    tree.unmarkAllContentItems();
    DcmDataset dataset2;
    DcmStack stack2;
    OFCHECK(doc.write(dataset2, &stack2).good());
    OFCHECK_EQUAL(stack2.card(), 0);
}


OFTEST(dcmsr_getCurrentNode)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    OFCHECK(tree.hasConstraintChecker());
    /* then add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    /* and check the current node */
    const DSRDocumentTreeNode *treeNode = tree.getCurrentNode();
    if (treeNode != NULL)
    {
        OFCHECK_EQUAL(treeNode->getRelationshipType(), DSRTypes::RT_contains);
        OFCHECK_EQUAL(treeNode->getValueType(), DSRTypes::VT_Num);
        OFCHECK_EQUAL(treeNode->getConceptName().getCodeMeaning(), "Distance");
    } else
        OFCHECK_FAIL("could not get read-only access to current node");
}


OFTEST(dcmsr_compareNodes)
{
    /* first, create an image tree node */
    DSRImageTreeNode node(DSRTypes::RT_contains);
    /* then, set its contents */
    OFCHECK(node.setValue(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4")).good());
    node.getFrameList().addItem(1);
    /* create a clone of this node */
    DSRImageTreeNode *newNode = node.clone();
    if (newNode != NULL)
    {
        /* and compare these nodes */
        OFCHECK(node == *newNode);
        /* then add more information */
        node.getFrameList().addItem(2);
        /* and compare the nodes again */
        OFCHECK(node != *newNode);
        /* make them "equal" again */
        newNode->getFrameList().addItem(2);
        OFCHECK(node == *newNode);
    }
    /* create an "incompatible" node */
    DSRNumTreeNode numNode(DSRTypes::RT_contains);
    /* and compare it to the initial node */
    OFCHECK(numNode != node);
    delete newNode;
    /* try the same with an "included template" tree node */
    DSRIncludedTemplateTreeNode templNode1(DSRSharedSubTemplate(NULL), DSRTypes::RT_contains);
    DSRIncludedTemplateTreeNode templNode2(templNode1);
    OFCHECK(templNode1 == templNode2);
    /* and a "by-reference" tree node */
    DSRByReferenceTreeNode byRefNode1(DSRTypes::RT_inferredFrom);
    DSRByReferenceTreeNode byRefNode2(DSRTypes::RT_inferredFrom);
    OFCHECK(!byRefNode1.isValid());
    OFCHECK(!byRefNode2.isValid());
    /* make the references valid */
    OFCHECK(byRefNode1.updateReference(1, DSRTypes::VT_Num));
    OFCHECK(byRefNode2.updateReference(2, DSRTypes::VT_Num));
    OFCHECK(byRefNode1.isValid());
    OFCHECK(byRefNode2.isValid());
    OFCHECK(byRefNode1 != byRefNode2);
    OFCHECK(byRefNode2.updateReference(1, DSRTypes::VT_Num));
    OFCHECK(byRefNode1 == byRefNode2);
}


OFTEST(dcmsr_printObservationUID)
{
    DSRTextTreeNode node(DSRTypes::RT_contains, "some text");
    /* nothing to print without observation date/time and UID */
    OFOStringStream stream1;
    OFCHECK(node.printExtended(stream1, DSRTypes::PF_printObservationUID).good());
    OFSTRINGSTREAM_GETOFSTRING(stream1, string1)
    OFCHECK_EQUAL(string1, "");
    /* set observation UID only */
    OFCHECK(node.setObservationUID("1.2.3.4").good());
    OFOStringStream stream2;
    OFCHECK(node.printExtended(stream2, 0 /*flags*/).good());
    OFSTRINGSTREAM_GETOFSTRING(stream2, string2)
    OFCHECK_EQUAL(string2, "");
    OFOStringStream stream3;
    OFCHECK(node.printExtended(stream3, DSRTypes::PF_printObservationUID).good());
    OFSTRINGSTREAM_GETOFSTRING(stream3, string3)
    OFCHECK_EQUAL(string3, " {1.2.3.4}");
    /* set observation date/time in addition */
    OFCHECK(node.setObservationDateTime("20261210123000").good());
    OFOStringStream stream4;
    OFCHECK(node.printExtended(stream4, 0 /*flags*/).good());
    OFSTRINGSTREAM_GETOFSTRING(stream4, string4)
    OFCHECK_EQUAL(string4, " {2026-12-10 12:30:00}");
    OFOStringStream stream5;
    OFCHECK(node.printExtended(stream5, DSRTypes::PF_printObservationUID).good());
    OFSTRINGSTREAM_GETOFSTRING(stream5, string5)
    OFCHECK_EQUAL(string5, " {2026-12-10 12:30:00, 1.2.3.4}");
}
