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
 *    test program for the search in context group classes (DSRContextGroup and CIDxxx)
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/cmr/cid11.h"
#include "dcmtk/dcmsr/cmr/cid29.h"
#include "dcmtk/dcmsr/cmr/cid42.h"
#include "dcmtk/dcmsr/cmr/cid100.h"
#include "dcmtk/dcmsr/cmr/cid218.h"
#include "dcmtk/dcmsr/cmr/cid244.h"
#include "dcmtk/dcmsr/cmr/cid247.h"
#include "dcmtk/dcmsr/cmr/cid270.h"
#include "dcmtk/dcmsr/cmr/cid4020.h"
#include "dcmtk/dcmsr/cmr/cid4021.h"
#include "dcmtk/dcmsr/cmr/cid4031.h"
#include "dcmtk/dcmsr/cmr/cid5000.h"
#include "dcmtk/dcmsr/cmr/cid5001.h"
#include "dcmtk/dcmsr/cmr/cid6147.h"
#include "dcmtk/dcmsr/cmr/cid7010.h"
#include "dcmtk/dcmsr/cmr/cid7011.h"
#include "dcmtk/dcmsr/cmr/cid7012.h"
#include "dcmtk/dcmsr/cmr/cid7021.h"
#include "dcmtk/dcmsr/cmr/cid7181.h"
#include "dcmtk/dcmsr/cmr/cid7445.h"
#include "dcmtk/dcmsr/cmr/cid7452.h"
#include "dcmtk/dcmsr/cmr/cid7453.h"
#include "dcmtk/dcmsr/cmr/cid7464.h"
#include "dcmtk/dcmsr/cmr/cid7469.h"
#include "dcmtk/dcmsr/cmr/cid7551.h"
#include "dcmtk/dcmsr/cmr/cid10013.h"
#include "dcmtk/dcmsr/cmr/cid10033.h"


// check that all standard codes of the given context group class can be found
template<class T>
static void checkStandardCodes()
{
    T ctxGroup;
    /* the general information on the context group should be complete */
    OFCHECK(!ctxGroup.getIdentifier().empty());
    OFCHECK(!ctxGroup.getName().empty());
    OFCHECK(!ctxGroup.getKeyword().empty());
    const size_t count = OFstatic_cast(size_t, T::last) + 1;
    for (size_t i = 0; i < count; ++i)
    {
        const DSRCodedEntryValue standardCode = T::getCodedEntry(OFstatic_cast(typename T::EnumType, i));
        DSRCodedEntryValue codedEntry = standardCode;
        OFCHECK(standardCode.isValid());
        OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
        OFCHECK_EQUAL(codedEntry.getCodeMeaning(), standardCode.getCodeMeaning());
    }
}


// check that all keywords of the given context group class can be found
template<class T>
static void checkKeywords()
{
    const size_t count = OFstatic_cast(size_t, T::last) + 1;
    for (size_t i = 0; i < count; ++i)
    {
        const typename T::EnumType value = OFstatic_cast(typename T::EnumType, i);
        const OFString keyword = T::getKeyword(value);
        typename T::EnumType foundValue = T::last;
        OFCHECK(!keyword.empty());
        OFCHECK(T::findKeyword(keyword, foundValue).good());
        OFCHECK(foundValue == value);
    }
}


OFTEST(dcmsr_findCodedEntryWithDuplicates)
{
    CID11_AdministrationRoute ctxGroup;
    /* this context group contains the same code twice (with different code meanings) */
    DSRCodedEntryValue codedEntry("372464004", "SCT", "Intradermal route");
    OFCHECK(ctxGroup.hasCodedEntry(codedEntry));
    /* the search prefers the entry with the same code meaning */
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Intradermal route");
    OFCHECK(codedEntry.setCode("372464004", "SCT", "Intracutaneous route").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Intracutaneous route");
    /* or the first one if none matches */
    OFCHECK(codedEntry.setCode("372464004", "SCT", "Some other route").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Intracutaneous route");
    /* both entries can also be accessed by their enumerated value */
    OFCHECK_EQUAL(CID11_AdministrationRoute::getCodedEntry(CID11_AdministrationRoute::IntracutaneousRoute).getCodeMeaning(), "Intracutaneous route");
    OFCHECK_EQUAL(CID11_AdministrationRoute::getCodedEntry(CID11_AdministrationRoute::IntradermalRoute).getCodeMeaning(), "Intradermal route");
    OFCHECK(ctxGroup.selectValue(CID11_AdministrationRoute::IntradermalRoute).good());
    OFCHECK_EQUAL(ctxGroup.getSelectedValue().getCodeMeaning(), "Intradermal route");
    OFCHECK(ctxGroup.checkSelectedValue(OFTrue /*definedContextGroup*/).good());
}


OFTEST(dcmsr_findCodedEntryInCodingSchemes)
{
    CID218_QuantitativeImageFeature ctxGroup;
    /* this context group contains codes from different coding schemes, check all of them */
    size_t count = 0;
    DSRCodedEntryValue codedEntry = CID218_QuantitativeImageFeature::getCodedEntry(CID218_QuantitativeImageFeature::IntensityHistogramMean);
    while (!codedEntry.isEmpty())
    {
        const OFString codeMeaning = codedEntry.getCodeMeaning();
        OFCHECK(ctxGroup.hasCodedEntry(codedEntry));
        OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
        OFCHECK_EQUAL(codedEntry.getCodeMeaning(), codeMeaning);
        codedEntry = CID218_QuantitativeImageFeature::getCodedEntry(OFstatic_cast(CID218_QuantitativeImageFeature::EnumType, ++count));
    }
    OFCHECK_EQUAL(count, 337);
    /* a different code meaning is replaced by the one from the context group */
    OFCHECK(codedEntry.setCode("X6K6", "IBSI", "Some other meaning").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Intensity Histogram Mean");
    /* also for the last code of a coding scheme (in the sorted list) */
    OFCHECK(codedEntry.setCode("130923", "DCM", "Some other meaning").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Number of voxels");
    OFCHECK(codedEntry.setCode("83036002", "SCT", "Some other meaning").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Lactate");
    /* check for unknown codes */
    OFCHECK(!ctxGroup.hasCodedEntry(DSRBasicCodedEntry("X6K6", "99TEST", "Intensity Histogram Mean")));
    OFCHECK(!ctxGroup.hasCodedEntry(DSRBasicCodedEntry("0000", "IBSI", "Unknown code")));
    OFCHECK(!ctxGroup.hasCodedEntry(DSRBasicCodedEntry("ZZZZ", "IBSI", "Unknown code")));
    /* the coding scheme version has to be empty (since none is specified in the list) */
    OFCHECK(ctxGroup.hasCodedEntry(DSRCodedEntryValue("X6K6", "IBSI", "Intensity Histogram Mean")));
    OFCHECK(!ctxGroup.hasCodedEntry(DSRCodedEntryValue("X6K6", "IBSI", "1.0", "Intensity Histogram Mean")));
    /* except for the default coding scheme version (e.g. "01" for "DCM") */
    OFCHECK(ctxGroup.hasCodedEntry(DSRCodedEntryValue("130923", "DCM", "01", "Number of voxels")));
    OFCHECK(!ctxGroup.hasCodedEntry(DSRCodedEntryValue("130923", "DCM", "02", "Number of voxels")));
    OFCHECK(codedEntry.setCode("130923", "DCM", "01", "Number of voxels").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK(codedEntry.getCodingSchemeVersion().empty());
}


OFTEST(dcmsr_getCodedEntryWithLongCodeValue)
{
    CID7181_AbstractMultiDimensionalImageModelComponentUnit ctxGroup;
    /* check a code with a code value of more than 16 characters (long code value) */
    DSRCodedEntryValue codedEntry = CMR_CID7181::getCodedEntry(CMR_CID7181::ParticlesPer100gTissue);
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "{Particles}/(100)g{Tissue}");
    OFCHECK(codedEntry.getCodeValueType() == DSRTypes::CVT_Long);
    OFCHECK(codedEntry.isValid());
    /* also when looked up in the context group */
    OFCHECK(codedEntry.setCode("{Particles}/(100)g{Tissue}", "UCUM", "Some other meaning", DSRTypes::CVT_Long).good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK(codedEntry.getCodeValueType() == DSRTypes::CVT_Long);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Particles/100g tissue");
    /* and a code with a short code value */
    codedEntry = CMR_CID7181::getCodedEntry(CMR_CID7181::mm);
    OFCHECK(codedEntry.getCodeValueType() == DSRTypes::CVT_Short);
}


OFTEST(dcmsr_getCodedEntryOfLanguage)
{
    CID5000_Language ctxGroup;
    /* check that the shortest language code is used (two characters if available) */
    OFCHECK_EQUAL(CID5000_Language::getCodedEntry(CID5000_Language::English).getCodeValue(), "en");
    OFCHECK_EQUAL(CID5000_Language::getCodedEntry(CID5000_Language::French).getCodeValue(), "fr");
    OFCHECK_EQUAL(CID5000_Language::getCodedEntry(CID5000_Language::German).getCodeValue(), "de");
    /* and that all codes can be found in the context group */
    DSRCodedEntryValue codedEntry("de", "RFC5646", "German");
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK(codedEntry.setCode("de-AT", "RFC5646", "German (AT)").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK(codedEntry.setCode("en-US", "RFC5646", "English (US)").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) == SR_EC_CodedEntryInStandardContextGroup);
    /* the three-character code is not valid (since a two-character code exists) */
    OFCHECK(codedEntry.setCode("deu", "RFC5646", "German").good());
    OFCHECK(ctxGroup.lookupCodedEntry(codedEntry) != SR_EC_CodedEntryInStandardContextGroup);
}


OFTEST(dcmsr_findAllStandardCodesInContextGroups)
{
    /* each enumerated value has to be found by its coded entry (checks the sorted index) */
    checkStandardCodes<CID11_AdministrationRoute>();
    checkStandardCodes<CID29_AcquisitionModality>();
    checkStandardCodes<CID42_NumericValueQualifier>();
    checkStandardCodes<CID100_QuantitativeDiagnosticImagingProcedure>();
    checkStandardCodes<CID218_QuantitativeImageFeature>();
    checkStandardCodes<CID244_Laterality>();
    checkStandardCodes<CID247_LateralityLeftRightOnly>();
    checkStandardCodes<CID270_ObserverType>();
    checkStandardCodes<CID4020_PETRadionuclide>();
    checkStandardCodes<CID4021_PETRadiopharmaceutical>();
    checkStandardCodes<CID4031_CommonAnatomicRegion>();
    checkStandardCodes<CID5000_Language>();
    checkStandardCodes<CID5001_Country>();
    checkStandardCodes<CID6147_ResponseCriteria>();
    checkStandardCodes<CID7010_KeyObjectSelectionDocumentTitle>();
    checkStandardCodes<CID7011_RejectedForQualityReason>();
    checkStandardCodes<CID7012_BestInSet>();
    checkStandardCodes<CID7021_MeasurementReportDocumentTitle>();
    checkStandardCodes<CID7181_AbstractMultiDimensionalImageModelComponentUnit>();
    checkStandardCodes<CID7445_DeviceParticipatingRole>();
    checkStandardCodes<CID7452_OrganizationalRole>();
    checkStandardCodes<CID7453_PerformingRole>();
    checkStandardCodes<CID7464_GeneralRegionOfInterestMeasurementModifier>();
    checkStandardCodes<CID7469_GenericIntensityAndSizeMeasurement>();
    checkStandardCodes<CID7551_GenericPurposeOfReferenceToImagesAndCoordinatesInMeasurement>();
    checkStandardCodes<CID10013_CTAcquisitionType>();
    checkStandardCodes<CID10033_CTReconstructionAlgorithm>();
    /* check the general information of some particular context groups */
    CID7010_KeyObjectSelectionDocumentTitle ctxGroup;
    OFCHECK_EQUAL(ctxGroup.getIdentifier(), "7010");
    OFCHECK_EQUAL(ctxGroup.getName(), "Key Object Selection Document Title");
    OFCHECK_EQUAL(ctxGroup.getKeyword(), "KeyObjectSelectionDocumentTitle");
    OFCHECK_EQUAL(CID5000_Language().getName(), "Language");
}


OFTEST(dcmsr_findKeywordsInContextGroups)
{
    /* each enumerated value has to be found by its keyword */
    checkKeywords<CID7010_KeyObjectSelectionDocumentTitle>();
    checkKeywords<CID7011_RejectedForQualityReason>();
    checkKeywords<CID7012_BestInSet>();
    /* check some particular keywords */
    CID7010_KeyObjectSelectionDocumentTitle::EnumType value = CID7010_KeyObjectSelectionDocumentTitle::last;
    OFCHECK_EQUAL(OFString(CID7010_KeyObjectSelectionDocumentTitle::getKeyword(CID7010_KeyObjectSelectionDocumentTitle::OfInterest)), "OfInterest");
    OFCHECK(CID7010_KeyObjectSelectionDocumentTitle::findKeyword("OfInterest", value).good());
    OFCHECK(value == CID7010_KeyObjectSelectionDocumentTitle::OfInterest);
    /* the search is case-sensitive, and the value is not changed if not found */
    OFCHECK(CID7010_KeyObjectSelectionDocumentTitle::findKeyword("ofinterest", value) == SR_EC_KeywordNotInContextGroup);
    OFCHECK(CID7010_KeyObjectSelectionDocumentTitle::findKeyword("", value) == SR_EC_KeywordNotInContextGroup);
    OFCHECK(CID7010_KeyObjectSelectionDocumentTitle::findKeyword("AAA", value) == SR_EC_KeywordNotInContextGroup);
    OFCHECK(CID7010_KeyObjectSelectionDocumentTitle::findKeyword("zzz", value) == SR_EC_KeywordNotInContextGroup);
    OFCHECK(value == CID7010_KeyObjectSelectionDocumentTitle::OfInterest);
    /* an invalid enumerated value results in an empty keyword (the value used here is still within the range of the type) */
    OFCHECK_EQUAL(OFString(CID7010_KeyObjectSelectionDocumentTitle::getKeyword(OFstatic_cast(CID7010_KeyObjectSelectionDocumentTitle::EnumType, CID7010_KeyObjectSelectionDocumentTitle::last + 1))), "");
    /* the keyword of the context group itself is still available */
    OFCHECK_EQUAL(CID7010_KeyObjectSelectionDocumentTitle().getKeyword(), "KeyObjectSelectionDocumentTitle");
}
