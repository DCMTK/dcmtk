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
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for the properties of UIDs
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcuid.h"


OFTEST(dcmdata_checkImageStorageSOPClasses)
{
  DcmUIDProperties properties;
  /* each storage SOP Class with IOD type "image" should be listed as an image SOP Class, and vice versa */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
    if (dcmGetPropertiesOfUID(sopClassUID, properties))
    {
      OFCHECK_MSG(properties.subType == EUST_Storage, OFString("SOP Class listed although not a storage SOP Class: ") + sopClassUID);
      if (properties.iodType == EUIT_Image)
        OFCHECK_MSG(dcmIsImageStorageSOPClassUID(sopClassUID), OFString("image storage SOP Class not listed as an image: ") + sopClassUID);
      else
        OFCHECK_MSG(!dcmIsImageStorageSOPClassUID(sopClassUID), OFString("SOP Class listed as an image although not an image: ") + sopClassUID);
    } else
      OFCHECK_FAIL(OFString("no properties for storage SOP Class: ") + sopClassUID);
  }
  /* each image SOP Class should also be listed as a storage SOP Class */
  for (int i = 0; i < numberOfDcmImageSOPClassUIDs; ++i)
    OFCHECK_MSG(dcmIsaStorageSOPClassUID(dcmImageSOPClassUIDs[i], ESSC_Patient), OFString("image SOP Class not listed as a storage SOP Class: ") + dcmImageSOPClassUIDs[i]);
}
