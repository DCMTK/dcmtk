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
 *  Module:  ofstd
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for class OFTimer
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftimer.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstream.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"


OFTEST(ofstd_OFTimer)
{
    OFTimer timer;
    // the elapsed time never decreases (monotonic clock)
    Uint64 last = timer.getElapsedTime();
    for (int i = 0; i < 1000; ++i)
    {
        const Uint64 now = timer.getElapsedTime();
        OFCHECK(now >= last);
        last = now;
    }
    // the elapsed time is measured (with a generous upper limit for slow systems)
    timer.reset();
    OFStandard::milliSleep(100);
    const Uint64 elapsed = timer.getElapsedTime();
    const double diff = timer.getDiff();
    OFCHECK(elapsed >= 90000);
    OFCHECK(elapsed < 5000000);
    OFCHECK(diff >= OFstatic_cast(double, OFstatic_cast(double, elapsed) / 1000000.0));
    OFCHECK(diff < 5);
    // after a reset, the elapsed time starts again from zero
    timer.reset();
    OFCHECK(timer.getElapsedTime() < elapsed);
    // the output operator uses a unit depending on the value range
    OFOStringStream stream;
    stream << timer << OFStringStream_ends;
    OFSTRINGSTREAM_GETOFSTRING(stream, result)
    OFCHECK(result.find(" ms") != OFString_npos);
}
