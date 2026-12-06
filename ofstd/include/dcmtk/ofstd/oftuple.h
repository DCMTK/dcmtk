/*
 *
 *  Copyright (C) 2014-2026, OFFIS e.V.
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
 *  Author:  Jan Schlamelcher
 *
 *  Purpose: This used to be a template class implementing a
 *    subset of std::tuple. Now OFtuple is simply std::tuple.
 *
 */

#ifndef OFTUPLE_H
#define OFTUPLE_H

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */
#include <tuple>

// include this file in doxygen documentation

/** @file oftuple.h
 *  @brief alias for std::tuple and related macros
 */


#define OFignore STD_NAMESPACE ignore
#define OFmake_tuple STD_NAMESPACE make_tuple
#define OFtie STD_NAMESPACE tie

/// alias for std::tuple
template<typename... Args>
using OFtuple = std::tuple<Args...>;

#endif // OFTUPLE_H
