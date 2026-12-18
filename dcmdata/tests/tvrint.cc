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
 *  Purpose: test program for the binary integer VRs (SS, US, SL, UL, SV, UV)
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oflimits.h"
#include "dcmtk/dcmdata/dcvrss.h"
#include "dcmtk/dcmdata/dcvrus.h"
#include "dcmtk/dcmdata/dcvrsl.h"
#include "dcmtk/dcmdata/dcvrul.h"
#include "dcmtk/dcmdata/dcvrsv.h"
#include "dcmtk/dcmdata/dcvruv.h"
#include "dcmtk/dcmdata/dctagkey.h"


/* check that putString() of the binary integer VRs accepts the full value range of
 * the respective type and rejects values outside of it (including negative values
 * for the unsigned VRs) instead of letting them wrap around silently */
OFTEST(dcmdata_integerVR_putStringRange)
{
    const DcmTagKey key(0x1111, 0x1111);
    DcmSignedShort ssElem(key);
    Sint16 ss = 0;
    OFCHECK(ssElem.putString("-32768\\+32767").good());
    OFCHECK(ssElem.getSint16(ss, 0).good());
    OFCHECK_EQUAL(ss, OFnumeric_limits<Sint16>::min());
    OFCHECK(ssElem.getSint16(ss, 1).good());
    OFCHECK_EQUAL(ss, OFnumeric_limits<Sint16>::max());
    OFCHECK(ssElem.putString("-32769").bad());
    OFCHECK(ssElem.putString("1\\32768").bad());

    DcmUnsignedShort usElem(key);
    Uint16 us = 1;
    OFCHECK(usElem.putString("0\\65535").good());
    OFCHECK(usElem.getUint16(us, 0).good());
    OFCHECK_EQUAL(us, 0);
    OFCHECK(usElem.getUint16(us, 1).good());
    OFCHECK_EQUAL(us, OFnumeric_limits<Uint16>::max());
    OFCHECK(usElem.putString("65536").bad());
    OFCHECK(usElem.putString("-1").bad());

    DcmSignedLong slElem(key);
    Sint32 sl = 0;
    OFCHECK(slElem.putString("-2147483648\\2147483647").good());
    OFCHECK(slElem.getSint32(sl, 0).good());
    OFCHECK_EQUAL(sl, OFnumeric_limits<Sint32>::min());
    OFCHECK(slElem.getSint32(sl, 1).good());
    OFCHECK_EQUAL(sl, OFnumeric_limits<Sint32>::max());
    OFCHECK(slElem.putString("-2147483649").bad());
    OFCHECK(slElem.putString("2147483648").bad());
    OFCHECK(slElem.putString("4294967298").bad());

    DcmUnsignedLong ulElem(key);
    Uint32 ul = 1;
    OFCHECK(ulElem.putString("0\\4294967295").good());
    OFCHECK(ulElem.getUint32(ul, 0).good());
    OFCHECK_EQUAL(ul, 0);
    OFCHECK(ulElem.getUint32(ul, 1).good());
    OFCHECK_EQUAL(ul, OFnumeric_limits<Uint32>::max());
    OFCHECK(ulElem.putString("4294967296").bad());
    OFCHECK(ulElem.putString("-1").bad());

    DcmSigned64bitVeryLong svElem(key);
    Sint64 sv = 0;
    OFCHECK(svElem.putString("-9223372036854775808\\9223372036854775807").good());
    OFCHECK(svElem.getSint64(sv, 0).good());
    OFCHECK_EQUAL(sv, OFnumeric_limits<Sint64>::min());
    OFCHECK(svElem.getSint64(sv, 1).good());
    OFCHECK_EQUAL(sv, OFnumeric_limits<Sint64>::max());
    OFCHECK(svElem.putString("-9223372036854775809").bad());
    OFCHECK(svElem.putString("9223372036854775808").bad());

    DcmUnsigned64bitVeryLong uvElem(key);
    Uint64 uv = 1;
    OFCHECK(uvElem.putString("0\\18446744073709551615").good());
    OFCHECK(uvElem.getUint64(uv, 0).good());
    OFCHECK_EQUAL(uv, 0);
    OFCHECK(uvElem.getUint64(uv, 1).good());
    OFCHECK_EQUAL(uv, OFnumeric_limits<Uint64>::max());
    OFCHECK(uvElem.putString("18446744073709551616").bad());
    OFCHECK(uvElem.putString("-1").bad());
}
