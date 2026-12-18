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
 *  Author:  GitHub user "dlazobnaKocka"
 *
 *  Purpose: test program for class DcmIntegerString
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oflimits.h"
#include "dcmtk/dcmdata/dcvris.h"
#include "dcmtk/dcmdata/dcdeftag.h"


/* check that DcmIntegerString::getSint32() accepts the full Sint32 range and rejects
 * values outside of it instead of letting them wrap around silently */
OFTEST(dcmdata_integerString_getSint32)
{
    DcmIntegerString intStr(DCM_NumberOfFrames);
    Sint32 val = 0;
    OFCHECK(intStr.putString(" -2147483648\\+2147483647 ").good());
    OFCHECK(intStr.getSint32(val, 0).good());
    OFCHECK_EQUAL(val, OFnumeric_limits<Sint32>::min());
    OFCHECK(intStr.getSint32(val, 1).good());
    OFCHECK_EQUAL(val, OFnumeric_limits<Sint32>::max());
    /* values outside the 32-bit range must not wrap around silently */
    OFCHECK(intStr.putString("2147483648\\-2147483649\\4294967297").good());
    OFCHECK(intStr.getSint32(val, 0).bad());
    OFCHECK(intStr.getSint32(val, 1).bad());
    OFCHECK(intStr.getSint32(val, 2).bad());
    OFCHECK(intStr.putString("abc").good());
    OFCHECK(intStr.getSint32(val).bad());
}
