/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for common status codes used in SR IOD classes
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/ioddef.h"

#include "dcmtk/dcmdata/dcerror.h"


// conditions constants
// (the SR IOD classes belong to the module "dcmsr", where codes 500 and above are reserved for them)
makeOFConditionConst(SR_IOD_EC_WrongDocumentType, OFM_dcmsr, 500, OF_error, "Wrong Document Type");
