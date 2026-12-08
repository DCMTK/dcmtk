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
 *  Purpose: Class for measurement of time (Header)
 *
 */


#ifndef OFTIMER_H
#define OFTIMER_H

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/oftypes.h"
#include "dcmtk/ofstd/ofdefine.h"

// include this file in doxygen documentation

/** @file oftimer.h
 *  @brief definitions for class OFTimer
 */

/*---------------------*
 *  class declaration  *
 *---------------------*/

/** A class for measurement of time.
 *  The time is measured with a monotonic clock, i.e. it is not affected by changes of
 *  the system time (e.g. by the user or by time synchronization). Internally, the time
 *  is stored as an integer value in microseconds.
 */
class DCMTK_OFSTD_EXPORT OFTimer
{

 public:

    /** constructor
     */
    OFTimer();

    /** reset start time
     */
    void reset();

    /** get elapsed time in seconds.
     *  This is the difference between the current and the start time.
     *
     ** @return elapsed time in seconds (as a floating point value)
     */
    double getDiff() const;

    /** get elapsed time in microseconds.
     *  This is the difference between the current and the start time.
     *
     ** @return elapsed time in microseconds (as an integer value)
     */
    Uint64 getElapsedTime() const;


 private:

    /** get current time of the monotonic clock
     *
     ** @return number of microseconds since an unspecified point in time
     */
    static Uint64 getTime();

    /// reference/start time (in microseconds since an unspecified point in time)
    Uint64 Start;
};


/** output the current time difference to the given stream.
 *  The output format is "<numeric value> <SI unit>" where "SI unit" is:
 *  - "ms" for milliseconds if the time difference is less than 1 second
 *  - "s" for seconds if the time difference is less than 60 seconds
 *  - "min" for minutes if the time difference is less than 3600 seconds
 *  - "h" for hours otherwise (i.e. the difference is 3600 seconds or more)
 *  @param stream output stream
 *  @param timer OFTimer object to print
 *  @return reference to the output stream
 */
DCMTK_OFSTD_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const OFTimer &timer);


#endif
