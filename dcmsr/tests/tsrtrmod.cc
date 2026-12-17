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
 *    test program for classes DSRTree and DSRTreeNodeCursor (modification of an existing tree)
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"

#include "tsrhelp.h"


OFTEST(dcmsr_removeTreeNode)
{
    DSRTree<> tree;
    OFString posString;
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* remove first child node, cursor is set to the next sibling */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 4), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.removeNode(), nodeID + 5);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.1");
    OFCHECK_EQUAL(tree.countNodes(), 5);
    /* remove only child node, cursor is set to the parent */
    OFCHECK_EQUAL_ONCE(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK(!tree.hasChildNodes());
    OFCHECK_EQUAL(tree.countNodes(), 4);
    /* remove last sibling, cursor is set to the previous sibling */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 3), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL(tree.countNodes(), 3);
    /* remove first sibling, the position of the next sibling changes */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 1), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.removeNode(), nodeID + 2);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.1");
    OFCHECK_EQUAL(tree.countNodes(), 2);
    /* remove the root node (with its remaining child node) */
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.removeNode(), 0 /* tree is now empty */);
    OFCHECK(tree.isEmpty());
    OFCHECK(!tree.isValid());
    /* removing a node from an empty tree fails */
    OFCHECK_EQUAL_ONCE(tree.removeNode(), 0);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
}


OFTEST(dcmsr_extractTreeNode)
{
    DSRTree<> tree;
    OFString posString;
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* extract a node with two child nodes from the tree */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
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
        OFCHECK_EQUAL_ONCE(newTree.addNode(node, DSRTypes::AM_belowCurrent), nodeID + 2);
        OFCHECK_EQUAL(newTree.countNodes(), 4);
        /* the moved nodes keep their IDs, which are still unique */
        OFCHECK_EQUAL_ONCE(newTree.gotoNode(nodeID + 5), nodeID + 5);
        OFCHECK_EQUAL(newTree.getPosition(posString), "1.1.2");
        OFCHECK_EQUAL_ONCE(newTree.gotoRoot(), rootID);
        OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 5), 0 /* not found */);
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
    /* first, create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* create a subtree of 2 nodes that replaces a node with two child nodes */
    DSRTree<> subTree;
    const DSRTypes::NodeID subNodeID = subTree.addNode(new DSRTreeNode());
    OFCHECK(subNodeID > 0);
    OFCHECK_EQUAL_ONCE(subTree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), subNodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(subTree.getAndRemoveRootNode()), subNodeID);
    OFCHECK(subTree.isEmpty());
    /* the old node and its child nodes have been deleted */
    OFCHECK_EQUAL(tree.countNodes(), 5);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2");
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 4), 0 /* not found */);
    /* check the references to the siblings and to the new child node */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(subNodeID), subNodeID);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), subNodeID);
    OFCHECK_EQUAL_ONCE(tree.gotoNext(), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(subNodeID + 1), subNodeID + 1);
    OFCHECK_EQUAL(tree.getPosition(posString), "1.2.1");
    /* replacing a node by nothing fails */
    OFCHECK_EQUAL_ONCE(tree.replaceNode(NULL), 0);
    OFCHECK_EQUAL(tree.getNodeID(), subNodeID + 1);
    /* check parent node of all tree nodes */
    OFCHECK(checkParentNodes(tree));
    OFCHECK(checkChildNodes(tree));
    OFCHECK(checkParentNodes(subTree));
    OFCHECK(checkChildNodes(subTree));
}


OFTEST(dcmsr_invalidTreeNodeOperations)
{
    DSRTree<> tree;
    /* operations on an empty tree fail */
    OFCHECK(!tree.isValid());
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(1), 0);
    OFCHECK_EQUAL_ONCE(tree.iterate(), 0);
    OFCHECK_EQUAL(tree.getNodeID(), 0);
    OFCHECK_EQUAL(tree.getLevel(), 0);
    /* create a simple tree (see tsrhelp.h) */
    const DSRTypes::NodeID nodeID = createSimpleTree(tree);
    /* adding nothing fails, the cursor remains unchanged */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(nodeID + 2), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(NULL), 0);
    OFCHECK_EQUAL(tree.getNodeID(), nodeID + 2);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    /* adding a node that has a preceding sibling (i.e. is part of a tree) fails */
    DSRTree<> otherTree;
    const DSRTypes::NodeID otherID = createSimpleTree(otherTree);
    OFCHECK_EQUAL_ONCE(otherTree.gotoNode(otherID + 3), otherID + 3);
    OFCHECK_EQUAL_ONCE(tree.addNode(otherTree.getNode()), 0);
    OFCHECK_EQUAL_ONCE(tree.replaceNode(otherTree.getNode()), 0);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    OFCHECK_EQUAL(otherTree.countNodes(), 6);
    /* searching for an invalid or unknown ID fails */
    OFCHECK_EQUAL_ONCE(tree.gotoNode(0), 0);
    OFCHECK_EQUAL_ONCE(tree.gotoNode(otherID), 0);
    /* adding a node to a non-empty tree with invalid cursor also fails */
    if (!tree.isValid())
    {
        DSRTreeNode *node = new DSRTreeNode();
        OFCHECK_EQUAL_ONCE(tree.addNode(node), 0);
        OFCHECK_EQUAL(tree.countNodes(), 6);
        delete node;
    } else
        OFCHECK_FAIL("cursor should be invalid after failed search");
    OFCHECK_EQUAL_ONCE(tree.gotoRoot(), nodeID + 0);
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
    OFCHECK_EQUAL_ONCE(singleTree.gotoRoot(), newRootID);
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
