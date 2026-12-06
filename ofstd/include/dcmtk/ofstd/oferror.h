/*
 *
 *  Copyright (C) 2017-2026, OFFIS e.V.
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
 *  Author: Nikolas Goldhammer
 *
 *  Purpose:
 *  Purpose: This used to be an implementation of a subset of
 *    std::error_category and std::error_code. Now these are simply typedefs.
 *
 */

#ifndef OFERROR_H
#define OFERROR_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/oftypes.h"
#include <system_error>

// include this file in doxygen documentation

/** @file oferror.h
 *  @brief type definitions and functions for error categories and codes
 */


/// alias for std::error_category
typedef STD_NAMESPACE error_category OFerror_category;
/// alias for std::error_code
typedef STD_NAMESPACE error_code OFerror_code;

inline const OFerror_category& OFsystem_category() { return STD_NAMESPACE system_category(); }
inline const OFerror_category& OFgeneric_category() { return STD_NAMESPACE generic_category(); }

#endif // OFERROR_H
