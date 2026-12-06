/*
 *
 *  Copyright (C) 1997-2026, OFFIS e.V.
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
 *  Author:  Andreas Barth
 *
 *  Purpose:
 *      Defines some C++ standard types that are not consistently
 *      supported by all C++ Compilers
 *
 */

#ifndef OFTYPES_H
#define OFTYPES_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/ofdefine.h"

// some C++ implementations only define printf format macros like PRIu32
// when this macro is defined before <inttypes.h> or <cinttypes> are included.
#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS 1
#endif

// include this file in doxygen documentation

/** @file oftypes.h
 *  @brief definition of standard types used throughout the toolkit
 */

#include "dcmtk/ofstd/ofstdinc.h"

#include <cstdint>
#include <cstddef>
#include <ostream>
#include <cinttypes>

#define OFTypename typename
#define OFlonglong long long
#define OFulonglong unsigned long long

using Sint8 = std::int8_t; ///< signed 8 bit integer
using Uint8 = std::uint8_t; ///< unsigned 8 bit integer
using Sint16 = std::int16_t; ///< signed 16 bit integer
using Uint16 = std::uint16_t; ///< unsigned 16 bit integer
using Sint32 = std::int32_t; ///< signed 32 bit integer
using Uint32 = std::uint32_t; ///< unsigned 32 bit integer
using Sint64 = std::int64_t; ///< signed 64 bit integer
using Uint64 = std::uint64_t; ///< unsigned 64 bit integer
using Float32 = float; ///< single precision floating point type (usually IEEE 754, 32 bit)
using Float64 = double; ///< double precision floating point type (usually IEEE 754, 64 bit)
using OFintptr_t = std::intptr_t; ///< signed integer type capable of holding a pointer
using OFuintptr_t = std::uintptr_t; ///< unsigned integer type capable of holding a pointer
using OFnullptr_t = std::nullptr_t; ///< type of the null pointer literal OFnullptr
using OFBool = bool; ///< boolean type
constexpr OFnullptr_t OFnullptr = nullptr; ///< null pointer literal
constexpr const OFBool OFTrue = true; ///< boolean value "true"
constexpr const OFBool OFFalse = false; ///< boolean value "false"

inline std::ostream& operator<<( std::ostream& o, OFnullptr_t /* unused */ )
{
    return o << "nullptr";
}

#endif // OFTYPES_H
