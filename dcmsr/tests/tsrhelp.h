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
 *    helper functions for the test programs of module dcmsr
 *
 */


#ifndef TSRHELP_H
#define TSRHELP_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrtree.h"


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


/* create a simple tree of 6 nodes (with a single root node):
 *   1      (nodeID + 0)
 *   1.1    (nodeID + 1)
 *   1.2    (nodeID + 2)
 *   1.2.1  (nodeID + 4)
 *   1.2.2  (nodeID + 5)
 *   1.3    (nodeID + 3)
 */
inline DSRTypes::NodeID createSimpleTree(DSRTree<> &tree)
{
    const DSRTypes::NodeID nodeID = tree.getNextNodeID();
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode()), nodeID + 0);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 1);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 3);
    OFCHECK_EQUAL_ONCE(tree.gotoPrevious(), nodeID + 2);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_belowCurrent), nodeID + 4);
    OFCHECK_EQUAL_ONCE(tree.addNode(new DSRTreeNode(), DSRTypes::AM_afterCurrent), nodeID + 5);
    OFCHECK_EQUAL(tree.countNodes(), 6);
    return nodeID;
}


#endif
