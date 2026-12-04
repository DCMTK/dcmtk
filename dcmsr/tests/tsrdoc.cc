/*
 *
 *  Copyright (C) 2014-2026, J. Riesmeier, Oldenburg, Germany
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
 *    test program for class DSRDocument
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsriodcc.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdict.h"


OFTEST(dcmsr_setAndGetPatientData)
{
    DSRDocument doc;
    OFString value;
    /* check whether the values are set correctly */
    OFCHECK(doc.setPatientName("Dow^John").good());
    OFCHECK(doc.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Dow^John");
    OFCHECK(doc.setPatientBirthDate("19600707").good());
    OFCHECK(doc.getPatientBirthDate(value).good());
    OFCHECK_EQUAL(value, "19600707");
    OFCHECK(doc.setPatientID("0815").good());
    OFCHECK(doc.getPatientID(value).good());
    OFCHECK_EQUAL(value, "0815");
    OFCHECK(doc.setIssuerOfPatientID("The Assigning Authority").good());
    OFCHECK(doc.getIssuerOfPatientID(value).good());
    OFCHECK_EQUAL(value, "The Assigning Authority");
    OFCHECK(doc.setPatientSex("M").good());
    OFCHECK(doc.getPatientSex(value).good());
    OFCHECK_EQUAL(value, "M");
    /* also check some recently introduced attributes */
    OFCHECK(doc.setPatientAge("042Y").good());
    OFCHECK(doc.getPatientAge(value).good());
    OFCHECK_EQUAL(value, "042Y");
    OFCHECK(doc.setPatientSize("1.88").good());
    OFCHECK(doc.getPatientSize(value).good());
    OFCHECK_EQUAL(value, "1.88");
    OFCHECK(doc.setPatientWeight("80").good());
    OFCHECK(doc.getPatientWeight(value).good());
    OFCHECK_EQUAL(value, "80");
}


OFTEST(dcmsr_setSpecificCharacterSet)
{
    /* first, create an SR document and set the character set */
    DSRDocument doc;
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
    OFCHECK(doc.setSpecificCharacterSet("ISO_IR 100").good());
    /* then pass a value with special or invalid characters to a setXXX() method */
    OFCHECK(doc.setPatientName("Riesmeier^J\366rg", OFTrue /*check*/).good());
    OFCHECK(doc.setPatientName("^^^^^^", OFTrue /*check*/).bad());
    OFCHECK(doc.setPatientName("^^^^^^", OFFalse /*check*/).good());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFTrue /*check*/).bad());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFFalse /*check*/).good());
    /* disable VR checker by setting and invalid character set and try again */
    OFCHECK(doc.setSpecificCharacterSet("UNKNOWN").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_invalid);
    OFCHECK(doc.setPatientName("^^^^^^", OFTrue /*check*/).good());
    OFCHECK(doc.setStudyDescription("not allowed: \n\010\r\014", OFTrue /*check*/).good());
    /* set default character repertoire (ASCII) and try again */
    OFCHECK(doc.setSpecificCharacterSet("").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
    OFCHECK(doc.setPatientName("Riesmeier^J\366rg", OFTrue /*check*/).bad());
    OFCHECK(doc.setSpecificCharacterSet("ISO_IR 6").good());
    OFCHECK_EQUAL(doc.getSpecificCharacterSetType(), DSRTypes::CS_ASCII);
}


OFTEST(dcmsr_changeDocumentType_1)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* try to change the type an the empty document */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).good());
    /* then, add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    /* and, try to change the document type again */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).good());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_ComprehensiveSR).good());
}


OFTEST(dcmsr_changeDocumentType_2)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then, add some content items (incl. by-reference relationship) */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    const DSRTypes::NodeID refTarget = tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Num, DSRTypes::AM_belowCurrent);
    OFCHECK(refTarget > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    const DSRTypes::NodeID refSource = tree.addByReferenceRelationship(DSRTypes::RT_inferredFrom, refTarget);
    OFCHECK(refSource > 0);
    OFCHECK(tree.gotoRoot());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    /* and, try to change the document type */
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_BasicTextSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_EnhancedSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_XRayRadiationDoseSR).bad());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_Comprehensive3DSR).good());
    OFCHECK(doc.changeDocumentType(DSRTypes::DT_ComprehensiveSR).good());
}


OFTEST(dcmsr_setDocumentTree)
{
    /* first, create an SR document to get an empty SR tree */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    DSRDocumentTree &tree = doc.getTree();
    /* then add some content items */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRTypes::AM_afterCurrent));
    OFCHECK(tree.getCurrentContentItem().setConceptName(DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasProperties, DSRTypes::VT_Code, DSRTypes::AM_belowCurrent));
    OFCHECK(tree.addContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Code, DSRTypes::AM_afterCurrent));
    OFCHECK_EQUAL(tree.countNodes(), 5);
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_ComprehensiveSR);
    /* create another SR tree (with less content items) */
    DSRDocumentTree newTree(DSRTypes::DT_EnhancedSR);
    OFCHECK(newTree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container, DSRCodedEntryValue("121111", "DCM", "Summary")).good());
    OFCHECK(newTree.addChildContentItem(DSRTypes::RT_contains, DSRTypes::VT_Num, DSRCodedEntryValue("121206", "DCM", "Distance")).good());
    OFCHECK(newTree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRCodedEntryValue("1234", "99_PRV", "NOS")).good());
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    OFCHECK_EQUAL(newTree.getDocumentType(), DSRTypes::DT_EnhancedSR);
    /* and, replace the SR tree of the SR document */
    OFCHECK(doc.setTree(newTree).good());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 3);
    OFCHECK_EQUAL(newTree.countNodes(), 3);
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);
}


OFTEST(dcmsr_readCodingSchemeIdentificationWithWrongTag)
{
    /* make sure data dictionary is loaded */
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFCHECK_FAIL("no data dictionary loaded, check environment variable: " DCM_DICT_ENVIRONMENT_VARIABLE);
        return;
    }

    /* first, create a coding scheme identification and write it to a dataset */
    DSRCodingSchemeIdentificationList codingSchemes;
    OFCHECK(codingSchemes.addItem("99_PRV").good());
    OFCHECK(codingSchemes.setCodingSchemeName("Private Coding Scheme").good());
    OFCHECK(codingSchemes.setCodingSchemeResponsibleOrganization("OFFIS e.V.").good());
    DcmDataset dataset;
    OFCHECK(codingSchemes.write(dataset).good());
    /* then, replace the attribute by the one that older DCMTK versions erroneously used */
    DcmItem *ditem = NULL;
    OFCHECK(dataset.findAndGetSequenceItem(DCM_CodingSchemeIdentificationSequence, ditem, 0 /*first item*/).good());
    if (ditem != NULL)
    {
        OFCHECK(ditem->findAndDeleteElement(DCM_CodingSchemeResponsibleOrganization).good());
        OFCHECK(ditem->putAndInsertString(DCM_ResponsibleOrganization, "OFFIS e.V.").good());
        /* the value should be read anyway */
        DSRCodingSchemeIdentificationList newCodingSchemes;
        OFString value;
        OFCHECK(newCodingSchemes.read(dataset, 0 /*flags*/).good());
        OFCHECK(newCodingSchemes.gotoItem("99_PRV").good());
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeName(value), "Private Coding Scheme");
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeResponsibleOrganization(value), "OFFIS e.V.");
        /* but the correct attribute takes precedence */
        OFCHECK(ditem->putAndInsertString(DCM_CodingSchemeResponsibleOrganization, "DCMTK").good());
        OFCHECK(newCodingSchemes.read(dataset, 0 /*flags*/).good());
        OFCHECK(newCodingSchemes.gotoItem("99_PRV").good());
        OFCHECK_EQUAL(newCodingSchemes.getCodingSchemeResponsibleOrganization(value), "DCMTK");
        /* and, the value is written to the correct attribute */
        DcmDataset newDataset;
        OFCHECK(newCodingSchemes.write(newDataset).good());
        OFCHECK(newDataset.findAndGetOFString(DCM_CodingSchemeResponsibleOrganization, value, 0 /*pos*/, OFTrue /*searchIntoSub*/).good());
        OFCHECK_EQUAL(value, "DCMTK");
        OFCHECK(newDataset.findAndGetOFString(DCM_ResponsibleOrganization, value, 0 /*pos*/, OFTrue /*searchIntoSub*/).bad());
    } else
        OFCHECK_FAIL("could not find first item of CodingSchemeIdentificationSequence in dataset");
}


OFTEST(dcmsr_getRootTemplateIdentification)
{
    /* check all document types for which a constraint checker exists */
    for (int i = OFstatic_cast(int, DSRTypes::DT_BasicTextSR); i <= OFstatic_cast(int, DSRTypes::DT_last); i++)
    {
        DSRIODConstraintChecker *checker = DSRTypes::createIODConstraintChecker(OFstatic_cast(DSRTypes::E_DocumentType, i));
        if (checker != NULL)
        {
            OFString templateIdentifier;
            OFString mappingResource;
            const OFCondition status = checker->getRootTemplateIdentification(templateIdentifier, mappingResource);
            OFCHECK(status.good());
            /* template identifier and mapping resource are either both empty or both non-empty */
            if (status == SR_EC_NoRootTemplate)
            {
                OFCHECK(templateIdentifier.empty());
                OFCHECK(mappingResource.empty());
            } else {
                OFCHECK(status == EC_Normal);
                OFCHECK(!templateIdentifier.empty());
                OFCHECK(!mappingResource.empty());
            }
            delete checker;
        }
    }
    /* check two particular document types */
    OFString templateIdentifier;
    OFString mappingResource;
    DSRIODConstraintChecker *checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_ComprehensiveSR);
    if (checker != NULL)
        OFCHECK(checker->getRootTemplateIdentification(templateIdentifier, mappingResource) == SR_EC_NoRootTemplate);
    else
        OFCHECK_FAIL("could not create constraint checker for Comprehensive SR");
    delete checker;
    checker = DSRTypes::createIODConstraintChecker(DSRTypes::DT_KeyObjectSelectionDocument);
    if (checker != NULL)
    {
        OFCHECK(checker->getRootTemplateIdentification(templateIdentifier, mappingResource) == EC_Normal);
        OFCHECK_EQUAL(templateIdentifier, "2010");
        OFCHECK_EQUAL(mappingResource, "DCMR");
    } else
        OFCHECK_FAIL("could not create constraint checker for Key Object Selection Document");
    delete checker;
}
