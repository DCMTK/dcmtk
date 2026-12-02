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

#include "dcmtk/ofstd/oflimits.h"

#ifdef WITH_THREADS
#include "dcmtk/ofstd/ofthread.h"
#include "dcmtk/ofstd/ofvector.h"


// number of threads and number of nodes created by each thread
static const size_t NumberOfThreads = 8;
static const size_t NumberOfNodes = 10000;


// thread that creates a number of tree nodes and stores their identifiers
class CreateTreeNodesThread
  : public OFThread
{
  public:
    CreateTreeNodesThread()
      : OFThread(),
        Idents(NumberOfNodes, 0)
    {
    }

    virtual void run()
    {
        for (size_t i = 0; i < NumberOfNodes; ++i)
        {
            const DSRTreeNode node;
            Idents[i] = node.getIdent();
        }
    }

    OFVector<DSRTypes::NodeID> Idents;
};
#endif /* WITH_THREADS */



// check whether the parent node is set correctly for all nodes of the given tree,
// i.e. whether it is identical to the parent node determined by the cursor
template<typename T>
static OFBool checkParentNodes(DSRTree<T> &tree)
{
    OFBool result = OFTrue;
    /* save the cursor of the tree since it is moved below */
    const DSRTreeNodeCursor<T> savedCursor(tree);
    if (tree.gotoRoot() > 0)
    {
        DSRTreeNodeCursor<T> cursor(tree);
        do {
            if (cursor.getNode()->getUp() != cursor.getParentNode())
                result = OFFalse;
        } while (result && (cursor.iterate() > 0));
    }
    /* restore the cursor of the tree */
    OFstatic_cast(DSRTreeNodeCursor<T> &, tree) = savedCursor;
    return result;
}


// check whether the last child node and the number of child nodes are set correctly
// for all nodes of the given tree, i.e. whether they match the list of child nodes
template<typename T>
static OFBool checkChildNodes(DSRTree<T> &tree)
{
    OFBool result = OFTrue;
    /* save the cursor of the tree since it is moved below */
    const DSRTreeNodeCursor<T> savedCursor(tree);
    if (tree.gotoRoot() > 0)
    {
        DSRTreeNodeCursor<T> cursor(tree);
        do {
            const DSRTreeNode *node = cursor.getNode();
            const DSRTreeNode *child = node->getDown();
            const DSRTreeNode *last = NULL;
            size_t count = 0;
            /* determine last child node and number of child nodes (if any) */
            while (child != NULL)
            {
                last = child;
                child = child->getNext();
                ++count;
            }
            if ((node->getLast() != last) || (node->getChildCount() != count))
                result = OFFalse;
        } while (result && (cursor.iterate() > 0));
    }
    /* restore the cursor of the tree */
    OFstatic_cast(DSRTreeNodeCursor<T> &, tree) = savedCursor;
    return result;
}


// tree that allows for setting the cursor to any of its nodes, i.e. without the stack
// of parent nodes that is created when navigating from the root node to this node
class TreeWithPartialCursor
  : public DSRTree<>
{
  public:
    DSRTypes::NodeID setCursorToNode(DSRTreeNode *node)
    {
        return setCursor(node);
    }
};


// tree node that allows for removing the reference to its last child node and the
// number of child nodes, i.e. for creating an inconsistent tree (for testing purposes)
class InconsistentTreeNode
  : public DSRTreeNode
{
  public:
    void resetChildNodes()
    {
        Last = NULL;
        ChildCount = 0;
    }
};

OFTEST(dcmsr_addTreeNode_1)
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 4);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then, insert new nodes into the tree and check the references */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 6);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 7);
    OFCHECK_EQUAL(tree.gotoNext(), nodeID + 6);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 8);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 7);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 9);
    /* also try new "add mode" */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), nodeID + 9);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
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
    OFCHECK_EQUAL(tree.iterate(), nodeID + 9);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 2);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 7);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 8);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 6);
    OFCHECK_EQUAL(tree.getLevel(), 2);
    OFCHECK_EQUAL(tree.iterate(), 0);
    /* check the goto node methods */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoFirst(), nodeID + 9);
    OFCHECK_EQUAL(tree.gotoNext(), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoLast(), nodeID + 6);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 8);
    /* and finally, delete them all */
    tree.clear();
    OFCHECK(tree.isEmpty());
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_addTreeNode_2)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNode_3)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNode_4)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 0), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     *   1.3    (nodeID + 3)
     *   1.4    (nodeID + 4)
     *   1.5    (nodeID + 5)
     */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 2);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 5);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNode_5)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree (i.e. add its first node) into the other one */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 0), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 3)
     *   1.2    (nodeID + 4)
     *   1.3    (nodeID + 5)
     *   1.4    (nodeID + 1)
     *   1.5    (nodeID + 2)
     */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 4);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 5);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 2);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


OFTEST(dcmsr_addTreeNode_6)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.countNodes(), 0);
    /* first, create a simple tree of 3 nodes and check the references:
     *   1      (nodeID + 0)
     *   1.1    (nodeID + 1)
     *   1.2    (nodeID + 2)
     */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* then, create another tree with 3 nodes on the same level */
    DSRTree<> newTree;
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode()), nodeID + 3);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(newTree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    /* and, insert the new tree before the root node of the other one */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(newTree.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* check resulting tree (should have a new root node now):
     *   1      (nodeID + 3)
     *   2      (nodeID + 4)
     *   3      (nodeID + 5)
     *   4      (nodeID + 0)
     *   4.1    (nodeID + 1)
     *   4.2    (nodeID + 2)
     */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 3);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(newTree));
    OFCHECK(checkChildNodes(newTree));
}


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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 4);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then, replace one of the nodes */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL(tree.replaceNode(new DSRTreeNode()), nodeID + 6);
    /* a subtree of 3 nodes has been replaced by 1 node */
    OFCHECK_EQUAL(tree.countNodes(), 4);
    /* finally, replace the root node */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.replaceNode(new DSRTreeNode()), nodeID + 7);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1");
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.1");
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    /* also try to go to a node based on its position */
    OFCHECK_EQUAL(tree.gotoNode("1.1"), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoNode("1"), nodeID + 0);
    OFCHECK_EQUAL(tree.gotoNode("1.3", OFFalse /*startFromRoot*/), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoNode("2"), 0 /* not found */);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoNext(), nodeID + 3);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 6);
    OFCHECK_EQUAL(tree.countNodes(), 7);
    /* then, check the number of children for all level-1 and -2 nodes */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.countChildNodes(), 6);
    OFCHECK_EQUAL(tree.countChildNodes(OFFalse /*searchIntoSub*/), 3);
    tree.gotoNode(nodeID + 1);
    OFCHECK_EQUAL(tree.countChildNodes(), 0);
    tree.gotoNode(nodeID + 2);
    OFCHECK_EQUAL(tree.countChildNodes(), 2);
    tree.gotoNode(nodeID + 3);
    OFCHECK_EQUAL(tree.countChildNodes(), 1);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 3);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 5);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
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
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* then, assign this tree to a new variable and check the nodes */
    DSRTree<> newTree = tree;
    OFCHECK_EQUAL(tree.countNodes(), 6);
    OFCHECK_EQUAL(newTree.countNodes(), 6);
    /* the assigned nodes should have new (unique) IDs */
    OFCHECK(newTree.gotoRoot() >= nodeID + 6);
    OFCHECK_EQUAL(newTree.gotoNode(nodeID + 2), 0 /* not found */);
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


OFTEST(dcmsr_cloneSubTree_1)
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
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


OFTEST(dcmsr_cloneSubTree_2)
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* then, extract a subtree and check its nodes */
    tree.gotoNode(nodeID + 2);
    DSRTree<> *subTree = tree.extractSubTree();
    if (subTree != NULL)
    {
        OFCHECK_EQUAL(subTree->countNodes(), 3);
        OFCHECK_EQUAL(subTree->getNodeID(), nodeID + 2);
        OFCHECK_EQUAL(subTree->iterate(), nodeID + 4);
        OFCHECK_EQUAL(subTree->iterate(), nodeID + 5);
        OFCHECK(checkParentNodes(*subTree));
        OFCHECK(checkChildNodes(*subTree));
        delete subTree;
    } else
        OFCHECK_FAIL("could not extract subtree");
    /* and check the original tree (again) */
    OFCHECK_EQUAL(tree.countNodes(), 3);
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 1);
    OFCHECK_EQUAL(tree.iterate(), nodeID + 3);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), rootID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), rootID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), rootID + 5);
    OFCHECK_EQUAL(tree.gotoPrevious(), rootID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 6);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), rootID + 7);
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
    OFCHECK_EQUAL(tree.gotoNode(nodeID), nodeID);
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
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("root"))), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("first child")), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("second child")), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("third child")), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(DSRTreeNodeAnnotation("grandchild")), DSRTypes::AM_afterCurrent), nodeID + 5);
    /* check whether the annotations are correct */
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("second child")), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("grandchild"), OFFalse /*startFromRoot*/), nodeID + 5);
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("bastard")), 0 /* not found */);
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("first child")), nodeID + 1);
    /* clear annotation of current node and try again */
    if (tree.isValid())
        tree.getNode()->clearAnnotation();
    else
        OFCHECK_FAIL("could not get current node");
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("first child")), 0 /* not found */);
    /* clear all annotations and check one again */
    tree.clearAnnotations();
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("root")), 0 /* not found */);
    OFCHECK_EQUAL(tree.gotoNode(DSRTreeNodeAnnotation("third child")), 0 /* not found */);
}



/* create a simple tree of 6 nodes (with a single root node):
 *   1      (nodeID + 0)
 *   1.1    (nodeID + 1)
 *   1.2    (nodeID + 2)
 *   1.2.1  (nodeID + 4)
 *   1.2.2  (nodeID + 5)
 *   1.3    (nodeID + 3)
 */
static DSRTypes::NodeID createSimpleTree(DSRTree<> &tree)
{
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    return nodeID;
}


OFTEST(dcmsr_removeTreeNode)
{
    DSRTree<> tree;
    OFString posString;
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* remove first child node, cursor is set to the next sibling */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 4), nodeID + 4);
    OFCHECK_EQUAL(tree.removeNode(), nodeID + 5);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.1");
    OFCHECK_EQUAL(tree.countNodes(), 5);
    /* remove only child node, cursor is set to the parent */
    OFCHECK_EQUAL(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK(!tree.hasChildNodes());
    OFCHECK_EQUAL(tree.countNodes(), 4);
    /* remove last sibling, cursor is set to the previous sibling */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* remove first sibling, the position of the next sibling changes */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.1");
    OFCHECK_EQUAL(tree.countNodes(), 2);
    /* remove the root node (with its remaining child node) */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL(tree.removeNode(), 0 /* tree is now empty */);
    OFCHECK(tree.isEmpty());
    OFCHECK(!tree.isValid());
    /* removing a node from an empty tree fails */
    OFCHECK_EQUAL(tree.removeNode(), 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_extractTreeNode)
{
    DSRTree<> tree;
    OFString posString;
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* extract a node with two child nodes from the tree */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    DSRTreeNode *node = tree.extractNode();
    if (node != NULL)
    {
        OFCHECK_EQUAL(node->getIdent(), nodeID + 2);
        OFCHECK(node->getPrev() == NULL);
        OFCHECK(node->getNext() == NULL);
        /* cursor is set to the next sibling (with a new position) */
        OFCHECK_EQUAL(tree.getNodeID(), nodeID + 3);
        OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
        OFCHECK_EQUAL(tree.countNodes(), 3);
        /* then, add the extracted node (incl. child nodes) to another tree */
        DSRTree<> newTree;
        const DSRTypes::NodeID rootID = newTree.addNode(new DSRTreeNode());
        OFCHECK(rootID > 0);
        OFCHECK_EQUAL(newTree.addNode(node, DSRTypes::AM_belowCurrent), nodeID + 2);
        OFCHECK_EQUAL(newTree.countNodes(), 4);
        /* the moved nodes keep their IDs, which are still unique */
        OFCHECK_EQUAL(newTree.gotoNode(nodeID + 5), nodeID + 5);
        OFCHECK_EQUAL(newTree.getPosition(posString), "1.1.2");
        OFCHECK_EQUAL(newTree.gotoRoot(), rootID);
        OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), 0 /* not found */);
        OFCHECK(checkParentNodes(newTree));
        OFCHECK(checkChildNodes(newTree));
    } else
        OFCHECK_FAIL("could not extract node");
    /* extracting a node from an empty tree fails */
    DSRTree<> emptyTree;
    OFCHECK(emptyTree.extractNode() == NULL);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(emptyTree));
    OFCHECK(checkChildNodes(emptyTree));
}


OFTEST(dcmsr_replaceTreeNodeWithSubTree)
{
    DSRTree<> tree;
    OFString posString;
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* create a subtree of 2 nodes that replaces a node with two child nodes */
    DSRTree<> subTree;
    const DSRTypes::NodeID subNodeID = subTree.addNode(new DSRTreeNode());
    OFCHECK(subNodeID > 0);
    OFCHECK_EQUAL(subTree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), subNodeID + 1);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL(tree.replaceNode(subTree.getAndRemoveRootNode()), subNodeID);
    OFCHECK(subTree.isEmpty());
    /* the old node and its child nodes have been deleted */
    OFCHECK_EQUAL(tree.countNodes(), 5);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 4), 0 /* not found */);
    /* check the references to the siblings and to the new child node */
    OFCHECK_EQUAL(tree.gotoNode(subNodeID), subNodeID);
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoNext(), subNodeID);
    OFCHECK_EQUAL(tree.gotoNext(), nodeID + 3);
    OFCHECK_EQUAL(tree.gotoNode(subNodeID + 1), subNodeID + 1);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.1");
    /* replacing a node by nothing fails */
    OFCHECK_EQUAL(tree.replaceNode(NULL), 0);
    OFCHECK_EQUAL(tree.getNodeID(), subNodeID + 1);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(subTree));
    OFCHECK(checkChildNodes(subTree));
}


OFTEST(dcmsr_navigateTreeNodes)
{
    DSRTree<> tree;
    OFString posString;
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* check the root node, i.e. no parent and no siblings */
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    OFCHECK(tree.getParentNode() == NULL);
    OFCHECK(!tree.hasSiblingNodes());
    OFCHECK_EQUAL(tree.gotoPrevious(), 0);
    OFCHECK_EQUAL(tree.gotoNext(), 0);
    OFCHECK_EQUAL(tree.goUp(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 0);
    /* check lookup of the first child node (without changing the cursor) */
    if (tree.getChildNode() != NULL)
        OFCHECK_EQUAL(tree.getChildNode()->getIdent(), nodeID + 1);
    else
        OFCHECK_FAIL("could not get child node");
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 0);
    /* check a node in the middle, i.e. with parent, siblings and child nodes */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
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
    OFCHECK_EQUAL(tree.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoFirst(), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoPrevious(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 1);
    OFCHECK_EQUAL(tree.gotoLast(), nodeID + 3);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    OFCHECK_EQUAL(tree.gotoNext(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 3);
    /* a node without child nodes */
    OFCHECK(tree.getChildNode() == NULL);
    OFCHECK_EQUAL(tree.goDown(), 0);
    OFCHECK_EQUAL(tree.gotoChild(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 3);
    /* go down and up again */
    OFCHECK_EQUAL(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL(tree.gotoChild(), nodeID + 4);
    OFCHECK_EQUAL(tree.getLevel(), 3);
    OFCHECK_EQUAL(tree.gotoParent(), nodeID + 2);
    OFCHECK_EQUAL(tree.getLevel(), 2);
}


OFTEST(dcmsr_invalidTreeNodeOperations)
{
    DSRTree<> tree;
    /* operations on an empty tree fail */
    OFCHECK(!tree.isValid());
    OFCHECK_EQUAL(tree.gotoRoot(), 0);
    OFCHECK_EQUAL(tree.gotoNode(1), 0);
    OFCHECK_EQUAL(tree.iterate(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), 0);
    OFCHECK_EQUAL(tree.getLevel(), 0);
    /* adding nothing fails, the cursor remains unchanged */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(NULL), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* adding a node that has a preceding sibling (i.e. is part of a tree) fails */
    DSRTree<> otherTree;
    const DSRTypes::NodeID otherID = createSimpleTree(otherTree);
    OFCHECK_EQUAL(otherTree.gotoNode(otherID + 3), otherID + 3);
    OFCHECK_EQUAL(tree.addNode(otherTree.getNode()), 0);
    OFCHECK_EQUAL(tree.replaceNode(otherTree.getNode()), 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    OFCHECK_EQUAL(otherTree.countNodes(), 6);
    /* searching for an invalid or unknown ID fails */
    OFCHECK_EQUAL(tree.gotoNode(0), 0);
    OFCHECK_EQUAL(tree.gotoNode(otherID), 0);
    /* adding a node to a non-empty tree with invalid cursor also fails */
    if (!tree.isValid())
    {
        DSRTreeNode *node = new DSRTreeNode();
        OFCHECK_EQUAL(tree.addNode(node), 0);
        OFCHECK_EQUAL(tree.countNodes(), 6);
        delete node;
    } else
        OFCHECK_FAIL("cursor should be invalid after failed search");
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID + 0);
    /* after removing the root node, the tree is empty and the cursor is invalid */
    DSRTree<> singleTree;
    OFCHECK(singleTree.addNode(new DSRTreeNode()) > 0);
    DSRTreeNode *rootNode = singleTree.getAndRemoveRootNode();
    OFCHECK(rootNode != NULL);
    OFCHECK(singleTree.isEmpty());
    OFCHECK(!singleTree.isValid());
    /* so, a new node becomes the root node of this tree */
    const DSRTypes::NodeID newRootID = singleTree.addNode(new DSRTreeNode());
    OFCHECK(newRootID > 0);
    OFCHECK_EQUAL(singleTree.gotoRoot(), newRootID);
    OFCHECK_EQUAL(singleTree.countNodes(), 1);
    if (rootNode != NULL)
        OFCHECK(rootNode->getDown() == NULL);
    delete rootNode;
    /* new tree nodes always have a valid ID */
    const DSRTreeNode node;
    OFCHECK(node.hasValidNodeID());
    OFCHECK(node.getIdent() > 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(otherTree));
    OFCHECK(checkChildNodes(otherTree));
    OFCHECK(checkParentNodes(singleTree));
    OFCHECK(checkChildNodes(singleTree));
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

OFTEST(dcmsr_createTreeNodesInThreads)
{
#ifdef WITH_THREADS
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    /* create tree nodes in multiple threads at the same time */
    CreateTreeNodesThread threads[NumberOfThreads];
    for (size_t i = 0; i < NumberOfThreads; ++i)
        OFCHECK_EQUAL(threads[i].start(), 0);
    for (size_t i = 0; i < NumberOfThreads; ++i)
        OFCHECK_EQUAL(threads[i].join(), 0);
    /* check whether the expected number of identifiers has been created */
    OFCHECK_EQUAL(tree.getNextNodeID(), nodeID + NumberOfThreads * NumberOfNodes);
    /* check whether each identifier has been created exactly once */
    OFVector<OFBool> used(NumberOfThreads * NumberOfNodes, OFFalse);
    size_t errors = 0;
    for (size_t i = 0; i < NumberOfThreads; ++i)
    {
        for (size_t j = 0; j < NumberOfNodes; ++j)
        {
            /* identifiers outside the expected range result in a very large index */
            const size_t index = threads[i].Idents[j] - nodeID;
            if ((index < used.size()) && !used[index])
                used[index] = OFTrue;
            else
                ++errors;
        }
    }
    OFCHECK_EQUAL(errors, 0);
#else
    DCMSR_WARN("DCMTK compiled without thread support, unit test dcmsr_createTreeNodesInThreads skipped");
#endif /* WITH_THREADS */
}


// helper class providing access to protected methods of the class DSRTreeNode
class TreeNodeCounter
  : public DSRTreeNode
{
  public:
    static OFBool setNextNodeID(const NodeID nodeID)
    {
        return DSRTreeNode::setNextNodeID(nodeID);
    }
};


OFTEST(dcmsr_treeNodeCounterOverflow)
{
    DSRTree<> tree;
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    const DSRTypes::NodeID maxNodeID = OFnumeric_limits<DSRTypes::NodeID>::max();
    /* the value 0 denotes an invalid identifier, so it cannot be set */
    OFCHECK(!TreeNodeCounter::setNextNodeID(0));
    OFCHECK_EQUAL(tree.getNextNodeID(), nodeID);
    /* set the tree node counter close to its maximum value */
    OFCHECK(TreeNodeCounter::setNextNodeID(maxNodeID - 2));
    OFCHECK_EQUAL(tree.getNextNodeID(), maxNodeID - 2);
    /* the last two identifiers are still valid (nodes on the same level) */
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), maxNodeID - 2);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), maxNodeID - 1);
    /* but no more identifiers can be created */
    OFCHECK_EQUAL(tree.getNextNodeID(), 0);
    DSRTreeNode *node = new DSRTreeNode();
    OFCHECK(!node->hasValidNodeID());
    OFCHECK_EQUAL(node->getIdent(), 0);
    /* a node with an invalid identifier is never added to a tree */
    OFCHECK_EQUAL(tree.addNode(node), 0);
    OFCHECK_EQUAL(tree.countNodes(), 2);
    OFCHECK_EQUAL(tree.getNodeID(), maxNodeID - 1);
    delete node;
    /* the tree node counter does not change after an overflow */
    OFCHECK_EQUAL(tree.getNextNodeID(), 0);
    /* restore the tree node counter, so valid identifiers can be created again */
    OFCHECK(TreeNodeCounter::setNextNodeID(nodeID));
    OFCHECK_EQUAL(tree.getNextNodeID(), nodeID);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID);
    OFCHECK_EQUAL(tree.countNodes(), 3);
}


/* create a list of two siblings (the first one with a child node):
 *   1      (nodeID + 0)
 *   1.1    (nodeID + 1)
 *   2      (nodeID + 2)
 */
static DSRTypes::NodeID createListOfSiblings(DSRTree<> &tree)
{
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    return nodeID;
}


OFTEST(dcmsr_parentNodeOfTreeNodes)
{
    DSRTree<> tree;
    DSRTree<> list;
    DSRTypes::NodeID listID = 0;
    /* first, create a simple tree (see above) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID);
    const DSRTreeNode *root = tree.getNode();
    OFCHECK(root->getUp() == NULL);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK(node2->getUp() == root);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    const DSRTreeNode *node3 = tree.getNode();
    OFCHECK(node3->getUp() == root);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    const DSRTreeNode *node5 = tree.getNode();
    OFCHECK(node5->getUp() == node2);
    /* the nodes on the top level of the list have no parent node */
    listID = createListOfSiblings(list);
    OFCHECK(checkParentNodes(list));
    OFCHECK(checkChildNodes(list));
    /* add a list of siblings after the current node */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings before the current (first child) node */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 4), nodeID + 4);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(node2->getDown() == tree.getNode());
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node (with child nodes) */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node (without child nodes) */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node3);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node3);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node, before its first child */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(node2->getDown() == tree.getNode());
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* ... also if there are no child nodes */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK(tree.getNode()->getUp() == node5);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node5);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the current (first child) node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(root->getDown() == tree.getNode());
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the current (last child) node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK_EQUAL(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings before the root node, i.e. on the top level */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the (new) root node by a list of siblings */
    const DSRTypes::NodeID rootID = listID;
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoRoot(), rootID);
    OFCHECK_EQUAL(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract a subtree, its root node has no parent node */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    DSRTree<> *subTree = tree.extractSubTree();
    if (subTree != NULL)
    {
        OFCHECK(node2->getUp() == NULL);
        OFCHECK(node2->getDown() != NULL);
        OFCHECK(node2->getDown()->getUp() == node2);
        OFCHECK(checkParentNodes(*subTree));
        OFCHECK(checkChildNodes(*subTree));
        /* and insert it again below another node */
        OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
        OFCHECK_EQUAL(tree.addNode(subTree->getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), nodeID + 2);
        OFCHECK(node2->getUp() == node3);
        delete subTree;
    } else
        OFCHECK_FAIL("could not extract subtree");
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract a single node (with child nodes) */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    DSRTreeNode *node = tree.extractNode();
    if (node != NULL)
    {
        OFCHECK(node->getUp() == NULL);
        OFCHECK(node->getPrev() == NULL);
        OFCHECK(node->getNext() == NULL);
        OFCHECK(checkParentNodes(tree));
        OFCHECK(checkChildNodes(tree));
        /* create a new tree with this node as the root */
        DSRTree<> newTree;
        OFCHECK_EQUAL(newTree.addNode(node), nodeID + 2);
        OFCHECK(node->getUp() == NULL);
        OFCHECK(checkParentNodes(newTree));
        OFCHECK(checkChildNodes(newTree));
    } else
        OFCHECK_FAIL("could not extract node");
    /* remove a node (with child nodes) */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* copy the tree and clone a subtree */
    OFCHECK_EQUAL(tree.gotoRoot(), listID);
    DSRTree<> copiedTree(tree);
    OFCHECK_EQUAL(copiedTree.countNodes(), tree.countNodes());
    OFCHECK(checkParentNodes(copiedTree));
    OFCHECK(checkChildNodes(copiedTree));
    OFCHECK_EQUAL(tree.gotoNode(nodeID), nodeID);
    DSRTree<> *clonedTree = tree.cloneSubTree();
    if (clonedTree != NULL)
    {
        OFCHECK(checkParentNodes(*clonedTree));
        OFCHECK(checkChildNodes(*clonedTree));
        delete clonedTree;
    } else
        OFCHECK_FAIL("could not clone subtree");
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_modifyTreeWithPartialCursor)
{
    TreeWithPartialCursor tree;
    /* first, create a simple tree (see above) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 4), nodeID + 4);
    DSRTreeNode *node4 = tree.getNode();
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    DSRTreeNode *node5 = tree.getNode();
    /* add a node before the first child node, the cursor does not know the parent node */
    OFCHECK_EQUAL(tree.setCursorToNode(node4), nodeID + 4);
    OFCHECK(!tree.hasParentNode());
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 6);
    DSRTreeNode *node6 = tree.getNode();
    OFCHECK(node2->getDown() == node6);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a node before the last child node, i.e. after the previous sibling */
    OFCHECK_EQUAL(tree.setCursorToNode(node5), nodeID + 5);
    OFCHECK_EQUAL(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 7);
    DSRTreeNode *node7 = tree.getNode();
    OFCHECK(node4->getNext() == node7);
    OFCHECK(node5->getPrev() == node7);
    OFCHECK_EQUAL(tree.countNodes(), 8);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the first child node */
    OFCHECK_EQUAL(tree.setCursorToNode(node6), nodeID + 6);
    OFCHECK_EQUAL(tree.replaceNode(new DSRTreeNode()), nodeID + 8);
    DSRTreeNode *node8 = tree.getNode();
    OFCHECK(node2->getDown() == node8);
    OFCHECK(node4->getPrev() == node8);
    OFCHECK_EQUAL(tree.countNodes(), 8);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract the first child node (with following siblings) */
    OFCHECK_EQUAL(tree.setCursorToNode(node8), nodeID + 8);
    OFCHECK(tree.extractNode() == node8);
    delete node8;
    OFCHECK(node2->getDown() == node4);
    OFCHECK(node4->getPrev() == NULL);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 4);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract the remaining child nodes, the last one has no siblings */
    OFCHECK(tree.extractNode() == node4);
    delete node4;
    OFCHECK(tree.extractNode() == node7);
    delete node7;
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 5);
    OFCHECK(tree.extractNode() == node5);
    delete node5;
    OFCHECK(node2->getDown() == NULL);
    /* the cursor is invalid, but the tree is not empty */
    OFCHECK(!tree.isValid());
    OFCHECK(!tree.isEmpty());
    OFCHECK_EQUAL(tree.countNodes(), 4);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_childNodesOfTreeNodes)
{
    DSRTree<> tree;
    DSRTree<> list;
    OFString posString;
    DSRTypes::NodeID listID = 0;
    /* first, create a simple tree (see above) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK(checkChildNodes(tree));
    OFCHECK_EQUAL(tree.gotoRoot(), nodeID);
    const DSRTreeNode *root = tree.getNode();
    OFCHECK_EQUAL(root->getLast()->getIdent(), nodeID + 3);
    OFCHECK_EQUAL(root->getChildCount(), 3);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK_EQUAL(node2->getLast()->getIdent(), nodeID + 5);
    OFCHECK_EQUAL(node2->getChildCount(), 2);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    const DSRTreeNode *node3 = tree.getNode();
    OFCHECK(node3->getLast() == NULL);
    OFCHECK_EQUAL(node3->getChildCount(), 0);
    /* add a node below a node with child nodes, i.e. after its last child node */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent) > 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.3");
    OFCHECK(node2->getLast() == tree.getNode());
    OFCHECK_EQUAL(node2->getChildCount(), 3);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below a node with child nodes */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.4");
    OFCHECK_EQUAL(node2->getLast()->getIdent(), listID + 2);
    OFCHECK_EQUAL(node2->getChildCount(), 5);
    OFCHECK_EQUAL(tree.gotoNext(), listID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.5");
    OFCHECK(checkChildNodes(tree));
    /* add a node below a node without child nodes */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent) > 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3.1");
    OFCHECK(node3->getLast() == tree.getNode());
    OFCHECK_EQUAL(node3->getChildCount(), 1);
    /* add a node after the last child node */
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent) > 0);
    const DSRTreeNode *last3 = tree.getNode();
    OFCHECK(node3->getLast() == last3);
    OFCHECK_EQUAL(node3->getChildCount(), 2);
    /* add a list of siblings before the last child node */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(node3->getLast() == last3);
    OFCHECK_EQUAL(node3->getChildCount(), 4);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings after a child node that is not the last one */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK_EQUAL(root->getLast()->getIdent(), nodeID + 3);
    OFCHECK_EQUAL(root->getChildCount(), 5);
    /* add a list of siblings after the last child node */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK_EQUAL(root->getLast()->getIdent(), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 7);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below a node without child nodes, before its first child */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    const DSRTreeNode *node5 = tree.getNode();
    OFCHECK_EQUAL(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK_EQUAL(node5->getLast()->getIdent(), listID + 2);
    OFCHECK_EQUAL(node5->getChildCount(), 2);
    /* ... and below a node with child nodes */
    const DSRTreeNode *last2 = node2->getLast();
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrentBeforeFirstChild) > 0);
    OFCHECK(node2->getLast() == last2);
    OFCHECK_EQUAL(node2->getChildCount(), 6);
    OFCHECK(checkChildNodes(tree));
    /* replace the last child node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL(tree.gotoNode(root->getLast()->getIdent()), root->getLast()->getIdent());
    OFCHECK_EQUAL(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK_EQUAL(root->getLast()->getIdent(), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 8);
    /* replace a child node that is not the last one by a single node */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK(tree.replaceNode(new DSRTreeNode()) > 0);
    OFCHECK_EQUAL(root->getLast()->getIdent(), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 8);
    OFCHECK(checkChildNodes(tree));
    /* remove the last child node, the previous sibling becomes the last child node */
    OFCHECK_EQUAL(tree.gotoNode(listID + 2), listID + 2);
    OFCHECK_EQUAL(tree.removeNode(), listID);
    OFCHECK(root->getLast() == tree.getNode());
    OFCHECK_EQUAL(root->getChildCount(), 7);
    /* remove the first child node */
    OFCHECK_EQUAL(tree.gotoParent(), nodeID);
    OFCHECK(tree.gotoChild() > 0);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK(root->getLast() != NULL);
    OFCHECK_EQUAL(root->getChildCount(), 6);
    OFCHECK(checkChildNodes(tree));
    /* remove all child nodes of a node, the last one has no siblings */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK(tree.gotoChild() > 0);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK_EQUAL(node5->getChildCount(), 1);
    OFCHECK(node5->getLast() == tree.getNode());
    OFCHECK_EQUAL(tree.removeNode(), nodeID + 5);
    OFCHECK(node5->getLast() == NULL);
    OFCHECK_EQUAL(node5->getChildCount(), 0);
    OFCHECK(checkChildNodes(tree));
    /* extract a subtree, its root node keeps its child nodes */
    OFCHECK_EQUAL(tree.gotoNode(nodeID + 2), nodeID + 2);
    const size_t count2 = node2->getChildCount();
    const size_t countRoot = root->getChildCount();
    DSRTree<> *subTree = tree.extractSubTree();
    if (subTree != NULL)
    {
        OFCHECK_EQUAL(node2->getChildCount(), count2);
        OFCHECK(node2->getLast() == last2);
        OFCHECK_EQUAL(root->getChildCount(), countRoot - 1);
        OFCHECK(checkChildNodes(*subTree));
        delete subTree;
    } else
        OFCHECK_FAIL("could not extract subtree");
    OFCHECK(checkChildNodes(tree));
    /* copy the tree */
    DSRTree<> copiedTree(tree);
    OFCHECK_EQUAL(copiedTree.countNodes(), tree.countNodes());
    OFCHECK(checkChildNodes(copiedTree));
}


OFTEST(dcmsr_addNodeWithoutLastChild)
{
    DSRTree<> tree;
    OFString posString;
    /* first, create a tree with a root node and two child nodes */
    InconsistentTreeNode *root = new InconsistentTreeNode();
    OFCHECK(tree.addNode(root) > 0);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent) > 0);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent) > 0);
    const DSRTreeNode *lastChild = tree.getNode();
    OFCHECK_EQUAL(root->getChildCount(), 2);
    /* then, remove the reference to the last child node and the number of child nodes */
    root->resetChildNodes();
    OFCHECK(root->getLast() == NULL);
    OFCHECK(!checkChildNodes(tree));
    /* adding a node below the root node still works, the missing values are determined again */
    OFCHECK(tree.gotoRoot() > 0);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent) > 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.3");
    OFCHECK(tree.getNode()->getPrev() == lastChild);
    OFCHECK(root->getLast() == tree.getNode());
    OFCHECK_EQUAL(root->getChildCount(), 3);
    /* check parent node and child nodes of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}
