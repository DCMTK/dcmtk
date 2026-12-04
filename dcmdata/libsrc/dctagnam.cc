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
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Implementation of the class DcmTagWithName
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/dcmdata/dctagnam.h"


DcmTagWithName::DcmTagWithName(const DcmTag &tag)
  : tagKey(tag.getTagKey()),
    tagName()
{
    /* a (temporary) copy of the tag is needed since DcmTag::getTagName() is not const */
    tagName = DcmTag(tag).getTagName();
}


DcmTagWithName::DcmTagWithName(const DcmTagKey &akey, const char *privCreator)
  : tagKey(akey),
    tagName(DcmTag(akey, privCreator).getTagName())
{
}


OFString DcmTagWithName::toString() const
{
    return tagName + " " + tagKey.toString();
}


STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const DcmTagWithName &obj)
{
    stream << obj.tagName << " " << obj.tagKey;
    return stream;
}


OFString &operator+=(OFString &str, const DcmTagWithName &obj)
{
    str += obj.tagName;
    str += ' ';
    str += obj.tagKey.toString();
    return str;
}
