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
 *    test program for the node identifiers of class DSRTreeNode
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
