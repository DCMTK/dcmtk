/*
 *
 *  Copyright (C) 2003-2026, OFFIS e.V.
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRIODConstraintChecker
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsriodcc.h"


DSRIODConstraintChecker::DSRIODConstraintChecker()
{
}


DSRIODConstraintChecker::~DSRIODConstraintChecker()
{
}


OFBool DSRIODConstraintChecker::isTemplateCheckedByIODClass() const
{
    /* by default, there is no dedicated IOD class */
    return OFFalse;
}


const char *DSRIODConstraintChecker::getIODClassName() const
{
    /* by default, there is no dedicated IOD class */
    return "";
}


OFCondition DSRIODConstraintChecker::checkRootConceptName(const DSRCodedEntryValue &conceptName) const
{
    /* the root concept name should never be empty */
    return conceptName.isEmpty() ? SR_EC_InvalidRootConceptName : EC_Normal;
}


// protected methods

OFBool DSRIODConstraintChecker::isExpectedConceptName(const DSRCodedEntryValue &conceptName,
                                                      const DSRBasicCodedEntry &expectedCode)
{
    OFString defaultVersion;
    /* use the default coding scheme version (if any) for the comparison */
    getDefaultCodingSchemeVersion(expectedCode.CodingSchemeDesignator, defaultVersion);
    return conceptName.isEqual(expectedCode, defaultVersion);
}
