/*
 *
 *  Copyright (C) 2025-2026, OFFIS e.V.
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
 *  Purpose: Tests for FGInterface class
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/dcmfg/fgfracon.h"
#include "dcmtk/dcmfg/fgimagedatatype.h"
#include "dcmtk/dcmfg/fginterface.h"
#include "dcmtk/dcmfg/fgpixeltransform.h"
#include "dcmtk/dcmfg/fgplanpo.h"
#include "dcmtk/dcmfg/fgpixmsr.h"
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dctest.h"    /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcistrmb.h"
#include "dcmtk/dcmdata/dcostrmb.h"
#include "dcmtk/dcmdata/dcsequen.h"
#include "dcmtk/dcmdata/dcuid.h"



OFTEST(dcmfg_fginterface_add_get)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    OFCHECK(fgi.getNumberOfFrames() == 0);

    // Add per-frame groups for 3 frames
    FGFrameContent fc0, fc1, fc2;
    OFCHECK(fc0.setStackID("S0").good());
    OFCHECK(fc1.setStackID("S1").good());
    OFCHECK(fc2.setStackID("S2").good());

    OFCHECK(fgi.addPerFrame(0, fc0).good());
    OFCHECK(fgi.addPerFrame(1, fc1).good());
    OFCHECK(fgi.addPerFrame(2, fc2).good());
    OFCHECK(fgi.getNumberOfFrames() == 3);

    // Retrieve per-frame and verify content
    OFBool isPerFrame = OFFalse;
    FGBase* fg = fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT, isPerFrame);
    OFCHECK(fg != NULL);
    OFCHECK(isPerFrame == OFTrue);
    if (fg)
    {
        OFString val;
        OFstatic_cast(FGFrameContent*, fg)->getStackID(val);
        OFCHECK(val == "S0");
    }

    fg = fgi.get(2, DcmFGTypes::EFG_FRAMECONTENT, isPerFrame);
    OFCHECK(fg != NULL);
    if (fg)
    {
        OFString val;
        OFstatic_cast(FGFrameContent*, fg)->getStackID(val);
        OFCHECK(val == "S2");
    }

    // Out-of-range frame returns NULL
    fg = fgi.get(99, DcmFGTypes::EFG_FRAMECONTENT);
    OFCHECK(fg == NULL);

    // Non-existent type returns NULL
    fg = fgi.get(0, DcmFGTypes::EFG_PLANEPOSPATIENT);
    OFCHECK(fg == NULL);
}


OFTEST(dcmfg_fginterface_shared)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;

    // Add per-frame first so that we have frames
    FGFrameContent fc0, fc1;
    OFCHECK(fc0.setStackID("F0").good());
    OFCHECK(fc1.setStackID("F1").good());
    OFCHECK(fgi.addPerFrame(0, fc0).good());
    OFCHECK(fgi.addPerFrame(1, fc1).good());

    // Add a shared group
    FGPixelMeasures pm;
    OFCHECK(pm.setPixelSpacing("0.5\\0.5").good());
    OFCHECK(fgi.addShared(pm).good());

    // get() should return shared group for any frame
    OFBool isPerFrame = OFTrue;
    FGBase* fg = fgi.get(0, DcmFGTypes::EFG_PIXELMEASURES, isPerFrame);
    OFCHECK(fg != NULL);
    OFCHECK(isPerFrame == OFFalse);

    fg = fgi.get(1, DcmFGTypes::EFG_PIXELMEASURES, isPerFrame);
    OFCHECK(fg != NULL);
    OFCHECK(isPerFrame == OFFalse);

    // getShared() accessor
    const FunctionalGroups* shared = fgi.getShared();
    OFCHECK(shared != NULL);

    // Delete shared
    OFCHECK(fgi.deleteShared(DcmFGTypes::EFG_PIXELMEASURES) == OFTrue);
    fg = fgi.get(0, DcmFGTypes::EFG_PIXELMEASURES);
    OFCHECK(fg == NULL);

    // Delete non-existent shared returns OFFalse
    OFCHECK(fgi.deleteShared(DcmFGTypes::EFG_PIXELMEASURES) == OFFalse);
}


OFTEST(dcmfg_fginterface_delete_perframe)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    FGFrameContent fc0, fc1, fc2;
    fc0.setStackID("A");
    fc1.setStackID("B");
    fc2.setStackID("C");
    OFCHECK(fgi.addPerFrame(0, fc0).good());
    OFCHECK(fgi.addPerFrame(1, fc1).good());
    OFCHECK(fgi.addPerFrame(2, fc2).good());

    // Delete single per-frame group
    OFCHECK(fgi.deletePerFrame(1, DcmFGTypes::EFG_FRAMECONTENT) == OFTrue);
    OFCHECK(fgi.get(1, DcmFGTypes::EFG_FRAMECONTENT) == NULL);

    // Other frames unaffected
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT) != NULL);
    OFCHECK(fgi.get(2, DcmFGTypes::EFG_FRAMECONTENT) != NULL);

    // Delete from out-of-range frame
    OFCHECK(fgi.deletePerFrame(99, DcmFGTypes::EFG_FRAMECONTENT) == OFFalse);
}


OFTEST(dcmfg_fginterface_delete_frame)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    FGFrameContent fc0, fc1;
    fc0.setStackID("X");
    fc1.setStackID("Y");
    OFCHECK(fgi.addPerFrame(0, fc0).good());
    OFCHECK(fgi.addPerFrame(1, fc1).good());

    // Delete all groups for frame 0
    size_t deleted = fgi.deleteFrame(0);
    OFCHECK(deleted > 0);
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT) == NULL);

    // Frame 1 unaffected
    OFCHECK(fgi.get(1, DcmFGTypes::EFG_FRAMECONTENT) != NULL);

    // getNumberOfFrames still returns 2 (vector size unchanged, slot is NULL)
    OFCHECK(fgi.getNumberOfFrames() == 2);

    // Delete again returns 0
    OFCHECK(fgi.deleteFrame(0) == 0);
}


OFTEST(dcmfg_fginterface_out_of_order_insert)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    FGFrameContent fc5, fc2, fc0;
    fc5.setStackID("5");
    fc2.setStackID("2");
    fc0.setStackID("0");

    // Insert out of order: 5, 2, 0
    OFCHECK(fgi.addPerFrame(5, fc5).good());
    OFCHECK(fgi.getNumberOfFrames() == 6); // vector resized to 6

    OFCHECK(fgi.addPerFrame(2, fc2).good());
    OFCHECK(fgi.addPerFrame(0, fc0).good());

    // Verify all three are retrievable
    FGBase* fg = fgi.get(5, DcmFGTypes::EFG_FRAMECONTENT);
    OFCHECK(fg != NULL);
    fg = fgi.get(2, DcmFGTypes::EFG_FRAMECONTENT);
    OFCHECK(fg != NULL);
    fg = fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT);
    OFCHECK(fg != NULL);

    // Gaps (frames 1, 3, 4) return NULL
    OFCHECK(fgi.get(1, DcmFGTypes::EFG_FRAMECONTENT) == NULL);
    OFCHECK(fgi.get(3, DcmFGTypes::EFG_FRAMECONTENT) == NULL);
    OFCHECK(fgi.get(4, DcmFGTypes::EFG_FRAMECONTENT) == NULL);
}


OFTEST(dcmfg_fginterface_replace_perframe)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    FGFrameContent fc_old, fc_new;
    fc_old.setStackID("OLD");
    fc_new.setStackID("NEW");

    OFCHECK(fgi.addPerFrame(0, fc_old).good());

    // Verify old value
    OFString val;
    FGFrameContent* fg = OFstatic_cast(FGFrameContent*, fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT));
    OFCHECK(fg != NULL);
    if (fg)
    {
        fg->getStackID(val);
        OFCHECK(val == "OLD");
    }

    // Replace with new value
    OFCHECK(fgi.addPerFrame(0, fc_new).good());
    fg = OFstatic_cast(FGFrameContent*, fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT));
    OFCHECK(fg != NULL);
    if (fg)
    {
        fg->getStackID(val);
        OFCHECK(val == "NEW");
    }
}


OFTEST(dcmfg_fginterface_write_read_roundtrip)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    fgi.setCheckOnWrite(OFFalse); // skip consistency check for this unit test

    // Add per-frame FrameContent for 3 frames
    for (Uint32 i = 0; i < 3; i++)
    {
        FGFrameContent fc;
        char buf[16];
        OFStandard::snprintf(buf, sizeof(buf), "F%u", i);
        fc.setStackID(buf);
        fc.setTemporalPositionIndex(i + 1);
        OFCHECK(fgi.addPerFrame(i, fc).good());
    }

    // Add shared PixelMeasures
    FGPixelMeasures pm;
    pm.setPixelSpacing("1.0\\1.0");
    OFCHECK(fgi.addShared(pm).good());

    // Write to dataset
    DcmItem dataset;
    OFCHECK(fgi.write(dataset).good());

    // Read into a fresh FGInterface
    FGInterface fgi2;
    OFCHECK(fgi2.read(dataset).good());
    OFCHECK(fgi2.getNumberOfFrames() == 3);

    // Verify per-frame content survived roundtrip
    for (Uint32 i = 0; i < 3; i++)
    {
        OFBool isPerFrame = OFFalse;
        FGFrameContent* fc = OFstatic_cast(FGFrameContent*,
            fgi2.get(i, DcmFGTypes::EFG_FRAMECONTENT, isPerFrame));
        OFCHECK(fc != NULL);
        OFCHECK(isPerFrame == OFTrue);
        if (fc)
        {
            OFString val;
            fc->getStackID(val);
            char buf[16];
            OFStandard::snprintf(buf, sizeof(buf), "F%u", i);
            OFCHECK(val == buf);
            Uint32 tpi = 0;
            fc->getTemporalPositionIndex(tpi);
            OFCHECK(tpi == i + 1);
        }
    }

    // Verify shared group survived roundtrip
    OFBool isPerFrame = OFTrue;
    FGPixelMeasures* pm2 = OFstatic_cast(FGPixelMeasures*,
        fgi2.get(0, DcmFGTypes::EFG_PIXELMEASURES, isPerFrame));
    OFCHECK(pm2 != NULL);
    OFCHECK(isPerFrame == OFFalse);
}


OFTEST(dcmfg_fginterface_clear)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    FGFrameContent fc;
    fc.setStackID("T");
    OFCHECK(fgi.addPerFrame(0, fc).good());
    OFCHECK(fgi.addPerFrame(1, fc).good());

    FGPixelMeasures pm;
    pm.setPixelSpacing("1\\1");
    OFCHECK(fgi.addShared(pm).good());

    OFCHECK(fgi.getNumberOfFrames() == 2);

    fgi.clear();
    OFCHECK(fgi.getNumberOfFrames() == 0);
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_FRAMECONTENT) == NULL);
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_PIXELMEASURES) == NULL);
}


OFTEST(dcmfg_fginterface_convert_shared_to_perframe)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;

    // Create 3 frames with FrameContent
    for (Uint32 i = 0; i < 3; i++)
    {
        FGFrameContent fc;
        char buf[16];
        OFStandard::snprintf(buf, sizeof(buf), "%u", i);
        fc.setStackID(buf);
        OFCHECK(fgi.addPerFrame(i, fc).good());
    }

    // Add shared PixelMeasures
    FGPixelMeasures pm;
    pm.setPixelSpacing("0.5\\0.5");
    OFCHECK(fgi.addShared(pm).good());

    // Verify it's shared
    OFBool isPerFrame = OFTrue;
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_PIXELMEASURES, isPerFrame) != NULL);
    OFCHECK(isPerFrame == OFFalse);

    // Now add a per-frame PixelMeasures with different content for frame 1;
    // this should trigger conversion from shared to per-frame for all frames
    FGPixelMeasures pm_different;
    pm_different.setPixelSpacing("1.0\\1.0");
    OFCHECK(fgi.addPerFrame(1, pm_different).good());

    // All frames should now have per-frame PixelMeasures
    for (Uint32 i = 0; i < 3; i++)
    {
        isPerFrame = OFFalse;
        FGBase* fg = fgi.get(i, DcmFGTypes::EFG_PIXELMEASURES, isPerFrame);
        OFCHECK(fg != NULL);
        OFCHECK(isPerFrame == OFTrue);
    }

    // Frame 1 should have the different value
    FGPixelMeasures* pm1 = OFstatic_cast(FGPixelMeasures*,
        fgi.get(1, DcmFGTypes::EFG_PIXELMEASURES));
    OFCHECK(pm1 != NULL);
    if (pm1)
    {
        Float64 val = 0.0;
        pm1->getPixelSpacing(val, 0);
        OFCHECK(val == 1.0);
    }
}


OFTEST(dcmfg_fginterface_write_1based_frames)
{
    // Regression test: when per-frame groups are added with 1-based frame
    // numbers (as dcmect's addFrame does), writing must produce exactly N
    // items in PerFrameFunctionalGroupsSequence, not N+1.
    // The bug was that writePerFrameFGSequential() used the vector index
    // (which includes a NULL slot at index 0) as the sequence item position,
    // causing findOrCreateSequenceItem() to create an extra empty item.

    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    fgi.setCheckOnWrite(OFFalse);

    // Add per-frame groups using 1-based frame numbers (mimics dcmect behavior)
    const Uint32 numFrames = 3;
    for (Uint32 f = 1; f <= numFrames; f++)
    {
        FGFrameContent fc;
        char buf[16];
        OFStandard::snprintf(buf, sizeof(buf), "F%u", f);
        fc.setStackID(buf);
        OFCHECK(fgi.addPerFrame(f, fc).good());
    }

    // Write to dataset
    DcmItem dataset;
    OFCHECK(fgi.write(dataset).good());

    // Verify PerFrameFunctionalGroupsSequence has exactly numFrames items
    DcmSequenceOfItems* perFrameSeq = NULL;
    OFCHECK(dataset.findAndGetSequence(DCM_PerFrameFunctionalGroupsSequence, perFrameSeq).good());
    OFCHECK(perFrameSeq != NULL);
    if (perFrameSeq)
    {
        OFCHECK(perFrameSeq->card() == numFrames);
    }

    // Read back and verify content survived the roundtrip
    FGInterface fgi2;
    OFCHECK(fgi2.read(dataset).good());
    OFCHECK(fgi2.getNumberOfFrames() == numFrames);

    for (Uint32 f = 0; f < numFrames; f++)
    {
        FGFrameContent* fc = OFstatic_cast(FGFrameContent*,
            fgi2.get(f, DcmFGTypes::EFG_FRAMECONTENT));
        OFCHECK(fc != NULL);
        if (fc)
        {
            OFString val;
            fc->getStackID(val);
            char buf[16];
            OFStandard::snprintf(buf, sizeof(buf), "F%u", f + 1);
            OFCHECK(val == buf);
        }
    }
}


// Check that writing with multiple threads produces the same sequence as
// writing with a single thread if there are frames without functional groups.
OFTEST(dcmfg_fginterface_write_parallel_gaps)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fgi;
    fgi.setCheckOnWrite(OFFalse);
    // Use frames 1-20 and 31-50, i.e. frame 0 and frames 21-30 do not exist
    for (Uint32 f = 1; f <= 50; f++)
    {
        if ((f > 20) && (f <= 30))
            continue;
        FGFrameContent fc;
        OFCHECK(fc.setInStackPositionNumber(f).good());
        OFCHECK(fgi.addPerFrame(f, fc).good());
    }

    DcmItem sequential, parallel;
    OFCHECK(fgi.write(sequential).good());
    fgi.setUseThreads(2);
    OFCHECK(fgi.write(parallel).good());

    DcmSequenceOfItems* perFrameSeq = NULL;
    OFCHECK(parallel.findAndGetSequence(DCM_PerFrameFunctionalGroupsSequence, perFrameSeq).good());
    if (perFrameSeq)
    {
        OFCHECK_EQUAL(perFrameSeq->card(), 40);
    }
    OFCHECK_EQUAL(sequential.compare(parallel), 0);
}


// Check that the functional group interface, which stores a copy of the given
// functional group, keeps the sub type of Pixel Value Transformation groups.
OFTEST(dcmfg_fginterface_pixel_value_transformation)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGPixelValueTransformation trans;
    trans.setFGType(FGPixelValueTransformation::E_PixelValTrans_CT);
    OFCHECK(trans.setRescaleIntercept("-1024").good());
    OFCHECK(trans.setRescaleSlope("1").good());
    OFCHECK(trans.setRescaleType("HU").good());

    FGInterface fgi;
    OFCHECK(fgi.addPerFrame(0, trans).good());
    FGPixelValueTransformation* copy
        = OFstatic_cast(FGPixelValueTransformation*, fgi.get(0, DcmFGTypes::EFG_PIXELVALUETRANSMETA));
    OFCHECK(copy != NULL);
    if (copy)
    {
        OFCHECK(copy->getFGType() == FGPixelValueTransformation::E_PixelValTrans_CT);
        OFCHECK_EQUAL(copy->compare(trans), 0);
    }
}


// Encode the given dataset with the given transfer syntax, and decode it again
static void encode_decode(DcmDataset& source, DcmDataset& dest, const E_TransferSyntax xfer)
{
    OFVector<Uint8> buffer(64 * 1024);
    DcmOutputBufferStream out(&buffer[0], OFstatic_cast(offile_off_t, buffer.size()));
    source.transferInit();
    OFCHECK(source.write(out, xfer, EET_UndefinedLength, NULL).good());
    source.transferEnd();
    void* data = NULL;
    offile_off_t length = 0;
    out.flushBuffer(data, length);

    DcmInputBufferStream in;
    in.setBuffer(data, length);
    in.setEos();
    dest.transferInit();
    OFCHECK(dest.read(in, xfer).good());
    dest.transferEnd();
}


// Write the Image Data Type functional group for a number of frames and read it again,
// for signed and unsigned pixel data, Explicit and Implicit VR, as well as one and two
// threads. Negative values of Zero Velocity Pixel Value were written with a VR of US,
// and all values were lost when reading a dataset with Implicit VR, where the VR
// depends on Pixel Representation in the main dataset.
OFTEST(dcmfg_fginterface_image_data_type)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const Uint32 numFrames = 20;
    const E_TransferSyntax xfers[] = { EXS_LittleEndianExplicit, EXS_LittleEndianImplicit };
    for (Uint16 pixRep = 0; pixRep <= 1; pixRep++)
    {
        FGInterface fgi;
        fgi.setCheckOnWrite(OFFalse); // skip consistency check for this unit test
        for (Uint32 frame = 0; frame < numFrames; frame++)
        {
            // Set the value for the other VR first, it must not be used
            FGImageDataType fg;
            OFCHECK(fg.setDataType("FLOW_VELOCITY").good());
            OFCHECK(fg.setAliasedDataType("NO").good());
            if (pixRep == 0)
            {
                OFCHECK(fg.setZeroVelocityPixelValueSS(1).good());
                OFCHECK(fg.setZeroVelocityPixelValueUS(OFstatic_cast(Uint16, 65531 - frame)).good());
            }
            else
            {
                OFCHECK(fg.setZeroVelocityPixelValueUS(1).good());
                OFCHECK(fg.setZeroVelocityPixelValueSS(OFstatic_cast(Sint16, -5 - OFstatic_cast(int, frame))).good());
            }
            OFCHECK(fgi.addPerFrame(frame, fg).good());
        }
        DcmDataset dataset;
        OFCHECK(dataset.putAndInsertUint16(DCM_PixelRepresentation, pixRep).good());
        OFCHECK(fgi.write(dataset).good());

        // Check VR that is used for writing
        DcmElement* elem = NULL;
        OFCHECK(dataset.findAndGetElement(DCM_ZeroVelocityPixelValue, elem, OFTrue /* searchIntoSub */).good());
        if (elem)
            OFCHECK_EQUAL(elem->getVR(), (pixRep == 0) ? EVR_US : EVR_SS);

        for (size_t x = 0; x < 2; x++)
        {
            DcmDataset decoded;
            encode_decode(dataset, decoded, xfers[x]);
            for (Uint32 threads = 1; threads <= 2; threads++)
            {
                FGInterface fgiForRead;
                fgiForRead.setUseThreads(threads);
                OFCHECK(fgiForRead.read(decoded).good());
                OFCHECK_EQUAL(fgiForRead.getNumberOfFrames(), numFrames);
                for (Uint32 frame = 0; frame < numFrames; frame++)
                {
                    FGImageDataType* fg
                        = OFstatic_cast(FGImageDataType*, fgiForRead.get(frame, DcmFGTypes::EFG_IMAGEDATATYPE));
                    OFCHECK(fg != NULL);
                    if (fg)
                    {
                        Sint32 value = 0;
                        OFCHECK(fg->getZeroVelocityPixelValue(value).good());
                        OFCHECK_EQUAL(value, ((pixRep == 0) ? 65531 : -5) - OFstatic_cast(Sint32, frame));
                        // There is only a single value
                        OFCHECK(fg->getZeroVelocityPixelValue(value, 1).bad());
                    }
                }
            }
        }
    }
}


// Check that the type of the Pixel Value Transformation functional group, which depends
// on the SOP Class UID of the main dataset, is the same for reading with one and with
// two threads. Reading with two threads always returned the default type for a dataset,
// and crashed for an item that is not part of a dataset.
OFTEST(dcmfg_fginterface_read_parallel_sop_class)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGPixelValueTransformation trans;
    trans.setFGType(FGPixelValueTransformation::E_PixelValTrans_CT);
    OFCHECK(trans.setRescaleIntercept("-1024").good());
    OFCHECK(trans.setRescaleSlope("1").good());
    OFCHECK(trans.setRescaleType("HU").good());
    FGInterface fgi;
    fgi.setCheckOnWrite(OFFalse); // skip consistency check for this unit test
    for (Uint32 frame = 0; frame < 20; frame++)
        OFCHECK(fgi.addPerFrame(frame, trans).good());

    DcmDataset dataset;
    DcmItem item;
    DcmItem* sources[] = { &dataset, &item };
    for (size_t s = 0; s < 2; s++)
    {
        OFCHECK(sources[s]->putAndInsertString(DCM_SOPClassUID, UID_EnhancedCTImageStorage).good());
        OFCHECK(fgi.write(*sources[s]).good());
        for (Uint32 threads = 1; threads <= 2; threads++)
        {
            FGInterface fgiForRead;
            fgiForRead.setUseThreads(threads);
            OFCHECK(fgiForRead.read(*sources[s]).good());
            FGPixelValueTransformation* fg = OFstatic_cast(FGPixelValueTransformation*,
                fgiForRead.get(19, DcmFGTypes::EFG_PIXELVALUETRANSMETA));
            OFCHECK(fg != NULL);
            if (fg)
                OFCHECK_EQUAL(fg->getFGType(), FGPixelValueTransformation::E_PixelValTrans_CT);
        }
    }
}
