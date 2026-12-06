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
 *  Purpose:
 *      This used to be a subset of C++11's type_traits for old compilers,
 *      now we just use <type_traits>.
 *
 */

#ifndef OFTRAITS_H
#define OFTRAITS_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/oftypes.h"
#include <type_traits>

// include this file in doxygen documentation

/** @file oftraits.h
 *  @brief aliases for type traits
 */


/// alias for std::enable_if
template<bool B,typename... ARGS>
using OFenable_if = std::enable_if<B,ARGS...>;

/// alias for std::conditional
template<bool B,typename... ARGS>
using OFconditional = std::conditional<B,ARGS...>;

/// alias for std::integral_constant
template<typename T,T Value>
using OFintegral_constant = std::integral_constant<T,Value>;

/// alias for std::is_signed
template<typename... ARGS>
using OFis_signed = std::is_signed<ARGS...>;

/// alias for std::is_unsigned
template<typename... ARGS>
using OFis_unsigned = std::is_unsigned<ARGS...>;

/// alias for std::is_same
template<typename... ARGS>
using OFis_same = std::is_same<ARGS...>;

/// alias for std::is_array
template<typename... ARGS>
using OFis_array = std::is_array<ARGS...>;

/// alias for std::is_function
template<typename... ARGS>
using OFis_function = std::is_function<ARGS...>;

/// alias for std::is_integral
template<typename... ARGS>
using OFis_integral = std::is_integral<ARGS...>;

/// alias for std::remove_pointer
template<typename... ARGS>
using OFremove_pointer = std::remove_pointer<ARGS...>;

/// alias for std::remove_reference
template<typename... ARGS>
using OFremove_reference = std::remove_reference<ARGS...>;

/// alias for std::remove_cv
template<typename... ARGS>
using OFremove_cv = std::remove_cv<ARGS...>;

/// alias for std::remove_const
template<typename... ARGS>
using OFremove_const = std::remove_const<ARGS...>;

/// alias for std::remove_volatile
template<typename... ARGS>
using OFremove_volatile = std::remove_volatile<ARGS...>;

/// alias for std::remove_extent
template<typename... ARGS>
using OFremove_extent = std::remove_extent<ARGS...>;

/// alias for std::add_pointer
template<typename... ARGS>
using OFadd_pointer = std::add_pointer<ARGS...>;

/// alias for std::decay
template<typename... ARGS>
using OFdecay = std::decay<ARGS...>;

/// alias for std::true_type
using OFtrue_type = std::true_type;
/// alias for std::false_type
using OFfalse_type = std::false_type;

#endif // OFTRAITS_H
