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
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for the frame sorter classes
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmfg/framesorter.h"
#include "dcmtk/ofstd/oftest.h"

// Check that FrameSorterIPP sorts frames along the slice direction, that
// frames at the same position keep their order, and that a frame without
// position is reported as an error.
OFTEST(dcmfg_framesorter_ipp)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fg;
    FGPlaneOrientationPatient planor;
    OFCHECK(planor.setImageOrientationPatient("1.0", "0.0", "0.0", "0.0", "1.0", "0.0").good());
    OFCHECK(fg.addShared(planor).good());

    const char* positions[] = { "3.0", "1.0", "2.0", "1.0", "-1.0" };
    for (Uint32 f = 0; f < 5; ++f)
    {
        FGPlanePosPatient planpo;
        OFCHECK(planpo.setImagePositionPatient("0.0", "0.0", positions[f]).good());
        OFCHECK(fg.addPerFrame(f, planpo).good());
    }

    FrameSorterIPP sorter;
    sorter.setSorterInput(&fg);
    FrameSorter::Results results;
    sorter.sort(results);
    OFCHECK(results.errorCode.good());
    const Uint32 expected[] = { 4, 1, 3, 2, 0 };
    OFCHECK_EQUAL(results.frameNumbers.size(), 5);
    OFCHECK_EQUAL(results.framePositions.size(), 5);
    for (size_t i = 0; i < results.frameNumbers.size() && i < 5; ++i)
    {
        OFCHECK_EQUAL(results.frameNumbers[i], expected[i]);
    }

    OFCHECK(fg.deletePerFrame(2, DcmFGTypes::EFG_PLANEPOSPATIENT));
    FrameSorter::Results badResults;
    sorter.sort(badResults);
    OFCHECK(badResults.errorCode.bad());
    OFCHECK(badResults.frameNumbers.empty());
}
