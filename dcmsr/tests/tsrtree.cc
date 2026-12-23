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
 *  Purpose:
 *    test program for classes DSRTree and DSRTreeNodeCursor
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"

#include "tsrhelp.h"


OFTEST(dcmsr_replaceTreeNode)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 6 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then, replace one of the nodes */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(new DSRTreeNode()), nodeID + 6);
    /* a subtree of 3 nodes has been replaced by 1 node */
    OFCHECK_EQUAL(tree.countNodes(), 4);
    /* finally, replace the root node */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(new DSRTreeNode()), nodeID + 7);
    OFCHECK_EQUAL(tree.countNodes(), 1);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_getPosition)
{
    DSRTree<> tree;
    OFString posString;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* create a simple tree of 4 nodes and directly check the position strings:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1");
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.1");
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    /* also try to go to a node based on its position */
    OFCHECK_EQUAL_ONCE(tree.gotoNode("1.1"), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoNode("1"), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNode("1.3", OFFalse /*startFromRoot*/), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoNode("2"), 0 /* not found */);
}


OFTEST(dcmsr_positionCounter)
{
    OFString posString;
    DSRPositionCounter counter;
    OFCHECK(!counter.isValid());
    OFCHECK_EQUAL(counter.getLevel(), 0);
    counter.initialize();
    OFCHECK(counter.isValid());
    OFCHECK_EQUAL(counter.getLevel(), 1);
    OFCHECK_EQUAL(counter.getString(posString), "1");
    /* increase and decrease the position on the current level */
    ++counter;
    counter += 3;
    OFCHECK_EQUAL(OFstatic_cast(size_t, counter), 5);
    --counter;
    counter -= 2;
    OFCHECK_EQUAL(OFstatic_cast(size_t, counter), 2);
    /* go one level down and up again */
    OFCHECK(counter.goDown());
    counter += 4;
    OFCHECK_EQUAL(counter.getLevel(), 2);
    OFCHECK_EQUAL(counter.getString(posString), "2.5");
    OFCHECK(counter.goUp());
    OFCHECK_EQUAL(counter.getString(posString), "2");
    /* subtracting too much makes the counter invalid (without underflow) */
    counter -= 3;
    OFCHECK(!counter.isValid());
    OFCHECK_EQUAL(OFstatic_cast(size_t, counter), 0);
    counter -= 1;
    OFCHECK_EQUAL(OFstatic_cast(size_t, counter), 0);
}


OFTEST(dcmsr_countChildNodes)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 7 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     *   1.3.1  (nodeID + 6)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 6);
    OFCHECK_EQUAL(tree.countNodes(), 7);
    /* then, check the number of children for all level-1 and -2 nodes */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.countChildNodes(), 6);
    OFCHECK_EQUAL(tree.countChildNodes(OFFalse /*searchIntoSub*/), 3);
    tree.gotoNode(nodeID + 1);
    OFCHECK_EQUAL(tree.countChildNodes(), 0);
    OFCHECK_EQUAL(tree.countChildNodes(OFFalse /*searchIntoSub*/), 0);
    tree.gotoNode(nodeID + 2);
    OFCHECK_EQUAL(tree.countChildNodes(), 2);
    OFCHECK_EQUAL(tree.countChildNodes(OFFalse /*searchIntoSub*/), 2);
    tree.gotoNode(nodeID + 3);
    OFCHECK_EQUAL(tree.countChildNodes(), 1);
    OFCHECK_EQUAL(tree.countChildNodes(OFFalse /*searchIntoSub*/), 1);
}


OFTEST(dcmsr_treeWithoutRoot)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 6 nodes (with 3 nodes on top-level!):
     *   1      (nodeID + 0)
     *   2      (nodeID + 1)
     *   2.1    (nodeID + 3)
     *   2.1.1  (nodeID + 5)
     *   2.2    (nodeID + 4)
     *   3      (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then clear the tree; should be empty now */
    tree.clear();
    OFCHECK(tree.isEmpty());
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_copyTree)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* then, copy this tree and check the nodes */
    OFString posString;
    DSRTree<> newTree(tree);
    OFCHECK_EQUAL(newTree.getPosition(posString), "1");
    OFCHECK(!newTree.hasParentNode());
    OFCHECK(!newTree.hasPreviousNode());
    OFCHECK(!newTree.hasNextNode());
    OFCHECK(newTree.hasChildNodes());
    newTree.iterate();
    OFCHECK_EQUAL(newTree.getPosition(posString), "1.1");
    OFCHECK(newTree.hasParentNode());
    OFCHECK(!newTree.hasPreviousNode());
    OFCHECK(newTree.hasNextNode());
    OFCHECK(!newTree.hasChildNodes());
    newTree.iterate();
    OFCHECK_EQUAL(newTree.getPosition(posString), "1.2");
    OFCHECK(newTree.hasParentNode());
    OFCHECK(newTree.hasPreviousNode());
    OFCHECK(newTree.hasNextNode());
    OFCHECK(newTree.hasChildNodes());
    newTree.iterate();
    OFCHECK_EQUAL(newTree.getPosition(posString), "1.2.1");
    OFCHECK(newTree.hasParentNode());
    OFCHECK(!newTree.hasPreviousNode());
    OFCHECK(newTree.hasNextNode());
    OFCHECK(!newTree.hasChildNodes());
    newTree.iterate();
    OFCHECK_EQUAL(newTree.getPosition(posString), "1.2.2");
    OFCHECK(newTree.hasParentNode());
    OFCHECK(newTree.hasPreviousNode());
    OFCHECK(!newTree.hasNextNode());
    OFCHECK(!newTree.hasChildNodes());
    newTree.iterate();
    OFCHECK_EQUAL(newTree.getPosition(posString), "1.3");
    OFCHECK(newTree.hasParentNode());
    OFCHECK(newTree.hasPreviousNode());
    OFCHECK(!newTree.hasNextNode());
    OFCHECK(!newTree.hasChildNodes());
    /* the copied nodes should have new (unique) IDs */
    size_t count = 0;
    OFCHECK(newTree.gotoRoot() > 0);
    do {
        OFCHECK(newTree.getNodeID() >= nodeID + 6);
        ++count;
    } while (newTree.iterate());
    OFCHECK_EQUAL(count, 6);
    /* and the original tree should be unchanged */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_assignTree)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then, assign this tree to a new variable and check the nodes */
    DSRTree<> newTree = tree;
    OFCHECK_EQUAL(tree.countNodes(), 6);
    OFCHECK_EQUAL(newTree.countNodes(), 6);
    /* the assigned nodes should have new (unique) IDs */
    OFCHECK(newTree.gotoRoot() >= nodeID + 6);
    OFCHECK_EQUAL_ONCE(newTree.gotoNode(nodeID + 2), 0 /* not found */);
    /* also assign the tree to an existing (non-empty) tree */
    DSRTree<> otherTree;
    OFCHECK(otherTree.addNode(new DSRTreeNode()) > 0);
    otherTree = tree;
    OFCHECK_EQUAL(otherTree.countNodes(), 6);
    OFCHECK(otherTree.gotoRoot() >= nodeID + 12);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(otherTree));
    OFCHECK(checkChildNodes(otherTree));
}


OFTEST(dcmsr_cloneSubTreeUpToGivenNode)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* then, clone a subtree and check its nodes */
    tree.gotoNode(nodeID + 1);
    OFString posString;
    DSRTree<> *newTree = tree.cloneSubTree(nodeID + 2);
    if (newTree != NULL)
    {
        OFCHECK_EQUAL(newTree->countNodes(), 4);
        OFCHECK_EQUAL(newTree->getPosition(posString), "1");
        OFCHECK(!newTree->hasParentNode());
        OFCHECK(!newTree->hasPreviousNode());
        OFCHECK(newTree->hasNextNode());
        OFCHECK(!newTree->hasChildNodes());
        newTree->iterate();
        OFCHECK_EQUAL(newTree->getPosition(posString), "2");
        OFCHECK(!newTree->hasParentNode());
        OFCHECK(newTree->hasPreviousNode());
        OFCHECK(!newTree->hasNextNode());
        OFCHECK(newTree->hasChildNodes());
        newTree->iterate();
        OFCHECK_EQUAL(newTree->getPosition(posString), "2.1");
        OFCHECK(newTree->hasParentNode());
        OFCHECK(!newTree->hasPreviousNode());
        OFCHECK(newTree->hasNextNode());
        OFCHECK(!newTree->hasChildNodes());
        newTree->iterate();
        OFCHECK_EQUAL(newTree->getPosition(posString), "2.2");
        OFCHECK(newTree->hasParentNode());
        OFCHECK(newTree->hasPreviousNode());
        OFCHECK(!newTree->hasNextNode());
        OFCHECK(!newTree->hasChildNodes());
        OFCHECK(checkParentNodes(*newTree));
        OFCHECK(checkChildNodes(*newTree));
        delete newTree;
    } else
        OFCHECK_FAIL("could not create clone of subtree");
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_cloneSubTree)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* then, clone a subtree and check its nodes */
    tree.gotoNode(nodeID + 2);
    OFString posString;
    DSRTree<> *newTree = tree.cloneSubTree();
    if (newTree != NULL)
    {
        OFCHECK_EQUAL(newTree->countNodes(), 3);
        OFCHECK_EQUAL(newTree->getPosition(posString), "1");
        OFCHECK(!newTree->hasParentNode());
        OFCHECK(!newTree->hasPreviousNode());
        OFCHECK(!newTree->hasNextNode());
        OFCHECK(newTree->hasChildNodes());
        newTree->iterate();
        OFCHECK_EQUAL(newTree->getPosition(posString), "1.1");
        OFCHECK(newTree->hasParentNode());
        OFCHECK(!newTree->hasPreviousNode());
        OFCHECK(newTree->hasNextNode());
        OFCHECK(!newTree->hasChildNodes());
        newTree->iterate();
        OFCHECK_EQUAL(newTree->getPosition(posString), "1.2");
        OFCHECK(newTree->hasParentNode());
        OFCHECK(newTree->hasPreviousNode());
        OFCHECK(!newTree->hasNextNode());
        OFCHECK(!newTree->hasChildNodes());
        OFCHECK(checkParentNodes(*newTree));
        OFCHECK(checkChildNodes(*newTree));
        delete newTree;
    } else
        OFCHECK_FAIL("could not create clone of subtree");
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_extractSubTree)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* first, create a simple tree of 6 nodes (with a single root node):
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.2.1  (nodeID + 4)
     *   1.2.2  (nodeID + 5)
     *   1.3    (nodeID + 3)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* then, extract a subtree and check its nodes */
    tree.gotoNode(nodeID + 2);
    DSRTree<> *subTree = tree.extractSubTree();
    if (subTree != NULL)
    {
        OFCHECK_EQUAL(subTree->countNodes(), 3);
        OFCHECK_EQUAL(subTree->getNodeID(), nodeID + 2);
        OFCHECK_EQUAL_ONCE(subTree->iterate(), nodeID + 4);
        OFCHECK_EQUAL_ONCE(subTree->iterate(), nodeID + 5);
        OFCHECK(checkParentNodes(*subTree));
        OFCHECK(checkChildNodes(*subTree));
        delete subTree;
    } else
        OFCHECK_FAIL("could not extract subtree");
    /* and check the original tree (again) */
    OFCHECK_EQUAL(tree.countNodes(), 3);
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_annotateTreeNode)
{
    DSRTreeNode node;
    /* a new tree node has no annotation */
    OFCHECK(!node.hasAnnotation());
    OFCHECK(node.getAnnotation().isEmpty());
    /* set an annotation, check and clear it */
    node.setAnnotation(DSRTreeNodeAnnotation("some text"));
    OFCHECK(node.hasAnnotation());
    OFCHECK_EQUAL(node.getAnnotation().getText(), "some text");
    node.clearAnnotation();
    OFCHECK(!node.hasAnnotation());
    /* an empty annotation is the same as no annotation */
    node.setAnnotation(DSRTreeNodeAnnotation(""));
    OFCHECK(!node.hasAnnotation());
}
