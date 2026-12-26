/*
 *
 *  Copyright (C) 2026, Open Connections GmbH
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
 *  Module:  dcmseg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for frame access and segment overlap computation
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmfg/fgpixmsr.h"
#include "dcmtk/dcmfg/fgplanor.h"
#include "dcmtk/dcmfg/fgplanpo.h"
#include "dcmtk/dcmfg/fgseg.h"
#include "dcmtk/dcmseg/overlaputil.h"
#include "dcmtk/dcmseg/segdoc.h"
#include "dcmtk/dcmseg/segment.h"
#include "dcmtk/ofstd/oftest.h"

// Create segmentation with the given frame size and number of segments, and with
// the given values for Image Orientation (Patient). The segmentation is either
// binary (default) or fractional.
static DcmSegmentation* createSeg(const Uint16 rows,
                                  const Uint16 cols,
                                  const Uint16 numSegments,
                                  const char* orient[6],
                                  const OFBool fractional = OFFalse)
{
    IODGeneralEquipmentModule::EquipmentInfo eq("OC", "OC_PRODUCT", "OC_DEVICE", "0.1");
    ContentIdentificationMacro ci("1", "LABEL", "DESCRIPTION", "Doe^John");
    DcmSegmentation* seg = NULL;
    if (fractional)
        OFCHECK(DcmSegmentation::createFractionalSegmentation(seg, rows, cols, DcmSegTypes::SFT_OCCUPANCY, 255, eq, ci)
                    .good());
    else
        OFCHECK(DcmSegmentation::createBinarySegmentation(seg, rows, cols, eq, ci).good());
    if (!seg)
        return NULL;
    for (Uint16 s = 0; s < numSegments; ++s)
    {
        CodeSequenceMacro category("85756007", "SCT", "Tissue");
        CodeSequenceMacro propType("51114001", "SCT", "Artery");
        DcmSegment* segment = NULL;
        Uint16 segNum       = 0;
        OFCHECK(DcmSegment::create(segment, "LABEL", category, propType, DcmSegTypes::SAT_AUTOMATIC, "ALGO").good());
        OFCHECK(seg->addSegment(segment, segNum).good());
    }
    FGPixelMeasures measures;
    OFCHECK(measures.setPixelSpacing("1.0\\1.0").good());
    OFCHECK(measures.setSliceThickness("1.0").good());
    OFCHECK(seg->addForAllFrames(measures).good());
    FGPlaneOrientationPatient planor;
    OFCHECK(planor.setImageOrientationPatient(orient[0], orient[1], orient[2], orient[3], orient[4], orient[5]).good());
    OFCHECK(seg->addForAllFrames(planor).good());
    return seg;
}

// Add frame for the given segment at the given position
static void addFrame(DcmSegmentation* seg, const Uint16 segNum, Uint8* pixels, const char* x, const char* y, const char* z)
{
    FGPlanePosPatient planpo;
    OFCHECK(planpo.setImagePositionPatient(x, y, z).good());
    OFVector<FGBase*> groups;
    groups.push_back(&planpo);
    OFCHECK(seg->addFrame(pixels, segNum, groups).good());
}

// Check that getFrame() returns NULL for frame numbers that do not exist,
// especially if the segmentation does not contain any frames at all. Computing
// the frame positions must fail in this case.
OFTEST(dcmseg_get_frame_range)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char* axial[] = { "1.0", "0.0", "0.0", "0.0", "1.0", "0.0" };
    OFunique_ptr<DcmSegmentation> seg(createSeg(2, 4, 1, axial));
    if (!seg)
        return;
    OFCHECK(seg->getFrame(0) == NULL);
    OverlapUtil util;
    util.setSegmentationObject(seg.get());
    OverlapUtil::DistinctFramePositions positions;
    OFCHECK(util.getFramesByPosition(positions).bad());
    Uint8 pixels[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
    addFrame(seg.get(), 1, pixels, "0.0", "0.0", "0.0");
    OFCHECK(seg->getFrame(0) != NULL);
    OFCHECK(seg->getFrame(1) == NULL);
}

// Check overlap matrix and segment groups, both for frames that completely fill
// their last byte and for frames that do not. Segment 1 overlaps
// with segments 2 and 3, on different slices. Segment 4 does not overlap at all.
// Therefore, two groups are sufficient.
OFTEST(dcmseg_overlap_groups)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char* axial[] = { "1.0", "0.0", "0.0", "0.0", "1.0", "0.0" };
    // 2x4 pixels fill a full byte, 3x3 pixels do not
    const Uint16 dims[][2] = { { 2, 4 }, { 3, 3 } };
    for (size_t d = 0; d < 2; ++d)
    {
        OFunique_ptr<DcmSegmentation> seg(createSeg(dims[d][0], dims[d][1], 4, axial));
        if (!seg)
            return;
        Uint8 left[9]  = { 1, 1, 0, 0, 0, 0, 0, 0, 0 };
        Uint8 mid[9]   = { 0, 1, 1, 0, 0, 0, 0, 0, 0 };
        Uint8 right[9] = { 0, 0, 0, 1, 0, 0, 0, 0, 0 };
        // First slice: segments 1 and 2 overlap
        addFrame(seg.get(), 1, left, "0.0", "0.0", "0.0");
        addFrame(seg.get(), 2, mid, "0.0", "0.0", "0.0");
        addFrame(seg.get(), 3, right, "0.0", "0.0", "0.0");
        // Second slice: segments 1 and 3 overlap
        addFrame(seg.get(), 4, right, "0.0", "0.0", "1.0");
        addFrame(seg.get(), 3, mid, "0.0", "0.0", "1.0");
        addFrame(seg.get(), 1, left, "0.0", "0.0", "1.0");

        OverlapUtil util;
        util.setSegmentationObject(seg.get());
        OverlapUtil::OverlapMatrix matrix;
        OFCHECK(util.getOverlapMatrix(matrix).good());
        const int expected[4][4] = { { 0, 1, 1, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 0, 0, 0 } };
        OFCHECK_EQUAL(matrix.size(), 4);
        for (size_t i = 0; i < matrix.size(); ++i)
        {
            OFCHECK_EQUAL(matrix[i].size(), 4);
            for (size_t j = 0; j < matrix[i].size(); ++j)
            {
                OFCHECK_EQUAL(OFstatic_cast(int, matrix[i][j]), expected[i][j]);
            }
        }
        OFCHECK(util.hasOverlappingSegments());

        OverlapUtil::SegmentGroups groups;
        OFCHECK(util.getNonOverlappingSegments(groups).good());
        OFCHECK_EQUAL(groups.size(), 2);
        if (groups.size() == 2)
        {
            OFCHECK_EQUAL(groups[0].size(), 2);
            OFCHECK_EQUAL(groups[0].front(), 1);
            OFCHECK_EQUAL(groups[0].back(), 4);
            OFCHECK_EQUAL(groups[1].size(), 2);
            OFCHECK_EQUAL(groups[1].front(), 2);
            OFCHECK_EQUAL(groups[1].back(), 3);
        }
    }
}

// Check the overlap matrix for every combination of 1-9 rows and 1-9 columns.
// For each pixel there is a segment that only contains this pixel. A further
// segment contains all pixels except for the last one, and another one contains
// only the last one. So a single pixel at each possible position decides whether
// two segments overlap. The expected result is computed from the original pixels.
OFTEST(dcmseg_overlap_all_sizes)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char* axial[] = { "1.0", "0.0", "0.0", "0.0", "1.0", "0.0" };
    for (Uint16 rows = 1; rows <= 9; ++rows)
    {
        for (Uint16 cols = 1; cols <= 9; ++cols)
        {
            const size_t numPixels   = OFstatic_cast(size_t, rows) * cols;
            const size_t numSegments = numPixels + 2;
            OFunique_ptr<DcmSegmentation> seg(createSeg(rows, cols, OFstatic_cast(Uint16, numSegments), axial));
            if (!seg)
                return;
            OFVector<OFVector<Uint8> > pixels(numSegments, OFVector<Uint8>(numPixels, 0));
            for (size_t p = 0; p < numPixels; ++p)
            {
                pixels[p][p]         = 1;
                pixels[numPixels][p] = (p + 1 < numPixels) ? 1 : 0;
            }
            pixels[numPixels + 1][numPixels - 1] = 1;
            for (size_t s = 0; s < numSegments; ++s)
            {
                addFrame(seg.get(), OFstatic_cast(Uint16, s + 1), &pixels[s][0], "0.0", "0.0", "0.0");
            }

            OverlapUtil util;
            util.setSegmentationObject(seg.get());
            OverlapUtil::OverlapMatrix matrix;
            OFCHECK(util.getOverlapMatrix(matrix).good());
            OFCHECK_EQUAL(matrix.size(), numSegments);
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    int expected = 0;
                    for (size_t p = 0; p < numPixels && i != j; ++p)
                    {
                        if (pixels[i][p] != 0 && pixels[j][p] != 0)
                            expected = 1;
                    }
                    if (matrix[i][j] != expected)
                    {
                        OFCHECK_FAIL("Wrong overlap for rows=" << rows << " cols=" << cols << " segments " << i + 1
                                                               << " and " << j + 1 << ", expected " << expected);
                    }
                }
            }
        }
    }
}

// Check the overlap matrix for fractional segmentations. Segments overlap if
// both have a value other than 0 at the same pixel, even if these values do not
// have any bit in common, like 1 and 2. Each segment covers two pixels: Segment
// 1 overlaps with segment 2, and segment 2 overlaps with segment 3.
OFTEST(dcmseg_overlap_fractional)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char* axial[] = { "1.0", "0.0", "0.0", "0.0", "1.0", "0.0" };
    // Number of pixels is a multiple of 8, or not
    const Uint16 dims[][2] = { { 2, 4 }, { 3, 3 } };
    for (size_t d = 0; d < 2; ++d)
    {
        const Uint16 rows = dims[d][0];
        const Uint16 cols = dims[d][1];
        OFunique_ptr<DcmSegmentation> seg(createSeg(rows, cols, 4, axial, OFTrue));
        if (!seg)
            return;
        // The last pixel is used by segments 2 and 3
        const size_t last = OFstatic_cast(size_t, rows) * cols - 1;
        Uint8 pixels[4][9];
        memset(pixels, 0, sizeof(pixels));
        pixels[0][0]    = 255;
        pixels[0][1]    = 1;
        pixels[1][1]    = 2;
        pixels[1][last] = 128;
        pixels[2][2]    = 255;
        pixels[2][last] = 127;
        pixels[3][3]    = 255;
        pixels[3][4]    = 1;
        for (Uint16 s = 0; s < 4; ++s)
        {
            addFrame(seg.get(), OFstatic_cast(Uint16, s + 1), pixels[s], "0.0", "0.0", "0.0");
        }

        OverlapUtil util;
        util.setSegmentationObject(seg.get());
        OverlapUtil::OverlapMatrix matrix;
        OFCHECK(util.getOverlapMatrix(matrix).good());
        const int expected[4][4] = { { 0, 1, 0, 0 }, { 1, 0, 1, 0 }, { 0, 1, 0, 0 }, { 0, 0, 0, 0 } };
        OFCHECK_EQUAL(matrix.size(), 4);
        for (size_t i = 0; i < matrix.size(); ++i)
        {
            for (size_t j = 0; j < matrix[i].size(); ++j)
            {
                OFCHECK_EQUAL(OFstatic_cast(int, matrix[i][j]), expected[i][j]);
            }
        }
    }
}

// Check that frames are assigned to their segments, and that Referenced Segment
// Numbers that are too large or missing are rejected. In this case, calling the
// same method again must fail, too, i.e. it must not return incomplete results
// of the first call. After correcting the number, all methods must succeed.
OFTEST(dcmseg_overlap_invalid_segment_number)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char* axial[] = { "1.0", "0.0", "0.0", "0.0", "1.0", "0.0" };
    OFunique_ptr<DcmSegmentation> seg(createSeg(2, 4, 2, axial));
    if (!seg)
        return;
    Uint8 pixels[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
    addFrame(seg.get(), 1, pixels, "0.0", "0.0", "0.0");
    addFrame(seg.get(), 2, pixels, "0.0", "0.0", "1.0");
    addFrame(seg.get(), 1, pixels, "0.0", "0.0", "2.0");
    FGSegmentation* segFG
        = OFstatic_cast(FGSegmentation*, seg->getFunctionalGroups().get(1, DcmFGTypes::EFG_SEGMENTATION));
    OFCHECK(segFG != NULL);
    if (!segFG)
        return;

    OverlapUtil util;
    util.setSegmentationObject(seg.get());
    OFVector<Uint32> frames;
    OverlapUtil::SegmentsByPosition segments;
    OverlapUtil::OverlapMatrix matrix;
    // There are only two segments. The value 0 means that the number is missing.
    const Uint16 invalid[] = { 3, 65535, 0 };
    for (size_t i = 0; i < 3; ++i)
    {
        if (invalid[i] != 0)
            OFCHECK(segFG->setReferencedSegmentNumber(invalid[i]).good());
        else
            segFG->clearData();
        util.clear();
        for (int call = 0; call < 2; ++call)
        {
            OFCHECK(util.getFramesForSegment(1, frames).bad());
            OFCHECK(util.getSegmentsByPosition(segments).bad());
            OFCHECK(util.getOverlapMatrix(matrix).bad());
        }

        OFCHECK(segFG->setReferencedSegmentNumber(2).good());
        OFCHECK(util.getFramesForSegment(1, frames).good());
        OFCHECK_EQUAL(frames.size(), 2);
        if (frames.size() == 2)
        {
            OFCHECK_EQUAL(frames[0], 0);
            OFCHECK_EQUAL(frames[1], 2);
        }
        OFCHECK(util.getFramesForSegment(2, frames).good());
        OFCHECK_EQUAL(frames.size(), 1);
        if (frames.size() == 1)
            OFCHECK_EQUAL(frames[0], 1);
        OFCHECK(util.getFramesForSegment(3, frames).bad());
        OFCHECK(util.getSegmentsByPosition(segments).good());
        OFCHECK_EQUAL(segments.size(), 3);
        OFCHECK(util.getOverlapMatrix(matrix).good());
        OFCHECK_EQUAL(matrix.size(), 2);
    }
}

// Check that frames are grouped by position if the slice direction has the same
// absolute value in two coordinates, i.e. if no coordinate changes the most.
OFTEST(dcmseg_overlap_oblique)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    // Slice direction is (0.5, -0.5, 0)
    const char* oblique[] = { "0.5", "0.5", "0.0", "0.0", "0.0", "-1.0" };
    OFunique_ptr<DcmSegmentation> seg(createSeg(2, 4, 2, oblique));
    if (!seg)
        return;
    Uint8 pixels[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
    addFrame(seg.get(), 1, pixels, "0.0", "0.0", "0.0");
    addFrame(seg.get(), 1, pixels, "1.0", "-1.0", "0.0");
    addFrame(seg.get(), 2, pixels, "1.0", "-1.0", "0.0");

    OverlapUtil util;
    util.setSegmentationObject(seg.get());
    OverlapUtil::DistinctFramePositions positions;
    OFCHECK(util.getFramesByPosition(positions).good());
    OFCHECK_EQUAL(positions.size(), 2);
    OFCHECK(util.hasOverlappingSegments());
}
