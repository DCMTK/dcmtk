/*
 *
 *  Copyright (C) 2019-2026, J. Riesmeier, Oldenburg, Germany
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
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for class DcmSequence and DcmPixelSequence
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofvector.h"

#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcsequen.h"
#include "dcmtk/dcmdata/dcpxitem.h"
#include "dcmtk/dcmdata/dcpixseq.h"
#include "dcmtk/dcmdata/dcdeftag.h"


#define NUMBER_OF_ITEMS 99999


OFTEST(dcmdata_sequenceInsert)
{
    DcmSequenceOfItems sequence(DCM_OtherPatientIDsSequence);
    /* add a large number of items to the sequence */
    unsigned long counter = 0;
    OFVector<DcmItem *> items(NUMBER_OF_ITEMS);
    for (unsigned long i = 0; i < NUMBER_OF_ITEMS; ++i)
    {
        items[i] = new DcmItem();
        if (sequence.insert(items[i]).good())
            ++counter;
    }
    /* check whether that worked (for-loop shouldn't take too long) */
    OFCHECK_EQUAL(counter, NUMBER_OF_ITEMS);
    /* access specific items (performance should be no issue) */
    OFCHECK(sequence.getItem(0) == items[0]);
    OFCHECK(sequence.getItem(2) == items[2]);
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS) == NULL);
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS - 1) == items[NUMBER_OF_ITEMS - 1]);
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS - 2) == items[NUMBER_OF_ITEMS - 2]);
    /* insert a single item before the current item */
    DcmItem *newItem = new DcmItem();
    OFCHECK(sequence.insertAtCurrentPos(newItem, OFTrue /*before*/).good());
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS - 2) == newItem);
    /* the items after the new item should have been shifted by one */
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS - 1) == items[NUMBER_OF_ITEMS - 2]);
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS) == items[NUMBER_OF_ITEMS - 1]);
    OFCHECK(sequence.getItem(NUMBER_OF_ITEMS + 1) == NULL);
}


OFTEST(dcmdata_pixelSequenceInsert)
{
    DcmPixelItem *pixelItem = NULL;
    DcmPixelSequence pixelSequence(DCM_PixelData);
    /* add a large number of items to the sequence */
    unsigned long counter = 0;
    for (unsigned long i = 0; i < NUMBER_OF_ITEMS; ++i)
    {
        if (pixelSequence.insert(new DcmPixelItem(DCM_PixelItemTag)).good())
            ++counter;
    }
    /* check whether that worked (for-loop shouldn't take too long) */
    OFCHECK_EQUAL(counter, NUMBER_OF_ITEMS);
    /* access specific items (performance should be no issue) */
    OFCHECK(pixelSequence.getItem(pixelItem, 0).good());
    OFCHECK(pixelSequence.getItem(pixelItem, 2).good());
    OFCHECK(pixelSequence.getItem(pixelItem, NUMBER_OF_ITEMS).bad());
    OFCHECK(pixelSequence.getItem(pixelItem, NUMBER_OF_ITEMS - 1).good());
    OFCHECK(pixelSequence.getItem(pixelItem, NUMBER_OF_ITEMS - 2).good());
}


OFTEST(dcmdata_findAndGetSequenceItem)
{
    DcmDataset dataset;
    DcmItem *item = NULL;
    /* first, create a dataset with a sequence and a pixel sequence */
    OFCHECK(dataset.insertSequenceItem(DCM_OtherPatientIDsSequence, new DcmItem()).good());
    OFCHECK(dataset.insertSequenceItem(DCM_PixelData, new DcmItem()).good());
    /* try to retrieve the item from the sequence elements */
    OFCHECK(dataset.findAndGetSequenceItem(DCM_OtherPatientIDsSequence, item).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_PixelData, item).good());
    /* the following should fail */
    OFCHECK(dataset.findAndGetSequenceItem(DCM_OtherPatientIDsSequence, item, 1).bad());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_PixelData, item, 1).bad());
    /* then, try to create the items by some other means */
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_OtherPatientIDsSequence, item, 1).good());
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_PixelData, item, 1).good());
    /* now, it should work */
    OFCHECK(dataset.findAndGetSequenceItem(DCM_OtherPatientIDsSequence, item, 1).good());
    OFCHECK(dataset.findAndGetSequenceItem(DCM_PixelData, item, 1).good());
}


OFTEST(dcmdata_accessSequenceWithUnexpectedVR)
{
    DcmDataset dataset;
    DcmSequenceOfItems *sequence = NULL;
    DcmItem *item = NULL;
    /* add an element that is not a sequence */
    OFCHECK(dataset.putAndInsertString(DCM_PatientID, "4711").good());
    /* and try to access it as if it were a sequence */
    OFCHECK(dataset.findAndGetSequence(DCM_PatientID, sequence) == EC_UnexpectedVR);
    OFCHECK(sequence == NULL);
    OFCHECK(dataset.findAndGetSequenceItem(DCM_PatientID, item) == EC_UnexpectedVR);
    OFCHECK(item == NULL);
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_PatientID, item) == EC_UnexpectedVR);
    OFCHECK(item == NULL);
    OFCHECK(dataset.findAndDeleteSequenceItem(DCM_PatientID, 0) == EC_UnexpectedVR);
    /* the new item is not inserted, so it has to be deleted */
    DcmItem *newItem = new DcmItem();
    OFCHECK(dataset.insertSequenceItem(DCM_PatientID, newItem) == EC_UnexpectedVR);
    delete newItem;
    /* the element is still unchanged */
    OFString value;
    OFCHECK(dataset.findAndGetOFString(DCM_PatientID, value).good());
    OFCHECK_EQUAL(value, "4711");
}
