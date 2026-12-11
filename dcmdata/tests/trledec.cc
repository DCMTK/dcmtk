/*
 *
 *  Copyright (C) 2026, OFFIS e.V.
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
 *  Module:  dcmdata
 *
 *  Purpose: test program for class DcmRLEDecoder
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcrledec.h"


// Decodes an RLE segment that contains the header byte -128 (0x80) between
// and after regular runs. PS3.5 G.3.2 defines it as a no-op that outputs
// nothing, so it must neither start a replicate run nor consume the byte
// following it.
OFTEST(dcmdata_rleDecoderNoOp)
{
    unsigned char rle[] = { 0x00, 'A', 0x80, 0xff, 'B', 0x80 };
    DcmRLEDecoder decoder(3);
    OFCHECK(decoder.decompress(rle, sizeof(rle)).good());
    OFCHECK(!decoder.fail());
    OFCHECK_EQUAL(decoder.size(), 3);
    const unsigned char *out = OFstatic_cast(unsigned char *, decoder.getOutputBuffer());
    OFCHECK(memcmp(out, "ABB", 3) == 0);
}
