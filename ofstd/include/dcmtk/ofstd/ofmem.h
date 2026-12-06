/*
 *
 *  Copyright (C) 2012-2026, OFFIS e.V.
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
 *  Purpose: This used to be fallback support for modern memory management
 *           approaches (e.g. smart pointers). Now OFshared_ptr and
 *           OFunique_ptr are just std::shared_ptr and std::unique_ptr.
 *
 */

#ifndef OFMEM_H
#define OFMEM_H

#include "dcmtk/config/osconfig.h" // make sure OS specific configuration is included first
#include "dcmtk/ofstd/ofutil.h"
#include <memory>

// include this file in doxygen documentation

/** @file ofmem.h
 *  @brief aliases for smart pointers
 */


/// alias for std::shared_ptr
template<typename... ARGS>
using OFshared_ptr = std::shared_ptr<ARGS...>;
/// alias for std::unique_ptr
template<typename... ARGS>
using OFunique_ptr = std::unique_ptr<ARGS...>;

#endif //OFMEM_H
