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
 *  Purpose: Tests for the FGStack and FGStackInterface classes
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmfg/fgfracon.h"
#include "dcmtk/dcmfg/stackinterface.h"
#include "dcmtk/ofstd/oftest.h"

/* Class that counts its instances in order to check whether stacks are freed */
class CountedStack : public FGStack
{
public:
    CountedStack(const OFString& stackID)
        : FGStack(stackID)
    {
        ++s_numInstances;
    }

    virtual ~CountedStack()
    {
        --s_numInstances;
    }

    static int s_numInstances;
};

int CountedStack::s_numInstances = 0;

// Add a frame with the given stack information to the functional groups
static void addStackFrame(FGInterface& fg, const Uint32 frameNo, const char* stackID, const Uint32 inStackPos)
{
    FGFrameContent fracon;
    OFCHECK(fracon.setStackID(stackID).good());
    OFCHECK(fracon.setInStackPositionNumber(inStackPos).good());
    OFCHECK(fg.addPerFrame(frameNo, fracon).good());
}

// Check that adding a frame twice overwrites its position, and that looking up
// a stack position returns the numbers of the frames found there.
OFTEST(dcmfg_stack_frames)
{
    FGStack stack("1");
    OFCHECK(stack.addFrame(10, 5));
    OFCHECK(stack.addFrame(11, 2));
    OFCHECK(stack.addFrame(12, 2));
    OFCHECK_EQUAL(stack.getInStackPos(10), 5);
    OFCHECK(stack.addFrame(10, 1));
    OFCHECK_EQUAL(stack.getInStackPos(10), 1);

    OFVector<Uint32> frames;
    stack.getFramesAtStackPos(2, frames);
    OFCHECK_EQUAL(frames.size(), 2);
    if (frames.size() == 2)
    {
        OFCHECK_EQUAL(frames[0], 11);
        OFCHECK_EQUAL(frames[1], 12);
    }
}

// Check that clear() frees the stacks owned by the stack interface.
OFTEST(dcmfg_stackinterface_clear)
{
    FGStackInterface stacks;
    OFCHECK(stacks.addStack(new CountedStack("1")));
    OFCHECK(stacks.addStack(new CountedStack("2")));
    OFCHECK_EQUAL(stacks.numStacks(), 2);
    OFCHECK_EQUAL(CountedStack::s_numInstances, 2);
    stacks.clear();
    OFCHECK_EQUAL(stacks.numStacks(), 0);
    OFCHECK_EQUAL(CountedStack::s_numInstances, 0);
}

// Check that stacks which are read from functional groups and written again
// keep the assignment of frames to stacks and in-stack positions.
OFTEST(dcmfg_stackinterface_roundtrip)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fg;
    addStackFrame(fg, 0, "A", 1);
    addStackFrame(fg, 1, "B", 1);
    addStackFrame(fg, 2, "A", 2);
    addStackFrame(fg, 3, "B", 2);

    FGStackInterface stacks;
    OFCHECK(stacks.read(fg).good());
    OFCHECK_EQUAL(stacks.numStacks(), 2);
    OFCHECK(stacks.checkConsistency(&fg));
    OFCHECK(stacks.write(fg).good());

    const char* expectedID[]   = { "A", "B", "A", "B" };
    const Uint32 expectedPos[] = { 1, 1, 2, 2 };
    for (Uint32 f = 0; f < 4; ++f)
    {
        FGFrameContent* fracon = OFstatic_cast(FGFrameContent*, fg.get(f, DcmFGTypes::EFG_FRAMECONTENT));
        OFCHECK(fracon != NULL);
        if (fracon)
        {
            OFString id;
            Uint32 pos = 0;
            OFCHECK(fracon->getStackID(id).good());
            OFCHECK(fracon->getInStackPositionNumber(pos).good());
            OFCHECK_EQUAL(id, expectedID[f]);
            OFCHECK_EQUAL(pos, expectedPos[f]);
        }
    }
}

// Check that the consistency check looks at all frames of a stack and rejects
// frame numbers and in-stack positions that are out of range.
OFTEST(dcmfg_stackinterface_check)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGInterface fg;
    addStackFrame(fg, 0, "1", 1);
    addStackFrame(fg, 1, "1", 2);

    // An empty stack is fine
    FGStackInterface empty;
    OFCHECK(empty.addStack(new FGStack("1")));
    OFCHECK(empty.checkConsistency(&fg));

    // The first frame of each stack is valid, only the second one is not
    const Uint32 badEntries[][2] = { { 2, 1 }, { 1, 3 }, { 1, 0 } };
    for (size_t i = 0; i < 3; ++i)
    {
        FGStackInterface stacks;
        FGStack* stack = new FGStack("1");
        OFCHECK(stack->addFrame(0, 1));
        OFCHECK(stack->addFrame(badEntries[i][0], badEntries[i][1]));
        OFCHECK(stacks.addStack(stack));
        OFCHECK(!stacks.checkConsistency(&fg));
    }
}
