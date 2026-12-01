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
static STD_NAMESPACE atomic<size_t> IdentCounter(1);
#else
// tree node counter used to create unique identifiers
static size_t IdentCounter = 1;
// mutex protecting access to the tree node counter
static OFMutex IdentCounterMutex;
#endif /* HAVE_STL_ATOMIC */
#else
// tree node counter used to create unique identifiers
static size_t IdentCounter = 1;
#endif /* WITH_THREADS */


/*------------------*
 *  implementation  *
 *------------------*/

size_t DSRTreeNode::getIdentCounter()
{
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.lock();
#endif
    /* get current value of the counter (atomic operation if available) */
    const size_t counter = IdentCounter;
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.unlock();
#endif
    return counter;
}


size_t DSRTreeNode::createIdent()
{
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.lock();
#endif
    /* get current value and increase the counter (atomic operation if available) */
    const size_t ident = IdentCounter++;
#if defined(WITH_THREADS) && !defined(HAVE_STL_ATOMIC)
    IdentCounterMutex.unlock();
#endif
    return ident;
}


// NB: the implementation of the template class has been moved to the header file
