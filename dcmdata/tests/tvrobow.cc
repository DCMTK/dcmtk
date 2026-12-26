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
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcovlay.h"
#include "dcmtk/dcmdata/dcpixel.h"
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


/* check that the result corresponds to the actual output of getOFString() for various VRs */
OFTEST(dcmdata_usesHexFormatForStringOutput)
{
    const DcmEVR hexVRs[] = { EVR_OB, EVR_OW, EVR_UN, EVR_UNKNOWN, EVR_UNKNOWN2B, EVR_ox, EVR_lt };
    const DcmEVR otherVRs[] = { EVR_LO, EVR_UI, EVR_DS, EVR_US, EVR_UL, EVR_FD, EVR_AT, EVR_OD, EVR_OF, EVR_OL, EVR_OV, EVR_SQ };
    for (size_t i = 0; i < sizeof(hexVRs) / sizeof(hexVRs[0]); ++i)
    {
        DcmElement *element = NULL;
        OFCHECK(DcmItem::newDicomElementWithVR(element, DcmTag(DCM_PatientID, hexVRs[i])).good());
        if (element != NULL)
        {
            OFString value;
            OFCHECK(element->usesHexFormatForStringOutput());
            OFCHECK(element->putString("12\\ab").good());
            OFCHECK(element->getOFStringArray(value).good());
            OFCHECK((value == "12\\ab") || (value == "0012\\00ab"));
            delete element;
        }
    }
    for (size_t j = 0; j < sizeof(otherVRs) / sizeof(otherVRs[0]); ++j)
    {
        DcmElement *element = NULL;
        OFCHECK(DcmItem::newDicomElementWithVR(element, DcmTag(DCM_PatientID, otherVRs[j])).good());
        if (element != NULL)
        {
            OFCHECK(!element->usesHexFormatForStringOutput());
            delete element;
        }
    }
    /* also check derived classes */
    OFCHECK(DcmPixelData(DCM_PixelData).usesHexFormatForStringOutput());
    OFCHECK(DcmOverlayData(DCM_OverlayData).usesHexFormatForStringOutput());
}
