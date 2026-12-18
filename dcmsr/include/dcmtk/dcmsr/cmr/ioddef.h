/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for common status codes used in SR IOD classes
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_IODDEF_H
#define CMR_IODDEF_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofcond.h"

#include "dcmtk/dcmsr/cmr/define.h"


// include this file in doxygen documentation

/** @file ioddef.h
 *  @brief status codes for SR IOD classes
 */


/*------------------------*
 *  constant definitions  *
 *------------------------*/

/** @name specific error conditions for SR IOD classes in module dcmsr/cmr
 */
///@{

/// error: the document to be read is not of the expected type (IOD)
extern DCMTK_CMR_EXPORT const OFConditionConst SR_IOD_EC_WrongDocumentType;

///@}

#endif
