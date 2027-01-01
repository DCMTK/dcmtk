/*
 *
 *  Copyright (C) 2015-2027, J. Riesmeier, Oldenburg, Germany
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
 *    test program for various CIDxxx and TIDxxx classes from the "Content Mapping Resource"
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofdiag.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/ofvector.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsrnumvl.h"
#include "dcmtk/dcmsr/dsrnumtn.h"
#include "dcmtk/dcmsr/codes/dcm.h"
#include "dcmtk/dcmsr/codes/sct.h"
#include "dcmtk/dcmsr/codes/ucum.h"
#include "dcmtk/dcmsr/cmr/logger.h"
#include "dcmtk/dcmsr/cmr/cid29e.h"
#include "dcmtk/dcmsr/cmr/cid42.h"
#include "dcmtk/dcmsr/cmr/cid244e.h"
#include "dcmtk/dcmsr/cmr/cid4020.h"
#include "dcmtk/dcmsr/cmr/cid4031e.h"
#include "dcmtk/dcmsr/cmr/cid7181.h"
#include "dcmtk/dcmsr/cmr/cid7445.h"
#include "dcmtk/dcmsr/cmr/cid7551.h"
#include "dcmtk/dcmsr/cmr/cid10013e.h"
#include "dcmtk/dcmsr/cmr/cid10033e.h"
#include "dcmtk/dcmsr/cmr/tid1001.h"
#include "dcmtk/dcmsr/cmr/tid1002.h"
#include "dcmtk/dcmsr/cmr/tid1003.h"
#include "dcmtk/dcmsr/cmr/tid1004.h"
#include "dcmtk/dcmsr/cmr/tid1204.h"
#include "dcmtk/dcmsr/cmr/tid1500.h"
#include "dcmtk/dcmsr/cmr/tid1600.h"
#include "dcmtk/dcmsr/cmr/tid2010.h"
#include "dcmtk/dcmsr/cmr/iodkos.h"
#include "dcmtk/dcmsr/cmr/srnumvl.h"
#include "dcmtk/dcmsr/cmr/srnumvlu.h"


OFTEST(dcmsr_CID29e_AcquisitionModality)
{
    CID29e_AcquisitionModality ctxGroup;
    DSRCodedEntryValue codedEntry;
    OFCHECK(!ctxGroup.hasSelectedValue());
    OFCHECK(ctxGroup.mapModality("CT").isValid());
    OFCHECK_EQUAL(ctxGroup.mapModality("MR").getCodeMeaning(), "Magnetic Resonance");
    /* invalid/unknown defined terms */
    OFCHECK(ctxGroup.mapModality("XYZ").isEmpty());
    OFCHECK(ctxGroup.mapModality("ABC", codedEntry) == SR_EC_UnsupportedValue);
    OFCHECK(ctxGroup.selectValue("").bad());
    /* also check the keyword of the context group */
    OFCHECK_EQUAL(ctxGroup.getKeyword(), "AcquisitionModality");
}


OFTEST(dcmsr_CID42_NumericValueQualifier)
{
    DSRNumericMeasurementValue numValue;
    /* set coded entry from context group and check the value */
    OFCHECK(numValue.setNumericValueQualifier(CID42_NumericValueQualifier(CID42_NumericValueQualifier::NotANumber)).good());
    OFCHECK(numValue.getNumericValueQualifier() == CODE_DCM_NotANumber);
    /* perform some tests with invalid coded entries */
    CID42_NumericValueQualifier ctxGroup;
    OFCHECK(ctxGroup.addCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "Meaning")).good());
    OFCHECK(ctxGroup.findCodedEntry(DSRBasicCodedEntry("", "99TEST", "Some invalid test code")).bad());
    OFCHECK(ctxGroup.findCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "-")).good());
    OFCHECK(ctxGroup.findCodedEntry(DSRBasicCodedEntry("", "", "")).bad());
    /* also check the keyword of the context group */
    OFCHECK_EQUAL(ctxGroup.getKeyword(), "NumericValueQualifier");
}


OFTEST(dcmsr_CID244e_Laterality)
{
    CID244e_Laterality ctxGroup;
    DSRCodedEntryValue codedEntry;
    OFCHECK(!ctxGroup.hasSelectedValue());
    OFCHECK_EQUAL(ctxGroup.mapImageLaterality("R").getCodeValue(), "24028007");
    OFCHECK(ctxGroup.mapImageLaterality("B", codedEntry).good());
    OFCHECK(ctxGroup.selectValue("L").good());
    OFCHECK(DSRCodedEntryValue(ctxGroup).getCodeMeaning() == "Left");
    /* invalid/unknown enumerated values */
    OFCHECK(!ctxGroup.mapImageLaterality("XYZ").isValid());
    OFCHECK(ctxGroup.mapImageLaterality("ABC", codedEntry) == SR_EC_InvalidValue);
    OFCHECK(ctxGroup.selectValue("").bad());
    /* also check the keyword of the context group */
    OFCHECK_EQUAL(ctxGroup.getKeyword(), "Laterality");
}


OFTEST(dcmsr_CID4031e_CommonAnatomicRegion)
{
    CID4031e_CommonAnatomicRegion ctxGroup("HEART");
    DSRCodedEntryValue codedEntry = ctxGroup;
    OFCHECK(ctxGroup.hasSelectedValue());
    OFCHECK(ctxGroup.getSelectedValue() == codedEntry);
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("ABDOMEN").getCodeMeaning(), "Abdomen");
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("KNEE").getCodeMeaning(), "Knee");
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("ZYGOMA").getCodeMeaning(), "Zygoma");
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("THORAX").getCodeMeaning(), "Chest");
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("TRUNK").getCodeMeaning(), "Trunk");
    /* code meaning is taken from the context group (differs from Table L-1) */
    OFCHECK_EQUAL(CMR_CID4031e::mapBodyPartExamined("ENDOCARDIAC").getCodeMeaning(), "Heart");
    /* invalid/unknown defined terms */
    OFCHECK(CMR_CID4031e::mapBodyPartExamined("XYZ").isEmpty());
    OFCHECK(CMR_CID4031e::mapBodyPartExamined("").isEmpty());
    OFCHECK(ctxGroup.selectValue("XYZ").bad());
}


OFTEST(dcmsr_CID7445_DeviceParticipatingRole)
{
    CID7445_DeviceParticipatingRole ctxGroup1;
    OFCHECK(!ctxGroup1.hasSelectedValue());
    OFCHECK(!ctxGroup1.hasCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "Some test code")));
    OFCHECK(!ctxGroup1.hasExtendedCodedEntries());
    /* add an extended code to the context group */
    OFCHECK(ctxGroup1.addCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "Some test code")).good());
    OFCHECK(ctxGroup1.hasCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "Some test code")));
    OFCHECK(ctxGroup1.findCodedEntry(CODE_DCM_Recording) == SR_EC_CodedEntryInStandardContextGroup);
    OFCHECK(ctxGroup1.findCodedEntry(DSRBasicCodedEntry("0815", "99TEST", "Some test code")) == SR_EC_CodedEntryIsExtensionOfContextGroup);
    OFCHECK(ctxGroup1.hasExtendedCodedEntries());
    /* try again with a non-extensible context group */
    CID7445_DeviceParticipatingRole ctxGroup2(DSRBasicCodedEntry("4711", "99TEST", "Some other test code"));
    ctxGroup2.setExtensible(OFFalse);
    OFCHECK(ctxGroup2.hasSelectedValue());
    OFCHECK(ctxGroup2.addCodedEntry(DSRBasicCodedEntry("4711", "99TEST", "Some other test code")).bad());
    OFCHECK(!ctxGroup2.hasExtendedCodedEntries());
    /* check whether the currently selected code is valid */
    OFCHECK(ctxGroup2.checkSelectedValue(OFFalse /*definedContextGroup*/).good());
    OFCHECK(ctxGroup2.checkSelectedValue(OFTrue /*definedContextGroup*/).bad());
    /* select another value (by two different ways) */
    OFCHECK(ctxGroup2.selectValue(CODE_DCM_XRayReadingDevice).good());
    OFCHECK(ctxGroup2.selectValue(CMR_CID7445::IrradiatingDevice).good());
    /* and finally, check the static get() function */
    DSRCodedEntryValue codeValue = CMR_CID7445::getCodedEntry(CMR_CID7445::Recording, OFTrue /*enhancedEncodingMode*/);
    OFCHECK(codeValue == CODE_DCM_Recording);
    OFCHECK_EQUAL(codeValue.getContextIdentifier(), "7445");
    OFCHECK_EQUAL(codeValue.getMappingResource(), "DCMR");
}


OFTEST(dcmsr_CID10013e_CTAcquisitionType)
{
    OFCHECK(CMR_CID10013e::mapAcquisitionType("SEQUENCED") == CODE_DCM_SequencedAcquisition);
    OFCHECK(CMR_CID10013e::mapAcquisitionType("CONSTANT_ANGLE") == CODE_DCM_ConstantAngleAcquisition);
    OFCHECK(CMR_CID10013e::mapAcquisitionType("FREE") == CODE_DCM_FreeAcquisition);
    /* invalid/unknown defined terms */
    OFCHECK(CMR_CID10013e::mapAcquisitionType("XYZ").isEmpty());
}


OFTEST(dcmsr_CID10033e_CTReconstructionAlgorithm)
{
    OFCHECK(CMR_CID10033e::mapReconstructionAlgorithm("FILTER_BACK_PROJ") == CODE_DCM_FilteredBackProjection);
    OFCHECK(CMR_CID10033e::mapReconstructionAlgorithm("ITERATIVE") == CODE_DCM_IterativeReconstruction);
    /* invalid/unknown defined terms */
    OFCHECK(CMR_CID10033e::mapReconstructionAlgorithm("XYZ").isEmpty());
}


OFTEST(dcmsr_TID1001_ObservationContext)
{
    TID1001_ObservationContext obsContext;
    OFList<CID7445_DeviceParticipatingRole> procRoles;
    procRoles.push_back(CMR_CID7445::IrradiatingDevice);
    procRoles.push_back(CMR_CID7445::Recording);
    /* check template identification */
    OFCHECK(obsContext.compareTemplateIdentication("1001", "DCMR"));
    /* empty template is not valid */
    OFCHECK(!obsContext.isValid());
    /* add person and device observers (also using the deprecated method, which is still tested) */
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(obsContext.addDeviceObserver("1.2.4.5.6.7.8.9.0").good());
    OFCHECK(obsContext.addPersonObserver("Doe^John", "", CMR_CID7452::Physician, CMR_CID7453::Referring).good());
    OFCHECK(obsContext.addDeviceObserver("007", "Some Name", "Some Manufacturer", "Some Model Name", "", "", procRoles, "AETITLE", OFFalse /*check*/).good());
#include DCMTK_DIAGNOSTIC_POP
    OFCHECK(obsContext.addPersonObserver("Doe^Jane", "Some Organization").good());
    /* add person and device observers using the helper classes */
    TID1001_ObservationContext::PersonObserver person("Doe^Jim");
    OFCHECK(person.setOrganizationName("Some Hospital").good());
    OFCHECK(obsContext.addPersonObserver(person).good());
    TID1001_ObservationContext::DeviceObserver device("1.2.3.4.5");
    OFCHECK(device.setManufacturer("Some Manufacturer").good());
    OFCHECK(obsContext.addDeviceObserver(device).good());
    /* check some additions that should fail */
    OFCHECK(obsContext.addPersonObserver("").bad());
#include DCMTK_DIAGNOSTIC_PUSH
#include DCMTK_DIAGNOSTIC_IGNORE_DEPRECATED_DECLARATIONS
    OFCHECK(obsContext.addDeviceObserver("").bad());
    OFCHECK(obsContext.addDeviceObserver("01").bad());
#include DCMTK_DIAGNOSTIC_POP
    OFCHECK(obsContext.addDeviceObserver(TID1001_ObservationContext::DeviceObserver("01")).bad());
    /* check whether all nodes are present */
    OFCHECK(obsContext.isValid());
    /* each observer is described by a separate instance of TID 1002, the last one is
     * empty since it was created by the failed additions */
    OFCHECK_EQUAL(obsContext.countNodes(), 7);
    OFCHECK_EQUAL(obsContext.countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 23);
    OFCHECK(obsContext.getObserverContext().isEmpty());
    /* check whether annotations are as expected */
    OFCHECK(obsContext.gotoAnnotatedNode("TID 1001 - Row 1") > 0);
    OFCHECK(obsContext.gotoNextAnnotatedNode("TID 1001 - Row 1") > 0);
    /* now, clone the document tree of the template, expand it and check the content */
    DSRDocumentSubTree *tree = obsContext.cloneTree();
    if (tree != NULL)
    {
        DSRDocumentSubTree *expandedTree = NULL;
        OFCHECK(tree->createExpandedSubTree(expandedTree).good());
        if (expandedTree != NULL)
        {
            OFCHECK_EQUAL(expandedTree->countNodes(), 23);
            /* observers are expected in the order of the method calls */
            const char *observerTypes = "DPDPPD";
            size_t pos = 0;
            if (expandedTree->gotoAnnotatedNode("TID 1002 - Row 1") > 0)
            {
                do {
                    OFCHECK(pos < 6);
                    if (pos < 6)
                        OFCHECK(expandedTree->getCurrentContentItem().getCodeValue() == ((observerTypes[pos] == 'P') ? CODE_DCM_Person : CODE_DCM_Device));
                    ++pos;
                } while (expandedTree->gotoNextAnnotatedNode("TID 1002 - Row 1") > 0);
            }
            OFCHECK_EQUAL(pos, 6);
            OFCHECK(expandedTree->gotoAnnotatedNode("TID 1004 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "1.2.4.5.6.7.8.9.0");
            OFCHECK(expandedTree->gotoNextAnnotatedNode("TID 1004 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "007");
            OFCHECK(expandedTree->gotoNextAnnotatedNode("TID 1004 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "1.2.3.4.5");
            OFCHECK(expandedTree->gotoAnnotatedNode("TID 1003 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "Doe^John");
            OFCHECK(expandedTree->gotoNextAnnotatedNode("TID 1003 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "Doe^Jane");
            OFCHECK(expandedTree->gotoNextAnnotatedNode("TID 1003 - Row 1") > 0);
            OFCHECK_EQUAL(expandedTree->getCurrentContentItem().getStringValue(), "Doe^Jim");
        } else
            OFCHECK_FAIL("could not create expanded version of subtree");
        delete expandedTree;
    } else
        OFCHECK_FAIL("could not create clone of subtree");
    delete tree;
    /* explicitly add a new instance of TID 1002, even if the current one is empty */
    OFCHECK(obsContext.addObserverContext().good());
    OFCHECK_EQUAL(obsContext.countNodes(), 7);
    OFCHECK(obsContext.addObserverContext(OFFalse /*checkEmpty*/).good());
    OFCHECK_EQUAL(obsContext.countNodes(), 8);
    /* clearing the template also clears the included template */
    obsContext.clear();
    OFCHECK(obsContext.isEmpty());
    OFCHECK(obsContext.getObserverContext().isEmpty());
    OFCHECK(!obsContext.isValid());
    /* an observer set in the current instance before it is added is not replaced */
    OFCHECK(obsContext.getObserverContext().setPersonObserver(person).good());
    OFCHECK(obsContext.isEmpty());
    OFCHECK(obsContext.addDeviceObserver(device).good());
    OFCHECK(obsContext.isValid());
    OFCHECK_EQUAL(obsContext.countNodes(), 2);
    OFCHECK(obsContext.getObserverContext().isDeviceObserver());
    OFCHECK(obsContext.gotoRoot() > 0);
    OFCHECK_EQUAL(obsContext.getCurrentContentItem().getAnnotationText(), "TID 1001 - Row 1");
}


OFTEST(dcmsr_TID1002_ObserverContext)
{
    TID1002_ObserverContext obsContext;
    TID1002_ObserverContext::PersonObserver person("Doe^Jim");
    OFCHECK(person.setOrganizationName("Some Hospital").good());
    OFCHECK(person.setOrganizationRole(CMR_CID7452::Nurse).good());
    OFCHECK(person.setProcedureRole(CMR_CID7453::Performing).good());
    /* an empty value resets the attribute */
    OFCHECK(person.setOrganizationRole(CID7452_OrganizationalRole()).good());
    OFCHECK(person.getOrganizationRole().isEmpty());
    TID1002_ObserverContext::DeviceObserver device1("1.2.4.5.6.7.8.9.0");
    TID1002_ObserverContext::DeviceObserver device2("007");
    OFCHECK(device2.setDeviceName("Some Name").good());
    OFCHECK(device2.setManufacturer("Some Manufacturer").good());
    OFCHECK(device2.setModelName("Some Model Name").good());
    OFCHECK(device2.setSerialNumber("Some Serial Number").good());
    OFCHECK(device2.addProcedureRole(CMR_CID7445::IrradiatingDevice).good());
    OFCHECK(device2.addProcedureRole(CMR_CID7445::Recording).good());
    OFCHECK(device2.addProcedureRole(CID7445_DeviceParticipatingRole()).bad());
    OFCHECK(device2.setStationAETitle("AETITLE").good());
    /* an empty value resets the attribute */
    OFCHECK(device2.setSerialNumber("").good());
    OFCHECK(device2.getSerialNumber().empty());
    OFCHECK_EQUAL(device2.getProcedureRoles().size(), 2);
    /* check template identification */
    OFCHECK(obsContext.compareTemplateIdentication("1002", "DCMR"));
    /* empty template is not valid */
    OFCHECK(!obsContext.isValid());
    OFCHECK(!obsContext.isPersonObserver());
    OFCHECK(!obsContext.isDeviceObserver());
    /* set a person observer */
    OFCHECK(obsContext.setPersonObserver(person).good());
    OFCHECK(obsContext.isValid());
    OFCHECK(obsContext.isPersonObserver());
    OFCHECK(!obsContext.isDeviceObserver());
    OFCHECK_EQUAL(obsContext.countNodes(), 4);
    OFCHECK(obsContext.gotoRoot() > 0);
    OFCHECK(obsContext.getCurrentContentItem().getConceptName() == CODE_DCM_ObserverType);
    OFCHECK(obsContext.getCurrentContentItem().getCodeValue() == CODE_DCM_Person);
    OFCHECK_EQUAL(obsContext.getCurrentContentItem().getAnnotationText(), "TID 1002 - Row 1");
    OFCHECK(obsContext.gotoNext() > 0);
    OFCHECK_EQUAL(obsContext.getCurrentContentItem().getStringValue(), "Doe^Jim");
    OFCHECK_EQUAL(obsContext.getCurrentContentItem().getAnnotationText(), "TID 1003 - Row 1");
    OFCHECK(obsContext.gotoAnnotatedNode("TID 1003 - Row 4") > 0);
    OFCHECK(obsContext.getCurrentContentItem().getCodeValue() == CODE_DCM_Performing);
    /* replace it by a device observer */
    OFCHECK(obsContext.setDeviceObserver(device2, OFFalse /*check*/).good());
    OFCHECK(obsContext.isValid());
    OFCHECK(!obsContext.isPersonObserver());
    OFCHECK(obsContext.isDeviceObserver());
    OFCHECK_EQUAL(obsContext.countNodes(), 8);
    OFCHECK(obsContext.gotoRoot() > 0);
    OFCHECK(obsContext.getCurrentContentItem().getConceptName() == CODE_DCM_ObserverType);
    OFCHECK(obsContext.getCurrentContentItem().getCodeValue() == CODE_DCM_Device);
    OFCHECK(obsContext.gotoAnnotatedNode("TID 1004 - Row 1") > 0);
    OFCHECK_EQUAL(obsContext.getCurrentContentItem().getStringValue(), "007");
    OFCHECK(obsContext.gotoNextAnnotatedNode("TID 1004 - Row 7") > 0);
    OFCHECK(obsContext.getCurrentContentItem().getCodeValue() == CODE_DCM_IrradiatingDevice);
    OFCHECK(obsContext.gotoNextAnnotatedNode("TID 1004 - Row 7") > 0);
    OFCHECK(obsContext.getCurrentContentItem().getCodeValue() == CODE_DCM_Recording);
    /* invalid observers do not replace the current one */
    OFCHECK(obsContext.setPersonObserver(TID1002_ObserverContext::PersonObserver("")).bad());
    OFCHECK(obsContext.setDeviceObserver(TID1002_ObserverContext::DeviceObserver("")).bad());
    OFCHECK(obsContext.setDeviceObserver(TID1002_ObserverContext::DeviceObserver("01")).bad());
    OFCHECK(obsContext.isDeviceObserver());
    OFCHECK_EQUAL(obsContext.countNodes(), 8);
    /* replace it by another device observer */
    OFCHECK(obsContext.setDeviceObserver(device1).good());
    OFCHECK(obsContext.isDeviceObserver());
    OFCHECK_EQUAL(obsContext.countNodes(), 2);
    /* clearing the template also resets the information on the observer */
    obsContext.clear();
    OFCHECK(obsContext.isEmpty());
    OFCHECK(!obsContext.isValid());
    OFCHECK(!obsContext.isPersonObserver());
    OFCHECK(!obsContext.isDeviceObserver());
}


OFTEST(dcmsr_TID1003_PersonObserverValue)
{
    DSRDocumentSubTree tree;
    TID1003_PersonObserverIdentifyingAttributes_Value person("Doe^Jane");
    /* set and reset some values */
    OFCHECK(person.setLoginName("jdoe").good());
    OFCHECK(person.setOrganizationName("Some Hospital").good());
    OFCHECK(person.setOrganizationRole(CMR_CID7452::Nurse).good());
    OFCHECK(person.setProcedureRole(CMR_CID7453::Performing).good());
    OFCHECK(person.setOrganizationRole(CID7452_OrganizationalRole()).good());
    OFCHECK(person.getOrganizationRole().isEmpty());
    OFCHECK_EQUAL(person.getLoginName(), "jdoe");
    OFCHECK_EQUAL(person.getOrganizationName(), "Some Hospital");
    /* add content items to the tree */
    OFCHECK(person.addContentItems(tree).good());
    OFCHECK_EQUAL(tree.countNodes(), 4);
    OFCHECK(tree.gotoAnnotatedNode("TID 1003 - Row 1") > 0);
    OFCHECK_EQUAL(tree.getCurrentContentItem().getStringValue(), "Doe^Jane");
    /* the login name follows directly after the person name */
    OFCHECK(tree.gotoNext() > 0);
    OFCHECK(tree.getCurrentContentItem().getConceptName() == CODE_DCM_PersonObserverLoginName);
    OFCHECK_EQUAL(tree.getCurrentContentItem().getStringValue(), "jdoe");
    OFCHECK_EQUAL(tree.getCurrentContentItem().getAnnotationText(), "TID 1003 - Row 1a");
    OFCHECK(tree.gotoAnnotatedNode("TID 1003 - Row 3") == 0);
    OFCHECK(tree.gotoAnnotatedNode("TID 1003 - Row 4") > 0);
    OFCHECK(tree.getCurrentContentItem().getCodeValue() == CODE_DCM_Performing);
    /* the mandatory person name is checked when adding the content items */
    DSRDocumentSubTree tree2;
    OFCHECK(TID1003_PersonObserverIdentifyingAttributes_Value("").addContentItems(tree2).bad());
}


OFTEST(dcmsr_TID1004_DeviceObserverValue)
{
    DSRDocumentSubTree tree;
    TID1004_DeviceObserverIdentifyingAttributes_Value device("1.2.3.4.5");
    /* set and reset some values */
    OFCHECK(device.setDeviceName("Some Name").good());
    OFCHECK(device.setManufacturer("Some Manufacturer").good());
    OFCHECK(device.setModelName("Some Model Name").good());
    OFCHECK(device.setSerialNumber("Some Serial Number").good());
    OFCHECK(device.setPhysicalLocation("Some Location").good());
    OFCHECK(device.addProcedureRole(CMR_CID7445::IrradiatingDevice).good());
    OFCHECK(device.addProcedureRole(CMR_CID7445::Recording).good());
    OFCHECK(device.addProcedureRole(CID7445_DeviceParticipatingRole()).bad());
    OFCHECK(device.setStationAETitle("AETITLE").good());
    OFCHECK(device.setSerialNumber("").good());
    OFCHECK(device.getSerialNumber().empty());
    OFCHECK_EQUAL(device.getProcedureRoles().size(), 2);
    /* add content items to the tree */
    OFCHECK(device.addContentItems(tree).good());
    OFCHECK_EQUAL(tree.countNodes(), 8);
    OFCHECK(tree.gotoAnnotatedNode("TID 1004 - Row 1") > 0);
    OFCHECK_EQUAL(tree.getCurrentContentItem().getStringValue(), "1.2.3.4.5");
    OFCHECK(tree.gotoAnnotatedNode("TID 1004 - Row 5") == 0);
    OFCHECK(tree.gotoAnnotatedNode("TID 1004 - Row 7") > 0);
    OFCHECK(tree.getCurrentContentItem().getCodeValue() == CODE_DCM_IrradiatingDevice);
    OFCHECK(tree.gotoNextAnnotatedNode("TID 1004 - Row 7") > 0);
    OFCHECK(tree.getCurrentContentItem().getCodeValue() == CODE_DCM_Recording);
    /* the mandatory device UID is checked when adding the content items */
    DSRDocumentSubTree tree2;
    OFCHECK(TID1004_DeviceObserverIdentifyingAttributes_Value("01").addContentItems(tree2).bad());
}


OFTEST(dcmsr_TID1204_LanguageOfContentItemAndDescendants)
{
    TID1204_LanguageOfContentItemAndDescendants lang;
    /* check template identification */
    OFCHECK(lang.compareTemplateIdentication("1204", "DCMR"));
    /* empty template is not valid */
    OFCHECK(!lang.isValid());
    /* add language */
    OFCHECK(lang.setLanguage(CID5000_Language::German_DE).good());
    OFCHECK(lang.isValid());
    OFCHECK_EQUAL(lang.countNodes(), 1);
    /* add language and separate country */
    OFCHECK(lang.setLanguage(CID5000_Language::German, CID5001_Country::Germany).good());
    OFCHECK(lang.isValid());
    OFCHECK_EQUAL(lang.countNodes(), 2);
}


OFTEST(dcmsr_TID1411_VolumetricROIMeasurements)
{
    CMR_TID1411_in_TID1500 volumetric;
    /* create a new volumetric measurements object and set the mandatory values */
    OFCHECK(volumetric.setTrackingIdentifier("tracking").good());
    OFCHECK(volumetric.setTrackingUniqueIdentifier("1.2.3.4.5").good());
    OFCHECK(volumetric.setTimePoint("1").good());
    OFCHECK(volumetric.hasMeasurementGroup());
    OFCHECK(volumetric.hasTrackingIdentifier());
    OFCHECK(volumetric.hasTrackingUniqueIdentifier());
    /* the measurement is still missing */
    OFCHECK(!volumetric.hasMeasurements());
    OFCHECK(!volumetric.isValid());
    /* do more sophisticated tests */
    CMR_TID1419_in_TID1411_in_TID1500 &measurement = volumetric.getMeasurement();
    OFCHECK(volumetric.addFindingSite(DSRBasicCodedEntry("EFGH", "99TEST", "Finding Site"), CMR_CID244::Bilateral).good());
    OFCHECK(!volumetric.hasMeasurements());
    OFCHECK(!measurement.hasMeasurement());
    OFCHECK(measurement.createNewMeasurement(CMR_CID7469::Volume, CMR_TID1419_in_TID1411_in_TID1500::MeasurementValue("15", CMR_CID7181::mm3)).good());
    OFCHECK(volumetric.hasMeasurements());
    OFCHECK(measurement.hasMeasurement());
    OFCHECK(measurement.setDerivation(CMR_CID7464::StandardDeviation).good());
    OFCHECK(measurement.addModifier(DSRBasicCodedEntry("ABCD", "99TEST", "Concept Name Modifier"), DSRBasicCodedEntry("ABCD.1", "99TEST", "Modifier 1")).good());
    OFCHECK(measurement.addFindingSite(DSRBasicCodedEntry("EFGH.1", "99TEST", "Finding Site 1"), CMR_CID244::Left).good());
    OFCHECK(measurement.addModifier(DSRBasicCodedEntry("ABCD", "99TEST", "Concept Name Modifier"), DSRBasicCodedEntry("ABCD.2", "99TEST", "Modifier 2")).good());
    OFCHECK(measurement.setMeasurementMethod(DSRCodedEntryValue("9876", "99TEST", "Some method")).good());
    OFCHECK(measurement.setAlgorithmIdentification("My Special Effects", "1.0").good());
    OFCHECK(measurement.setRealWorldValueMap(DSRCompositeReferenceValue(UID_RealWorldValueMappingStorage, "2.0.3.0.4.0")).good());
    OFCHECK(measurement.addFindingSite(DSRBasicCodedEntry("EFGH.2", "99TEST", "Finding Site 2"), CID244e_Laterality(), DSRBasicCodedEntry("EFGH.2-1", "99TEST", "Finding Site 2 Modifier")).good());
    OFCHECK(measurement.setEquivalentMeaningOfConceptName("blabla").good());
    OFCHECK(measurement.addDerivationParameter(CODE_DCM_Derivation, CMR_SRNumericMeasurementValue("1.5", CODE_UCUM_cm)).good());
    OFCHECK(volumetric.addQualitativeEvaluation(CODE_DCM_Conclusion, "it's not ok").good());
    OFCHECK(measurement.setAlgorithmIdentification("My New Special Effects", "2.0").good());
    OFCHECK(measurement.getAlgorithmIdentification().addParameter("Parameter #1").good());
    OFCHECK(measurement.getAlgorithmIdentification().addParameter("Parameter #2").good());
    OFCHECK(measurement.isValid());

    /* check number of content items (expected) */
    OFCHECK_EQUAL(volumetric.getTree().countNodes(OFTrue /*searchIntoSubTemplates*/), 25);
    OFCHECK_EQUAL(volumetric.getTree().countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse), 23);

    /* output content of the tree (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        volumetric.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                               DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


OFTEST(dcmsr_TID1500_MeasurementReport)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    TID1500_MeasurementReport report(CMR_CID7021::ImagingMeasurementReport);
    DSRCodedEntryValue title;
    /* check initial settings */
    OFCHECK(!report.isValid());
    OFCHECK(report.getDocumentTitle(title).good());
    OFCHECK(title == CODE_DCM_ImagingMeasurementReport);
    OFCHECK(report.compareTemplateIdentication("1500", "DCMR"));
    /* create a new report */
    OFCHECK(report.createNewMeasurementReport(CMR_CID7021::PETMeasurementReport).good());
    OFCHECK(report.getDocumentTitle(title).good());
    OFCHECK(title == CODE_DCM_PETMeasurementReport);
    /* set the language */
    OFCHECK(report.setLanguage(CID5000_Language::English).good());
    /* set details on the observation context */
    OFCHECK(report.getObservationContext().addPersonObserver("Doe^Jane", "Some Organization").good());
    /* create new image library (only needed after clear) */
    OFCHECK(report.hasImageLibrary(OFFalse /*checkChildren*/));
    OFCHECK(!report.hasImageLibrary(OFTrue /*checkChildren*/));
    OFCHECK(report.getImageLibrary().createNewImageLibrary().good());
    OFCHECK(report.hasImageLibrary(OFFalse /*checkChildren*/));
    OFCHECK(report.hasImageLibrary(OFTrue /*checkChildren*/));
    /* set two values for "procedure reported" */
    OFCHECK(!report.hasProcedureReported());
    OFCHECK(report.addProcedureReported(CMR_CID100::PETWholeBody).good());
    OFCHECK(report.addProcedureReported(DSRCodedEntryValue("4711", "99TEST", "Some other test code")).good());
    OFCHECK(report.hasProcedureReported());
    OFCHECK(report.isValid());
    /* some further checks */
    OFCHECK(report.hasImagingMeasurements());
    OFCHECK(report.hasVolumetricROIMeasurements());
    OFCHECK(report.hasIndividualMeasurements());
    OFCHECK(!report.hasQualitativeEvaluations());
    OFCHECK(!report.hasImagingMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(!report.hasVolumetricROIMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(!report.hasIndividualMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(!report.hasQualitativeEvaluations(OFTrue /*checkChildren*/));
    /* add two further volumetric ROI measurements */
    OFCHECK(report.addVolumetricROIMeasurements().good());
    OFCHECK(report.addVolumetricROIMeasurements(OFFalse /*checkEmpty*/).good());
    OFCHECK(!report.hasVolumetricROIMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.getVolumetricROIMeasurements().setTrackingUniqueIdentifier("1.2.3.4.5").good());
    OFCHECK(report.hasVolumetricROIMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.addVolumetricROIMeasurements().good());
    /* fill volumetric ROI measurements with data */
    TID1500_MeasurementReport::TID1411_Measurements &volMeasurements = report.getVolumetricROIMeasurements();
    OFCHECK(!volMeasurements.isValid());
    OFCHECK(volMeasurements.compareTemplateIdentication("1411", "DCMR"));
    OFCHECK(volMeasurements.setTrackingIdentifier("aorta reference region").good());
    OFCHECK(volMeasurements.setTrackingUniqueIdentifier("1.2.3.4.5").good());
    OFCHECK(volMeasurements.setTrackingIdentifier("some reference region").good());
    OFCHECK(volMeasurements.setActivitySession("1").good());
    OFCHECK(volMeasurements.setTimePoint("1.1").good());
    OFCHECK(volMeasurements.setSourceSeriesForSegmentation("6.7.8.9.0").good());
    OFCHECK(volMeasurements.setFinding(DSRBasicCodedEntry("0815", "99TEST", "Some test code")).good());
    OFCHECK(!volMeasurements.isValid());
    /* test two ways of adding a referenced segment */
    DSRImageReferenceValue segment(UID_SegmentationStorage, "1.0.2.0.3.0");
    segment.getSegmentList().addItem(1);
    DcmDataset dataset;
    DcmItem *ditem = NULL;
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_SurfaceSegmentationStorage).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPInstanceUID, "99.0").good());
    OFCHECK(dataset.findOrCreateSequenceItem(DCM_SegmentSequence, ditem).good());
    if (ditem != NULL)
    {
        OFCHECK(ditem->putAndInsertUint16(DCM_SegmentNumber, 1).good());
        OFCHECK(ditem->putAndInsertString(DCM_TrackingID, "blabla").good());
        OFCHECK(ditem->putAndInsertString(DCM_TrackingUID, "1.2.3").good());
    }
    OFCHECK(volMeasurements.setReferencedSegment(segment).good());
    OFCHECK(volMeasurements.setReferencedSegment(DSRImageReferenceValue(UID_SegmentationStorage, "1.0")).bad());
    /* a label map segmentation is accepted, an image is not */
    DSRImageReferenceValue labelMap(UID_LabelMapSegmentationStorage, "1.0.2.0.3.1");
    labelMap.getSegmentList().addItem(1);
    OFCHECK(volMeasurements.setReferencedSegment(labelMap).good());
    DSRImageReferenceValue image(UID_CTImageStorage, "1.0.2.0.3.2");
    image.getSegmentList().addItem(1);
    OFCHECK(volMeasurements.setReferencedSegment(image) == CMR_EC_InvalidSegmentationObject);
    /* the same for the dataset of a label map segmentation */
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_LabelMapSegmentationStorage).good());
    OFCHECK(volMeasurements.setReferencedSegment(dataset, 1).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_SurfaceSegmentationStorage).good());
    OFCHECK(volMeasurements.setReferencedSegment(dataset, 1).good());
    dataset.clear();
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_RealWorldValueMappingStorage).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPInstanceUID, "99.9").good());
    OFCHECK(volMeasurements.setRealWorldValueMap(DSRCompositeReferenceValue(UID_RealWorldValueMappingStorage, "2.0.3.0.4.0")).good());
    OFCHECK(volMeasurements.setRealWorldValueMap(DSRCompositeReferenceValue(UID_CTImageStorage, "2.0")).bad());
    OFCHECK(volMeasurements.setRealWorldValueMap(dataset).good());
    OFCHECK(volMeasurements.addFindingSite(CODE_SCT_AorticArch).good());
    OFCHECK(volMeasurements.setMeasurementMethod(DSRCodedEntryValue(CODE_DCM_SUVBodyWeightCalculationMethod)).good());
    OFCHECK(volMeasurements.isValid());
    /* add two measurement values */
    const CMR_TID1411_in_TID1500::MeasurementValue numVal1("99", CMR_CID7181::StandardizedUptakeValueBodyWeight);
    const CMR_TID1411_in_TID1500::MeasurementValue numVal2(CMR_CID42::MeasurementFailure);
    OFCHECK(!volMeasurements.hasMeasurements());
    OFCHECK(volMeasurements.addMeasurement(CMR_CID7469::SUVbw, numVal1).good());
    OFCHECK(volMeasurements.getMeasurement().setDerivation(CMR_CID7464::Mean).good());
    OFCHECK(volMeasurements.getMeasurement().setAlgorithmIdentification("My Algorithm", "0.9").good());
    OFCHECK(volMeasurements.addMeasurement(CMR_CID7469::SUVbw, numVal2).good());
    OFCHECK(volMeasurements.getMeasurement().setDerivation(CMR_CID7464::Mode).good());
    OFCHECK(volMeasurements.getMeasurement().setMeasurementMethod(DSRCodedEntryValue("0815", "99TEST", "Some test code")).good());
    OFCHECK(volMeasurements.hasMeasurements());
    OFCHECK(volMeasurements.isValid());
    /* also add an individual measurement */
    TID1500_MeasurementReport::TID1501_Measurements &linMeasurements = report.getIndividualMeasurements();
    OFCHECK(!linMeasurements.isValid());
    OFCHECK(linMeasurements.compareTemplateIdentication("1501", "DCMR"));
    OFCHECK(linMeasurements.setTrackingIdentifier("aorta reference region").good());
    OFCHECK(linMeasurements.setTrackingUniqueIdentifier("1.2.3.4.5").good());
    const CMR_TID1501_in_TID1500::MeasurementValue numVal3("11", CMR_CID7181::mm);
    OFCHECK(linMeasurements.addMeasurement(CMR_CID7469::Distance, numVal3).good());
    OFCHECK(linMeasurements.addMeasurement(CMR_CID7469::Diameter, numVal3).good());

    /* now, add some qualitative evaluations */
    const DSRCodedEntryValue code("1234", "99TEST", "not bad");
    OFCHECK(report.addQualitativeEvaluation(DSRBasicCodedEntry("0815", "99TEST", "Some test code"), code).good());
    OFCHECK(report.addQualitativeEvaluation(DSRBasicCodedEntry("4711", "99TEST", "Some other test code"), "very good").good());
    /* and, add another finding site (introduced with CP-1591) */
    OFCHECK(volMeasurements.addFindingSite(DSRCodedEntryValue("0815", "99TEST", "Some test code")).good());
    /* some final checks */
    OFCHECK(report.isValid());
    OFCHECK(report.hasImagingMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.hasVolumetricROIMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.hasIndividualMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.hasQualitativeEvaluations(OFTrue /*checkChildren*/));

    /* check number of content items (expected) */
    OFCHECK_EQUAL(report.getTree().countNodes(), 14);
    OFCHECK_EQUAL(report.getTree().countNodes(OFTrue /*searchIntoSubTemplates*/), 53);
    OFCHECK_EQUAL(report.getTree().countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 38);
    /* create an expanded version of the tree */
    DSRDocumentSubTree *tree = NULL;
    OFCHECK(report.getTree().createExpandedSubTree(tree).good());
    /* and check whether all content items are there */
    if (tree != NULL)
    {
        OFCHECK_EQUAL(tree->countNodes(), 38);
        OFCHECK_EQUAL(tree->countNodes(OFTrue /*searchIntoSubTemplates*/), 38);
        OFCHECK_EQUAL(tree->countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 38);
        delete tree;
    } else
        OFCHECK_FAIL("could create expanded tree");

    /* try to insert the root template into an SR document */
    DSRDocument doc;
    OFCHECK(!doc.isValid());
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_BasicTextSR);
    OFCHECK(doc.getTree().hasConstraintChecker());
    OFCHECK(doc.setTreeFromRootTemplate(report, OFFalse /*expandTree*/).good());
    OFCHECK(doc.isValid());
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);
    OFCHECK(doc.getTree().hasConstraintChecker());
    /* now, do the same with an expanded document tree */
    OFCHECK(doc.setTreeFromRootTemplate(report, OFTrue  /*expandTree*/).good());
    OFCHECK(doc.isValid());
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);

    /* output content of the tree (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        report.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                           DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


OFTEST(dcmsr_TID1500_MeasurementReport_minimal)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create a minimal TID 1500 report (to test changes introduced by CP-1998) */
    TID1500_MeasurementReport report(CMR_CID7021::ImagingMeasurementReport);
    /* set details on the observation context */
    OFCHECK(report.getObservationContext().addPersonObserver("Doe^Jane", "Some Organization").good());
    /* and add a single qualitative evaluation */
    OFCHECK(report.addQualitativeEvaluation(DSRBasicCodedEntry("4711", "99TEST", "Some other test code"), "very good").good());

    /* perform some checks */
    OFCHECK(report.isValid());
    OFCHECK(!report.hasProcedureReported());
    OFCHECK(report.hasImageLibrary(OFFalse /*checkChildren*/));
    OFCHECK(!report.hasImageLibrary(OFTrue/*checkChildren*/));
    OFCHECK(report.hasImagingMeasurements(OFFalse /*checkChildren*/));
    OFCHECK(!report.hasImagingMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(!report.hasVolumetricROIMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(!report.hasIndividualMeasurements(OFTrue /*checkChildren*/));
    OFCHECK(report.hasQualitativeEvaluations(OFTrue /*checkChildren*/));

    /* try to insert the root template into an SR document */
    DSRDocument doc;
    OFCHECK(doc.setTreeFromRootTemplate(report, OFTrue /*expandTree*/).good());
    OFCHECK(doc.isValid());
    OFCHECK(doc.getTree().hasConstraintChecker());

    /* remove empty "Imaging Measurements" (TID 1500 - Row 6) CONTAINER */
    OFCHECK_EQUAL(doc.getTree().countNodes(), 7);
    OFCHECK(doc.getTree().gotoNamedChildNode(CODE_DCM_ImagingMeasurements) > 0);
    OFCHECK(doc.getTree().removeCurrentContentItem() > 0);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 6);

    /* output content of both the tree and the SR document (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        report.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                           DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
        COUT << "---" << OFendl;
        doc.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                        DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


OFTEST(dcmsr_TID1501_MeasurementGroup)
{
    CMR_TID1501_in_TID1500 group;
    /* create a new measurement group and set the mandatory values */
    OFCHECK(group.setTrackingIdentifier("tracking").good());
    OFCHECK(group.setTrackingUniqueIdentifier("1.2.3.4.5").good());
    OFCHECK(group.setTimePoint("1").good());
    OFCHECK(group.hasMeasurementGroup());
    OFCHECK(group.hasTrackingIdentifier());
    OFCHECK(group.hasTrackingUniqueIdentifier());
    /* the measurement is still missing */
    OFCHECK(!group.hasMeasurements());
    OFCHECK(!group.isValid());
    /* do more sophisticated tests, e.g. on TID 300 */
    CMR_TID300_in_TID1501_in_TID1500 &measurement = group.getMeasurement();
    OFCHECK(!group.hasMeasurements());
    OFCHECK(!measurement.hasMeasurement());
    OFCHECK(measurement.createNewMeasurement(CMR_CID7469::Distance, CMR_TID1501_in_TID1500::MeasurementValue("5", CMR_CID7181::cm)).good());
    OFCHECK(group.hasMeasurements());
    OFCHECK(measurement.hasMeasurement());
    OFCHECK(group.isValid());
    OFCHECK(measurement.setDerivation(CMR_CID7464::StandardDeviation).good());
    OFCHECK(measurement.addModifier(DSRBasicCodedEntry("ABCD", "99TEST", "Concept Name Modifier"), DSRBasicCodedEntry("ABCD.1", "99TEST", "Modifier 1")).good());
    OFCHECK(measurement.addFindingSite(DSRBasicCodedEntry("EFGH.1", "99TEST", "Finding Site 1"), CMR_CID244::Left).good());
    OFCHECK(measurement.addModifier(DSRBasicCodedEntry("ABCD", "99TEST", "Concept Name Modifier"), DSRBasicCodedEntry("ABCD.2", "99TEST", "Modifier 2")).good());
    OFCHECK(measurement.setMeasurementMethod(DSRCodedEntryValue("9876", "99TEST", "Some method")).good());
    OFCHECK(measurement.setRealWorldValueMap(DSRCompositeReferenceValue(UID_RealWorldValueMappingStorage, "2.0.3.0.4.0")).good());
    OFCHECK(measurement.addFindingSite(DSRBasicCodedEntry("EFGH.2", "99TEST", "Finding Site 2"), CID244e_Laterality(), DSRBasicCodedEntry("EFGH.2-1", "99TEST", "Finding Site 2 Modifier")).good());
    OFCHECK(measurement.setEquivalentMeaningOfConceptName("blabla").good());
    OFCHECK(measurement.addDerivationParameter(CODE_DCM_Derivation, CMR_SRNumericMeasurementValue("1.5", CODE_UCUM_cm)).good());
    OFCHECK(measurement.addImage(DSRCodedEntryValue(CODE_DCM_SourceImageForImageProcessingOperation), DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4")).good());
    DSRSpatialCoordinatesValue spatialCoord(DSRTypes::GT_Point);
    spatialCoord.getGraphicDataList().addItem(100, 200);
    OFCHECK(measurement.addSpatialCoordinates(CMR_CID7551::ApproximateSpatialLocation, spatialCoord, DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4")).good());
    OFCHECK(group.addQualitativeEvaluation(CODE_DCM_Conclusion, "it's ok").good());
    OFCHECK_EQUAL(group.countNodes(OFTrue /*searchIntoSubTemplates*/), 21);
    /* add extra content items (TID 1501 is extensible) */
    OFCHECK(group.addExtraContentItem(DSRTypes::RT_contains, DSRTypes::VT_Container).good());
    OFCHECK(group.addExtraContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent).good());
    OFCHECK(group.getCurrentContentItem().setConceptName(CODE_DCM_Comment).good());
    OFCHECK(group.getCurrentContentItem().setStringValue("some extra stuff").good());
    OFCHECK(group.gotoAnnotatedNode("TID 1501 - Row 3") > 0);
    OFCHECK(group.addExtraContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Code).good());
    OFCHECK(group.getCurrentContentItem().setConceptName(CODE_DCM_FindingObservationType).good());
    OFCHECK(group.getCurrentContentItem().setCodeValue(DSRBasicCodedEntry("0815", "99TEST", "Some test code")).good());
    OFCHECK_EQUAL(group.countNodes(OFTrue /*searchIntoSubTemplates*/), 24);
    /* and, finally, change an existing template value and add a measurement */
    OFCHECK(group.setTrackingIdentifier("tracking #2").good());
    OFCHECK(group.addMeasurement(CMR_CID7469::Diameter, CMR_TID1501_in_TID1500::MeasurementValue("10", CMR_CID7181::mm)).good());
    OFCHECK_EQUAL(group.countNodes(OFTrue /*searchIntoSubTemplates*/), 26);

    /* output content of the tree (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        group.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                          DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


OFTEST(dcmsr_TID1600_ImageLibrary)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    TID1600_ImageLibrary library;
    DcmItem *item1, *item2;
    /* check template identification */
    OFCHECK(library.compareTemplateIdentication("1600", "DCMR"));
    /* create four image datasets */
    DcmDataset dataset1;
    OFCHECK(dataset1.putAndInsertString(DCM_SOPClassUID, UID_CTImageStorage).good());
    OFCHECK(dataset1.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9.0").good());
    OFCHECK(dataset1.putAndInsertString(DCM_Modality, "CT").good());
    OFCHECK(dataset1.putAndInsertString(DCM_StudyDate, "20150818").good());
    OFCHECK(dataset1.putAndInsertUint16(DCM_Columns, 512).good());
    OFCHECK(dataset1.putAndInsertUint16(DCM_Rows, 512).good());
    OFCHECK(dataset1.putAndInsertString(DCM_PixelSpacing, "0.5\\1.5").good());
    OFCHECK(dataset1.putAndInsertString(DCM_BodyPartExamined, "HEAD").good());
    OFCHECK(dataset1.putAndInsertString(DCM_ImageOrientationPatient, "1.000000\\0.000000\\0.000000\\0.000000\\1.000000\\0.000000").good());
    OFCHECK(dataset1.putAndInsertString(DCM_ImagePositionPatient, "-120.000000\\-120.000000\\-545.000000").good());
    OFCHECK(dataset1.findOrCreateSequenceItem(DCM_SharedFunctionalGroupsSequence, item1, -2).good());
    if (item1 != NULL)
    {
        OFCHECK(item1->findOrCreateSequenceItem(DCM_CTAcquisitionTypeSequence, item2, -2).good());
        if (item2 != NULL)
            OFCHECK(item2->putAndInsertString(DCM_AcquisitionType, "SPIRAL").good());
        OFCHECK(item1->findOrCreateSequenceItem(DCM_CTReconstructionSequence, item2, -2).good());
        if (item2 != NULL)
            OFCHECK(item2->putAndInsertString(DCM_ReconstructionAlgorithm, "ITERATIVE").good());
    }
    DcmDataset dataset2;
    OFCHECK(dataset2.putAndInsertString(DCM_SOPClassUID, UID_PositronEmissionTomographyImageStorage).good());
    OFCHECK(dataset2.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9.1").good());
    OFCHECK(dataset2.putAndInsertString(DCM_Modality, "PT").good());
    OFCHECK(dataset2.putAndInsertString(DCM_ImageLaterality, "B").good());
    OFCHECK(DSRCodedEntryValue("T-32000", "SRT", "Heart").writeSequence(dataset2, DCM_AnatomicRegionSequence).good());
    OFCHECK(dataset2.findOrCreateSequenceItem(DCM_RadiopharmaceuticalInformationSequence, item1, -2).good());
    if (item1 != NULL)
    {
        OFCHECK(DSRCodedEntryValue("C-128A2", "SRT", "^68^Germanium").writeSequence(*item1, DCM_RadionuclideCodeSequence).good());
        OFCHECK(item1->putAndInsertString(DCM_RadiopharmaceuticalVolume, "50.5").good());
    }
    DcmDataset dataset3;
    OFCHECK(dataset3.putAndInsertString(DCM_SOPClassUID, UID_SecondaryCaptureImageStorage).good());
    OFCHECK(dataset3.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9.2").good());
    OFCHECK(dataset3.putAndInsertString(DCM_Modality, "OT").good());
    OFCHECK(dataset3.putAndInsertString(DCM_BodyPartExamined, "EAR").good());
    OFCHECK(dataset3.putAndInsertString(DCM_FrameOfReferenceUID, "1.2.3.4.5.6.7.8.9.3").good());
    DcmDataset dataset4;
    OFCHECK(dataset4.putAndInsertString(DCM_SOPClassUID, UID_DigitalXRayImageStorageForPresentation).good());
    OFCHECK(dataset4.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9.4").good());
    OFCHECK(dataset4.putAndInsertString(DCM_Modality, "DX").good());
    OFCHECK(dataset4.putAndInsertString(DCM_PatientOrientation, "A\\F").good());
    OFCHECK(dataset4.putAndInsertString(DCM_PositionerPrimaryAngle, "45").good());
    OFCHECK(dataset4.putAndInsertString(DCM_PositionerSecondaryAngle, "-45").good());
    OFCHECK(DSRCodedEntryValue("R-10202", "SRT", "frontal").writeSequence(dataset4, DCM_ViewCodeSequence).good());
    OFCHECK(dataset4.findAndGetSequenceItem(DCM_ViewCodeSequence, item1).good());
    if (item1 != NULL)
    {
        OFCHECK(item1->findOrCreateSequenceItem(DCM_ViewModifierCodeSequence, item2, -2).good());
        if (item2 != NULL)
            OFCHECK(DSRCodedEntryValue("4711", "99TEST", "some strange modifier").writeSequenceItem(*item2, DCM_ViewModifierCodeSequence).good());
        OFCHECK(item1->findOrCreateSequenceItem(DCM_ViewModifierCodeSequence, item2, -2).good());
        if (item2 != NULL)
            OFCHECK(DSRCodedEntryValue("4711b", "99TEST", "some even more strange modifier").writeSequenceItem(*item2, DCM_ViewModifierCodeSequence).good());
    }
    /* add two image groups */
    TID1600_ImageLibrary::ConceptNameList descriptors;
    descriptors.push_back(CODE_DCM_Modality);
    descriptors.push_back(CODE_DCM_TargetRegion);
    OFCHECK(library.isValid());
    OFCHECK(library.hasImageLibrary());
    OFCHECK(library.addImageGroup().good());
    OFCHECK(library.addImageEntry(dataset1, TID1600_ImageLibrary::withoutSelectedDescriptors, descriptors).good());
    OFCHECK(library.addImageGroupDescriptors(dataset1, TID1600_ImageLibrary::withSelectedDescriptors, descriptors).good());
    OFCHECK(library.addImageGroup().good());
    OFCHECK(library.addImageEntry(dataset2, TID1600_ImageLibrary::withAllDescriptors).good());
    OFCHECK(library.setPETImageRadionuclide(CID4020_PETRadionuclide::_18_Fluorine).good());
    OFCHECK(library.setPETImageRadiopharmaceuticalAgent(CID4021_PETRadiopharmaceutical::Fluorodeoxyglucose_F18).good());
    OFCHECK(library.setPETImageRadiopharmaceuticalStartDateTime("20151212").good());
    OFCHECK(library.setPETImageRadiopharmaceuticalVolume(DSRNumericMeasurementValue("99.9", CODE_UCUM_cm3)).good());
    OFCHECK(library.setPETImageRadionuclideTotalDose(DSRNumericMeasurementValue("9999", CODE_UCUM_Bq)).good());
    OFCHECK(library.addImageEntry(dataset1, TID1600_ImageLibrary::withAllDescriptors).good());
    OFCHECK(library.setPETImageRadionuclide(CID4020_PETRadionuclide::_18_Fluorine).bad());
    OFCHECK(library.addImageEntry(dataset3, TID1600_ImageLibrary::withoutDescriptors).good());
    OFCHECK(library.addImageEntry(dataset4, TID1600_ImageLibrary::withAllDescriptors).good());
    /* the following two calls should fail */
    OFCHECK(library.addImageGroupDescriptors(dataset3, TID1600_ImageLibrary::withoutDescriptors).bad());
    OFCHECK(library.addImageGroupDescriptors(dataset3, TID1600_ImageLibrary::withSelectedDescriptors, TID1600_ImageLibrary::ConceptNameList()).bad());
    OFCHECK(library.addImageGroupDescriptors(dataset3, TID1600_ImageLibrary::withAllDescriptors).good());
    /* check modality code of most recently added entry */
    DSRCodedEntryValue modality;
    OFCHECK(library.getImageEntryModality(modality).good());
    OFCHECK(modality == CODE_DCM_DigitalRadiography);
    /* try to add another invocation of TID 1602 */
    OFCHECK(library.addImageGroupDescriptors(dataset4, TID1600_ImageLibrary::withAllDescriptors).bad());
    /* create another group for testing the "move common descriptors" method */
    OFCHECK(library.addImageGroup().good());
    OFCHECK(library.addImageEntry(dataset1, TID1600_ImageLibrary::withAllDescriptors).good());
    OFCHECK(dataset1.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.8.9.10").good());
    OFCHECK(dataset1.putAndInsertString(DCM_PixelSpacing, "1.0\\1.0").good());
    OFCHECK(library.addImageEntry(dataset1, TID1600_ImageLibrary::withAllDescriptors).good());

    /* check number of expected content items */
    OFCHECK_EQUAL(library.countNodes(), 100);

    /* move common descriptors to group level */
    OFCHECK(library.moveCommonImageDescriptorsToImageGroups() == EC_Normal);
    OFCHECK(library.moveCommonImageDescriptorsToImageGroups() == CMR_EC_NoImageLibraryEntryDescriptorsToBeMoved);

    /* check number of expected content items (again) */
    OFCHECK_EQUAL(library.countNodes(), 84);

    /* output content of the tree (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        library.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                            DSRTypes::PF_printNodeID | DSRTypes::PF_indicateEnhancedEncodingMode | DSRTypes::PF_printAnnotation |
                            DSRTypes::PF_printLongSOPClassName);
    }

    /* empty template is not valid */
    library.clear();
    OFCHECK(!library.isValid());
    OFCHECK(!library.hasImageLibrary());
    /* cannot add image group to empty template */
    OFCHECK(library.addImageGroup().bad());
    /* try again... */
    OFCHECK(library.createNewImageLibrary().good());
    OFCHECK(library.isValid());
    OFCHECK(library.hasImageLibrary());
    OFCHECK(library.addImageGroup().good());
}


// get annotations of the child nodes of the root (separated by ", ")
static OFString getAnnotationsOfChildNodes(TID2010_KeyObjectSelection &kos)
{
    OFString result;
    if ((kos.gotoRoot() > 0) && (kos.gotoChild() > 0))
    {
        do {
            if (!result.empty())
                result += ", ";
            result += kos.getCurrentContentItem().getAnnotationText();
        } while (kos.gotoNext() > 0);
    }
    return result;
}


OFTEST(dcmsr_TID2010_KeyObjectSelection)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    TID2010_KeyObjectSelection kos(CMR_CID7010::OfInterest);
    DSRCodedEntryValue title;
    /* check initial settings */
    OFCHECK(!kos.isValid());
    OFCHECK(kos.getDocumentTitle(title).good());
    OFCHECK(title == CODE_DCM_OfInterest);
    OFCHECK(kos.compareTemplateIdentication("2010", "DCMR"));
    OFCHECK(!kos.hasDocumentTitleModifier());
    OFCHECK(!kos.hasProcedureCode());
    OFCHECK(!kos.hasKeyObjectDescription());
    OFCHECK(!kos.hasObjectReferences());
    OFCHECK_EQUAL(getAnnotationsOfChildNodes(kos), "TID 2010 - Row 5, TID 2010 - Row 6");
    /* the document title "Manifest with Description" is not yet supported */
    TID2010_KeyObjectSelection kos2(CMR_CID7010::ManifestWithDescription);
    OFCHECK(kos2.isEmpty());
    OFCHECK(kos2.createNewKeyObjectSelection(CMR_CID7010::ManifestWithDescription) == CMR_EC_UnsupportedDocumentTitle);
    OFCHECK(kos2.isEmpty());
    OFCHECK(kos2.setKeyObjectDescription("no document") == CMR_EC_NoKeyObjectSelection);
    OFCHECK(kos2.addPersonObserver(TID2010_KeyObjectSelection::PersonObserver("Doe^Jane")) == CMR_EC_NoKeyObjectSelection);
    /* create a new document */
    OFCHECK(kos.createNewKeyObjectSelection(CMR_CID7010::RejectedForQualityReasons).good());
    OFCHECK(kos.getDocumentTitle(title).good());
    OFCHECK(title == CODE_DCM_RejectedForQualityReasons);
    /* add content items in reverse order of the template table */
    OFCHECK(kos.addCompositeReference(DSRCompositeReferenceValue(UID_EncapsulatedPDFStorage, "1.2.3.4.5.6.7.1")).good());
    OFCHECK(kos.addWaveformReference(DSRWaveformReferenceValue(UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.2")).good());
    OFCHECK(kos.addImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.3")).good());
    OFCHECK(kos.setKeyObjectDescription("Some description").good());
    OFCHECK(kos.addPersonObserver(TID2010_KeyObjectSelection::PersonObserver("Doe^Jane")).good());
    OFCHECK(kos.addDeviceObserver(TID2010_KeyObjectSelection::DeviceObserver("1.2.3.4.5.6.7.8")).good());
    OFCHECK(kos.setLanguage(CID5000_Language::English_US).good());
    OFCHECK(kos.addProcedureCode(DSRCodedEntryValue("4711", "99TEST", "Some procedure")).good());
    OFCHECK(kos.setDocumentTitleModifier(CMR_CID7011::MotionBlur).good());
    OFCHECK(kos.addDocumentTitleModifier(DSRCodedEntryValue("0815", "99TEST", "Some modifier")).good());
    OFCHECK(kos.addDocumentTitleModifier(DSRCodedEntryValue("0816", "99TEST", "Another modifier")).good());
    OFCHECK_EQUAL(getAnnotationsOfChildNodes(kos), "TID 2010 - Row 2, TID 2010 - Row 2, TID 2010 - Row 3, TID 2010 - Row 4b, "
        "TID 2010 - Row 5, TID 2010 - Row 6, TID 2010 - Row 6, TID 2010 - Row 7, TID 2010 - Row 10, TID 2010 - Row 9, TID 2010 - Row 8");
    /* replace values of existing content items */
    OFCHECK(kos.setDocumentTitleModifier(CMR_CID7011::Positioning).good());
    OFCHECK(kos.setKeyObjectDescription("Another description").good());
    OFCHECK_EQUAL(kos.countNodes(), 12);
    OFCHECK(kos.hasDocumentTitleModifier());
    OFCHECK(kos.hasProcedureCode());
    OFCHECK(kos.hasKeyObjectDescription());
    OFCHECK(kos.hasObjectReferences());
    OFCHECK(kos.isValid());
    /* check some error cases */
    OFCHECK(kos.setDocumentTitleModifier(CMR_CID7012::Series) == CMR_EC_WrongDocumentTitle);
    OFCHECK(kos.addDocumentTitleModifier(DSRCodedEntryValue()) == EC_IllegalParameter);
    OFCHECK(kos.addDocumentTitleModifier(DSRCodedEntryValue("08\\17", "99TEST", "Invalid modifier", DSRTypes::CVT_auto, OFFalse /*check*/)) == SR_EC_InvalidValue);
    OFCHECK(kos.addProcedureCode(DSRCodedEntryValue("4712", "99\\TEST", "Invalid procedure", DSRTypes::CVT_auto, OFFalse /*check*/)) == SR_EC_InvalidValue);
    OFCHECK(kos.setKeyObjectDescription("") == EC_IllegalParameter);
    OFCHECK(kos.addImageReference(DSRImageReferenceValue()) == EC_IllegalParameter);
    OFCHECK(kos.addImageReference(DSRImageReferenceValue(UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.4", OFFalse /*check*/)) == SR_EC_InvalidValue);
    OFCHECK(kos.addWaveformReference(DSRWaveformReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.5", OFFalse /*check*/)) == SR_EC_InvalidValue);
    OFCHECK(kos.addCompositeReference(DSRCompositeReferenceValue("1.2.3.4.5.6.7.x", "1.2.3.4.5.6.7.6", OFFalse /*check*/)) == SR_EC_InvalidValue);
    OFCHECK_EQUAL(kos.countNodes(), 12);

    /* add references to objects from a dataset */
    DcmDataset dataset;
    OFCHECK(kos.addObjectReference(dataset).bad());
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_MRImageStorage).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPInstanceUID, "1.2.3.4.5.6.7.11").good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Image);
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_GeneralAudioWaveformStorage).good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Waveform);
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_GrayscaleSoftcopyPresentationStateStorage).good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Composite);
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_SurfaceSegmentationStorage).good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Composite);
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, UID_DICONDE_UltrasoundWaveformStorage).good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Composite);
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, "1.2.3.4.5.6.7.99").good());
    OFCHECK(kos.addObjectReference(dataset).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Composite);
    OFCHECK(kos.addObjectReference(dataset, TID2010_KeyObjectSelection::ImageObject) == SR_EC_InvalidValue);
    /* add a reference to selected frames of an image with a presentation state */
    DSRImageReferenceValue imageRef(UID_UltrasoundMultiframeImageStorage, "1.2.3.4.5.6.7.21", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.4.5.6.7.22");
    imageRef.getFrameList().addItem(2);
    imageRef.getFrameList().addItem(5);
    OFCHECK(kos.addImageReference(imageRef).good());
    OFCHECK_EQUAL(kos.getCurrentContentItem().getImageReference().getFrameList().getNumberOfItems(), 2);
    OFCHECK_EQUAL(kos.getCurrentContentItem().getImageReference().getPresentationState().getSOPInstanceUID(), "1.2.3.4.5.6.7.22");
    /* an invalid reference to a presentation state is rejected (and not silently ignored) */
    OFCHECK(kos.addImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.23", UID_CTImageStorage, "1.2.3.4.5.6.7.24", OFFalse /*check*/)) == SR_EC_InvalidValue);
    /* identical references are not added again (which is regarded as successful) */
    OFCondition status = kos.addImageReference(imageRef);
    OFCHECK(status.good());
    OFCHECK(status == CMR_EC_DuplicateObjectReference);
    OFCHECK(kos.addImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.3")) == CMR_EC_DuplicateObjectReference);
    OFCHECK(kos.addWaveformReference(DSRWaveformReferenceValue(UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.2")) == CMR_EC_DuplicateObjectReference);
    OFCHECK(kos.addCompositeReference(DSRCompositeReferenceValue(UID_EncapsulatedPDFStorage, "1.2.3.4.5.6.7.1")) == CMR_EC_DuplicateObjectReference);
    OFCHECK(kos.addObjectReference(dataset) == CMR_EC_DuplicateObjectReference);
    OFCHECK_EQUAL(kos.countNodes(), 19);
    /* but a reference to other frames of the same image is added */
    imageRef.getFrameList().addItem(7);
    OFCHECK(kos.addImageReference(imageRef) == EC_Normal);
    OFCHECK_EQUAL(kos.countNodes(), 20);
    OFCHECK(kos.isValid());

    /* try to insert the root template into an SR document */
    DSRDocument doc;
    OFCHECK(doc.setTreeFromRootTemplate(kos, OFTrue /*expandTree*/).good());
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_KeyObjectSelectionDocument);
    OFCHECK(doc.isValid());
    OFCHECK(doc.getTree().hasConstraintChecker());
    /* an invalid root template is rejected by default (and the document tree remains unchanged) */
    TID2010_KeyObjectSelection kos3(CMR_CID7010::OfInterest);
    OFCHECK(!kos3.isValid());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 22);
    OFCHECK(doc.setTreeFromRootTemplate(kos3, OFTrue /*expandTree*/) == SR_EC_InvalidTemplateStructure);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 22);
    /* unless the check is disabled */
    OFCHECK(doc.setTreeFromRootTemplate(kos3, OFTrue /*expandTree*/, OFFalse /*checkTemplate*/).good());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 1);
    OFCHECK(doc.setTreeFromRootTemplate(kos, OFTrue /*expandTree*/).good());
    /* add all referenced objects to the evidence sequence (required for this IOD) */
    OFList<DSRCompositeReferenceValue> objectList;
    doc.getTree().collectReferencedCompositeObjects(objectList);
    OFCHECK_EQUAL(objectList.size(), 6);
    for (OFListConstIterator(DSRCompositeReferenceValue) iter = objectList.begin(); iter != objectList.end(); ++iter)
        OFCHECK(doc.getCurrentRequestedProcedureEvidence().addItem("1.2.3.4.5.6.7.100", "1.2.3.4.5.6.7.101", iter->getSOPClassUID(), iter->getSOPInstanceUID()).good());
    OFCHECK(doc.checkEvidence().good());
    /* write the SR document to a dataset */
    DcmDataset outputDataset;
    OFCHECK(doc.write(outputDataset).good());
    /* the type of the referenced object can also be specified (without checking it) */
    OFCHECK(kos.addObjectReference(dataset, TID2010_KeyObjectSelection::ImageObject, OFFalse /*check*/).good());
    OFCHECK(kos.getCurrentContentItem().getValueType() == DSRTypes::VT_Image);
    OFCHECK_EQUAL(kos.countNodes(), 21);

    /* "Best In Set" requires the document title modifier from CID 7012 */
    OFCHECK(kos.createNewKeyObjectSelection(CMR_CID7010::BestInSet).good());
    OFCHECK(kos.addImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.3")).good());
    OFCHECK(!kos.isValid());
    OFCHECK(kos.setDocumentTitleModifier(CMR_CID7011::MotionBlur) == CMR_EC_WrongDocumentTitle);
    OFCHECK(kos.setDocumentTitleModifier(CMR_CID7012::Series).good());
    OFCHECK(kos.isValid());
    OFCHECK_EQUAL(getAnnotationsOfChildNodes(kos), "TID 2010 - Row 4, TID 2010 - Row 5, TID 2010 - Row 6, TID 2010 - Row 8");

    /* output content of both the tree and the SR document (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        kos.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                        DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
        COUT << "---" << OFendl;
        doc.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                        DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


// create a dataset with the UIDs of a (referenced) composite object
static void createCompositeObject(DcmDataset &dataset,
                                  const char *sopClassUID,
                                  const char *sopInstanceUID,
                                  const char *seriesInstanceUID,
                                  const char *studyInstanceUID)
{
    dataset.clear();
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, sopClassUID).good());
    OFCHECK(dataset.putAndInsertString(DCM_SOPInstanceUID, sopInstanceUID).good());
    OFCHECK(dataset.putAndInsertString(DCM_SeriesInstanceUID, seriesInstanceUID).good());
    OFCHECK(dataset.putAndInsertString(DCM_StudyInstanceUID, studyInstanceUID).good());
}


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRKeyObjectSelectionDocumentIOD kos;
    /* check initial settings */
    OFCHECK_EQUAL(kos.getDocumentType(), DSRTypes::DT_KeyObjectSelectionDocument);
    OFCHECK(!kos.hasTemplateContent());
    OFCHECK(!kos.isValid());
    /* create a new document */
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.hasTemplateContent());
    OFCHECK(!kos.isValid());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 1);
    /* the document title "Manifest with Description" is not yet supported */
    DSRKeyObjectSelectionDocumentIOD kos2;
    OFCHECK(kos2.createNewDocument(CMR_CID7010::ManifestWithDescription) == CMR_EC_UnsupportedDocumentTitle);
    OFCHECK(!kos2.hasTemplateContent());
    /* add references to objects from two series of the same study */
    DcmDataset object;
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.addObjectReference(object).good());
    createCompositeObject(object, UID_MRImageStorage, "1.2.3.4.5.6.7.12", "1.2.3.4.5.6.7.102", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.addObjectReference(object).good());
    createCompositeObject(object, UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.13", "1.2.3.4.5.6.7.102", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfStudies(), 1);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
    /* referencing the same object twice adds neither a content item nor an entry to the evidence */
    const size_t numNodes = kos.getTemplateContent().countNodes();
    OFCondition status = kos.addObjectReference(object);
    OFCHECK(status.good());
    OFCHECK(status == CMR_EC_DuplicateObjectReference);
    OFCHECK_EQUAL(kos.getTemplateContent().countNodes(), numNodes);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
    /* nothing is added if one of the steps fails */
    createCompositeObject(object, UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.14", "1.2.3.4.5.6.7.102", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.addObjectReference(object, TID2010_KeyObjectSelection::ImageObject) == SR_EC_InvalidValue);
    OFCHECK(object.putAndInsertString(DCM_StudyInstanceUID, "").good());
    OFCHECK(kos.addObjectReference(object).bad());
    /* an object that is already referenced in a different series is rejected */
    createCompositeObject(object, UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.13", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.addObjectReference(object) == SR_EC_SOPInstanceInDifferentSeries);
    OFCHECK_EQUAL(kos.getTemplateContent().countNodes(), numNodes);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
    OFCHECK(kos.isValid());
    /* use the template class for further content items */
    OFCHECK(kos.getTemplateContent().setKeyObjectDescription("Some description").good());
    OFCHECK(kos.getTemplateContent().addPersonObserver(TID2010_KeyObjectSelection::PersonObserver("Doe^Jane")).good());
    /* set some patient and study data (methods of the base class) */
    OFCHECK(kos.setPatientName("Doe^John").good());
    OFCHECK(kos.setStudyDescription("Some study").good());
    OFCHECK(kos.createNewSeriesInStudy("1.2.3.4.5.6.7.100").good());
    /* write the document to a dataset (the template content is transferred first) */
    DcmDataset dataset;
    OFCHECK(kos.write(dataset).good());
    OFCHECK(!kos.getDocumentTree().isEmpty());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 7);
    OFCHECK(kos.isValid());
    /* referencing an already referenced object again does not modify the template content */
    createCompositeObject(object, UID_TwelveLeadECGWaveformStorage, "1.2.3.4.5.6.7.13", "1.2.3.4.5.6.7.102", "1.2.3.4.5.6.7.100");
    OFCHECK(kos.isSynchronized());
    OFCHECK(kos.addObjectReference(object) == CMR_EC_DuplicateObjectReference);
    OFCHECK(kos.isSynchronized());
    /* references added with the template class are not listed in the evidence */
    OFCHECK(kos.getTemplateContent().addImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.15")).good());
    DcmDataset dataset2;
    OFCHECK(kos.write(dataset2) == SR_EC_IncompleteEvidence);
    OFCHECK(kos.getCurrentRequestedProcedureEvidence().addItem("1.2.3.4.5.6.7.100", "1.2.3.4.5.6.7.101", UID_CTImageStorage, "1.2.3.4.5.6.7.15").good());
    OFCHECK(kos.write(dataset2).good());

    /* read the document from the first dataset */
    DSRKeyObjectSelectionDocumentIOD kos3;
    OFCHECK(kos3.read(dataset).good());
    OFCHECK(!kos3.hasTemplateContent());
    OFCHECK(kos3.isValid());
    OFCHECK_EQUAL(kos3.getDocumentTree().countNodes(), 7);
    OFCHECK_EQUAL(kos3.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 3);
    OFString value;
    OFCHECK(kos3.getPatientName(value).good());
    OFCHECK_EQUAL(value, "Doe^John");
    OFCHECK(kos3.getStudyInstanceUID(value).good());
    OFCHECK_EQUAL(value, "1.2.3.4.5.6.7.100");
    /* a read-only access to the (empty) template content does not affect writing */
    OFCHECK(!kos3.getTemplateContent().hasObjectReferences());
    DcmDataset dataset3;
    OFCHECK(kos3.write(dataset3).good());
    OFCHECK_EQUAL(kos3.getDocumentTree().countNodes(), 7);

    /* output content of the document (in debug mode only) */
    if (DCM_dcmsrCmrLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
    {
        kos.print(COUT, DSRTypes::PF_printTemplateIdentification | DSRTypes::PF_printAllCodes | DSRTypes::PF_printSOPInstanceUID |
                        DSRTypes::PF_printNodeID | DSRTypes::PF_printAnnotation | DSRTypes::PF_printLongSOPClassName);
    }
}


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_readOtherDocuments)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create a document of another type */
    DSRDocument doc(DSRTypes::DT_BasicTextSR);
    OFCHECK(doc.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("121060", "DCM", "History")).good());
    DcmDataset dataset;
    OFCHECK(doc.write(dataset).good());
    /* reading it with the IOD class fails */
    DSRKeyObjectSelectionDocumentIOD kos;
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCondition status = kos.read(dataset);
    OFCHECK(status == SR_IOD_EC_WrongDocumentType);
    OFCHECK(!kos.hasTemplateContent());
    OFCHECK(kos.getDocumentTree().isEmpty());
    /* a dataset without SOP Class UID is rejected by the base class */
    OFCHECK(dataset.putAndInsertString(DCM_SOPClassUID, "").good());
    status = kos.read(dataset);
    OFCHECK(status.bad());
    OFCHECK(status != SR_IOD_EC_WrongDocumentType);

    /* create a key object selection document with a title that is not contained in CID 7010 */
    DSRDocument doc2(DSRTypes::DT_KeyObjectSelectionDocument);
    OFCHECK(doc2.getTree().addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(doc2.getTree().getCurrentContentItem().setConceptName(DSRCodedEntryValue("4711", "99TEST", "Some title")).good());
    OFCHECK(doc2.getTree().addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRTypes::AM_belowCurrent) > 0);
    OFCHECK(doc2.getTree().getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.5.6.7.11")).good());
    OFCHECK(doc2.getCurrentRequestedProcedureEvidence().addItem("1.2.3.4.5.6.7.100", "1.2.3.4.5.6.7.101", UID_CTImageStorage, "1.2.3.4.5.6.7.11").good());
    DcmDataset dataset2;
    OFCHECK(doc2.write(dataset2).good());
    /* reading it with the IOD class only reports a warning (since CID 7010 is extensible) */
    OFCHECK(kos.read(dataset2).good());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 2);

#ifdef WITH_LIBXML
    /* the same applies to reading from XML */
    OFString filename;
    if (OFTempFile::createFile(filename, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrcmr_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        STD_NAMESPACE ofstream stream(filename.c_str());
        OFCHECK(doc.writeXML(stream).good());
        stream.close();
        status = kos.readXML(filename);
        OFCHECK(status == SR_IOD_EC_WrongDocumentType);
        OFCHECK(kos.getDocumentTree().isEmpty());
        stream.open(filename.c_str());
        OFCHECK(doc2.writeXML(stream).good());
        stream.close();
        OFCHECK(kos.readXML(filename).good());
        OFCHECK_EQUAL(kos.getDocumentType(), DSRTypes::DT_KeyObjectSelectionDocument);
        OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 2);
        OFStandard::deleteFile(filename);
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_PARTIALLY_SKIPPED("libxml");
#endif
}


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_transferTemplateContent)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRKeyObjectSelectionDocumentIOD kos;
    DcmDataset object;
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(!kos.isSynchronized());
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK(!kos.isSynchronized());
    /* the template content is transferred automatically when accessing the document tree */
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 2);
    OFCHECK(kos.isSynchronized());
    /* any access to the template content is regarded as a modification */
    OFCHECK(kos.getTemplateContent().setKeyObjectDescription("Some description").good());
    OFCHECK(!kos.isSynchronized());
    /* the template content is also transferred when checking the document */
    OFCHECK(kos.isValid());
    OFCHECK(kos.isSynchronized());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 3);
    OFCHECK(kos.getTemplateContent().hasKeyObjectDescription());
    OFCHECK(!kos.isSynchronized());
    OFCHECK(kos.checkEvidence().good());
    OFCHECK(kos.isSynchronized());
    OFCHECK(kos.getTemplateContent().hasKeyObjectDescription());
    OFCHECK_EQUAL(kos.getDocument().getDocumentType(), DSRTypes::DT_KeyObjectSelectionDocument);
    OFCHECK(kos.isSynchronized());
    /* the document tree can be copied to another document, e.g. for modifying it */
    DSRDocument doc;
    OFCHECK(doc.setTree(kos.getDocumentTree()).good());
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_KeyObjectSelectionDocument);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 3);
    /* after reading a document, the template content is empty */
    DcmDataset dataset;
    OFCHECK(kos.write(dataset).good());
    OFCHECK(kos.read(dataset).good());
    OFCHECK(!kos.hasTemplateContent());
    OFCHECK(!kos.isSynchronized());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 3);
    /* i.e. accessing it does not replace the document tree */
    OFCHECK(!kos.getTemplateContent().hasKeyObjectDescription());
    OFCHECK_EQUAL(kos.getDocumentTree().countNodes(), 3);
    OFCHECK(!kos.isSynchronized());
    OFCHECK(kos.isValid());
}


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_checkPatientOfObjects)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRKeyObjectSelectionDocumentIOD kos;
    DcmDataset object1, object2, object3;
    createCompositeObject(object1, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    createCompositeObject(object2, UID_CTImageStorage, "1.2.3.4.5.6.7.12", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    createCompositeObject(object3, UID_CTImageStorage, "1.2.3.4.5.6.7.13", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(object1.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(object2.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(object3.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(object2.putAndInsertString(DCM_IssuerOfPatientID, "Hospital A").good());
    OFCHECK(object3.putAndInsertString(DCM_IssuerOfPatientID, "Hospital B").good());
    /* an object with a Patient ID is rejected if the patient is unknown in the document */
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.addObjectReference(object1) == SR_EC_CannotCheckPatientIdentity);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 0);
    /* the first issuer is remembered if there is none in the document */
    OFCHECK(kos.readStudyData(object1).good());
    OFCHECK(kos.addObjectReference(object1).good());
    OFCHECK(kos.addObjectReference(object2).good());
    OFCHECK(kos.addObjectReference(object3) == SR_EC_DifferentPatient);
    OFCHECK(kos.addObjectReference(object1) == CMR_EC_DuplicateObjectReference);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 2);
    /* this does not affect a new document, and neither does an object that is rejected */
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.readStudyData(object1).good());
    OFCHECK(object2.putAndInsertString(DCM_PatientID, "4712").good());
    OFCHECK(kos.addObjectReference(object2) == SR_EC_DifferentPatient);
    OFCHECK(kos.addObjectReference(object3).good());
}


// count all objects that are rejected by the consistency checks
// (the marked parts of the source code are used in the documentation, see kos.dox)
//! [counting checker]
class CountingConsistencyChecker
  : public DSRConsistencyChecker
{

  public:

    /* the variable has to exist as long as the checker is used */
    CountingConsistencyChecker(size_t &count)
      : Count(count)
    {
    }

    /* perform the default checks and count the errors */
    virtual OFCondition checkConsistency(const DSRDocument &document,
                                         DcmItem &dataset)
    {
        const OFCondition result = DSRConsistencyChecker::checkConsistency(document, dataset);
        if (result.bad())
            ++Count;
        return result;
    }

  private:

    size_t &Count;
};
//! [counting checker]


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_setConsistencyChecker)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRKeyObjectSelectionDocumentIOD kos;
    DcmDataset object;
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(object.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.readStudyData(object).good());
    OFCHECK(kos.addObjectReference(object).good());
    /* an object of a different patient is rejected, i.e. nothing is added */
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.12", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(object.putAndInsertString(DCM_PatientID, "4712").good());
    const size_t numNodes = kos.getTemplateContent().countNodes();
    OFCHECK(kos.addObjectReference(object) == SR_EC_DifferentPatient);
    OFCHECK_EQUAL(kos.getTemplateContent().countNodes(), numNodes);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 1);
    /* the same object is accepted if the checks are disabled */
    kos.disableConsistencyChecker();
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK_EQUAL(kos.getTemplateContent().countNodes(), numNodes + 1);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 2);
    /* the checker is still used after creating a new document */
    //! [use counting checker]
    size_t count = 0;
    DSRUniqueConsistencyChecker checker(new CountingConsistencyChecker(count));
    /* the pointer is moved, i.e. it is empty afterwards */
    kos.setConsistencyChecker(OFmove(checker));
    //! [use counting checker]
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.setPatientID("4712").good());
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK_EQUAL(count, 0);
    OFCHECK(kos.setPatientID("4711").good());
    OFCHECK(kos.addObjectReference(object) == SR_EC_DifferentPatient);
    OFCHECK_EQUAL(count, 1);
    /* the default checker also rejects the object, but does not count it */
    kos.restoreDefaultConsistencyChecker();
    OFCHECK(kos.addObjectReference(object) == SR_EC_DifferentPatient);
    OFCHECK_EQUAL(count, 1);
    /* an empty pointer also disables the checks */
    kos.setConsistencyChecker(DSRUniqueConsistencyChecker());
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK_EQUAL(count, 1);
    /* only accept objects of a single study */
    //! [use single study checker]
    kos.setConsistencyChecker(DSRUniqueConsistencyChecker(new DSRSingleStudyConsistencyChecker()));
    //! [use single study checker]
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.readStudyData(object).good());
    OFCHECK(kos.addObjectReference(object).good());
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.13", "1.2.3.4.5.6.7.201", "1.2.3.4.5.6.7.200");
    OFCHECK(object.putAndInsertString(DCM_PatientID, "4712").good());
    OFCHECK(kos.addObjectReference(object) == SR_EC_DifferentStudy);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 1);
}


// also take over attributes that are not supported by the base class
// (the marked parts of the source code are used in the documentation, see kos.dox)
//! [additional attributes]
class ExtendedKeyObjectSelectionDocument
  : public DSRKeyObjectSelectionDocumentIOD
{

  public:

    ExtendedKeyObjectSelectionDocument()
      : TagKeys({ DCM_PatientBirthTime, DCM_PatientComments }),
        Attributes()
    {
    }

    virtual void clear()
    {
        DSRKeyObjectSelectionDocumentIOD::clear();
        Attributes.clear();
    }

    /* this method is also called by read() */
    virtual OFCondition readStudyData(DcmItem &dataset,
                                      const size_t flags = 0)
    {
        /* attributes that are missing in the dataset are skipped */
        DcmDataset attributes;
        OFCondition result = copyAndConvertAttributes(dataset, TagKeys, flags, attributes);
        if (result.good())
            result = DSRKeyObjectSelectionDocumentIOD::readStudyData(dataset, flags);
        if (result.good())
            Attributes = attributes;
        return result;
    }

    virtual OFCondition write(DcmItem &dataset,
                              DcmStack *markedItems = NULL)
    {
        OFCondition result = DSRKeyObjectSelectionDocumentIOD::write(dataset, markedItems);
        /* also write a copy of each additional attribute */
        for (size_t i = 0; (i < TagKeys.size()) && result.good(); ++i)
        {
            if (Attributes.tagExists(TagKeys[i]))
                result = Attributes.findAndInsertCopyOfElement(TagKeys[i], &dataset, OFTrue /*replaceOld*/);
        }
        return result;
    }

  protected:

    /* do not mix data of different patients */
    virtual void clearPatientData()
    {
        DSRKeyObjectSelectionDocumentIOD::clearPatientData();
        Attributes.clear();
    }

  private:

    OFVector<DcmTagKey> TagKeys;
    DcmDataset Attributes;
};
//! [additional attributes]


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_additionalAttributes)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    OFString value;
    DcmDataset object, dataset;
    ExtendedKeyObjectSelectionDocument kos;
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(object.putAndInsertString(DCM_PatientID, "4711").good());
    OFCHECK(object.putAndInsertString(DCM_PatientBirthTime, "1200").good());
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos.readStudyData(object).good());
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK(kos.write(dataset).good());
    OFCHECK(dataset.findAndGetOFString(DCM_PatientBirthTime, value).good());
    OFCHECK_EQUAL(value, "1200");
    OFCHECK(!dataset.tagExists(DCM_PatientComments));
    /* the attributes are also kept when reading and writing the document */
    ExtendedKeyObjectSelectionDocument kos2;
    OFCHECK(kos2.read(dataset).good());
    OFCHECK(dataset.clear().good());
    OFCHECK(kos2.write(dataset).good());
    OFCHECK(dataset.findAndGetOFString(DCM_PatientBirthTime, value).good());
    OFCHECK_EQUAL(value, "1200");
    /* data of different patients is not mixed */
    DcmDataset patient;
    OFCHECK(patient.putAndInsertString(DCM_PatientID, "4712").good());
    OFCHECK(kos2.readPatientData(patient).good());
    OFCHECK(dataset.clear().good());
    OFCHECK(kos2.write(dataset).good());
    OFCHECK(!dataset.tagExists(DCM_PatientBirthTime));
    /* but it is kept if only the study is different */
    kos.createNewStudy();
    OFCHECK(dataset.clear().good());
    OFCHECK(kos.write(dataset).good());
    OFCHECK(dataset.tagExists(DCM_PatientBirthTime));
    /* a new document does not contain any of the attributes */
    OFCHECK(kos2.readStudyData(object).good());
    OFCHECK(kos2.createNewDocument(CMR_CID7010::OfInterest).good());
    OFCHECK(kos2.setPatientID("4711").good());
    OFCHECK(kos2.addObjectReference(object).good());
    OFCHECK(dataset.clear().good());
    OFCHECK(kos2.write(dataset).good());
    OFCHECK(!dataset.tagExists(DCM_PatientBirthTime));
    /* check whether the values are converted to the character set of the document */
    if (DcmSpecificCharacterSet::isSupportedCharacterSet("ISO_IR 100"))
    {
        OFCHECK(object.putAndInsertString(DCM_SpecificCharacterSet, "ISO_IR 100").good());
        OFCHECK(object.putAndInsertString(DCM_PatientComments, "K\366ln").good());
        OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
        OFCHECK(kos.setSpecificCharacterSetType(DSRTypes::CS_UTF8).good());
        OFCHECK(kos.readStudyData(object, DSRTypes::RF_convertCharacterSet).good());
        OFCHECK(kos.addObjectReference(object).good());
        OFCHECK(dataset.clear().good());
        OFCHECK(kos.write(dataset).good());
        OFCHECK(dataset.findAndGetOFString(DCM_SpecificCharacterSet, value).good());
        OFCHECK_EQUAL(value, "ISO_IR 192");
        OFCHECK(dataset.findAndGetOFString(DCM_PatientComments, value).good());
        OFCHECK_EQUAL(value, "K\303\266ln");
    }
}


OFTEST(dcmsr_KeyObjectSelectionDocumentIOD_addObjectWithUnexpectedVR)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DSRKeyObjectSelectionDocumentIOD kos;
    OFCHECK(kos.createNewDocument(CMR_CID7010::OfInterest).good());
    const size_t numNodes = kos.getTemplateContent().countNodes();
    /* an object is rejected if any of its UIDs cannot be used because of its VR, i.e. nothing is added */
    const DcmTagKey tagKeys[] = { DCM_StudyInstanceUID, DCM_SeriesInstanceUID, DCM_SOPClassUID, DCM_SOPInstanceUID };
    const Uint8 bytes[] = { 0x31, 0x2e, 0x32, 0x00 };
    for (size_t i = 0; i < sizeof(tagKeys) / sizeof(tagKeys[0]); ++i)
    {
        DcmDataset object;
        createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
        OFCHECK(object.putAndInsertUint8Array(DcmTag(tagKeys[i], EVR_OB), bytes, sizeof(bytes)).good());
        OFCHECK(kos.addObjectReference(object) == SR_EC_InvalidValue);
    }
    OFCHECK_EQUAL(kos.getTemplateContent().countNodes(), numNodes);
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 0);
    /* but a UID with another string VR is accepted */
    DcmDataset object;
    createCompositeObject(object, UID_CTImageStorage, "1.2.3.4.5.6.7.11", "1.2.3.4.5.6.7.101", "1.2.3.4.5.6.7.100");
    OFCHECK(object.putAndInsertString(DcmTag(DCM_SOPInstanceUID, EVR_LO), "1.2.3.4.5.6.7.11").good());
    OFCHECK(kos.addObjectReference(object).good());
    OFCHECK_EQUAL(kos.getCurrentRequestedProcedureEvidence().getNumberOfInstances(), 1);
}


OFTEST(dcmsr_CMR_SRNumericMeasurementValue)
{
    CMR_SRNumericMeasurementValue numValue;
    /* set coded entry from context group and check the value */
    OFCHECK(numValue.setNumericValueQualifier(CID42_NumericValueQualifier(CMR_CID42::NotANumber, OFTrue /*enhancedEncodingMode*/)).good());
    OFCHECK(numValue.getNumericValueQualifier() == CODE_DCM_NotANumber);
    OFCHECK(numValue.getNumericValueQualifier().usesEnhancedEncodingMode());
    OFCHECK(numValue.isValid());
    /* set coded entry from context group (using its type) and check the value */
    OFCHECK(numValue.setNumericValueQualifier(CMR_CID42::ValueUnknown).good());
    OFCHECK(numValue.getNumericValueQualifier() == CODE_DCM_ValueUnknown);
    OFCHECK(!numValue.getNumericValueQualifier().usesEnhancedEncodingMode());
    OFCHECK(numValue.isValid());
    /* set numeric measurement value to tree node */
    DSRNumTreeNode numNode(DSRTypes::RT_hasProperties);
    OFCHECK(numNode.setValue(numValue, OFTrue /*check*/).good());
    /* set coded entry that is not part of the context group */
    OFCHECK(numValue.setNumericValueQualifier(DSRBasicCodedEntry("0815", "99TEST", "Some test code"), OFTrue /*check*/) == SR_EC_CodedEntryNotInContextGroup);
    OFCHECK(numValue.isValid());
    OFCHECK(numValue.setNumericValueQualifier(DSRBasicCodedEntry("0815", "99TEST", "Some test code"), OFFalse /*check*/).good());
    OFCHECK(!numValue.isValid());
    /* check assignment operator */
    numValue = DSRNumericMeasurementValue(CODE_DCM_NotANumber);
    OFCHECK(numValue.isValid());
}


OFTEST(dcmsr_CMR_SRNumericMeasurementValueWithUnits_baselineGroup)
{
    /* start without a numeric value (but with a value qualifier) */
    CMR_SRNumericMeasurementValueWithUnits<CMR_CID7181> numValue(CMR_CID42::NotANumber);
    OFCHECK(numValue.isEmpty());
    OFCHECK(numValue.isValid());
    OFCHECK(numValue.getNumericValue().empty());
    OFCHECK(numValue.getMeasurementUnit().isEmpty());
    OFCHECK(!numValue.getNumericValueQualifier().isEmpty());
    /* set numeric value and measurement unit (from given context group) */
    OFCHECK(numValue.setValue("999", CMR_CID7181::Counts).good());
    OFCHECK(!numValue.isEmpty());
    OFCHECK(numValue.isValid());
    OFCHECK_EQUAL(numValue.getNumericValue(), "999");
    OFCHECK_EQUAL(numValue.getMeasurementUnit(), CMR_CID7181::getCodedEntry(CMR_CID7181::Counts));
    /* set coded entry that is not part of the context group */
    OFCHECK(numValue.setNumericValueQualifier(DSRBasicCodedEntry("0815", "99TEST", "Some test code"), OFTrue /*check*/).bad());
}


OFTEST(dcmsr_CMR_SRNumericMeasurementValueWithUnits_definedGroup)
{
    /* start with a numeric value that has an unknown measurement unit */
    const DSRCodedEntryValue validUnit(CMR_CID7181::getCodedEntry(CMR_CID7181::Counts));
    const DSRCodedEntryValue validQualifier(CMR_CID42::getCodedEntry(CMR_CID42::MeasurementFailure));
    const DSRCodedEntryValue invalidUnit("0815", "99TEST", "Some test code");
    const DSRCodedEntryValue invalidQualifier("4711", "99TEST", "Some other test code");
    CMR_SRNumericMeasurementValueWithUnits<CMR_CID7181, OFTrue /*T_DefinedGroup*/> numValue("1.5", invalidUnit);
    /* coded entry is not part of the defined context group (i.e. not set)*/
    OFCHECK(numValue.isEmpty());
    OFCHECK(numValue.isValid());
    /* try with a valid (defined) measurement unit */
    OFCHECK(numValue.setValue("1.5", CMR_CID7181::Counts).good());
    OFCHECK(numValue.isValid());
    /* try to disable the (extended) validity check */
    OFCHECK(numValue.setValue("1.5", invalidUnit, invalidQualifier, OFFalse /*check*/).good());
    OFCHECK(!numValue.isValid());
    OFCHECK(numValue.isComplete());
    OFCHECK_EQUAL(numValue.getMeasurementUnit(), invalidUnit);
    /* finally, set the measurement unit and value qualifier manually */
    OFCHECK(numValue.setMeasurementUnit(validUnit).good());
    OFCHECK(numValue.setNumericValueQualifier(validQualifier).good());
    OFCHECK(numValue.isValid());
}
