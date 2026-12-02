/*
 *
 *  Copyright (C) 2000-2026, OFFIS e.V.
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
 *    classes: DSRTreeNode, DSRTree
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrtree.h"

#include "dcmtk/ofstd/oflimits.h"

#ifdef WITH_THREADS
#ifdef HAVE_STL_ATOMIC
#include <atomic>
#else
#include "dcmtk/ofstd/ofthread.h"
#endif /* HAVE_STL_ATOMIC */
#endif /* WITH_THREADS */


/*-------------------*
 *  global counters  *
 *-------------------*/

#ifdef WITH_THREADS
#ifdef HAVE_STL_ATOMIC
// tree node counter used to create unique identifiers (atomic, i.e. thread-safe)
static STD_NAMESPACE atomic<DSRTypes::NodeID> IdentCounter(1);
#else
// tree node counter used to create unique identifiers
static DSRTypes::NodeID IdentCounter = 1;
// mutex protecting access to the tree node counter
static OFMutex IdentCounterMutex;
#endif /* HAVE_STL_ATOMIC */
#else
// tree node counter used to create unique identifiers
static DSRTypes::NodeID IdentCounter = 1;
#endif /* WITH_THREADS */

// maximum value of the tree node counter, i.e. no more identifiers can be created
static const DSRTypes::NodeID MaxIdentCounter = OFnumeric_limits<DSRTypes::NodeID>::max();


/*------------------*
 *  implementation  *
 *------------------*/

DSRTypes::NodeID DSRTreeNode::getNextNodeID()
{
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.lock();
#endif
    /* get current value of the counter (atomic operation if available) */
    const NodeID counter = IdentCounter;
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.unlock();
#endif
    /* return 0 if no more IDs can be created */
    return (counter < MaxIdentCounter) ? counter : 0;
}


OFBool DSRTreeNode::setNextNodeID(const NodeID nodeID)
{
    OFBool result = OFFalse;
    /* the value 0 denotes an invalid identifier */
    if (nodeID > 0)
    {
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
        IdentCounterMutex.lock();
#endif
        /* set new value of the counter (atomic operation if available) */
        IdentCounter = nodeID;
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
        IdentCounterMutex.unlock();
#endif
        result = OFTrue;
    }
    return result;
}


DSRTypes::NodeID DSRTreeNode::createIdent()
{
    /* the value 0 denotes an invalid identifier */
    NodeID ident = 0;
#ifdef WITH_THREADS
#ifdef HAVE_STL_ATOMIC
    NodeID counter = IdentCounter.load();
    /* try to increase the counter until it succeeds or the maximum has been reached */
    while ((ident == 0) && (counter < MaxIdentCounter))
    {
        /* atomic operation: only succeeds if the counter has not been changed in the
           meantime by another thread, otherwise 'counter' is set to its current value */
        if (IdentCounter.compare_exchange_weak(counter, counter + 1))
            ident = counter;
    }
#else
    IdentCounterMutex.lock();
    /* increase the counter unless the maximum value has been reached */
    if (IdentCounter < MaxIdentCounter)
        ident = IdentCounter++;
    IdentCounterMutex.unlock();
#endif /* HAVE_STL_ATOMIC */
#else
    /* increase the counter unless the maximum value has been reached */
    if (IdentCounter < MaxIdentCounter)
        ident = IdentCounter++;
#endif /* WITH_THREADS */
    /* a node with an invalid identifier cannot be added to a tree, so report it */
    if (ident == 0)
        DCMSR_ERROR("Cannot create unique node identifier, maximum number reached");
    return ident;
}


// NB: the implementation of the template class has been moved to the header file
