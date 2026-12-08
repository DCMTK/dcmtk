/*
 *
 *  Copyright (C) 2026, OFFIS e.V.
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
 *  Module:  ofstd
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for classes OFOrderedSet and OFUnorderedSet
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofoset.h"
#include "dcmtk/ofstd/ofuoset.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFOrderedSet)
{
    OFOrderedSet<int> set1;
    set1.Insert(3);
    set1.Insert(1);
    set1.Insert(2);
    OFCHECK_EQUAL(set1.NumberOfElements(), 3);
    OFCHECK_EQUAL(set1[0], 3);
    OFCHECK_EQUAL(set1[2], 2);
    // copy constructor
    OFOrderedSet<int> set2(set1);
    OFCHECK(set2 == set1);
    // assignment operator (resulted in an endless recursion in previous versions)
    OFOrderedSet<int> set3;
    set3.Insert(4);
    set3 = set1;
    OFCHECK_EQUAL(set3.NumberOfElements(), 3);
    OFCHECK(set3 == set1);
    // assignment to itself
    const OFOrderedSet<int> &ref = set3;
    set3 = ref;
    OFCHECK(set3 == set1);
    // assign() method
    OFOrderedSet<int> set4;
    set4.assign(set1);
    OFCHECK(set4 == set1);
    // the copies are independent of the original set
    set1.Remove(1);
    OFCHECK_EQUAL(set1.NumberOfElements(), 2);
    OFCHECK_EQUAL(set2.NumberOfElements(), 3);
    OFCHECK_EQUAL(set3.NumberOfElements(), 3);
    OFCHECK_EQUAL(set4.NumberOfElements(), 3);
    OFCHECK(set4 != set1);
}


OFTEST(ofstd_OFUnorderedSet)
{
    OFUnorderedSet<int> set1;
    set1.Insert(3);
    set1.Insert(1);
    set1.Insert(2);
    OFCHECK_EQUAL(set1.NumberOfElements(), 3);
    // copy constructor
    OFUnorderedSet<int> set2(set1);
    OFCHECK(set2 == set1);
    // assignment operator
    OFUnorderedSet<int> set3;
    set3.Insert(4);
    set3 = set1;
    OFCHECK_EQUAL(set3.NumberOfElements(), 3);
    OFCHECK(set3 == set1);
    OFCHECK(!set3.Contains(4));
    // the copies are independent of the original set
    set1.Remove(1);
    OFCHECK_EQUAL(set1.NumberOfElements(), 2);
    OFCHECK_EQUAL(set2.NumberOfElements(), 3);
    OFCHECK(set3 != set1);
}
