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
 *  Purpose: test program for class DcmOtherByteOtherWord
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcvrobow.h"
#include "dcmtk/dcmdata/dcdeftag.h"


/* check that putString() of OB and OW accepts the full value range of a byte or word,
 * respectively, and rejects larger or negative values instead of truncating them silently */
OFTEST(dcmdata_otherByteOtherWord_putStringRange)
{
    DcmOtherByteOtherWord obElem(DcmTag(DCM_EncapsulatedDocument, EVR_OB));
    Uint8 byteVal = 1;
    OFCHECK(obElem.putString("00\\ff").good());
    OFCHECK(obElem.getUint8(byteVal, 0).good());
    OFCHECK_EQUAL(byteVal, 0x00);
    OFCHECK(obElem.getUint8(byteVal, 1).good());
    OFCHECK_EQUAL(byteVal, 0xff);
    OFCHECK(obElem.putString("100").bad());
    OFCHECK(obElem.putString("00\\1ff").bad());
    OFCHECK(obElem.putString("12345").bad());
    OFCHECK(obElem.putString("-1").bad());

    DcmOtherByteOtherWord owElem(DcmTag(DCM_RedPaletteColorLookupTableData, EVR_OW));
    Uint16 wordVal = 1;
    OFCHECK(owElem.putString("0000\\ffff").good());
    OFCHECK(owElem.getUint16(wordVal, 0).good());
    OFCHECK_EQUAL(wordVal, 0x0000);
    OFCHECK(owElem.getUint16(wordVal, 1).good());
    OFCHECK_EQUAL(wordVal, 0xffff);
    OFCHECK(owElem.putString("10000").bad());
    OFCHECK(owElem.putString("0000\\12345").bad());
    OFCHECK(owElem.putString("-1").bad());
}
