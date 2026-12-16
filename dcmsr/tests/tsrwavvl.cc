/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation are maintained by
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
 *    test program for class DSRWaveformReferenceValue
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmdata/dcuid.h"

#include "dcmtk/dcmsr/dsrwavvl.h"


OFTEST(dcmsr_checkWaveformSOPClasses)
{
    DcmUIDProperties properties;
    /* each waveform storage SOP Class of the DICOM standard (incl. retired ones) and of DICONDE known to "dcmdata" should be accepted, and no other SOP Class */
    for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
    {
        const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
        DSRWaveformReferenceValue wavValue;
        const OFBool accepted = wavValue.setSOPClassUID(sopClassUID, OFTrue /*check*/).good();
        if (dcmGetPropertiesOfUID(sopClassUID, properties) && (properties.iodType == EUIT_Waveform) && ((properties.standard == EUS_DICOM) || (properties.standard == EUS_DICONDE)) &&
            ((properties.validity == EUV_Standard) || (properties.validity == EUV_Retired)))
        {
            OFCHECK_MSG(accepted, OFString("waveform SOP Class not accepted: ") + sopClassUID);
        } else
            OFCHECK_MSG(!accepted, OFString("SOP Class accepted although not a waveform: ") + sopClassUID);
    }
}
