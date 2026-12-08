/*
 *
 *  Copyright (C) 1999-2026, OFFIS e.V.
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
 *  Purpose: Class for measurement of time (Source)
 *
 */


#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/oftimer.h"
#include "dcmtk/ofstd/ofcast.h"

#include <chrono>


/*------------------*
 *  implementation  *
 *------------------*/

OFTimer::OFTimer()
  : Start(getTime())
{
}


void OFTimer::reset()
{
    Start = getTime();
}


double OFTimer::getDiff() const
{
    // convert microseconds to seconds
    return OFstatic_cast(double, getElapsedTime()) / 1000000;
}


Uint64 OFTimer::getElapsedTime() const
{
    // the monotonic clock never decreases, so there is no underflow
    return getTime() - Start;
}


Uint64 OFTimer::getTime()
{
    // use a monotonic clock that is not affected by changes of the system time
    const STD_NAMESPACE chrono::microseconds time = STD_NAMESPACE chrono::duration_cast<STD_NAMESPACE chrono::microseconds>(STD_NAMESPACE chrono::steady_clock::now().time_since_epoch());
    return OFstatic_cast(Uint64, time.count());
}


STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const OFTimer &timer)
{
    const Uint64 second = 1000000;  // in microseconds
    const Uint64 minute = 60 * second;
    const Uint64 hour = 60 * minute;
    const Uint64 elapsed = timer.getElapsedTime();
    const double value = OFstatic_cast(double, elapsed);
    // output elapsed time in units depending on the value range
    if (elapsed < second)
        stream << (value / 1000) << " ms";
    else if (elapsed < minute)
        stream << (value / second) << " s";
    else if (elapsed < hour)
        stream << (value / minute) << " min";
    else
        stream << (value / hour) << " h";
    return stream;
}
