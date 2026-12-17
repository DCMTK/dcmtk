/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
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
 *    test program for the references to parent and child nodes of class DSRTreeNode
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"

#include "tsrhelp.h"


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


/* get the node ID of the given tree node (0 if 'node' is NULL) */
static DSRTypes::NodeID getNodeIdent(const DSRTreeNode *node)
{
    return (node != NULL) ? node->getIdent() : 0;
}


/* create a list of two siblings (the first one with a child node):
 *   1      (nodeID + 0)
 *   1.1    (nodeID + 1)
 *   2      (nodeID + 2)
 */
static DSRTypes::NodeID createListOfSiblings(DSRTree<> &tree)
{
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 3);
    return nodeID;
}


OFTEST(dcmsr_parentNodeOfTreeNodes)
{
    DSRTree<> tree;
    DSRTree<> list;
    DSRTypes::NodeID listID = 0;
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID);
    const DSRTreeNode *root = tree.getNode();
    OFCHECK(root->getUp() == NULL);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK(node2->getUp() == root);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    const DSRTreeNode *node3 = tree.getNode();
    OFCHECK(node3->getUp() == root);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    const DSRTreeNode *node5 = tree.getNode();
    OFCHECK(node5->getUp() == node2);
    /* the nodes on the top level of the list have no parent node */
    listID = createListOfSiblings(list);
    OFCHECK(checkParentNodes(list));
    OFCHECK(checkChildNodes(list));
    /* add a list of siblings after the current node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings before the current (first child) node */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 4), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(node2->getDown() == tree.getNode());
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node (with child nodes) */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node (without child nodes) */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == node3);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node3);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below the current node, before its first child */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(node2->getDown() == tree.getNode());
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* ... also if there are no child nodes */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK(tree.getNode()->getUp() == node5);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node5);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the current (first child) node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(root->getDown() == tree.getNode());
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == root);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the current (last child) node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == node2);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings before the root node, i.e. on the top level */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the (new) root node by a list of siblings */
    const DSRTypes::NodeID rootID = listID;
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), rootID);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK(tree.getNode()->getUp() == NULL);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract a subtree, its root node has no parent node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    DSRTree<> *subTree = tree.extractSubTree();
    if (subTree != NULL)
    {
        OFCHECK(node2->getUp() == NULL);
        OFCHECK(node2->getDown() != NULL);
        OFCHECK(node2->getDown()->getUp() == node2);
        OFCHECK(checkParentNodes(*subTree));
        OFCHECK(checkChildNodes(*subTree));
        /* and insert it again below another node */
        OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
        OFCHECK_EQUAL_ONCE(tree.addNode(subTree->getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), nodeID + 2);
        OFCHECK(node2->getUp() == node3);
        delete subTree;
    } else
        OFCHECK_FAIL("could not extract subtree");
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract a single node (with child nodes) */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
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
        OFCHECK_EQUAL_ONCE(newTree.addNode(node), nodeID + 2);
        OFCHECK(node->getUp() == NULL);
        OFCHECK(checkParentNodes(newTree));
        OFCHECK(checkChildNodes(newTree));
    } else
        OFCHECK_FAIL("could not extract node");
    /* remove a node (with child nodes) */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* copy the tree and clone a subtree */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), listID);
    DSRTree<> copiedTree(tree);
    OFCHECK_EQUAL(copiedTree.countNodes(), tree.countNodes());
    OFCHECK(checkParentNodes(copiedTree));
    OFCHECK(checkChildNodes(copiedTree));
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID), nodeID);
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
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 4), nodeID + 4);
    DSRTreeNode *node4 = tree.getNode();
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    DSRTreeNode *node5 = tree.getNode();
    /* add a node before the first child node, the cursor does not know the parent node */
    OFCHECK_EQUAL_ONCE(tree.setCursorToNode(node4), nodeID + 4);
    OFCHECK(!tree.hasParentNode());
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 6);
    DSRTreeNode *node6 = tree.getNode();
    OFCHECK(node2->getDown() == node6);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* add a node before the last child node, i.e. after the previous sibling */
    OFCHECK_EQUAL_ONCE(tree.setCursorToNode(node5), nodeID + 5);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_beforeCurrent), nodeID + 7);
    DSRTreeNode *node7 = tree.getNode();
    OFCHECK(node4->getNext() == node7);
    OFCHECK(node5->getPrev() == node7);
    OFCHECK_EQUAL(tree.countNodes(), 8);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* replace the first child node */
    OFCHECK_EQUAL_ONCE(tree.setCursorToNode(node6), nodeID + 6);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(new DSRTreeNode()), nodeID + 8);
    DSRTreeNode *node8 = tree.getNode();
    OFCHECK(node2->getDown() == node8);
    OFCHECK(node4->getPrev() == node8);
    OFCHECK_EQUAL(tree.countNodes(), 8);
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    /* extract the first child node (with following siblings) */
    OFCHECK_EQUAL_ONCE(tree.setCursorToNode(node8), nodeID + 8);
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
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    OFCHECK(checkChildNodes(tree));
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID);
    const DSRTreeNode *root = tree.getNode();
    OFCHECK_EQUAL(getNodeIdent(root->getLast()), nodeID + 3);
    OFCHECK_EQUAL(root->getChildCount(), 3);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    const DSRTreeNode *node2 = tree.getNode();
    OFCHECK_EQUAL(getNodeIdent(node2->getLast()), nodeID + 5);
    OFCHECK_EQUAL(node2->getChildCount(), 2);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    const DSRTreeNode *node3 = tree.getNode();
    OFCHECK(node3->getLast() == NULL);
    OFCHECK_EQUAL(node3->getChildCount(), 0);
    /* add a node below a node with child nodes, i.e. after its last child node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent) > 0);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.3");
    OFCHECK(node2->getLast() == tree.getNode());
    OFCHECK_EQUAL(node2->getChildCount(), 3);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below a node with child nodes */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.goUp(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrent), listID);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.4");
    OFCHECK_EQUAL(getNodeIdent(node2->getLast()), listID + 2);
    OFCHECK_EQUAL(node2->getChildCount(), 5);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), listID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.5");
    OFCHECK(checkChildNodes(tree));
    /* add a node below a node without child nodes */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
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
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_beforeCurrent), listID);
    OFCHECK(node3->getLast() == last3);
    OFCHECK_EQUAL(node3->getChildCount(), 4);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings after a child node that is not the last one */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK_EQUAL(getNodeIdent(root->getLast()), nodeID + 3);
    OFCHECK_EQUAL(root->getChildCount(), 5);
    /* add a list of siblings after the last child node */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_afterCurrent), listID);
    OFCHECK_EQUAL(getNodeIdent(root->getLast()), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 7);
    OFCHECK(checkChildNodes(tree));
    /* add a list of siblings below a node without child nodes, before its first child */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    const DSRTreeNode *node5 = tree.getNode();
    OFCHECK_EQUAL_ONCE(tree.addNode(list.getAndRemoveRootNode(), DSRTypes::AM_belowCurrentBeforeFirstChild), listID);
    OFCHECK_EQUAL(getNodeIdent(node5->getLast()), listID + 2);
    OFCHECK_EQUAL(node5->getChildCount(), 2);
    /* ... and below a node with child nodes */
    const DSRTreeNode *last2 = node2->getLast();
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrentBeforeFirstChild) > 0);
    OFCHECK(node2->getLast() == last2);
    OFCHECK_EQUAL(node2->getChildCount(), 6);
    OFCHECK(checkChildNodes(tree));
    /* replace the last child node by a list of siblings */
    listID = createListOfSiblings(list);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(getNodeIdent(root->getLast())), getNodeIdent(root->getLast()));
    OFCHECK_EQUAL_ONCE(tree.replaceNode(list.getAndRemoveRootNode()), listID);
    OFCHECK_EQUAL(getNodeIdent(root->getLast()), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 8);
    /* replace a child node that is not the last one by a single node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK(tree.replaceNode(new DSRTreeNode()) > 0);
    OFCHECK_EQUAL(getNodeIdent(root->getLast()), listID + 2);
    OFCHECK_EQUAL(root->getChildCount(), 8);
    OFCHECK(checkChildNodes(tree));
    /* remove the last child node, the previous sibling becomes the last child node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(listID + 2), listID + 2);
    OFCHECK_EQUAL_ONCE(tree.removeNode(), listID);
    OFCHECK(root->getLast() == tree.getNode());
    OFCHECK_EQUAL(root->getChildCount(), 7);
    /* remove the first child node */
    OFCHECK_EQUAL_ONCE(tree.gotoParent(), nodeID);
    OFCHECK(tree.gotoChild() > 0);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK(root->getLast() != NULL);
    OFCHECK_EQUAL(root->getChildCount(), 6);
    OFCHECK(checkChildNodes(tree));
    /* remove all child nodes of a node, the last one has no siblings */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), nodeID + 5);
    OFCHECK(tree.gotoChild() > 0);
    OFCHECK(tree.removeNode() > 0);
    OFCHECK_EQUAL(node5->getChildCount(), 1);
    OFCHECK(node5->getLast() == tree.getNode());
    OFCHECK_EQUAL_ONCE(tree.removeNode(), nodeID + 5);
    OFCHECK(node5->getLast() == NULL);
    OFCHECK_EQUAL(node5->getChildCount(), 0);
    OFCHECK(checkChildNodes(tree));
    /* extract a subtree, its root node keeps its child nodes */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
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
    /* first, create a tree with a root node and two child nodes:
     *   1    (root node)
     *   1.1
     *   1.2  (last child node)
     */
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
