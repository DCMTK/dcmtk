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
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Helper macros for unit tests that use the data dictionary
 *
 */


#ifndef DCTEST_H
#define DCTEST_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcdict.h"

// include this file in doxygen documentation

/** @file dctest.h
 *  @brief helper macros for unit tests that use the data dictionary
 */

/** check whether the global data dictionary is loaded. If not, a failure is
 *  reported and the current test case is aborted. Can only be used inside
 *  OFTEST(). Should be used at the beginning of all test cases that depend on
 *  the data dictionary (directly or indirectly), since they might crash or
 *  report misleading failures otherwise.
 */
#define DCMDATA_REQUIRE_DICTIONARY() \
    do { \
        if (!dcmDataDict.isDictionaryLoaded()) { \
            OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE); \
            return; \
        } \
    } while (0)

#endif
