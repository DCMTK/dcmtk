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
 *  Module:  dcmdata
 *
 *  Author:  Michael Onken
 *
 *  Purpose: test program for class DcmAttributeTag
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcvrat.h"
#include "dcmtk/dcmdata/dcdeftag.h"


/* check that putString() of AT accepts group and element numbers in the full 16-bit
 * range and rejects larger values instead of truncating them silently */
OFTEST(dcmdata_attributeTag_putStringRange)
{
    DcmAttributeTag atElem(DCM_FrameIncrementPointer);
    DcmTagKey tagVal;
    OFCHECK(atElem.putString("(0008,0020)\\(ffff,ffff)").good());
    OFCHECK(atElem.getTagVal(tagVal, 0).good());
    OFCHECK_EQUAL(tagVal, DcmTagKey(0x0008, 0x0020));
    OFCHECK(atElem.getTagVal(tagVal, 1).good());
    OFCHECK_EQUAL(tagVal, DcmTagKey(0xffff, 0xffff));
    OFCHECK(atElem.putString("(10008,0020)").bad());
    OFCHECK(atElem.putString("(0008,0020)\\(0008,10020)").bad());
    OFCHECK(atElem.putString("(100000008,0020)").bad());
    OFCHECK(atElem.putString("(0008,-1)").bad());
    /* the parentheses are mandatory and empty values are not allowed */
    OFCHECK(atElem.putString("0008,0020").bad());
    OFCHECK(atElem.putString("(0008,0020)\\").bad());
}
