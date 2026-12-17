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
 *    test program for the navigation in classes DSRTree, DSRDocumentTree and DSRDocumentSubTree
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"
#include "dcmtk/dcmsr/dsrdoc.h"

#include "tsrhelp.h"


OFTEST(dcmsr_gotoParentUntilRoot)
{
    DSRTree<> tree;
    const DSRTypes::NodeID rootID = tree.getNextNodeID();
    /* first, create a simple tree of 8 nodes and check the references:
     *   1          (rootID + 0)
     *   1.1        (rootID + 1)
     *   1.2        (rootID + 2)
     *   1.2.1      (rootID + 4)
     *   1.2.1.1    (rootID + 6)
     *   1.2.1.1.1  (rootID + 7)
     *   1.2.2      (rootID + 5)
     *   1.3        (rootID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), rootID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), rootID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 5);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), rootID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 6);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 7);
    /* then, go one level up until the root node is reached */
    DSRTypes::NodeID prevID;
    DSRTypes::NodeID nodeID = tree.getNodeID();
    do {
        prevID = nodeID;
        nodeID = tree.gotoParent();
    } while (nodeID != 0);
    /* check whether it is really the root node */
    OFCHECK_EQUAL(prevID, rootID);
    OFCHECK_EQUAL(tree.getNodeID(), rootID);
    /* try again starting at another child node */
    nodeID = rootID + 5;
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID), nodeID);
    do {
        prevID = nodeID;
        nodeID = tree.gotoParent();
    } while (nodeID != 0);
    /* check whether it is really the root node */
    OFCHECK_EQUAL(prevID, rootID);
    OFCHECK_EQUAL(tree.getNodeID(), rootID);
}


OFTEST(dcmsr_gotoAnnotatedTreeNode)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (5 of them are annotated):
     *   1      (nodeID + 0)  "root"
     *   1.1    (nodeID + 1)  "first child"
     *   1.2    (nodeID + 2)  "second child"
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)  "grandchild"
     *   1.3    (nodeID + 3)  "third child"
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("root"))), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("first child")), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("second child")), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("third child")), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("grandchild")), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* check whether the annotations are correct */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("second child")), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("grandchild"), OFFalse /*startFromRoot*/), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("bastard")), 0 /* not found */);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("first child")), nodeID + 1);
    /* clear annotation of current node and try again */
    if (tree.isValid())
        tree.getNode()->clearAnnotation();
    else
        OFCHECK_FAIL("could not get current node");
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("first child")), 0 /* not found */);
    /* clear all annotations and check one again */
    tree.clearAnnotations();
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("root")), 0 /* not found */);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(DSRTreeNodeAnnotation("third child")), 0 /* not found */);
}


OFTEST(dcmsr_navigateTreeNodes)
{
    DSRTree<> tree;
    OFString posString;
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* check the root node, i.e. no parent and no siblings */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK(tree.getParentNode() == NULL);
    OFCHECK(!tree.hasSiblingNodes());
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), 0);
    OFCHECK_EQUAL_ONCE(tree.goUp(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 0);
    /* check lookup of the first child node (without changing the cursor) */
    if (tree.getChildNode() != NULL)
        OFCHECK_EQUAL(tree.getChildNode()->getIdent(), nodeID + 1);
    else
        OFCHECK_FAIL("could not get child node");
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 0);
    /* check a node in the middle, i.e. with parent, siblings and child nodes */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK(tree.hasSiblingNodes());
    if ((tree.getParentNode() != NULL) && (tree.getPreviousNode() != NULL) &&
        (tree.getNextNode() != NULL) && (tree.getChildNode() != NULL))
    {
        OFCHECK_EQUAL(tree.getParentNode()->getIdent(), nodeID + 0);
        OFCHECK_EQUAL(tree.getPreviousNode()->getIdent(), nodeID + 1);
        OFCHECK_EQUAL(tree.getNextNode()->getIdent(), nodeID + 3);
        OFCHECK_EQUAL(tree.getChildNode()->getIdent(), nodeID + 4);
    } else
        OFCHECK_FAIL("could not get related nodes");
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 2);
    /* go to the first and last sibling */
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoLast(), nodeID + 3);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 3);
    /* a node without child nodes */
    OFCHECK(tree.getChildNode() == NULL);
    OFCHECK_EQUAL_ONCE(tree.goDown(), 0);
    OFCHECK_EQUAL_ONCE(tree.gotoChild(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 3);
    /* go down and up again */
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoChild(), nodeID + 4);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL_ONCE(tree.gotoParent(), nodeID + 2);
    OFCHECK_EQUAL(tree.getLevel(), 2);
}


OFTEST(dcmsr_gotoFirstAndLastNode)
{
    DSRTree<> tree;
    OFString posString;
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* then, add two siblings to the root node:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     *   2      (nodeID + 6)
     *   3      (nodeID + 7)
     */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 6);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 7);
    /* go to the first and last node on the top level, i.e. without parent node */
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1");
    OFCHECK_EQUAL_ONCE(tree.gotoLast(), nodeID + 7);
    OFCHECK_EQUAL(tree.getPosition(posString), "3");
    /* go to the first and last node on lower levels, i.e. with parent node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoLast(), nodeID + 3);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.1");
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 4);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.1");
    OFCHECK_EQUAL_ONCE(tree.gotoLast(), nodeID + 5);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.2");
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    /* a cursor that starts in the middle of a list of siblings does not know the parent node,
       so the position is relative to the start node (and becomes invalid before it) */
    DSRTreeNodeCursor<> cursor(tree.getNode());
    OFCHECK_EQUAL(cursor.getPosition(posString), "1");
    OFCHECK_EQUAL_ONCE(cursor.gotoLast(), nodeID + 3);
    OFCHECK_EQUAL(cursor.getPosition(posString), "2");
    OFCHECK_EQUAL_ONCE(cursor.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL(cursor.getPosition(posString), "");
}


OFTEST(dcmsr_gotoNodeByValue)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items:
     *   1        CONTAINER (root)
     *   1.1      contains TEXT
     *   1.2      contains NUM "NUM #1"
     *   1.2.1    has properties CODE  (nodeID1)
     *   1.2.2    has concept mod CODE "Distance"  (nodeID2)
     *   1.3      contains NUM "NUM #2"
     *   1.3.1    has properties CODE  (nodeID3)
     *   1.3.2    has concept mod CODE "Height"  (nodeID4)
     *   1.3.2.1  has concept mod CODE "Unknown failure"  (nodeID5)
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID1 = tree.getNodeID();
    const DSRDocumentTreeNode *node1 = tree.getCurrentNode();
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708080800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID2 = tree.getNodeID();
    const DSRDocumentTreeNode *node2 = tree.getCurrentNode();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708081200").good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID3 = tree.getNodeID();
    const DSRDocumentTreeNode *node3 = tree.getCurrentNode();
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708280800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID4 = tree.getNodeID();
    const DSRDocumentTreeNode *node4 = tree.getCurrentNode();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121207", "DCM", "Height")).good());
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708280800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID5 = tree.getNodeID();
    const DSRDocumentTreeNode *node5 = tree.getCurrentNode();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("111221", "DCM", "Unknown failure")).good());
    /* and check the "search by value" function */
    if ((node1 != NULL) && (node2 != NULL) && (node3 != NULL) && (node4 != NULL) && (node5 != NULL))
    {
        OFCHECK_EQUAL_ONCE(tree.gotoNode(*node1), nodeID1);
        OFCHECK_EQUAL_ONCE(tree.gotoNode(*node4), nodeID4);
        OFCHECK_EQUAL_ONCE(tree.gotoNode(*node2), nodeID2);
        OFCHECK_EQUAL_ONCE(tree.gotoNode(*node3, OFFalse /*startFromRoot*/), nodeID3);
        OFCHECK_EQUAL_ONCE(tree.gotoNode(*node5), nodeID5);
    } else
        OFCHECK_FAIL("could not get read-only access to current node");
}


OFTEST(dcmsr_gotoMatchingNode)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items:
     *   1        CONTAINER (root)
     *   1.1      contains TEXT
     *   1.2      contains NUM "NUM #1"
     *   1.2.1    has properties CODE  (nodeID1)
     *   1.2.2    has concept mod CODE "Distance"  (nodeID2)
     *   1.3      contains NUM "NUM #2"
     *   1.3.1    has properties CODE  (nodeID3)
     *   1.3.2    has concept mod CODE "Height"  (nodeID4)
     *   1.3.2.1  has concept mod CODE "Unknown failure"  (nodeID5)
     *   1.3.2.2  has properties COMPOSITE  (nodeID6)
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID1 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708080800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID2 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708081200").good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID3 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708280800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID4 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121207", "DCM", "Height")).good());
    OFCHECK(tree.getCurrentContentItem().setObservationDateTime("201708280800").good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID5 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("111221", "DCM", "Unknown failure")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Composite, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID6 = tree.getNodeID();
    /* and check the "search by filter" function */
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(DSRDocumentTreeNodeConceptNameFilter(DSRCodedEntryValue("121206", "DCM", "Distance"))), nodeID2);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(DSRDocumentTreeNodeValueTypeFilter(DSRTypes::VT_Code)), nodeID3);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(DSRDocumentTreeNodeHasChildrenFilter(OFFalse /*hasChildren*/)), nodeID5);
    DSRDocumentTreeNodeAndFilter filter1;
    OFCHECK(filter1.addFilter(new DSRDocumentTreeNodeValueTypeFilter(DSRTypes::VT_Code)).good());
    OFCHECK(filter1.addFilter(new DSRDocumentTreeNodeRelationshipTypeFilter(DSRTypes::RT_hasConceptMod)).good());
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(filter1, OFTrue /*startFromRoot*/), nodeID2);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter1), nodeID4);
    DSRDocumentTreeNodeOrFilter filter2;
    OFCHECK(filter2.addFilter(new DSRDocumentTreeNodeValueTypeFilter(DSRTypes::VT_Code)).good());
    OFCHECK(filter2.addFilter(new DSRDocumentTreeNodeRelationshipTypeFilter(DSRTypes::RT_hasConceptMod)).good());
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(filter2, OFTrue /*startFromRoot*/), nodeID1);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter2), nodeID2);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter2), nodeID3);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter2), nodeID4);
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(DSRDocumentTreeNodeObservationDateTimeFilter("201708081000", "201708081400")), nodeID2);
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(DSRDocumentTreeNodeObservationDateTimeFilter("20170828", "" /*toDateTime*/)), nodeID3);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(DSRDocumentTreeNodeObservationDateTimeFilter("" /*fromDateTime*/, "201708280800")), nodeID4);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(DSRDocumentTreeNodeHasConceptNameFilter(OFFalse /*hasConceptName*/)), nodeID6);
    OFCHECK_EQUAL_ONCE(tree.gotoMatchingNode(DSRDocumentTreeNodeObservationDateTimeFilter("20170828080001", "" /*toDateTime*/)), 0 /* not found */);
    /* change observation date/time for all content items */
    OFCHECK(tree.setObservationDateTime("201803151800").good());
    /* ... and check again */
    const DSRDocumentTreeNodeObservationDateTimeFilter filter3("20180101", "20181231");
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID1), nodeID1);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter3), nodeID2);
    OFCHECK(tree.iterate() /* skip one node */);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter3), nodeID3);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter3), nodeID4);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter3), nodeID5);
    OFCHECK_EQUAL_ONCE(tree.gotoNextMatchingNode(filter3), nodeID6);
}


OFTEST(dcmsr_gotoNamedNode)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    const DSRTypes::NodeID nodeID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("1234", "99_PRV", "NOS")).good());
    /* and check the "search by name" function */
    OFCHECK_EQUAL_ONCE(tree.gotoNamedNode(DSRCodedEntryValue("121206", "DCM", "Distance")), nodeID);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedNode(DSRCodedEntryValue("1234", "99_PRV", "NOS")), nodeID + 1);
}


OFTEST(dcmsr_gotoNamedChildNode)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items:
     *   1        CONTAINER (root)
     *   1.1      contains TEXT
     *   1.2      contains NUM "NUM #1"
     *   1.2.1    has properties CODE
     *   1.2.2    has concept mod CODE "Distance"  (nodeID1)
     *   1.3      contains NUM "NUM #2"
     *   1.3.1    has properties CODE
     *   1.3.2    has concept mod CODE "Height"  (nodeID2)
     *   1.3.2.1  has concept mod CODE "Unknown failure"
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID1 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID2 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121207", "DCM", "Height")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("111221", "DCM", "Unknown failure")).good());
    /* and check the "search by name" function */
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")) > 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedChildNode(DSRCodedEntryValue("121206", "DCM", "Distance")), nodeID1);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")) > 0);
    OFCHECK(tree.gotoNamedChildNode(DSRCodedEntryValue("121207", "DCM", "Height")) == 0);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")) > 0);
    OFCHECK(tree.gotoNamedChildNode(DSRCodedEntryValue("111221", "DCM", "Unknown failure")) == 0);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")) > 0);
    OFCHECK(tree.gotoNamedChildNode(DSRCodedEntryValue("121206", "DCM", "Distance")) == 0);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")) > 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedChildNode(DSRCodedEntryValue("121207", "DCM", "Height")), nodeID2);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")) > 0);
    OFCHECK(tree.gotoNamedChildNode(DSRCodedEntryValue("111221", "DCM", "Unknown failure")) == 0);
}


OFTEST(dcmsr_gotoNamedNodeInSubTree)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items:
     *   1        CONTAINER (root)
     *   1.1      contains TEXT
     *   1.2      contains NUM "NUM #1"  (numID1)
     *   1.2.1    has properties CODE
     *   1.2.2    has concept mod CODE "Distance"  (nodeID1)
     *   1.3      contains NUM "NUM #2"  (numID2)
     *   1.3.1    has properties CODE
     *   1.3.2    has concept mod CODE "Height"  (nodeID2)
     *   1.3.2.1  has concept mod CODE "Unknown failure"  (nodeID3)
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID1 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.goUp() > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID nodeID2 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121207", "DCM", "Height")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    const DSRTypes::NodeID nodeID3 = tree.getNodeID();
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("111221", "DCM", "Unknown failure")).good());
    /* and check the "search by name" function */
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")) > 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedNodeInSubTree(DSRCodedEntryValue("121206", "DCM", "Distance")), nodeID1);
    const DSRTypes::NodeID numID1 = tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1"));
    OFCHECK(numID1 > 0);
    OFCHECK(tree.gotoNamedNodeInSubTree(DSRCodedEntryValue("121207", "DCM", "Height")) == 0);
    /* the cursor should not have been moved */
    OFCHECK_EQUAL(tree.getNodeID(), numID1);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-1", "99_PRV", "NUM #1")) > 0);
    OFCHECK(tree.gotoNamedChildNode(DSRCodedEntryValue("111221", "DCM", "Unknown failure")) == 0);
    const DSRTypes::NodeID numID2 = tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2"));
    OFCHECK(numID2 > 0);
    OFCHECK(tree.gotoNamedNodeInSubTree(DSRCodedEntryValue("121206", "DCM", "Distance")) == 0);
    /* the cursor should not have been moved */
    OFCHECK_EQUAL(tree.getNodeID(), numID2);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")) > 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedNodeInSubTree(DSRCodedEntryValue("121207", "DCM", "Height")), nodeID2);
    OFCHECK(tree.gotoNamedNode(DSRCodedEntryValue("N-2", "99_PRV", "NUM #2")) > 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNamedNodeInSubTree(DSRCodedEntryValue("111221", "DCM", "Unknown failure")), nodeID3);
}


OFTEST(dcmsr_gotoAnnotatedNode)
{
    /* first, create a new SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items (and annotate them) */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(tree.getCurrentContentItem().setAnnotationText("Root Node").good());
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.getCurrentContentItem().setAnnotationText("Numeric Node").good());
    const DSRTypes::NodeID nodeID = tree.getNodeID();
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("1234", "99_PRV", "NOS")).good());
    OFCHECK(tree.getCurrentContentItem().setAnnotationText("Text Node").good());
    /* and check the "search by name" function */
    OFCHECK_EQUAL_ONCE(tree.gotoAnnotatedNode("Numeric Node"), nodeID);
    OFCHECK_EQUAL_ONCE(tree.gotoAnnotatedNode("Text Node"), nodeID + 1);
}
