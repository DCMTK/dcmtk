/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file with UCUM Code Definitions (Coding Scheme "UCUM")
 *
 *  Generated semi-automatically from DICOM PS 3.16-2015c
 *  Checked against DICOM PS 3.16-2026e
 *  File created on 2015-08-24 by J. Riesmeier
 *  Last modified on 2026-12-15 by J. Riesmeier
 *
 *  NB: This file does not yet contain all codes defined in PS 3.16 since the
 *      mapping of the code meaning to a compiler-friendly representation is
 *      much more complex than for other coding schemes.
 *
 */


#ifndef CODES_UCUM_H
#define CODES_UCUM_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrcodvl.h"

#include "dcmtk/ofstd/ofdeprec.h"


/*-----------------------*
 *  general information  *
 *-----------------------*/

#define CODE_UCUM_CodingSchemeDesignator              "UCUM"
#define CODE_UCUM_CodingSchemeName                    "UCUM"
#define CODE_UCUM_CodingSchemeDescription             "Unified Code for Units of Measure"
#define CODE_UCUM_CodingSchemeResponsibleOrganization "Regenstrief Institute"
#define CODE_UCUM_CodingSchemeUID                     "2.16.840.1.113883.6.8"


/*--------------------*
 *  code definitions  *
 *--------------------*/

// The basic scheme for creating the names is as follows:
//   'CODE_' + <coding-scheme-designator> + ['_RETIRED'] + '_' + <code-name>
// where <coding-scheme-designator> is "UCUM" and <code-name> is either
// - a cleaned camel-case version of the code meaning (if unique within this coding scheme) or
// - a cleaned camel-case version of the code meaning with an underscore and the code value appended or
// - simply the code value with an underscore character appended (if code meaning contains an equation).
// The "cleaned camel-case version of the code meaning" is an attempt to map the free text
// description of the code meaning to a compiler-friendly but still human-readable representation.

#define CODE_UCUM_Pixels            DSRBasicCodedEntry("{pixels}", "UCUM", "pixels")
#define CODE_UCUM_Degrees           DSRBasicCodedEntry("deg", "UCUM", "deg")
#define CODE_UCUM_RangeMinus1To1    DSRBasicCodedEntry("{-1:1}", "UCUM", "range: -1:1")
#define CODE_UCUM_mm                DSRBasicCodedEntry("mm", "UCUM", "mm")
#define CODE_UCUM_cm                DSRBasicCodedEntry("cm", "UCUM", "cm")
#define CODE_UCUM_cm3               DSRBasicCodedEntry("cm3", "UCUM", "cm3")
#define CODE_UCUM_ml                DSRBasicCodedEntry("ml", "UCUM", "ml")
#define CODE_UCUM_s                 DSRBasicCodedEntry("s", "UCUM", "s")
#define CODE_UCUM_min               DSRBasicCodedEntry("min", "UCUM", "min")
#define CODE_UCUM_Bq                DSRBasicCodedEntry("Bq", "UCUM", "Bq")
#define CODE_UCUM_BqPerMol          DSRBasicCodedEntry("Bq/mol", "UCUM", "Bq/mol")
#define CODE_UCUM_mmolPerL          DSRBasicCodedEntry("mmol/l", "UCUM", "mmol/l")
#define CODE_UCUM_CountsPerSecond   DSRBasicCodedEntry("{counts}/s", "UCUM", "counts/s")


/*-------------------------------*
 *  deprecated code definitions  *
 *-------------------------------*/

// The following code definitions use code meanings that differ from the
// current edition of the DICOM standard.  They are only kept for reasons of
// backward compatibility and will be removed in a future version.

/// helper function for deprecated macro CODE_UCUM_Minus1To1
OFdeprecated_msg("use CODE_UCUM_RangeMinus1To1 instead")
inline DSRBasicCodedEntry CODE_UCUM_Minus1To1_deprecated() { return DSRBasicCodedEntry("{-1:1}", "UCUM", "{-1:1}"); }
/// helper function for deprecated macro CODE_UCUM_Millimeter
OFdeprecated_msg("use CODE_UCUM_mm instead")
inline DSRBasicCodedEntry CODE_UCUM_Millimeter_deprecated() { return DSRBasicCodedEntry("mm", "UCUM", "millimeter"); }
/// helper function for deprecated macro CODE_UCUM_Centimeter
OFdeprecated_msg("use CODE_UCUM_cm instead")
inline DSRBasicCodedEntry CODE_UCUM_Centimeter_deprecated() { return DSRBasicCodedEntry("cm", "UCUM", "centimeter"); }

#define CODE_UCUM_Minus1To1         CODE_UCUM_Minus1To1_deprecated()
#define CODE_UCUM_Millimeter        CODE_UCUM_Millimeter_deprecated()
#define CODE_UCUM_Centimeter        CODE_UCUM_Centimeter_deprecated()

#endif
