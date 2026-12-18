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
 *  Module: dcmsr
 *
 *  Author: Michael Onken
 *
 *  Purpose:
 *    test program for the string conversion of the integer list classes
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oflimits.h"

#include "dcmtk/dcmsr/dsrtypes.h"
#include "dcmtk/dcmsr/dsrimgfr.h"
#include "dcmtk/dcmsr/dsrimgse.h"
#include "dcmtk/dcmsr/dsrtcosp.h"
#include "dcmtk/dcmsr/dsrwavch.h"


OFTEST(dcmsr_putStringRange)
{
    /* check that putString() of the integer list classes accepts the full value range
     * of the respective item type and rejects values outside of it (including negative
     * values for the unsigned types) instead of letting them wrap around silently
     */
    DSRImageFrameList frameList;
    Sint32 frame = 0;
    OFCHECK(frameList.putString("1,-2147483648,2147483647").good());
    OFCHECK_EQUAL(frameList.getNumberOfItems(), 3);
    OFCHECK(frameList.getItem(2, frame).good());
    OFCHECK_EQUAL(frame, OFnumeric_limits<Sint32>::min());
    OFCHECK(frameList.getItem(3, frame).good());
    OFCHECK_EQUAL(frame, OFnumeric_limits<Sint32>::max());
    OFCHECK(frameList.putString("1,2147483648").bad());
    OFCHECK(frameList.putString("-2147483649").bad());
    OFCHECK(frameList.putString("4294967298").bad());

    DSRImageSegmentList segmentList;
    Uint16 segment = 0;
    OFCHECK(segmentList.putString("0,65535").good());
    OFCHECK_EQUAL(segmentList.getNumberOfItems(), 2);
    OFCHECK(segmentList.getItem(2, segment).good());
    OFCHECK_EQUAL(segment, OFnumeric_limits<Uint16>::max());
    OFCHECK(segmentList.putString("1,65536").bad());
    OFCHECK(segmentList.putString("-1").bad());

    DSRReferencedSamplePositionList positionList;
    Uint32 position = 0;
    OFCHECK(positionList.putString("0,4294967295").good());
    OFCHECK_EQUAL(positionList.getNumberOfItems(), 2);
    OFCHECK(positionList.getItem(2, position).good());
    OFCHECK_EQUAL(position, OFnumeric_limits<Uint32>::max());
    OFCHECK(positionList.putString("1,4294967296").bad());
    OFCHECK(positionList.putString("-1").bad());

    DSRWaveformChannelList channelList;
    Uint16 group = 0;
    Uint16 channel = 0;
    OFCHECK(channelList.putString("1/2,65535/65535").good());
    OFCHECK_EQUAL(channelList.getNumberOfItems(), 2);
    OFCHECK(channelList.getItem(1, group, channel).good());
    OFCHECK_EQUAL(group, 1);
    OFCHECK_EQUAL(channel, 2);
    OFCHECK(channelList.getItem(2, group, channel).good());
    OFCHECK_EQUAL(group, OFnumeric_limits<Uint16>::max());
    OFCHECK_EQUAL(channel, OFnumeric_limits<Uint16>::max());
    OFCHECK(channelList.putString("65536/1").bad());
    OFCHECK(channelList.putString("1/2,1/65536").bad());
    OFCHECK(channelList.putString("1/-1").bad());
    OFCHECK(channelList.putString("1,2").bad());

    /* the same applies to DSRTypes::stringToNumber(), which returns 0 in case of error */
    OFCHECK_EQUAL(DSRTypes::stringToNumber("12345"), 12345);
    OFCHECK_EQUAL(DSRTypes::stringToNumber("-1"), 0);
    OFCHECK_EQUAL(DSRTypes::stringToNumber("99999999999999999999999"), 0);
    OFCHECK_EQUAL(DSRTypes::stringToNumber("abc"), 0);
    OFCHECK_EQUAL(DSRTypes::stringToNumber(NULL), 0);
}
