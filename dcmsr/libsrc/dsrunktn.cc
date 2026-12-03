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
 *    classes: DSRUnknownTreeNode
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrtypes.h"
#include "dcmtk/dcmsr/dsrunktn.h"


DSRUnknownTreeNode::DSRUnknownTreeNode(const E_RelationshipType relationshipType)
  : DSRDocumentTreeNode(relationshipType, VT_unknown)
{
}


DSRUnknownTreeNode::DSRUnknownTreeNode(const DSRUnknownTreeNode &node)
  : DSRDocumentTreeNode(node)
{
}


DSRUnknownTreeNode::~DSRUnknownTreeNode()
{
}


DSRUnknownTreeNode *DSRUnknownTreeNode::clone() const
{
    return new DSRUnknownTreeNode(*this);
}


OFBool DSRUnknownTreeNode::isValid() const
{
    return OFFalse;
}


OFBool DSRUnknownTreeNode::hasValidValue() const
{
    return OFFalse;
}


OFCondition DSRUnknownTreeNode::writeXML(STD_NAMESPACE ostream & /*stream*/,
                                         const size_t /*flags*/) const
{
    /* the value is unknown and cannot be written */
    return SR_EC_UnknownValueType;
}


OFCondition DSRUnknownTreeNode::writeContentItem(DcmItem & /*dataset*/) const
{
    /* the value is unknown and cannot be written */
    return SR_EC_UnknownValueType;
}
