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
 *  Purpose: test program for putString() of the VR classes with binary values
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcvrss.h"
#include "dcmtk/dcmdata/dcvrus.h"
#include "dcmtk/dcmdata/dcvrsl.h"
#include "dcmtk/dcmdata/dcvrul.h"
#include "dcmtk/dcmdata/dcvrsv.h"
#include "dcmtk/dcmdata/dcvruv.h"
#include "dcmtk/dcmdata/dcvrfl.h"
#include "dcmtk/dcmdata/dcvrfd.h"
#include "dcmtk/dcmdata/dcvrat.h"
#include "dcmtk/dcmdata/dcvrobow.h"
#include "dcmtk/dcmdata/dctag.h"


/* Check the behavior that putString() of all VR classes with binary values has in
 * common. "valid" consists of four values, "invalid" contains a value that cannot be
 * converted, and "bytesPerValue" is the size of a single value in the element.
 */
static void checkPutString(DcmElement &elem,
                           const char *valid,
                           const char *invalid,
                           const Uint32 bytesPerValue)
{
    /* all values of a multi-valued string are stored */
    OFCHECK(elem.putString(valid).good());
    OFCHECK_EQUAL(elem.getLength(), 4 * bytesPerValue);
    /* a value that cannot be converted is an error and leaves the element untouched */
    OFCHECK(elem.putString(invalid) == EC_CorruptedData);
    OFCHECK_EQUAL(elem.getLength(), 4 * bytesPerValue);
    /* only the given number of characters is used, here: the first two values */
    const char *separator = strchr(valid, '\\');
    separator = (separator != NULL) ? strchr(separator + 1, '\\') : NULL;
    OFCHECK(separator != NULL);
    if (separator != NULL)
    {
        OFCHECK(elem.putString(valid, OFstatic_cast(Uint32, separator - valid)).good());
        OFCHECK_EQUAL(elem.getLength(), 2 * bytesPerValue);
    }
    /* an empty string clears the value */
    OFCHECK(elem.putString("").good());
    OFCHECK_EQUAL(elem.getLength(), 0);
    OFCHECK(elem.putString(valid).good());
    OFCHECK(elem.putString(NULL, 0).good());
    OFCHECK_EQUAL(elem.getLength(), 0);
}


/* check that putString() of the VR classes with binary values splits a multi-valued
 * string, converts all values, rejects a string with an invalid value without changing
 * the element, respects the given string length and clears the value for an empty string */
OFTEST(dcmdata_binaryVR_putString)
{
    const DcmTagKey key(0x1111, 0x1111);

    DcmSignedShort ssElem(key);
    checkPutString(ssElem, "1\\-2\\3\\4", "1\\x\\3\\4", 2);
    DcmUnsignedShort usElem(key);
    checkPutString(usElem, "1\\2\\3\\4", "1\\\\3\\4", 2);
    DcmSignedLong slElem(key);
    checkPutString(slElem, "1\\-2\\3\\4", "1\\-2\\3\\", 4);
    DcmUnsignedLong ulElem(key);
    checkPutString(ulElem, "1\\2\\3\\4", "\\2\\3\\4", 4);
    DcmSigned64bitVeryLong svElem(key);
    checkPutString(svElem, "1\\-2\\3\\4", "1\\-2\\3\\x", 8);
    DcmUnsigned64bitVeryLong uvElem(key);
    checkPutString(uvElem, "1\\2\\3\\4", "1\\2\\-3\\4", 8);

    DcmFloatingPointSingle flElem(key);
    checkPutString(flElem, "1.5\\-2.25\\1e3\\0", "1.5\\\\1e3\\0", 4);
    Float32 fl = 0;
    OFCHECK(flElem.putString("1.5\\-2.25\\1e3").good());
    OFCHECK(flElem.getFloat32(fl, 0).good());
    OFCHECK_EQUAL(fl, 1.5f);
    OFCHECK(flElem.getFloat32(fl, 1).good());
    OFCHECK_EQUAL(fl, -2.25f);
    OFCHECK(flElem.getFloat32(fl, 2).good());
    OFCHECK_EQUAL(fl, 1000.0f);

    DcmFloatingPointDouble fdElem(key);
    checkPutString(fdElem, "1.5\\-2.25\\1e3\\0", "1.5\\abc\\1e3\\0", 8);
    Float64 fd = 0;
    OFCHECK(fdElem.putString("1.5\\-2.25\\1e3").good());
    OFCHECK(fdElem.getFloat64(fd, 0).good());
    OFCHECK_EQUAL(fd, 1.5);
    OFCHECK(fdElem.getFloat64(fd, 1).good());
    OFCHECK_EQUAL(fd, -2.25);
    OFCHECK(fdElem.getFloat64(fd, 2).good());
    OFCHECK_EQUAL(fd, 1000.0);

    DcmAttributeTag atElem(key);
    checkPutString(atElem, "(0008,0020)\\(0010,0010)\\(0020,000d)\\(7fe0,0010)",
                   "(0008,0020)\\(0010,0010\\(0020,000d)\\(7fe0,0010)", 4);
    DcmTagKey at;
    OFCHECK(atElem.putString("(0008,0020)\\(7fe0,0010)").good());
    OFCHECK(atElem.getTagVal(at, 0).good());
    OFCHECK_EQUAL(at, DcmTagKey(0x0008, 0x0020));
    OFCHECK(atElem.getTagVal(at, 1).good());
    OFCHECK_EQUAL(at, DcmTagKey(0x7fe0, 0x0010));

    DcmOtherByteOtherWord obElem(DcmTag(key, EVR_OB));
    checkPutString(obElem, "01\\02\\0a\\ff", "01\\zz\\0a\\ff", 1);
    DcmOtherByteOtherWord owElem(DcmTag(key, EVR_OW));
    checkPutString(owElem, "0001\\0002\\000a\\ffff", "0001\\0002\\\\ffff", 2);
}
