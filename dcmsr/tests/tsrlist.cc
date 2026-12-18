/*
 *
 *  Copyright (C) 2016-2026, J. Riesmeier, Oldenburg, Germany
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    test program for class DSRListOfItems and derived classes
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofdiag.h"

#include "dcmtk/dcmsr/dsrtlist.h"
#include "dcmtk/dcmsr/dsrimgfr.h"
#include "dcmtk/dcmsr/dsrimgse.h"
#include "dcmtk/dcmsr/dsrtcosp.h"
#include "dcmtk/dcmsr/dsrtcoto.h"
#include "dcmtk/dcmsr/dsrtcodt.h"
#include "dcmtk/dcmsr/dsrwavch.h"
#include "dcmtk/dcmsr/dsrscogr.h"
#include "dcmtk/dcmsr/dsrsc3gr.h"


// small dummy struct to use as list element, ensuring no other instance
// of DSRListOfItems with this element type exists as a workaround for
// Visual Studio not understanding C++ templates (again)
struct Elem
{
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_SHADOW
    Elem(int i = 0) : i(i) {}
#include DCMTK_DIAGNOSTIC_POP
    OFBool operator==(const Elem& rhs) const {return i == rhs.i;}
    int i;
};


// provide EmptyItem for instantiation
template<>
const Elem& DSRgetEmptyItem<Elem>()
{
    static const Elem e;
    return e;
}


OFTEST(dcmsr_addItems)
{
    /* prepare test data */
    OFVector<Elem> vec;
    for (int i = 0; i < 10; ++i)
        vec.push_back(i);
    /* add data to list */
    DSRListOfItems<Elem> lst;
    lst.addItems(vec);
    /* and check result */
    OFCHECK_EQUAL(lst.getNumberOfItems(), 10);
    for (int j = 0; j < 10; ++j)
        OFCHECK_EQUAL(lst.getItem(j + 1).i, j);
    OFCHECK(lst.isElement(7));
    OFCHECK(!lst.isElement(10));
}


OFTEST(dcmsr_getItems)
{
    DSRListOfItems<Elem> lst;
    /* add data to list */
    for (int i = 0; i < 10; ++i)
        lst.addItem(i);
    /* and check result */
    OFCHECK_EQUAL(lst.getNumberOfItems(), 10);
    OFVector<Elem> vec;
    OFCHECK(lst.getItems(vec).good());
    OFCHECK_EQUAL(vec.size(), 10);
    for (int j = 0; j < 10; ++j)
        OFCHECK_EQUAL(vec.at(j).i, j);
}


OFTEST(dcmsr_getItemOfLists)
{
    /* check both variants of getItem() for the list classes of the dcmsr library,
     * also with an invalid index, which requires the exported specialization of
     * DSRgetEmptyItem() when linking against the shared library
     */
    DSRImageFrameList frameList;
    Sint32 frame = 0;
    frameList.addItem(-5);
    frameList.addItem(7);
    OFCHECK_EQUAL(frameList.getItem(1), -5);
    OFCHECK_EQUAL(frameList.getItem(2), 7);
    OFCHECK_EQUAL(frameList.getItem(0), 0);
    OFCHECK_EQUAL(frameList.getItem(3), 0);
    OFCHECK(frameList.getItem(2, frame).good());
    OFCHECK_EQUAL(frame, 7);
    OFCHECK(frameList.getItem(3, frame).bad());
    OFCHECK_EQUAL(frame, 7);
    OFCHECK(frameList.removeItem(3).bad());
    OFCHECK_EQUAL(frameList.getNumberOfItems(), 2);

    DSRImageSegmentList segmentList;
    Uint16 segment = 0;
    segmentList.addItem(3);
    OFCHECK_EQUAL(segmentList.getItem(1), 3);
    OFCHECK_EQUAL(segmentList.getItem(2), 0);
    OFCHECK(segmentList.getItem(1, segment).good());
    OFCHECK_EQUAL(segment, 3);
    OFCHECK(segmentList.getItem(2, segment).bad());
    OFCHECK_EQUAL(segment, 3);

    DSRReferencedSamplePositionList positionList;
    Uint32 position = 0;
    positionList.addItem(100000);
    OFCHECK_EQUAL(positionList.getItem(1), 100000);
    OFCHECK_EQUAL(positionList.getItem(2), 0);
    OFCHECK(positionList.getItem(1, position).good());
    OFCHECK_EQUAL(position, 100000);
    OFCHECK(positionList.getItem(2, position).bad());
    OFCHECK_EQUAL(position, 100000);

    DSRReferencedTimeOffsetList offsetList;
    Float64 offset = 0;
    offsetList.addItem(1.5);
    OFCHECK_EQUAL(offsetList.getItem(1), 1.5);
    OFCHECK_EQUAL(offsetList.getItem(2), 0);
    OFCHECK(offsetList.getItem(1, offset).good());
    OFCHECK_EQUAL(offset, 1.5);
    OFCHECK(offsetList.getItem(2, offset).bad());
    OFCHECK_EQUAL(offset, 1.5);

    DSRReferencedDateTimeList dateTimeList;
    OFString dateTime;
    dateTimeList.addItem("20261218235500");
    OFCHECK_EQUAL(dateTimeList.getItem(1), "20261218235500");
    OFCHECK(dateTimeList.getItem(2).empty());
    OFCHECK(dateTimeList.getItem(1, dateTime).good());
    OFCHECK_EQUAL(dateTime, "20261218235500");
    OFCHECK(dateTimeList.getItem(2, dateTime).bad());
    OFCHECK_EQUAL(dateTime, "20261218235500");

    /* the following classes hide the getItem() methods of the base class */
    DSRWaveformChannelList channelList;
    const DSRListOfItems<DSRWaveformChannelItem> &channelItems = channelList;
    Uint16 group = 0;
    Uint16 channel = 0;
    channelList.addItem(1, 2);
    OFCHECK_EQUAL(channelItems.getItem(1).MultiplexGroupNumber, 1);
    OFCHECK_EQUAL(channelItems.getItem(1).ChannelNumber, 2);
    OFCHECK_EQUAL(channelItems.getItem(2).MultiplexGroupNumber, 0);
    OFCHECK_EQUAL(channelItems.getItem(2).ChannelNumber, 0);
    OFCHECK(channelList.getItem(1, group, channel).good());
    OFCHECK_EQUAL(group, 1);
    OFCHECK_EQUAL(channel, 2);
    OFCHECK(channelList.getItem(2, group, channel).bad());
    OFCHECK_EQUAL(group, 0);
    OFCHECK_EQUAL(channel, 0);

    DSRGraphicDataList graphicList;
    Float32 column = 0;
    Float32 row = 0;
    graphicList.addItem(1.5, 2.5);
    OFCHECK_EQUAL(graphicList.getItem(1).Column, 1.5);
    OFCHECK_EQUAL(graphicList.getItem(1).Row, 2.5);
    OFCHECK_EQUAL(graphicList.getItem(2).Column, 0);
    OFCHECK_EQUAL(graphicList.getItem(2).Row, 0);
    OFCHECK(graphicList.getItem(1, column, row).good());
    OFCHECK_EQUAL(column, 1.5);
    OFCHECK_EQUAL(row, 2.5);
    OFCHECK(graphicList.getItem(2, column, row).bad());
    OFCHECK_EQUAL(column, 0);
    OFCHECK_EQUAL(row, 0);

    DSRGraphicData3DList graphic3DList;
    Float32 x = 0;
    Float32 y = 0;
    Float32 z = 0;
    graphic3DList.addItem(1.5, 2.5, 3.5);
    OFCHECK_EQUAL(graphic3DList.getItem(1).XCoord, 1.5);
    OFCHECK_EQUAL(graphic3DList.getItem(1).YCoord, 2.5);
    OFCHECK_EQUAL(graphic3DList.getItem(1).ZCoord, 3.5);
    OFCHECK_EQUAL(graphic3DList.getItem(2).XCoord, 0);
    OFCHECK_EQUAL(graphic3DList.getItem(2).YCoord, 0);
    OFCHECK_EQUAL(graphic3DList.getItem(2).ZCoord, 0);
    OFCHECK(graphic3DList.getItem(1, x, y, z).good());
    OFCHECK_EQUAL(x, 1.5);
    OFCHECK_EQUAL(y, 2.5);
    OFCHECK_EQUAL(z, 3.5);
    OFCHECK(graphic3DList.getItem(2, x, y, z).bad());
    OFCHECK_EQUAL(x, 0);
    OFCHECK_EQUAL(y, 0);
    OFCHECK_EQUAL(z, 0);
}
