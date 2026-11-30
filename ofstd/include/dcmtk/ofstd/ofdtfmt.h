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
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Definitions for formatted date and time values
 *
 */


#ifndef OFDTFMT_H
#define OFDTFMT_H

#include "dcmtk/config/osconfig.h"

// include this file in doxygen documentation

/** @file ofdtfmt.h
 *  @brief Definitions for formatted date and time values
 */


/*---------------------*
 *  type declarations  *
 *---------------------*/

/** check mode for parsing ISO formatted date and time values.
 *  ISO 8601 defines a "basic format" without delimiters (e.g.\ "YYYYMMDD", "HHMMSS" and
 *  "&HHMM") and an "extended format" with delimiters (e.g.\ "YYYY-MM-DD", "HH:MM:SS" and
 *  "&HH:MM"). See the respective parsing methods of the classes OFDate, OFTime and OFDateTime
 *  for details.
 */
enum E_ISOFormatCheck
{
    /// accept ISO basic and extended format, as well as other delimiters and separators
    IFC_lenient,
    /// accept ISO basic and extended format only, without mixing both formats within a value
    IFC_strict,
    /// accept ISO basic format only (e.g.\ as used for DICOM)
    IFC_basicOnly,
    /// accept ISO extended format only (e.g.\ as used for XML)
    IFC_extendedOnly
};


#endif
