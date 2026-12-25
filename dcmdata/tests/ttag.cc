/*
 *
 *  Copyright (C) 2023-2026, OFFIS e.V.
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
 *  Purpose: test program for class DcmTag and DcmTagKey
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcelem.h"
#include "dcmtk/dcmdata/dctag.h"
#include "dcmtk/dcmdata/dctagnam.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/ofstd/ofstream.h"


static OFString printTagWithName(const DcmTag &tag)
{
  OFOStringStream stream;
  stream << DcmTagWithName(tag) << OFStringStream_ends;
  OFSTRINGSTREAM_GETOFSTRING(stream, result)
  return result;
}


OFTEST(dcmdata_compareTag)
{
  const DcmTag tag1(0x0011, 0x1000, "Private Creator");
  const DcmTag tag2(0x0011, 0x1000, "Other Private Creator");
  const DcmTag tag3(0x0011, 0x1000);
  const DcmTag tag4(0x0011, 0x1000);
  const DcmTag tag5(0x0011, 0x1001, "Private Creator");
  /* compare the tags */
  OFCHECK(tag1 == tag1);
  OFCHECK(tag1 != tag2);
  OFCHECK(!(tag1 == tag2));
  OFCHECK(tag1 != tag3);
  OFCHECK(!(tag1 == tag3));
  OFCHECK(tag2 != tag3);
  OFCHECK(!(tag2 == tag3));
  OFCHECK(tag3 == tag4);
  OFCHECK(tag1 != tag5);
  OFCHECK(!(tag1 == tag5));
}


OFTEST(dcmdata_compareTagKey)
{
  const DcmTag tag1(0x0011, 0x1000, "Private Creator");
  const DcmTag tag2(0x0011, 0x1000, "Other Private Creator");
  const DcmTagKey tag3(0x0011, 0x1000);
  const DcmTagKey tag4(0x0011, 0x1000);
  const DcmTagKey tag5(0x0011, 0x1001);
  /* compare the tags */
  OFCHECK(tag1 == tag2.getTagKey());
  OFCHECK(tag1 == tag3);
  OFCHECK(tag2 == tag3);
  OFCHECK(tag3 == tag4);
  OFCHECK(tag1 != tag5);
  OFCHECK(!(tag1 == tag5));
  OFCHECK(tag2 != tag5);
  OFCHECK(!(tag2 == tag5));
  OFCHECK(tag4 != tag5);
  OFCHECK(!(tag4 == tag5));
}


/* check that DcmTagKey::fromString() accepts tag keys with and without parentheses,
 * reports the end of the tag key and rejects malformed tag keys as well as group or
 * element numbers that do not fit into 16 bits (without modifying the tag key) */
OFTEST(dcmdata_tagKeyFromString)
{
  DcmTagKey key;
  const char *end = NULL;
  OFCHECK(key.fromString("0010,0020"));
  OFCHECK_EQUAL(key, DCM_PatientID);
  OFCHECK(key.fromString("(0008,0018)"));
  OFCHECK_EQUAL(key, DCM_SOPInstanceUID);
  OFCHECK(key.fromString(DCM_PatientName.toString().c_str()));
  OFCHECK_EQUAL(key, DCM_PatientName);
  OFCHECK(key.fromString("FFFF,ffff"));
  OFCHECK_EQUAL(key, DcmTagKey(0xffff, 0xffff));
  /* whitespace in front of the numbers and of the parentheses */
  OFCHECK(key.fromString(" ( 0010, 0020 )"));
  OFCHECK_EQUAL(key, DCM_PatientID);
  /* characters following the tag key */
  OFCHECK(key.fromString("0010,0010=Doe^John", &end));
  OFCHECK_EQUAL(key, DCM_PatientName);
  OFCHECK_EQUAL(OFString(end), "=Doe^John");
  OFCHECK(key.fromString("(0010,0020)[0]", &end));
  OFCHECK_EQUAL(key, DCM_PatientID);
  OFCHECK_EQUAL(OFString(end), "[0]");
  /* invalid tag keys, both the tag key and the end pointer are not modified */
  end = NULL;
  OFCHECK(!key.fromString(NULL));
  OFCHECK(!key.fromString(""));
  OFCHECK(!key.fromString("PatientName"));
  OFCHECK(!key.fromString("0010"));
  OFCHECK(!key.fromString("0010,"));
  OFCHECK(!key.fromString("0010 ,0010"));
  OFCHECK(!key.fromString("(0010,0010", &end));
  /* group or element numbers must not be truncated silently */
  OFCHECK(!key.fromString("10010,0010"));
  OFCHECK(!key.fromString("0010,10010"));
  OFCHECK(!key.fromString("(100000010,0010)"));
  OFCHECK(!key.fromString("0010,-1", &end));
  OFCHECK_EQUAL(key, DCM_PatientID);
  OFCHECK(end == NULL);
}


/* check that DcmTag::findTagFromName() accepts a numeric tag of the form "gggg,eeee"
 * and does not truncate group or element numbers above 0xffff to another valid tag */
OFTEST(dcmdata_findTagFromName)
{
  DcmTag tag;
  OFCHECK(DcmTag::findTagFromName("0010,0020", tag).good());
  OFCHECK_EQUAL(tag, DCM_PatientID);
  OFCHECK(DcmTag::findTagFromName("0029,1010", tag).good());
  OFCHECK_EQUAL(tag, DcmTagKey(0x0029, 0x1010));
  OFCHECK(DcmTag::findTagFromName("10010,0020", tag).bad());
  OFCHECK(DcmTag::findTagFromName("0010,10020", tag).bad());
}


OFTEST(dcmdata_hasDictionaryVR)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();
  /* public tag with a single VR */
  OFCHECK(DcmTag(DCM_PatientID).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_PatientID, EVR_LO).hasDictionaryVR());
  OFCHECK(!DcmTag(DCM_PatientID, EVR_SH).hasDictionaryVR());
  OFCHECK(!DcmTag(DCM_PatientID, EVR_UN).hasDictionaryVR());
  /* public tags with multiple VRs */
  OFCHECK(DcmTag(DCM_SmallestImagePixelValue, EVR_US).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_SmallestImagePixelValue, EVR_SS).hasDictionaryVR());
  OFCHECK(!DcmTag(DCM_SmallestImagePixelValue, EVR_UL).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_LUTData, EVR_US).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_LUTData, EVR_OW).hasDictionaryVR());
  OFCHECK(!DcmTag(DCM_LUTData, EVR_OB).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_PixelData, EVR_OB).hasDictionaryVR());
  OFCHECK(DcmTag(DCM_PixelData, EVR_OW).hasDictionaryVR());
  OFCHECK(!DcmTag(DCM_PixelData, EVR_UN).hasDictionaryVR());
  /* unknown private tag */
  OFCHECK(!DcmTag(0x0011, 0x1000, "Private Creator").hasDictionaryVR());
  OFCHECK(!DcmTag(DcmTagKey(0x0011, 0x1000), EVR_LO).hasDictionaryVR());
  /* elements from a dataset, the VR of the element is checked */
  DcmDataset dataset;
  DcmElement *element = NULL;
  OFCHECK(dataset.putAndInsertString(DCM_PatientID, "4711").good());
  OFCHECK(dataset.findAndGetElement(DCM_PatientID, element).good());
  if (element != NULL)
    OFCHECK(element->getTag().hasDictionaryVR());
  OFCHECK(dataset.putAndInsertString(DcmTag(DCM_PatientID, EVR_SH), "4711").good());
  OFCHECK(dataset.findAndGetElement(DCM_PatientID, element).good());
  if (element != NULL)
    OFCHECK(!element->getTag().hasDictionaryVR());
}


OFTEST(dcmdata_printTagWithName)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();
  /* public tag, passed as a tag key */
  OFCHECK_EQUAL(printTagWithName(DCM_PatientName), "PatientName (0010,0010)");
  /* public tag, passed as a const tag (with cached attribute name) */
  DcmTag tag(DCM_CodingSchemeResponsibleOrganization);
  OFCHECK_EQUAL(OFString(tag.getTagName()), "CodingSchemeResponsibleOrganization");
  const DcmTag &constTag = tag;
  OFCHECK_EQUAL(printTagWithName(constTag), "CodingSchemeResponsibleOrganization (0008,0116)");
  /* unknown private tag (passed as a tag and as a tag key with private creator) */
  OFCHECK_EQUAL(printTagWithName(DcmTag(0x0011, 0x1000, "Private Creator")), DcmTag_ERROR_TagName " (0011,1000)");
  OFCHECK_EQUAL(DcmTagWithName(DcmTagKey(0x0011, 0x1000), "Private Creator").toString(), DcmTag_ERROR_TagName " (0011,1000)");
  /* the helper class can also be used directly, e.g. in log messages */
  OFOStringStream stream;
  stream << "Using " << DcmTagWithName(DCM_ResponsibleOrganization) << " as "
    << DcmTagWithName(DCM_CodingSchemeResponsibleOrganization) << OFStringStream_ends;
  OFSTRINGSTREAM_GETOFSTRING(stream, result)
  OFCHECK_EQUAL(result, "Using ResponsibleOrganization (0010,2299) as CodingSchemeResponsibleOrganization (0008,0116)");
  /* or as a string (without a stream) */
  OFCHECK_EQUAL(DcmTagWithName(DCM_PatientName).toString(), "PatientName (0010,0010)");
  /* or appended to a string */
  OFString message = "Missing ";
  message += DcmTagWithName(DCM_PatientName);
  OFCHECK_EQUAL(message, "Missing PatientName (0010,0010)");
  /* the same object can be used more than once (attribute name is only looked up once) */
  const DcmTagWithName tagWithName(DCM_PatientID);
  OFCHECK_EQUAL(tagWithName.toString(), "PatientID (0010,0020)");
  OFCHECK_EQUAL(tagWithName.toString(), "PatientID (0010,0020)");
  /* and both parts are also available separately */
  OFCHECK_EQUAL(tagWithName.getTagName(), "PatientID");
  OFCHECK(tagWithName.getTagKey() == DCM_PatientID);
}
