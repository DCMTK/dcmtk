/*
 *
 *  Copyright (C) 2016-2026, OFFIS e.V.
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
 *  Module:  dcmiod
 *
 *  Author:  Jan Schlamelcher
 *
 *  Purpose: Tests for Image Pixel Module functionalities
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmiod/iodimage.h"
#include "dcmtk/dcmiod/modfloatingpointimagepixel.h"
#include "dcmtk/dcmiod/modimagepixel.h"
#include "dcmtk/ofstd/oftest.h"

OFTEST(dcmiod_imagepixel)
{
    DcmIODImage<IODImagePixelModule<Uint8>, IODFloatingPointImagePixelModule> image1;
    DcmIODImage<IODImagePixelModule<Uint8>, IODImagePixelModule<Uint8>, IODDoubleFloatingPointImagePixelModule> image2(
        OFin_place<IODImagePixelModule<Uint8> >);
}

OFTEST(dcmiod_double_float_pixel_padding)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    IODDoubleFloatingPointImagePixelModule module;
    Float64 value = 0.0;

    // Double Float Pixel Padding Value (0028,0123) is not set yet
    OFCHECK(module.getDoubleFloatPixelPaddingValue(value).bad());

    // Value written by the setter must be returned by the getter
    OFCHECK(module.setDoubleFloatPixelPaddingValue(-1024.5).good());
    OFCHECK(module.getDoubleFloatPixelPaddingValue(value).good());
    OFCHECK_EQUAL(value, -1024.5);

    // Same for Double Float Pixel Padding Range Limit (0028,0124)
    value = 0.0;
    OFCHECK(module.setDoubleFloatPixelPaddingRangeLimit(-2000.25).good());
    OFCHECK(module.getDoubleFloatPixelPaddingRangeLimit(value).good());
    OFCHECK_EQUAL(value, -2000.25);
}

// Check that copying and assigning a frame copies all of its pixels, and that
// the copy owns its pixel data even if the original does not.
OFTEST(dcmiod_frame_copy)
{
    Uint16 pixels[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    DcmIODTypes::Frame<Uint16> frame(pixels, sizeof(pixels));
    frame.setReleaseMemory(OFFalse);

    DcmIODTypes::Frame<Uint16> copied(frame);
    DcmIODTypes::Frame<Uint16> assigned(2);
    assigned = frame;
    OFCHECK_EQUAL(copied.getLengthInBytes(), sizeof(pixels));
    OFCHECK_EQUAL(assigned.getLengthInBytes(), sizeof(pixels));
    OFCHECK(copied.getPixelData() != frame.getPixelData());
    OFCHECK(assigned.getPixelData() != frame.getPixelData());
    OFCHECK(memcmp(copied.getPixelData(), pixels, sizeof(pixels)) == 0);
    OFCHECK(memcmp(assigned.getPixelData(), pixels, sizeof(pixels)) == 0);
    OFCHECK(copied.m_releaseMemory);
    OFCHECK(assigned.m_releaseMemory);

    // Assigning to a frame must not free pixel data the frame does not own
    DcmIODTypes::Frame<Uint16> external(pixels, sizeof(pixels));
    external.setReleaseMemory(OFFalse);
    external = copied;
    OFCHECK(external.getPixelData() != pixels);

    // Empty frames can be copied, too
    DcmIODTypes::Frame<Uint16> empty;
    DcmIODTypes::Frame<Uint16> emptyCopy(empty);
    OFCHECK_EQUAL(emptyCopy.getLengthInBytes(), 0);
}

// Check that both values of Pixel Aspect Ratio can be read after setting them. The
// getter always failed since the attribute has a VR of IS. Also check that a value that
// does not fit into Uint16 is rejected, and that the result is 0 in this case.
OFTEST(dcmiod_imagepixel_aspect_ratio)
{
    DCMDATA_REQUIRE_DICTIONARY();

    IODImagePixelModule<Uint8> pixel;
    Uint16 value = 0;
    OFCHECK(pixel.setPixelAspectRatio("4", "3").good());
    OFCHECK(pixel.getPixelAspectRatio(value, 0).good());
    OFCHECK_EQUAL(value, 4);
    OFCHECK(pixel.getPixelAspectRatio(value, 1).good());
    OFCHECK_EQUAL(value, 3);

    // Negative values are valid IS but cannot be returned as Uint16
    OFCHECK(pixel.setPixelAspectRatio("-1", "1").good());
    OFCHECK(pixel.getPixelAspectRatio(value, 0) == EC_InvalidValue);
    OFCHECK_EQUAL(value, 0);
}
