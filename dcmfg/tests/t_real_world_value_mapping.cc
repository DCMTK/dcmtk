/*
 *
 *  Copyright (C) 2026, Open Connections GmbH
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
 *  Module:  dcmfg
 *
 *  Purpose: Tests for Real World Value Mapping FG class
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dctest.h"    /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmdata/dcvrus.h"
#include "dcmtk/dcmfg/fginterface.h"
#include "dcmtk/dcmfg/fgrealworldvaluemapping.h"
#include "dcmtk/ofstd/ofmem.h"
#include "dcmtk/ofstd/oftest.h"

// The getters for First and Last Value Mapped must return the values written
// by the corresponding setters, i.e. read (0040,9216)/(0040,9211) and
// (0040,9214)/(0040,9213), respectively.
OFTEST(dcmfg_real_world_value_mapping_first_last_value_mapped)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGRealWorldValueMapping::RWVMItem item;
    Sint32 intValue = 0;
    Float64 floatValue = 0.0;

    OFCHECK(item.setRealWorldValueFirstValueMappedUnsigned(10).good());
    OFCHECK(item.setRealWorldValueLastValueMappedUnsigned(4095).good());
    OFCHECK(item.getRealWorldValueFirstValueMapped(intValue).good());
    OFCHECK_EQUAL(intValue, 10);
    OFCHECK(item.getRealWorldValueLastValueMapped(intValue).good());
    OFCHECK_EQUAL(intValue, 4095);

    // Signed values must be stored with VR SS, not US
    OFCHECK(item.setRealWorldValueFirstValueMappedSigned(-5).good());
    OFCHECK(item.setRealWorldValueLastValueMappedSigned(100).good());
    OFCHECK(item.getRealWorldValueFirstValueMapped(intValue).good());
    OFCHECK_EQUAL(intValue, -5);
    OFCHECK(item.getRealWorldValueLastValueMapped(intValue).good());
    OFCHECK_EQUAL(intValue, 100);
    DcmElement* elem = NULL;
    OFCHECK(item.getData().findAndGetElement(DCM_RealWorldValueFirstValueMapped, elem).good());
    OFCHECK(elem != NULL && elem->getVR() == EVR_SS);

    // Element with VR "xs" from the dictionary, e.g. read from an implicit VR
    // file without Pixel Representation in the same item
    DcmUnsignedShort* us = new DcmUnsignedShort(DCM_RealWorldValueFirstValueMapped);
    OFCHECK(us->putUint16(7).good());
    OFCHECK(item.getData().insert(us, OFTrue /* replace old */).good());
    OFCHECK(item.getRealWorldValueFirstValueMapped(intValue).good());
    OFCHECK_EQUAL(intValue, 7);

    OFCHECK(item.setDoubleFloatRealWorldValueFirstValueMapped(-1.5).good());
    OFCHECK(item.setDoubleFloatRealWorldValueLastValueMapped(2.5).good());
    OFCHECK(item.getDoubleFloatRealWorldValueFirstValueMapped(floatValue).good());
    OFCHECK_EQUAL(floatValue, -1.5);
    OFCHECK(item.getDoubleFloatRealWorldValueLastValueMapped(floatValue).good());
    OFCHECK_EQUAL(floatValue, 2.5);
}


// Create a content item for the Quantity Definition Sequence with the given code
static ContentItemMacro* create_quantity(const OFString& code)
{
    ContentItemMacro* quantity = new ContentItemMacro();
    OFCHECK(quantity->setValueType(ContentItemMacro::VT_CODE).good());
    quantity->getEntireConceptNameCodeSequence().push_back(new CodeSequenceMacro("246205007", "SCT", "Quantity"));
    quantity->getEntireConceptCodeSequence().push_back(new CodeSequenceMacro(code, "99TEST", "Some quantity"));
    return quantity;
}


// Fill functional group with two items. The parameters are used in the last item only.
static void create_mapping(FGRealWorldValueMapping& fg,
                           const Sint16 firstValue = -5,
                           const OFString& unit = "mm2/s",
                           const OFString& quantity = "Q2")
{
    for (int n = 0; n < 2; n++)
    {
        const OFBool last = (n == 1);
        FGRealWorldValueMapping::RWVMItem* item = new FGRealWorldValueMapping::RWVMItem();
        OFCHECK(item->setRealWorldValueFirstValueMappedSigned(last ? firstValue : -5).good());
        OFCHECK(item->setRealWorldValueLastValueMappedSigned(100).good());
        OFCHECK(item->setRealWorldValueIntercept(0.0).good());
        OFCHECK(item->setRealWorldValueSlope(1.0).good());
        OFCHECK(item->setLUTExplanation("Explanation").good());
        OFCHECK(item->setLUTLabel("Label").good());
        OFCHECK(item->getMeasurementUnitsCode().set(last ? unit : "mm2/s", "UCUM", "Unit").good());
        item->getEntireQuantityDefinitionSequence().push_back(create_quantity("Q1"));
        item->getEntireQuantityDefinitionSequence().push_back(create_quantity(last ? quantity : "Q2"));
        fg.getRealWorldValueMapping().push_back(item);
    }
}


// Check that the VR of First and Last Value Mapped is derived from Pixel Representation
// in the main dataset if it is unknown, i.e. if the dataset was read from Implicit VR.
// The values were always interpreted as unsigned in this case.
OFTEST(dcmfg_real_world_value_mapping_implicit_vr)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    for (Uint16 pixRep = 0; pixRep <= 1; pixRep++)
    {
        DcmDataset dataset;
        DcmItem* fgItem = NULL;
        OFCHECK(dataset.putAndInsertUint16(DCM_PixelRepresentation, pixRep).good());
        OFCHECK(dataset.findOrCreateSequenceItem(DCM_SharedFunctionalGroupsSequence, fgItem).good());
        if (!fgItem)
            return;
        FGRealWorldValueMapping fg;
        create_mapping(fg);
        OFCHECK(fg.write(*fgItem).good());

        // Replace elements by those that are created when reading Implicit VR
        DcmItem* item = NULL;
        OFCHECK(fgItem->findAndGetSequenceItem(DCM_RealWorldValueMappingSequence, item).good());
        if (!item)
            return;
        DcmUnsignedShort* first = new DcmUnsignedShort(DCM_RealWorldValueFirstValueMapped);
        DcmUnsignedShort* last  = new DcmUnsignedShort(DCM_RealWorldValueLastValueMapped);
        OFCHECK_EQUAL(first->getVR(), EVR_xs);
        OFCHECK(first->putUint16(65531).good());
        OFCHECK(last->putUint16(65535).good());
        OFCHECK(item->insert(first, OFTrue /* replace old */).good());
        OFCHECK(item->insert(last, OFTrue /* replace old */).good());

        FGRealWorldValueMapping fgForRead;
        OFCHECK(fgForRead.read(*fgItem).good());
        OFCHECK_EQUAL(fgForRead.getRealWorldValueMapping().size(), 2u);
        if (fgForRead.getRealWorldValueMapping().empty())
            return;
        FGRealWorldValueMapping::RWVMItem* rwvm = fgForRead.getRealWorldValueMapping()[0];
        Sint32 value = 0;
        OFCHECK(rwvm->getRealWorldValueFirstValueMapped(value).good());
        OFCHECK_EQUAL(value, (pixRep == 0) ? 65531 : -5);
        OFCHECK(rwvm->getRealWorldValueLastValueMapped(value).good());
        OFCHECK_EQUAL(value, (pixRep == 0) ? 65535 : -1);

        // The VR must also be correct when writing the functional group again
        DcmItem dest;
        DcmElement* elem = NULL;
        OFCHECK(fgForRead.write(dest).good());
        OFCHECK(dest.findAndGetElement(DCM_RealWorldValueFirstValueMapped, elem, OFTrue /* searchIntoSub */).good());
        if (elem)
            OFCHECK_EQUAL(elem->getVR(), (pixRep == 0) ? EVR_US : EVR_SS);
    }
}


// Check that equal functional groups are considered equal, also if only one of them has
// already been written, and that a difference in any of the attributes is found. This
// includes the codes of the last item in the Quantity Definition Sequence. Also check
// that a shared functional group is only used for frames if it is really equal.
OFTEST(dcmfg_real_world_value_mapping_compare)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGRealWorldValueMapping fg, equal, otherValue, otherUnit, otherQuantity, empty;
    create_mapping(fg);
    create_mapping(equal);
    create_mapping(otherValue, -6);
    create_mapping(otherUnit, -5, "cm2/s");
    create_mapping(otherQuantity, -5, "mm2/s", "Q3");
    OFunique_ptr<FGBase> clone(fg.clone());

    OFCHECK_EQUAL(empty.compare(FGRealWorldValueMapping()), 0);
    OFCHECK_EQUAL(fg.compare(fg), 0);
    OFCHECK_EQUAL(fg.compare(equal), 0);
    OFCHECK_EQUAL(fg.compare(*clone), 0);
    OFCHECK(fg.compare(empty) != 0);
    OFCHECK(empty.compare(fg) != 0);
    OFCHECK(fg.compare(otherValue) != 0);
    OFCHECK(fg.compare(otherUnit) != 0);
    OFCHECK(fg.compare(otherQuantity) != 0);

    // The result must not depend on whether an object has already been written
    DcmItem dest;
    OFCHECK(fg.write(dest).good());
    OFCHECK_EQUAL(fg.compare(equal), 0);
    OFCHECK_EQUAL(equal.compare(fg), 0);
    OFCHECK(fg.compare(otherQuantity) != 0);

    // Frame 0 can use the shared functional group, frame 1 cannot
    FGInterface fgi;
    OFBool isPerFrame = OFTrue;
    OFCHECK(fgi.addShared(fg).good());
    OFCHECK(fgi.addPerFrame(0, equal).good());
    OFCHECK(fgi.get(0, DcmFGTypes::EFG_REALWORLDVALUEMAPPING, isPerFrame) != NULL);
    OFCHECK_EQUAL(isPerFrame, OFFalse);
    OFCHECK(fgi.addPerFrame(1, otherQuantity).good());
    FGBase* frame1 = fgi.get(1, DcmFGTypes::EFG_REALWORLDVALUEMAPPING, isPerFrame);
    OFCHECK_EQUAL(isPerFrame, OFTrue);
    OFCHECK(frame1 != NULL);
    if (frame1)
        OFCHECK_EQUAL(frame1->compare(otherQuantity), 0);
}
