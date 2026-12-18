/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation are maintained by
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
 *    classes: DSRBaseIOD
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrbiod.h"


DSRBaseIOD::DSRBaseIOD(const E_DocumentType documentType)
  : DSRDocument(documentType)
{
}


DSRBaseIOD::~DSRBaseIOD()
{
}


OFBool DSRBaseIOD::isValid()
{
    /* update the document tree first, the document is invalid if this fails */
    return updateDocumentTree().good() && DSRDocument::isValid();
}


const DSRDocumentTree &DSRBaseIOD::getDocumentTree()
{
    /* update the document tree first (errors are reported by the derived class) */
    updateDocumentTree();
    return DSRDocument::getTree();
}


const DSRDocument &DSRBaseIOD::getDocument()
{
    /* update the document tree first (errors are reported by the derived class) */
    updateDocumentTree();
    return *this;
}


OFCondition DSRBaseIOD::getSpecificCharacterSet(OFString &value,
                                                const signed long pos) const
{
    return DSRDocument::getSpecificCharacterSet(value, pos);
}


OFCondition DSRBaseIOD::checkEvidence(OFList<DSRCompositeReferenceValue> *missingObjects,
                                      OFList<DSRCompositeReferenceValue> *superfluousObjects)
{
    /* update the document tree first */
    OFCondition result = updateDocumentTree();
    if (result.good())
        result = DSRDocument::checkEvidence(missingObjects, superfluousObjects);
    return result;
}


// protected methods

OFCondition DSRBaseIOD::updateDocumentTree()
{
    /* nothing to do in this base class */
    return EC_Normal;
}
