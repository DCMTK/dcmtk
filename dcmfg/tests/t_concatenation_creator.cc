/*
 *
 *  Copyright (C) 2019-2026, OFFIS e.V.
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
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for ConcatenationCreator class
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmfg/concatenationcreator.h"
#include "dcmtk/dcmfg/fgtypes.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstring.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofvector.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdict.h"
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcsequen.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcvrobow.h"

// NEMA CT Test files are available at:
// ftp://medical.nema.org/medical/dicom/Multiframe/CT/nemamfct.images.tar.bz2
static OFString NEMA_ENHANCED_CT_DIR = "/home/michael/Downloads/NEMA/DISCIMG/IMAGES/";
static OFString CT1                  = NEMA_ENHANCED_CT_DIR + PATH_SEPARATOR + "CT0001";

OFTEST(dcmfg_concatenation_creator)
{
    if (!OFStandard::fileExists(CT1))
        return;
    DcmFileFormat dcmff;
    OFCondition result = dcmff.loadFile(CT1);
    ConcatenationCreator cc;
    result = cc.setCfgInput(dcmff.getDataset(), OFFalse /* do not take ownership */);
    OFCHECK(result.good());
    if (result.good())
    {
        size_t numInstances = cc.getNumInstances();
        OFCHECK(numInstances == 3);
        for (size_t i = 0; result.good() && (i < numInstances); i++)
        {
            DcmFileFormat destff;
            result = cc.writeNextInstance(*(destff.getDataset()));
            OFCHECK(result.good());
            if (result.good())
            {
                OFTempFile tf(O_RDWR, "", "", ".dcm");
                result = destff.saveFile(tf.getFilename(), EXS_LittleEndianExplicit);
                OFCHECK(result.good());
            }
        }
    }
}

OFTEST(dcmfg_concatenation_creator_fail)
{
    if (!OFStandard::fileExists(CT1))
        return;
    DcmFileFormat dcmff;
    OFCondition result = dcmff.loadFile(CT1);
    ConcatenationCreator cc;
    cc.setCfgFramesPerInstance(55);
    result = cc.setCfgInput(dcmff.getDataset(), OFFalse /* do not take ownership */);
    OFCHECK(result.good());
    OFTempFile tf(O_RDWR, "", "", ".dcm");
    result = cc.writeNextInstance(tf.getFilename());
    OFCHECK(result == FG_EC_NotEnoughFrames);
}

// Fill dataset with the minimum of attributes ConcatenationCreator requires
// for its input, i.e. everything but the Pixel Data attribute. The Per-Frame
// Functional Groups Sequence gets numPerFrameItems (empty) items.
static void fillSourceDataset(DcmItem& dset,
                              const Uint16 rows,
                              const Uint16 cols,
                              const Uint16 bitsAlloc,
                              const Uint32 numFrames,
                              const Uint32 numPerFrameItems)
{
    char buf[32];
    OFStandard::snprintf(buf, sizeof(buf), "%lu", OFstatic_cast(unsigned long, numFrames));
    OFCHECK(dset.putAndInsertString(DCM_SOPClassUID, UID_SegmentationStorage).good());
    OFCHECK(dset.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9").good());
    OFCHECK(dset.putAndInsertString(DCM_NumberOfFrames, buf).good());
    OFCHECK(dset.putAndInsertUint16(DCM_Rows, rows).good());
    OFCHECK(dset.putAndInsertUint16(DCM_Columns, cols).good());
    OFCHECK(dset.putAndInsertUint16(DCM_BitsAllocated, bitsAlloc).good());
    OFCHECK(dset.putAndInsertUint16(DCM_SamplesPerPixel, 1).good());
    OFCHECK(dset.putAndInsertString(DCM_PhotometricInterpretation, "MONOCHROME2").good());
    DcmItem* item = NULL;
    OFCHECK(dset.findOrCreateSequenceItem(DCM_SharedFunctionalGroupsSequence, item, 0).good());
    DcmSequenceOfItems* perFrame = new DcmSequenceOfItems(DCM_PerFrameFunctionalGroupsSequence);
    for (Uint32 n = 0; n < numPerFrameItems; n++)
    {
        OFCHECK(perFrame->insert(new DcmItem()).good());
    }
    OFCHECK(dset.insert(perFrame).good());
}

// Write all concatenation instances and collect the pixel data of all of them
// (in the order written) in dstPixelData. Returns EC_Normal if all instances
// could be written, the error returned by ConcatenationCreator otherwise.
// Note that pixel data of odd length is padded to even length, i.e. only
// the last instance should have an odd number of pixel data bytes.
static OFCondition writeAllInstances(ConcatenationCreator& cc, OFVector<Uint8>& dstPixelData)
{
    OFCondition result;
    while (result.good())
    {
        DcmItem dst;
        result = cc.writeNextInstance(dst);
        if (result.good())
        {
            const Uint8* data   = NULL;
            unsigned long count = 0;
            result              = dst.findAndGetUint8Array(DCM_PixelData, data, &count);
            for (unsigned long n = 0; result.good() && (n < count); n++)
            {
                dstPixelData.push_back(data[n]);
            }
        }
    }
    return (result == FG_EC_ConcatenationComplete) ? EC_Normal : result;
}

// Run ConcatenationCreator on the given number of frames with the given
// dimensions, using the first pixelDataLength bytes of a buffer filled with a
// test pattern as source pixel data (8 bit buffer for Bits Allocated 1 and 8,
// 16 bit buffer for Bits Allocated 16). Returns the result of writing all
// instances. If successful, the pixel data written must equal the first
// numBytesExpected bytes of the source pixel data.
static OFCondition splitBuffer(const Uint16 rows,
                               const Uint16 cols,
                               const Uint16 bitsAlloc,
                               const Uint32 numFrames,
                               const Uint32 numFramesPerInstance,
                               const size_t pixelDataLength,
                               const size_t numBytesExpected = 0)
{
    DcmItem dset;
    fillSourceDataset(dset, rows, cols, bitsAlloc, numFrames, numFrames);
    // Allocate one extra word so that there is always something to point to
    OFVector<Uint16> src(pixelDataLength / 2 + 1);
    Uint8* src8 = OFreinterpret_cast(Uint8*, &src[0]);
    for (size_t n = 0; n < pixelDataLength; n++)
    {
        src8[n] = OFstatic_cast(Uint8, n % 251);
    }
    ConcatenationCreator cc;
    OFCHECK(cc.setCfgFramesPerInstance(numFramesPerInstance).good());
    OFCondition result;
    if (bitsAlloc == 16)
        result = cc.setCfgInput(&dset, &src[0], pixelDataLength, OFFalse /* do not take ownership */);
    else
        result = cc.setCfgInput(&dset, src8, pixelDataLength, OFFalse /* do not take ownership */);
    OFCHECK(result.good());
    OFVector<Uint8> dst;
    if (result.good())
        result = writeAllInstances(cc, dst);
    if (result.good())
    {
        OFCHECK(dst.size() >= numBytesExpected);
        if (dst.size() >= numBytesExpected)
        {
            OFCHECK((numBytesExpected == 0) || (memcmp(&dst[0], src8, numBytesExpected) == 0));
        }
    }
    return result;
}

// Regression test for a heap over-read in ConcatenationCreator: source pixel
// data that is shorter than announced by Rows, Columns, Bits Allocated and
// Number of Frames must be rejected instead of copying memory from behind the
// end of the source buffer into the concatenation instances. Pixel data of
// exactly the required length must still be accepted, also for 1 bit data
// where frames are stored without padding between them.
OFTEST(dcmfg_concatenation_creator_short_pixdata)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }

    // Dataset with Pixel Data attribute announcing 25 frames with 64 bytes
    // each (8 bit) but providing only 2 bytes
    {
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 8, 25, 25);
        const Uint8 pixData[2] = { 0x41, 0x42 };
        OFCHECK(dset.putAndInsertUint8Array(DCM_PixelData, pixData, 2).good());
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(&dset, OFFalse /* do not take ownership */).good());
        OFCHECK(cc.getNumInstances() == 0);
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst) == FG_EC_PixelDataDimensionsInvalid);
    }

    // Same for 16 bit: 25 frames with 128 bytes each but only 2 bytes provided
    {
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 16, 25, 25);
        const Uint16 pixData[1] = { 0x4142 };
        OFCHECK(dset.putAndInsertUint16Array(DCM_PixelData, pixData, 1).good());
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(&dset, OFFalse /* do not take ownership */).good());
        OFCHECK(cc.getNumInstances() == 0);
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst) == FG_EC_PixelDataDimensionsInvalid);
    }

    // 8 bit: 25 frames with 64 bytes each require 1600 bytes
    OFCHECK(splitBuffer(8, 8, 8, 25, 10, 1599) == FG_EC_PixelDataDimensionsInvalid);
    OFCHECK(splitBuffer(8, 8, 8, 25, 10, 1600, 1600).good());

    // 16 bit: 25 frames with 128 bytes each require 3200 bytes
    OFCHECK(splitBuffer(8, 8, 16, 25, 10, 3198) == FG_EC_PixelDataDimensionsInvalid);
    OFCHECK(splitBuffer(8, 8, 16, 25, 10, 3200).good());

    // 1 bit: 16 frames with 9 bits each require 144 bits, i.e. 18 bytes
    OFCHECK(splitBuffer(3, 3, 1, 16, 16, 17) == FG_EC_PixelDataDimensionsInvalid);
    OFCHECK(splitBuffer(3, 3, 1, 16, 16, 18, 18).good());

    // 1 bit: 20 frames with 9 bits each require 180 bits, i.e. 23 bytes
    OFCHECK(splitBuffer(3, 3, 1, 20, 16, 22) == FG_EC_PixelDataDimensionsInvalid);
    OFCHECK(splitBuffer(3, 3, 1, 20, 16, 23).good());

    // Maximum frame size: the number of bits per frame exceeds 32 bits
    OFCHECK(splitBuffer(65535, 65535, 16, 2, 2, 16) == FG_EC_PixelDataDimensionsInvalid);

    // Maximum frame size and Number of Frames: the total number of bits
    // exceeds 64 bits. The Per-Frame Functional Groups Sequence is left empty
    // since the pixel data size is checked first.
    {
        DcmItem dset;
        fillSourceDataset(dset, 65535, 65535, 16, 2147483647, 0);
        Uint16 pixData[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(&dset, pixData, sizeof(pixData), OFFalse /* do not take ownership */).good());
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst) == FG_EC_PixelDataDimensionsInvalid);
    }
}

// Checks that for Bits Allocated = 1 no bits get lost if the last byte of a
// concatenation instance is only partly occupied, i.e. that the number of
// pixel data bytes of such an instance is rounded up to the next full byte.
OFTEST(dcmfg_concatenation_creator_1bit_partial_byte)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }

    // 20 frames with 9 bits each (180 bits, i.e. 23 bytes): the first instance
    // gets 16 frames (18 bytes), the last one 4 frames (36 bits, i.e. 5 bytes)
    OFCHECK(splitBuffer(3, 3, 1, 20, 16, 23, 23).good());

    // Same input but all 20 frames in a single instance (23 bytes)
    OFCHECK(splitBuffer(3, 3, 1, 20, 20, 23, 23).good());
}

// Checks that ConcatenationCreator rejects configurations and input it cannot
// handle: zero frames per instance (division by zero) and color images, whose
// frames are larger than Rows * Columns * Bits Allocated.
OFTEST(dcmfg_concatenation_creator_unsupported)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }
    Uint8 pixData[1600];
    memset(pixData, 0, sizeof(pixData));

    // Zero frames per instance is rejected, the default (25) is kept
    {
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 8, 25, 25);
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgFramesPerInstance(0).bad());
        OFCHECK(cc.setCfgInput(&dset, pixData, sizeof(pixData), OFFalse /* do not take ownership */).good());
        OFCHECK(cc.getNumInstances() == 1);
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst).good());
    }

    // RGB image with three samples per pixel (4 frames with 192 bytes each)
    {
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 8, 4, 4);
        OFCHECK(dset.putAndInsertUint16(DCM_SamplesPerPixel, 3).good());
        OFCHECK(dset.putAndInsertString(DCM_PhotometricInterpretation, "RGB").good());
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgFramesPerInstance(2).good());
        OFCHECK(cc.setCfgInput(&dset, pixData, 768, OFFalse /* do not take ownership */).good());
        OFCHECK(cc.getNumInstances() == 0);
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst) == FG_EC_UnsupportedPixelDataLayout);
    }

    // Monochrome image claiming three samples per pixel
    {
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 8, 4, 4);
        OFCHECK(dset.putAndInsertUint16(DCM_SamplesPerPixel, 3).good());
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgFramesPerInstance(2).good());
        OFCHECK(cc.setCfgInput(&dset, pixData, 768, OFFalse /* do not take ownership */).good());
        DcmItem dst;
        OFCHECK(cc.writeNextInstance(dst) == FG_EC_UnsupportedPixelDataLayout);
    }
}

// Checks that ConcatenationCreator handles a Pixel Data attribute that is not
// stored in an element of class DcmPixelData, as it happens when a dataset is
// read from a file where Pixel Data is encoded with VR "UN".
OFTEST(dcmfg_concatenation_creator_pixel_data_element)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }
    Uint8 pixData[1600];
    for (size_t n = 0; n < sizeof(pixData); n++)
    {
        pixData[n] = OFstatic_cast(Uint8, n % 251);
    }
    DcmItem dset;
    fillSourceDataset(dset, 8, 8, 8, 25, 25);
    DcmOtherByteOtherWord* elem = new DcmOtherByteOtherWord(DcmTag(DCM_PixelData, EVR_OB));
    OFCHECK(elem->putUint8Array(pixData, sizeof(pixData)).good());
    OFCHECK(dset.insert(elem).good());

    ConcatenationCreator cc;
    OFCHECK(cc.setCfgFramesPerInstance(10).good());
    OFCHECK(cc.setCfgInput(&dset, OFFalse /* do not take ownership */).good());
    OFCHECK(cc.getNumInstances() == 3);
    OFVector<Uint8> dst;
    OFCHECK(writeAllInstances(cc, dst).good());
    OFCHECK(dst.size() == sizeof(pixData));
    if (dst.size() == sizeof(pixData))
    {
        OFCHECK(memcmp(&dst[0], pixData, sizeof(pixData)) == 0);
    }
}

// Create a dataset on the heap with the given number of 8x8 frames (8 bit) and
// a Pixel Data attribute filled with a test pattern depending on seed
static DcmItem* createSourceDataset(const Uint32 numFrames, const Uint8 seed)
{
    DcmItem* dset = new DcmItem();
    fillSourceDataset(*dset, 8, 8, 8, numFrames, numFrames);
    OFVector<Uint8> pixData(numFrames * 64);
    for (size_t n = 0; n < pixData.size(); n++)
    {
        pixData[n] = OFstatic_cast(Uint8, (n + seed) % 251);
    }
    OFCHECK(dset->putAndInsertUint8Array(DCM_PixelData, &pixData[0], OFstatic_cast(unsigned long, pixData.size()))
                .good());
    return dset;
}

// Checks how ConcatenationCreator manages its input: a dataset handed over
// including ownership is freed exactly once, and setting new input discards
// the former one together with everything derived from it, also if the class
// has already been configured for the former input.
OFTEST(dcmfg_concatenation_creator_input_handling)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }

    // Dataset (with Pixel Data attribute) owned by the creator
    {
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(createSourceDataset(25, 0), OFTrue /* take ownership */).good());
        OFVector<Uint8> dst;
        OFCHECK(writeAllInstances(cc, dst).good());
        OFCHECK(dst.size() == 1600);
    }

    // New input after the creator has been configured for the former one
    {
        ConcatenationCreator cc;
        DcmItem* first = createSourceDataset(25, 0);
        OFCHECK(cc.setCfgInput(first, OFFalse /* do not take ownership */).good());
        OFCHECK(cc.getNumInstances() == 1);
        DcmItem* second = createSourceDataset(50, 100);
        OFCHECK(cc.setCfgInput(second, OFFalse /* do not take ownership */).good());
        delete first;
        OFCHECK(cc.getNumInstances() == 2);
        OFVector<Uint8> dst;
        OFCHECK(writeAllInstances(cc, dst).good());
        const Uint8* expected = NULL;
        unsigned long count   = 0;
        OFCHECK(second->findAndGetUint8Array(DCM_PixelData, expected, &count).good());
        OFCHECK((count == 3200) && (dst.size() == 3200));
        if (expected && (count == 3200) && (dst.size() == 3200))
        {
            OFCHECK(memcmp(&dst[0], expected, 3200) == 0);
        }
        delete second;
    }

    // Owned dataset replaced by another one, which is then set a second time
    {
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(createSourceDataset(25, 0), OFTrue /* take ownership */).good());
        DcmItem* second = createSourceDataset(50, 100);
        OFCHECK(cc.setCfgInput(second, OFTrue /* take ownership */).good());
        OFCHECK(cc.setCfgInput(second, OFTrue /* take ownership */).good());
        OFCHECK(cc.getNumInstances() == 2);
        OFVector<Uint8> dst;
        OFCHECK(writeAllInstances(cc, dst).good());
        OFCHECK(dst.size() == 3200);
    }

    // Owned dataset with separate, owned pixel data replaced by another one
    {
        ConcatenationCreator cc;
        for (int n = 0; n < 2; n++)
        {
            DcmItem* dset = new DcmItem();
            fillSourceDataset(*dset, 8, 8, 8, 25, 25);
            Uint8* pixData = new Uint8[1600];
            memset(pixData, n, 1600);
            OFCHECK(cc.setCfgInput(dset, pixData, 1600, OFTrue /* take ownership */).good());
        }
        OFVector<Uint8> dst;
        OFCHECK(writeAllInstances(cc, dst).good());
        OFCHECK((dst.size() == 1600) && (dst[0] == 1));
    }

    // Invalid input: nothing is set, nothing is freed by the creator
    {
        ConcatenationCreator cc;
        OFCHECK(cc.setCfgInput(OFnullptr, OFTrue /* take ownership */).bad());
        DcmItem dset;
        fillSourceDataset(dset, 8, 8, 8, 25, 25);
        // no Pixel Data attribute
        OFCHECK(cc.setCfgInput(&dset, OFTrue /* take ownership */).bad());
        OFCHECK(cc.getNumInstances() == 0);
    }
}

// Checks that ConcatenationCreator handles more than 65535 source frames,
// i.e. that the frame counter does not overflow: 70000 frames of 2 bytes
// each must end up in 70 instances with unchanged pixel data.
OFTEST(dcmfg_concatenation_creator_many_frames)
{
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }
    OFCHECK(splitBuffer(1, 2, 8, 70000, 1000, 140000, 140000).good());
}
