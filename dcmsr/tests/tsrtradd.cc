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
 *    test program for classes DSRTree and DSRTreeNodeCursor (adding nodes to a tree)
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"

#include "tsrhelp.h"


OFTEST(dcmsr_addTreeNode)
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
    /* then, insert new nodes into the tree and check the references */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 6);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 7);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), nodeID + 6);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 8);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 7);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 9);
    /* also try new "add mode" */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), nodeID + 9);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 10);
    /* iterate over all nodes of the resulting tree:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 9)
     *   1.2    (nodeID + 1)
     *   1.3    (nodeID + 2)
     *   1.3.1  (nodeID + 4)
     *   1.3.2  (nodeID + 5)
     *   1.4    (nodeID + 3)
     *   1.5    (nodeID + 7)
     *   1.6    (nodeID + 8)
     *   1.7    (nodeID + 6)
     */
    OFCHECK_EQUAL(tree.getLevel(), 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 9);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 2);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 7);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 8);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 6);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), 0);
    /* check the goto node methods */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoFirst(), nodeID + 9);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoLast(), nodeID + 6);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 8);
    /* and finally, delete them all */
    tree.clear();
    OFCHECK(tree.isEmpty());
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_addTreeNodesAfterCurrent)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNodesBeforeCurrent)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNodesBelowCurrent)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 0), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.3    (nodeID + 3)
     *   1.4    (nodeID + 4)
     *   1.5    (nodeID + 5)
     */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 5);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNodesBeforeFirstChild)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 0), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 3)
     *   1.2    (nodeID + 4)
     *   1.3    (nodeID + 5)
     *   1.4    (nodeID + 1)
     *   1.5    (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNodesBeforeRoot)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree before the root node of the other one */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree (should have a new root node now):
     *   1      (nodeID + 3)
     *   2      (nodeID + 4)
     *   3      (nodeID + 5)
     *   4      (nodeID + 0)
     *   4.1    (nodeID + 1)
     *   4.2    (nodeID + 2)
     */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 3);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}
