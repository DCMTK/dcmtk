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
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for CT X-Ray Details FG and CT Additional X-Ray Source FG
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmfg/fgctadditionalxraysource.h"
#include "dcmtk/dcmfg/fgctxraydetails.h"
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */

// Check the values of a CT X-Ray Details item as set by the test below
static void check_xray_details_item(FGCTXRayDetails::FGCTXRayDetailsItem& item)
{
    OFString val;
    OFCHECK(item.getFilterType(val).good());
    OFCHECK_EQUAL(val, "WEDGE");
    OFCHECK(item.getFilterMaterial(val, -1 /* all components */).good());
    OFCHECK_EQUAL(val, "COPPER\\TIN");

    // Focal Spots is DS, Calcium Scoring Mass Factor Device is FL
    OFVector<Float64> values;
    OFCHECK(item.getFocalSpots(values).good());
    OFCHECK_EQUAL(values.size(), 2u);
    if (values.size() == 2u)
    {
        OFCHECK_EQUAL(values[0], 0.5);
        OFCHECK_EQUAL(values[1], 1.25);
    }
    values.clear();
    OFCHECK(item.getCalciumScoringMassFactorDevice(values).good());
    OFCHECK_EQUAL(values.size(), 3u);
    if (values.size() == 3u)
    {
        OFCHECK_EQUAL(values[0], 1.5);
        OFCHECK_EQUAL(values[1], 2.5);
        OFCHECK_EQUAL(values[2], 3.5);
    }

    OFVector<Uint16> indices;
    OFCHECK(item.getReferencedPathIndex(indices).good());
    OFCHECK_EQUAL(indices.size(), 1u);
    if (indices.size() == 1u)
        OFCHECK_EQUAL(indices[0], 4);
}

// Set the multi-valued attributes of a CT X-Ray Details item and check that the getters
// return the same values, both directly and after writing and reading the functional
// group. The getter for Filter Material returned Filter Type, and the getters that
// return a vector of Float64 always failed for attributes with a VR of DS or FL. Also
// check that a wrong number of values is rejected for an attribute with a VM of 3, and
// that setting fewer values than before does not leave any of the old values behind.
OFTEST(dcmfg_ct_xray_details)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGCTXRayDetails fg;
    FGCTXRayDetails::FGCTXRayDetailsItem* item = new FGCTXRayDetails::FGCTXRayDetailsItem;
    fg.getCTXRayDetailsItems().push_back(item);
    OFVector<Float64> spots;
    spots.push_back(0.5);
    spots.push_back(1.25);
    OFVector<Float32> factors;
    factors.push_back(1.5f);
    factors.push_back(2.5f);
    factors.push_back(3.5f);
    // These values must be replaced completely by the ones that are set below
    OFVector<Float64> old_spots(3, 9.0);
    OFVector<Uint16> old_indices(3, 9);
    OFCHECK(item->setFocalSpots(old_spots).good());
    OFCHECK(item->setReferencedPathIndex(old_indices).good());
    OFCHECK(item->setKVP(120.0).good());
    OFCHECK(item->setFilterType("WEDGE").good());
    OFCHECK(item->setFilterMaterial("COPPER\\TIN").good());
    OFCHECK(item->setFocalSpots(spots).good());
    OFCHECK(item->setReferencedPathIndex(OFVector<Uint16>(1, 4)).good());
    OFCHECK(item->setCalciumScoringMassFactorDevice(factors).good());
    // Calcium Scoring Mass Factor Device must have exactly three values, others are
    // rejected without changing the existing ones
    factors.pop_back();
    OFCHECK(item->setCalciumScoringMassFactorDevice(factors).bad());
    check_xray_details_item(*item);

    // Write functional group, and read it again
    DcmItem dest_item;
    OFCHECK(fg.write(dest_item).good());
    FGCTXRayDetails fg_for_read;
    OFCHECK(fg_for_read.read(dest_item).good());
    OFCHECK_EQUAL(fg_for_read.getCTXRayDetailsItems().size(), 1u);
    if (fg_for_read.getCTXRayDetailsItems().size() == 1u)
        check_xray_details_item(*fg_for_read.getCTXRayDetailsItems()[0]);
}

// Check that the string setters for Focal Spots and Filter Material of a CT Additional
// X-Ray Source item accept more than one value since both have a VM of 1-n, and that a
// value with an invalid VR is still rejected.
OFTEST(dcmfg_ct_additional_xray_source)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    FGCTAdditionalXRaySource::FGCTAdditionalXRaySourceItem item;
    OFString val;
    OFCHECK(item.setFocalSpots(OFString("0.5\\1.25")).good());
    OFCHECK(item.getFocalSpots(val, -1 /* all components */).good());
    OFCHECK_EQUAL(val, "0.5\\1.25");
    OFCHECK(item.setFilterMaterial("COPPER\\TIN").good());
    OFCHECK(item.getFilterMaterial(val, -1 /* all components */).good());
    OFCHECK_EQUAL(val, "COPPER\\TIN");
    OFCHECK(item.setFocalSpots(OFString("0.5\\abc")).bad());
    OFCHECK(item.setFilterMaterial("COPPER\\tin").bad());
}
