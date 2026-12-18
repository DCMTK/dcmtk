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
 *  Author:  Michael Onken
 *
 *  Purpose: test program for class OFCommandLine
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofcmdln.h"
#include "dcmtk/ofstd/oflimits.h"
#include "dcmtk/ofstd/ofstd.h"

/* a number that does not fit into any integer type */
#define TOO_LARGE "99999999999999999999999"

/* helper class that parses the command line "--option <value> <value>", i.e. the
 * given value is available both as the value of an option and as a parameter */
class TestCommandLine : public OFCommandLine
{
  public:
    TestCommandLine(const char *value)
    {
        addParam("param", "test parameter");
        addOption("--option", "-o", 1, "[v]alue: integer", "test option");
        char *argv[4];
        argv[0] = OFconst_cast(char *, "tofcmdln");
        argv[1] = OFconst_cast(char *, "--option");
        argv[2] = OFconst_cast(char *, value);
        argv[3] = OFconst_cast(char *, value);
        OFCHECK(parseLine(4, argv) == PS_Normal);
        OFCHECK(findOption("--option"));
    }
};

/* check that the integer values of options and parameters are accepted in the full
 * range of the integer type, and that values out of range are rejected instead of
 * being mapped to another number */
OFTEST(ofstd_OFCommandLine_integerRange)
{
    char buffer[64];
    OFCmdSignedInt sintVal = 0;
    OFCmdUnsignedInt uintVal = 0;

    /* signed integer: limits of the type */
    OFStandard::snprintf(buffer, sizeof(buffer), "%ld", OFnumeric_limits<OFCmdSignedInt>::max());
    {
        TestCommandLine cmd(buffer);
        OFCHECK(cmd.getValue(sintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(sintVal, OFnumeric_limits<OFCmdSignedInt>::max());
        sintVal = 0;
        OFCHECK(cmd.getParam(1, sintVal) == OFCommandLine::PVS_Normal);
        OFCHECK_EQUAL(sintVal, OFnumeric_limits<OFCmdSignedInt>::max());
    }
    /* signed integer: hexadecimal notation is supported */
    {
        TestCommandLine cmd("0x10");
        OFCHECK(cmd.getValue(sintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(sintVal, 16);
    }
    /* signed integer: out of range */
    {
        TestCommandLine cmd(TOO_LARGE);
        OFCHECK(cmd.getValue(sintVal) == OFCommandLine::VS_Invalid);
        OFCHECK(cmd.getParam(1, sintVal) == OFCommandLine::PVS_Invalid);
    }

    /* unsigned integer: limits of the type */
    OFStandard::snprintf(buffer, sizeof(buffer), "%lu", OFnumeric_limits<OFCmdUnsignedInt>::max());
    {
        TestCommandLine cmd(buffer);
        OFCHECK(cmd.getValue(uintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(uintVal, OFnumeric_limits<OFCmdUnsignedInt>::max());
        uintVal = 0;
        OFCHECK(cmd.getParam(1, uintVal) == OFCommandLine::PVS_Normal);
        OFCHECK_EQUAL(uintVal, OFnumeric_limits<OFCmdUnsignedInt>::max());
    }
    /* unsigned integer: out of range */
    {
        TestCommandLine cmd(TOO_LARGE);
        OFCHECK(cmd.getValue(uintVal) == OFCommandLine::VS_Invalid);
        OFCHECK(cmd.getParam(1, uintVal) == OFCommandLine::PVS_Invalid);
    }

    /* size value: with and without suffix */
    {
        TestCommandLine cmd("10");
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(uintVal, 10);
    }
    {
        TestCommandLine cmd("10k");
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(uintVal, 10240);
    }
    {
        TestCommandLine cmd("2G");
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Normal);
        OFCHECK_EQUAL(uintVal, 2147483648UL);
    }
    /* size value: garbage after the suffix */
    {
        TestCommandLine cmd("10kb");
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Invalid);
    }
    /* size value: out of range, also after scaling */
    {
        TestCommandLine cmd(TOO_LARGE);
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Invalid);
    }
    {
        TestCommandLine cmd(TOO_LARGE "k");
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Invalid);
    }
    {
        TestCommandLine cmd(buffer);
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Normal);
    }
    {
        OFString value(buffer);
        value += "k";
        TestCommandLine cmd(value.c_str());
        OFCHECK(cmd.getSizeValue(uintVal) == OFCommandLine::VS_Overflow);
    }
}
