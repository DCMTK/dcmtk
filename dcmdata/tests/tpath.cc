/*
 *
 *  Copyright (C) 2008-2026, OFFIS e.V.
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
 *  Author:  Michael Onken
 *
 *  Purpose: Test program for testing path features of DcmItem
 *           and DcmSequenceOfItem
 *
 */

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dctk.h"
#include "dcmtk/dcmdata/dcpath.h"
#include "dcmtk/dcmdata/dctest.h"    /* for DCMDATA_REQUIRE_DICTIONARY() */


static OFLogger tpathLogger = OFLog::getLogger("dcmtk.test.tpath");

#define CHECK_GOOD(check) OFCHECK((check).good())

#define RETURN_ERROR(msg) do { \
    OFOStringStream oss; \
    OFCondition cond; \
    oss << msg << OFStringStream_ends; \
    OFSTRINGSTREAM_GETSTR(oss, str) \
    cond = makeOFCondition(OFM_dcmdata, 1, OF_error, str); \
    OFSTRINGSTREAM_FREESTR(str) \
    return cond; \
} while (0)


static OFCondition testPathInsertionsWithoutWildcard(const OFString& path,
                                                     DcmDataset *dset,
                                                     const Uint16& expectedNumObjects,
                                                     const OFBool& expectFailed = OFFalse,
                                                     const OFBool& createIfNecessary = OFTrue)
{
  DcmPathProcessor proc;
  OFCondition result = proc.findOrCreatePath(dset, path, createIfNecessary);
  if (result.bad())
  {
    if (!expectFailed)
    {
      OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
      RETURN_ERROR("Path " << (createIfNecessary ? "insertion" : "lookup") << " failed: " << result.text());
    }
    return EC_Normal;
  }

  // get results
  OFList< DcmPath* > results;
  Uint32 numResults = proc.getResults(results);
  if (numResults != 1)
  {
    // non-wildcard insertion should ALWAYS only return one result
    OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
    RETURN_ERROR("Returned path list does contain more than one result but no wildcard was specified");
  }
  DcmPath* oneResult = * (results.begin());

  if (oneResult->size() != expectedNumObjects)
  {
    if (!expectFailed)
    {
      OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
      RETURN_ERROR("Returned object list does not contain " << expectedNumObjects << " but only " << oneResult->size() << "elements");
    }
  }
  else
  {
    OFListIterator(DcmPathNode*) it = oneResult->begin();
    for (Uint16 i=0; i < expectedNumObjects; i++)
    {
      if (*it == NULL)
      {
        OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
        RETURN_ERROR("Path insertion failed: One of the created objects is NULL");
      }
      it++;
    }
  }

  OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... OK");
  return EC_Normal;
}

static OFCondition testPathInsertionsWithWildcard(const OFString& path,
                                                  DcmDataset *dset,
                                                  const Uint16& expectedNumResults,
                                                  const OFBool& expectFailed = OFFalse,
                                                  const OFBool& createIfNecessary = OFTrue)
{
  DcmPathProcessor proc;
  OFCondition result = proc.findOrCreatePath(dset, path, createIfNecessary);
  if (result.bad())
  {
    if (!expectFailed)
    {
      OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
      RETURN_ERROR("Path " << (createIfNecessary ? "insertion" : "lookup") << " failed: " << result.text());
    }
    return EC_Normal;
  }

  // get results
  OFList< DcmPath* > results;
  Uint32 numResults = proc.getResults(results);
  if ( (numResults != expectedNumResults) && !expectFailed )
  {
    OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
    RETURN_ERROR("Expected " << expectedNumResults << " but " << numResults << " results were returned");
  }
  // check results
  OFListIterator(DcmPath*) oneResult = results.begin();
  while (oneResult != results.end())
  {
    if (*oneResult)
    {
      OFListIterator(DcmPathNode*) it = (*oneResult)->begin();
      while (it != (*oneResult)->end())
      {
        if (*it == NULL)
        {
          OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
          RETURN_ERROR("Path insertion failed: One of the result paths contains NULL");
        }
        it++;
      }
    }
    else
    {
      OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... FAILED!");
      RETURN_ERROR("Path insertion failed: One of the returned paths is NULL");
    }
    oneResult++;
  }
  OFLOG_DEBUG(tpathLogger, "Path: " << path << " ... OK");
  return EC_Normal;
}

/* check that DcmPath::parseItemNoFromPath() accepts item numbers in the full 32-bit
 * range as well as the wildcard, and rejects negative numbers and numbers that are
 * too large instead of mapping them to another item */
OFTEST(dcmdata_pathItemNo)
{
  Uint32 itemNo = 0;
  OFBool wasWildcard = OFTrue;
  OFString path = "[4294967295].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).good());
  OFCHECK_EQUAL(itemNo, OFnumeric_limits<Uint32>::max());
  OFCHECK(!wasWildcard);
  OFCHECK_EQUAL(path, "PatientName");
  path = "[0]";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).good());
  OFCHECK_EQUAL(itemNo, 0);
  OFCHECK(path.empty());
  path = "[*].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).good());
  OFCHECK(wasWildcard);
  OFCHECK_EQUAL(path, "PatientName");
  /* item numbers must not be truncated silently */
  path = "[4294967296].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).bad());
  path = "[99999999999999999999].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).bad());
  path = "[-1].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).bad());
  path = "[].PatientName";
  OFCHECK(DcmPath::parseItemNoFromPath(path, itemNo, wasWildcard).bad());
}

/* check that DcmPathProcessor decides by the element that is actually stored whether a
 * path can be continued into a sequence: an element that is a sequence according to the
 * data dictionary but is stored with another VR must not be treated as a sequence, and a
 * sequence that is unknown to the dictionary can be traversed */
OFTEST(dcmdata_pathSequenceType)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();

  DcmDataset dset;
  DcmPathProcessor proc;
  OFList<DcmPath*> results;
  /* Referenced Image Sequence stored as a Long String */
  DcmElement *elem = new DcmLongString(DcmTag(DCM_ReferencedImageSequence, EVR_LO));
  OFCHECK(elem->putString("not a sequence").good());
  OFCHECK(dset.insert(elem).good());
  OFCHECK(proc.findOrCreatePath(&dset, "ReferencedImageSequence[0].ReferencedSOPInstanceUID", OFFalse /*only find*/).bad());
  OFCHECK(proc.findOrCreatePath(&dset, "ReferencedImageSequence[0].ReferencedSOPInstanceUID", OFTrue /*create*/).bad());
  OFCHECK(proc.findOrCreatePath(&dset, "ReferencedImageSequence[0]", OFFalse /*only find*/).bad());
  /* the element is still stored as it was and can be addressed itself */
  OFCHECK_EQUAL(dset.card(), 1);
  OFCHECK(proc.findOrCreatePath(&dset, "ReferencedImageSequence", OFFalse /*only find*/).good());
  OFCHECK_EQUAL(proc.getResults(results), 1);
  if (!results.empty() && (results.front()->back() != NULL))
    OFCHECK(results.front()->back()->m_obj == elem);

  /* private sequence without an entry in the data dictionary */
  DcmSequenceOfItems *seq = new DcmSequenceOfItems(DcmTag(DcmTagKey(0x0029, 0x1010), EVR_SQ));
  DcmItem *item = new DcmItem();
  OFCHECK(item->putAndInsertString(DCM_PatientName, "Doe^John").good());
  OFCHECK(seq->insert(item).good());
  OFCHECK(dset.insert(seq).good());
  results.clear();
  OFCHECK(proc.findOrCreatePath(&dset, "(0029,1010)[0].PatientName", OFFalse /*only find*/).good());
  OFCHECK_EQUAL(proc.getResults(results), 1);
  if (!results.empty() && (results.front()->back() != NULL))
    OFCHECK(results.front()->back()->m_obj == item->getElement(0));
  OFCHECK(proc.findOrCreatePath(&dset, "(0029,1010)[1].PatientName", OFFalse /*only find*/).bad());
}

/* check that DcmPathProcessor::applyPathWithValue() and putElementValue() set a valid
 * value, and that the error for a value that cannot be set names the attribute, its
 * VR and the value, with a hint on the notation for an attribute that is not in the
 * data dictionary */
OFTEST(dcmdata_pathValueError)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();

  DcmDataset dset;
  DcmPathProcessor proc;
  Uint16 rows = 0;
  OFCHECK(proc.applyPathWithValue(&dset, "Rows=512").good());
  OFCHECK(dset.findAndGetUint16(DCM_Rows, rows).good());
  OFCHECK_EQUAL(rows, 512);

  /* a value that does not fit the VR */
  OFCondition cond = proc.applyPathWithValue(&dset, "Rows=abc");
  OFCHECK(cond.bad());
  OFString text = cond.text();
  OFCHECK(text.find("'abc'") != OFString_npos);
  OFCHECK(text.find("(0028,0010) Rows") != OFString_npos);
  OFCHECK(text.find("VR US") != OFString_npos);
  OFCHECK(text.find("hexadecimal") == OFString_npos);
  /* the same within a sequence item */
  cond = proc.applyPathWithValue(&dset, "(0008,1115)[0].Columns=-1");
  OFCHECK(cond.bad());
  text = cond.text();
  OFCHECK(text.find("'-1'") != OFString_npos);
  OFCHECK(text.find("(0028,0011) Columns") != OFString_npos);
  OFCHECK(text.find("VR US") != OFString_npos);

  /* an attribute that is not in the dictionary takes hexadecimal bytes only */
  const Uint8 *bytes = NULL;
  unsigned long count = 0;
  OFCHECK(proc.applyPathWithValue(&dset, "(0010,0100)=0a\\ff").good());
  OFCHECK(dset.findAndGetUint8Array(DcmTagKey(0x0010, 0x0100), bytes, &count).good());
  OFCHECK_EQUAL(count, 2);
  if ((bytes != NULL) && (count == 2))
  {
    OFCHECK_EQUAL(bytes[0], 0x0a);
    OFCHECK_EQUAL(bytes[1], 0xff);
  }
  cond = proc.applyPathWithValue(&dset, "(0010,0100)=x");
  OFCHECK(cond.bad());
  text = cond.text();
  OFCHECK(text.find("'x'") != OFString_npos);
  OFCHECK(text.find("(0010,0100)") != OFString_npos);
  OFCHECK(text.find("VR UN") != OFString_npos);
  OFCHECK(text.find("hexadecimal") != OFString_npos);

  /* a long value is shortened in the message */
  const OFString longValue(200, 'z');
  DcmElement *elem = NULL;
  OFCHECK(dset.findAndGetElement(DCM_Rows, elem).good());
  cond = DcmPathProcessor::putElementValue(elem, longValue);
  OFCHECK(cond.bad());
  text = cond.text();
  OFCHECK(text.find(OFString(64, 'z') + "...'") != OFString_npos);
  OFCHECK(text.find(OFString(65, 'z')) == OFString_npos);
  OFCHECK(DcmPathProcessor::putElementValue(elem, "7").good());
  OFCHECK(dset.findAndGetUint16(DCM_Rows, rows).good());
  OFCHECK_EQUAL(rows, 7);
  OFCHECK(DcmPathProcessor::putElementValue(NULL, "7").bad());
}

/* check that DcmPathProcessor::findItem() returns the item that a path leads to, for
 * tags as well as dictionary names, and that it fails for an item or sequence that
 * does not exist, for a path that does not end with an item, and for a wildcard */
OFTEST(dcmdata_pathFindItem)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();

  /* ReferencedSeriesSequence with one item that contains a ReferencedImageSequence with two items */
  DcmDataset dset;
  DcmItem *seriesItem = NULL;
  DcmItem *imageItem0 = NULL;
  DcmItem *imageItem1 = NULL;
  OFCHECK(dset.findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, seriesItem, 0).good());
  OFCHECK(seriesItem != NULL);
  if (seriesItem == NULL) return;
  OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedImageSequence, imageItem0, 0).good());
  OFCHECK(seriesItem->findOrCreateSequenceItem(DCM_ReferencedImageSequence, imageItem1, 1).good());
  OFCHECK(seriesItem->putAndInsertString(DCM_SeriesInstanceUID, "1.2.3").good());

  DcmItem *item = NULL;
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[0]", item).good());
  OFCHECK(item == seriesItem);
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[0].(0008,1140)[1]", item).good());
  OFCHECK(item == imageItem1);
  OFCHECK(DcmPathProcessor::findItem(&dset, "ReferencedSeriesSequence[0].ReferencedImageSequence[0]", item).good());
  OFCHECK(item == imageItem0);
  /* the search can also start in an item */
  OFCHECK(DcmPathProcessor::findItem(seriesItem, "ReferencedImageSequence[1]", item).good());
  OFCHECK(item == imageItem1);

  /* item or sequence does not exist */
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[1]", item) == EC_TagNotFound);
  OFCHECK(item == NULL);
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[0].(0008,1140)[2]", item) == EC_TagNotFound);
  OFCHECK(DcmPathProcessor::findItem(&dset, "ContentSequence[0]", item) == EC_TagNotFound);
  /* path does not end with an item */
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)", item).bad());
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[0].SeriesInstanceUID", item).bad());
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[0].SeriesInstanceUID[0]", item).bad());
  /* wildcards, invalid paths and parameters */
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[*]", item).bad());
  OFCHECK(DcmPathProcessor::findItem(&dset, "(0008,1115)[x]", item).bad());
  OFCHECK(DcmPathProcessor::findItem(&dset, "NoSuchName[0]", item).bad());
  OFCHECK(DcmPathProcessor::findItem(&dset, "", item).bad());
  OFCHECK(DcmPathProcessor::findItem(NULL, "(0008,1115)[0]", item).bad());
  OFCHECK(item == NULL);
  /* nothing has been created */
  OFCHECK_EQUAL(dset.card(), 1);
  OFCHECK_EQUAL(seriesItem->card(), 2);
}

OFTEST(dcmdata_pathAccess)
{
  /* check that the data dictionary is loaded (required by this test) */
  DCMDATA_REQUIRE_DICTIONARY();

  DcmFileFormat dcmff;
  DcmDataset *dset = dcmff.getDataset();
  OFString path;
  const OFString precalculatedDump =
    "# Dicom-Data-Set\n# Used TransferSyntax: Unknown Transfer Syntax\n(0040,a730) SQ (Sequence with explicit length #=6)      #   0, 1 ContentSequence\n"
    "  (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "  (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "  (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "  (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "  (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0040,a043) SQ (Sequence with explicit length #=1)      #   0, 1 ConceptNameCodeSequence\n"
    "          (fffe,e000) na (Item with explicit length #=2)          #   0, 1 Item\n            (0008,0100) SH (no value available)                     #   0, 0 CodeValue\n"
    "            (0008,0104) LO (no value available)                     #   0, 0 CodeMeaning\n          (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "        (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "(fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n";

  const OFString precalculatedDump2 =
    "# Dicom-Data-Set\n# Used TransferSyntax: Unknown Transfer Syntax\n(0010,0020) LO (no value available)                     #   0, 0 PatientID\n"
    "(0040,a730) SQ (Sequence with explicit length #=6)      #   0, 1 ContentSequence\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n  (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "    (0040,a730) SQ (Sequence with explicit length #=4)      #   0, 1 ContentSequence\n      (fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n"
    "        (0010,0020) LO (no value available)                     #   0, 0 PatientID\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=0)          #   0, 1 Item\n      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n"
    "      (fffe,e000) na (Item with explicit length #=2)          #   0, 1 Item\n        (0010,0010) PN (no value available)                     #   0, 0 PatientName\n"
    "        (0040,a043) SQ (Sequence with explicit length #=1)      #   0, 1 ConceptNameCodeSequence\n          (fffe,e000) na (Item with explicit length #=2)          #   0, 1 Item\n"
    "            (0008,0100) SH (no value available)                     #   0, 0 CodeValue\n            (0008,0104) LO (no value available)                     #   0, 0 CodeMeaning\n"
    "          (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n        (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "      (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n    (fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n"
    "  (fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n(fffe,e0dd) na (SequenceDelimitationItem for re-encod.) #   0, 0 SequenceDelimitationItem\n";

  const Uint32 precalculatedLength = 148;
  const Uint32 precalculatedLength2 = 464;

  /* ********************************************************************* */
  /* Test insertions using no wildcards                                    */
  /* ********************************************************************* */

  OFLOG_DEBUG(tpathLogger, "These insertions should work:\n"
                        << "=============================");
  path = "PatientID";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1));
  path = "ContentSequence";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1));
  path = "(0040,A730)";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1));
  path = "(0040,A730)[5]";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 2));
  path = "(0040,A730)[5].ContentSequence[3].ConceptNameCodeSequence[0].CodeValue";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 7));
  path = "ContentSequence[5].ContentSequence[3].ConceptNameCodeSequence[0].(0008,0104)";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 7));

  OFLOG_DEBUG(tpathLogger, "\nThese insertions should NOT work (wrong syntax):\n"
                          << "================================================");

  path = "ContentSequences";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFTrue));
  path = "(1234,ContentSequences";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFTrue));
  path = "(00X4,A730)";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFTrue));
  path = "(0040,A730)[-5]";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 2, OFTrue));
  path = "(0040,A730)[a].ContentSequence[3].ConceptNameCodeSequence[0].CodeValue";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 7, OFTrue));

  OFLOG_DEBUG(tpathLogger, "\nThese find routines should work:\n"
                          << "================================");

  path = "PatientID";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFFalse, OFFalse /* do not create */));
  path = "ContentSequence";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFFalse, OFFalse /* do not create */));
  path = "(0040,A730)";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFFalse, OFFalse /* do not create */));
  path = "(0040,A730)[5]";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 2, OFFalse, OFFalse /* do not create */));
  path = "(0040,A730)[5].ContentSequence[3].ConceptNameCodeSequence[0].CodeValue";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 7, OFFalse, OFFalse /* do not create */));
  path = "ContentSequence[5].ContentSequence[3].ConceptNameCodeSequence[0].(0008,0104)";
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 7, OFFalse, OFFalse /* do not create */));

  OFLOG_DEBUG(tpathLogger, "\nThese find routines should NOT work:\n"
                          << "====================================");

  path = "PatientName"; // was never inserted
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFTrue, OFFalse /* do not create */));
  path = "(0040,A730)[6]"; // we only have 6 items in there (not 7)
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 2, OFTrue, OFFalse /* do not create */));
  path = "ConceptNameCodeSequence"; // should not exist on main level
  CHECK_GOOD(testPathInsertionsWithoutWildcard(path, dset, 1, OFTrue, OFFalse /* do not create */));

  OFLOG_DEBUG(tpathLogger, "\nChecking dataset length:\n"
                          << "========================");
  Uint32 length = dset->calcElementLength(EXS_LittleEndianExplicit,EET_ExplicitLength);
  if (length == precalculatedLength)
  {
    OFLOG_DEBUG(tpathLogger, "Checking whether length of encoded dataset matches pre-calculated length ... OK");
  }
  else
  {
    OFLOG_DEBUG(tpathLogger, "Checking whether length of encoded dataset matches pre-calculated length ... FAILED!");
    OFLOG_DEBUG(tpathLogger, "Length is " << length << ", but should be " << precalculatedLength);
    OFLOG_DEBUG(tpathLogger, "Please check dump and adapt test in case of false alarm:" << OFendl);
    OFLOG_DEBUG(tpathLogger, "Dump of assembled test object:");
    OFLOG_DEBUG(tpathLogger, DcmObject::PrintHelper(*dset));
    OFLOG_DEBUG(tpathLogger, "Dump of pre-defined template:" << OFendl);
    OFLOG_DEBUG(tpathLogger, precalculatedDump);
    OFCHECK_FAIL("Wrong length");
  }

  /* ********************************************************************* */
  /* Test insertions using wildcards                                       */
  /* ********************************************************************* */

  OFLOG_DEBUG(tpathLogger, "\nThese wildcard insertions should work:\n"
                          << "======================================");
  path = "ContentSequence[*].ContentSequence[3].PatientName";
  CHECK_GOOD(testPathInsertionsWithWildcard(path, dset, 6, OFFalse /* should work*/, OFTrue /*do create*/));
  path = "ContentSequence[*].ContentSequence[0].PatientID";
  CHECK_GOOD(testPathInsertionsWithWildcard(path, dset, 6, OFFalse /* should work*/, OFTrue /*do create*/));

  OFLOG_DEBUG(tpathLogger, "\nTesting wildcard insertions should NOT work:\n"
                          << "============================================");
  path = "SourceImageSequence[*]";
  CHECK_GOOD(testPathInsertionsWithWildcard(path, dset, 0, OFTrue /* should fail*/, OFTrue /*do create*/));
  path = "ContentSequence[*].SourceImageSequence[*]";
  CHECK_GOOD(testPathInsertionsWithWildcard(path, dset, 0, OFTrue /* should fail*/, OFTrue /*do create*/));

  OFLOG_DEBUG(tpathLogger, "\nChecking dataset length:\n"
                          << "========================");
  length = dset->calcElementLength(EXS_LittleEndianExplicit,EET_ExplicitLength);
  if (length == precalculatedLength2)
  {
    OFLOG_DEBUG(tpathLogger, "Checking whether length of encoded dataset matches pre-calculated length ... OK");
  }
  else
  {
    OFLOG_DEBUG(tpathLogger, "Checking whether length of encoded dataset matches pre-calculated length ... FAILED!");
    OFLOG_DEBUG(tpathLogger, "Length is " << length << ", but should be " << precalculatedLength2);
    OFLOG_DEBUG(tpathLogger, "Please check dump and adapt test in case of false alarm:" << OFendl);
    OFLOG_DEBUG(tpathLogger, "Dump of assembled test object:");
    OFLOG_DEBUG(tpathLogger, DcmObject::PrintHelper(*dset));
    OFLOG_DEBUG(tpathLogger, "Dump of pre-defined template:" << OFendl);
    OFLOG_DEBUG(tpathLogger, precalculatedDump2);
    OFCHECK_FAIL("Wrong length");
  }
}
