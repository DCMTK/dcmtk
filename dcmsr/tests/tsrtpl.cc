/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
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
 *    test program for classes DSRRootTemplate and DSRSubTemplate
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmsr/dsrdoc.h"
#include "dcmtk/dcmsr/dsrdocst.h"
#include "dcmtk/dcmsr/dsrrtpl.h"
#include "dcmtk/dcmsr/dsrstpl.h"
#include "dcmtk/dcmsr/dsrreftn.h"


/* minimal test class for root template (Basic Diagnostic Imaging Report) */
class SRTestTemplate2000
  : public DSRRootTemplate
{

  public:

    SRTestTemplate2000()
      : DSRRootTemplate(DT_BasicTextSR, "2000", "DCMR", UID_DICOMContentMappingResource)
    {
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container) > 0);
    }
};

/* minimal test class for sub-template (Person Observer Identifying Attributes) */
class SRTestTemplate1003
  : public DSRSubTemplate
{

  public:

    SRTestTemplate1003()
      : DSRSubTemplate("1003", "DCMR")
    {
        setExtensible();
        /* make sure that at least the PNAME content item is there */
        OFCHECK(addContentItem(RT_unknown, VT_PName, DSRCodedEntryValue("121008", "DCM", "Person Observer Name")).good());
    }
};

/* minimal test class for sub-template that starts with an included template (Observer Context) */
class SRTestTemplate1002
  : public DSRSubTemplate
{

  public:

    SRTestTemplate1002()
      : DSRSubTemplate("1002", "DCMR")
    {
        /* include sub-template as the first content item */
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplate1003()), AM_afterCurrent, RT_hasObsContext).good());
    }
};

/* minimal test class for sub-template (Planar ROI Measurements) */
class SRTestTemplate1410
  : public DSRSubTemplate
{

  public:

    SRTestTemplate1410()
      : DSRSubTemplate("1410", "DCMR")
    {
        setExtensible();
        setOrderSignificant();
        /* make sure that at least the "root" CONTAINER is there */
        OFCHECK(addContentItem(RT_unknown, VT_Container, DSRCodedEntryValue("125007", "DCM", "Measurement Group")).good());
        /* ... and two mandatory child nodes */
        OFCHECK(addChildContentItem(RT_hasObsContext, VT_Text, DSRCodedEntryValue("112039", "DCM", "Tracking Identifier")).good());
        OFCHECK(addContentItem(RT_hasObsContext, VT_UIDRef, DSRCodedEntryValue("112040", "DCM", "Tracking Unique Identifier")).good());
    }
};

/* minimal test class for root template with included templates (Measurement Report) */
class SRTestTemplate1500
  : public DSRRootTemplate
{

  public:

    SRTestTemplate1500()
      : DSRRootTemplate(DT_EnhancedSR, "1500", "DCMR", UID_DICOMContentMappingResource)
    {
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container, DSRCodedEntryValue("126000", "DCM", "Imaging Measurement Report")).good());
        /* ... and include two sub-templates */
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplate1003()), AM_belowCurrent, RT_hasObsContext).good());
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplate1410()), AM_afterCurrent, RT_contains).good());
    }
};

/* minimal test class for template with by-reference relationship (Measurement Group) */
class SRTestTemplate1501
  : public DSRSubTemplate
{

  public:

    SRTestTemplate1501()
      : DSRSubTemplate("1501", "DCMR", UID_DICOMContentMappingResource)
    {
        setExtensible();
        /* make sure that at least the top-level CONTAINER is there */
        OFCHECK(addContentItem(RT_contains, VT_Container, DSRCodedEntryValue("125007,", "DCM", "Measurement Group")).good());
        /* ... and add two measurements, one referring to the other */
        OFCHECK(addChildContentItem(RT_contains, VT_Num, DSRCodedEntryValue("12345", "99TEST", "Some Measurement")).good());
        const NodeID nodeID = getNodeID();
        OFCHECK(addContentItem(RT_contains, VT_Num, DSRCodedEntryValue("09876", "99TEST", "Some other Measurement")).good());
        OFCHECK(addByReferenceRelationship(RT_inferredFrom, nodeID) > 0);
        /* update by-reference relationships (prepare for cloning) */
        OFCHECK(updateByReferenceRelationships().good());
    }
};


/* minimal test class for included sub-template with contained by-reference relationship */
class SRTestTemplate1410with1501
  : public DSRSubTemplate
{

  public:

    SRTestTemplate1410with1501()
      : DSRSubTemplate("1410", "DCMR")
    {
        setExtensible();
        /* insert sub-template with some content items */
        OFCHECK(insertExtraTemplate(SRTestTemplate1410(), AM_belowCurrent, RT_contains).good());
        /* include sub-template with by-reference relationship */
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplate1501()), AM_belowCurrent, RT_contains).good());
    }
};


/* minimal test class for root template with the mandatory CONTAINER */
class SRTestRootTemplate
  : public DSRRootTemplate
{

  public:

    SRTestRootTemplate()
      : DSRRootTemplate(DT_ComprehensiveSR, "0815", "99TEST")
    {
        setExtensible();
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container, DSRCodedEntryValue("1234", "99TEST", "Some test code")).good());
    }
};


/* minimal test class for root template with nested included templates */
class SRTestRootTemplateWith1002
  : public DSRRootTemplate
{

  public:

    SRTestRootTemplateWith1002()
      : DSRRootTemplate(DT_ComprehensiveSR, "0817", "99TEST")
    {
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container, DSRCodedEntryValue("1234", "99TEST", "Some test code")).good());
        /* ... and include a sub-template that starts with an included template itself */
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplate1002()), AM_belowCurrent, RT_hasObsContext).good());
    }
};


/* minimal test class for sub-template with a referenced image */
class SRTestTemplateWithImage
  : public DSRSubTemplate
{

  public:

    SRTestTemplateWithImage()
      : DSRSubTemplate("4711", "99TEST")
    {
        /* add an IMAGE content item that references a CT image */
        OFCHECK(addContentItem(RT_contains, VT_Image, DSRCodedEntryValue("1234", "99TEST", "Some test code")).good());
        OFCHECK(getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.9")).good());
    }
};

/* minimal test class for root template that includes a sub-template with a referenced image */
class SRTestRootTemplateWithImage
  : public DSRRootTemplate
{

  public:

    SRTestRootTemplateWithImage()
      : DSRRootTemplate(DT_ComprehensiveSR, "0815", "99TEST")
    {
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container, DSRCodedEntryValue("1234", "99TEST", "Some test code")).good());
        /* ... and include a sub-template with a referenced image */
        OFCHECK(includeTemplate(DSRSharedSubTemplate(new SRTestTemplateWithImage()), AM_belowCurrent, RT_contains).good());
    }
};


/* minimal test class for root template that includes the same sub-template twice */
class SRTestRootTemplateWith1501Twice
  : public DSRRootTemplate
{

  public:

    SRTestRootTemplateWith1501Twice()
      : DSRRootTemplate(DT_ComprehensiveSR, "0816", "99TEST")
    {
        setExtensible();
        /* make sure that at least the root CONTAINER is there */
        OFCHECK(addContentItem(RT_isRoot, VT_Container, DSRCodedEntryValue("1234", "99TEST", "Some test code")).good());
        /* ... and include the same sub-template (with by-reference relationship) twice */
        const DSRSharedSubTemplate subTempl(new SRTestTemplate1501());
        OFCHECK(includeTemplate(subTempl, AM_belowCurrent, RT_contains).good());
        OFCHECK(includeTemplate(subTempl, AM_afterCurrent, RT_contains).good());
        /* ... and add two content items, one referring to the other */
        OFCHECK(addContentItem(RT_contains, VT_Text, AM_afterCurrent) > 0);
        const NodeID nodeID = getNodeID();
        OFCHECK(addContentItem(RT_contains, VT_Text, AM_afterCurrent) > 0);
        OFCHECK(addByReferenceRelationship(RT_inferredFrom, nodeID) > 0);
    }
};


OFTEST(dcmsr_rootTemplate)
{
    /* first, create an empty SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    /* then, create an almost empty "Basic Diagnostic Imaging Report" (TID 2000) */
    SRTestTemplate2000 templ;
    /* perform some basic checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_ComprehensiveSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 0);
    OFCHECK_EQUAL(templ.getDocumentType(), DSRTypes::DT_BasicTextSR);
    OFCHECK_EQUAL(templ.countNodes(), 1);
    OFCHECK_EQUAL(templ.getTemplateIdentifier(), "2000");
    OFCHECK_EQUAL(templ.getMappingResource(), "DCMR");
    OFCHECK_EQUAL(templ.getMappingResourceUID(), UID_DICOMContentMappingResource);
    OFCHECK(templ.isRootTemplate());
    OFCHECK(!templ.isExtensible());
    OFCHECK(!templ.isOrderSignificant());
    /* replace the document tree with the content of the template */
    OFCHECK(doc.setTreeFromRootTemplate(templ, OFFalse /*expandTree*/).good());
    /* and perform some further checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_BasicTextSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 1);
    OFCHECK(doc.getTree().compareTemplateIdentification("2000", "DCMR"));
    OFCHECK(doc.getTree().compareTemplateIdentification("2000", "DCMR", UID_DICOMContentMappingResource));
    OFCHECK(!doc.getTree().compareTemplateIdentification("200", "DCMR"));
    OFCHECK(!doc.getTree().compareTemplateIdentification("2000", "DCM"));
    /* replacing the document tree resets the finalized flag (with and without expanding) */
    OFCHECK(doc.completeDocument().good());
    OFCHECK(doc.finalizeDocument().good());
    OFCHECK(doc.setTreeFromRootTemplate(templ, OFFalse /*expandTree*/).good());
    OFCHECK(!doc.isFinalized());
    OFCHECK(doc.finalizeDocument().good());
    OFCHECK(doc.setTreeFromRootTemplate(templ).good());
    OFCHECK(!doc.isFinalized());
}


OFTEST(dcmsr_insertTemplateIntoDocTree)
{
    /* first, create an empty SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    /* then, create an almost empty "Planar ROI Measurements" (TID 1410) */
    SRTestTemplate1410 templ;
    /* and, an empty SR document tree */
    DSRDocumentTree tree(DSRTypes::DT_EnhancedSR);
    /* perform some basic checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_ComprehensiveSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 0);
    OFCHECK_EQUAL(tree.getDocumentType(), DSRTypes::DT_EnhancedSR);
    OFCHECK_EQUAL(tree.countNodes(), 0);
    OFCHECK_EQUAL(templ.countNodes(), 3);
    OFCHECK_EQUAL(templ.getTemplateIdentifier(), "1410");
    OFCHECK_EQUAL(templ.getMappingResource(), "DCMR");
    OFCHECK_EQUAL(templ.getMappingResourceUID(), "");
    OFCHECK(!templ.isRootTemplate());
    OFCHECK(templ.isExtensible());
    OFCHECK(templ.isOrderSignificant());
    /* insert TID 1410 into the tree ... */
    OFCHECK(tree.insertSubTree(templ.cloneTree(), DSRTypes::AM_belowCurrent, DSRTypes::RT_isRoot).good());
    /* and replace the tree of the SR document with the content of the template */
    OFCHECK(doc.setTree(tree).good());
    /* finally, perform some further checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 3);
    OFCHECK(doc.getTree().compareTemplateIdentification("1410", "DCMR"));
}


OFTEST(dcmsr_insertExtraTemplate)
{
    /* first, create an empty SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    /* then, create an almost empty "Basic Diagnostic Imaging Report" (TID 2000) */
    SRTestTemplate2000 templ1;
    /* and make it extensible (only needed for this test) */
    templ1.setExtensible();
    /* also create an almost empty "Person Observer Identifying Attributes" (TID 1003) */
    SRTestTemplate1003 templ2;
    /* perform some basic checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_ComprehensiveSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 0);
    OFCHECK_EQUAL(templ1.getDocumentType(), DSRTypes::DT_BasicTextSR);
    OFCHECK_EQUAL(templ1.countNodes(), 1);
    OFCHECK_EQUAL(templ2.countNodes(), 1);
    /* insert TID 1003 into TID 2000 */
    OFCHECK(templ1.insertExtraTemplate(templ2, DSRTypes::AM_belowCurrent, DSRTypes::RT_hasAcqContext).good());
    OFCHECK_EQUAL(templ1.countNodes(), 2);
    OFCHECK_EQUAL(templ2.countNodes(), 1);
    /* replace the document tree with the content of the template */
    OFCHECK(doc.setTreeFromRootTemplate(templ1, OFFalse /*expandTree*/).good());
    /* and perform some further checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_BasicTextSR);
    OFCHECK_EQUAL(doc.getTree().countNodes(), 2);
    OFCHECK(doc.getTree().compareTemplateIdentification("2000", "DCMR"));
}


OFTEST(dcmsr_addExtraContentItem)
{
    /* first, create an almost empty "Planar ROI Measurements" (TID 1410) */
    SRTestTemplate1410 templ;
    /* then, add additional content items (since the template is extensible) */
    OFCHECK(templ.isExtensible());
    OFCHECK(templ.addExtraContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text).good());
    OFCHECK(templ.getCurrentContentItem().setConceptName(DSRBasicCodedEntry("121106", "DCM", "Comment")).good());
    OFCHECK(templ.getCurrentContentItem().setStringValue("Some comment").good());
    OFCHECK(templ.addExtraContentItem(DSRTypes::RT_hasConceptMod, DSRTypes::VT_Text, DSRTypes::AM_belowCurrent).good());
    OFCHECK(templ.getCurrentContentItem().setConceptName(DSRBasicCodedEntry("121051", "DCM", "Equivalent Meaning of Value")).good());
    OFCHECK(templ.getCurrentContentItem().setStringValue("blabla").good());
    OFCHECK(templ.gotoParent() > 0);
    /* also try to add if template is non-extensible */
    templ.setExtensible(OFFalse);
    OFCHECK(templ.addExtraContentItem(DSRTypes::RT_contains, DSRTypes::VT_Container) == SR_EC_NonExtensibleTemplate);
    /* finally, perform some further checks */
    OFCHECK_EQUAL(templ.countNodes(), 5);
    OFCHECK_EQUAL(templ.countChildNodes(), 1);
}


OFTEST(dcmsr_createExpandedTree)
{
    /* first, create an empty SR document */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    /* then, create an almost empty "Measurement Report" (TID 1500) */
    SRTestTemplate1500 templ;
    OFCHECK_EQUAL(templ.countNodes(), 3);
    /* and set its content as the document tree (with expanded sub-templates) */
    OFCHECK(doc.getTree().isEmpty());
    OFCHECK(doc.setTreeFromRootTemplate(templ, OFTrue /*expandTree*/).good());
    OFCHECK(doc.getTree().isExpandedDocumentTree());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 5);
    /* do the same without expanding the (included) sub-templates */
    OFCHECK(doc.setTreeFromRootTemplate(templ, OFFalse /*expandTree*/).good());
    OFCHECK(!doc.getTree().isExpandedDocumentTree());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 3);
    /* and perform some further checks */
    OFCHECK_EQUAL(doc.getDocumentType(), DSRTypes::DT_EnhancedSR);
    OFCHECK(doc.getTree().compareTemplateIdentification("1500", "DCMR"));
}


OFTEST(dcmsr_createExpandedTreeWithNestedTemplates)
{
    /* create a root template with nested included templates */
    SRTestRootTemplateWith1002 templ;
    OFCHECK_EQUAL(templ.countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 2);
    /* set its content as the document tree (with expanded sub-templates) */
    DSRDocument doc(DSRTypes::DT_ComprehensiveSR);
    OFCHECK(doc.setTreeFromRootTemplate(templ, OFTrue /*expandTree*/).good());
    /* and check whether the nested sub-template has also been expanded */
    OFCHECK(doc.getTree().isExpandedDocumentTree());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 2);
    OFCHECK(doc.getTree().gotoNamedNode(DSRCodedEntryValue("121008", "DCM", "Person Observer Name")) > 0);
}


OFTEST(dcmsr_collectReferencedCompositeObjects)
{
    DSRDocumentSubTree tree;
    OFList<DSRCompositeReferenceValue> objectList;
    DSRImageReferenceValue imageRef(UID_CTImageStorage, "1.2.3.4.1", UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1");
    OFCHECK(imageRef.setRealWorldValueMapping(DSRCompositeReferenceValue(UID_RealWorldValueMappingStorage, "1.2.3.6.1")).good());
    /* check empty tree */
    OFCHECK_EQUAL_ONCE(tree.collectReferencedCompositeObjects(objectList), 0);
    OFCHECK(objectList.empty());
    /* add some content items:
     *   CONTAINER
     *     IMAGE (with presentation state and real world value mapping)
     *     IMAGE (same image, but without accompanying objects)
     *     WAVEFORM
     *     COMPOSITE
     *     IMAGE (empty value)
     *     IMAGE (same image, but with a different SOP Class)
     *     TEXT
     */
    OFCHECK(tree.addContentItem(DSRTypes::RT_isRoot, DSRTypes::VT_Container) > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image, DSRTypes::AM_belowCurrent) > 0);
    OFCHECK(tree.getCurrentContentItem().setImageReference(imageRef).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image) > 0);
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_CTImageStorage, "1.2.3.4.1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Waveform) > 0);
    OFCHECK(tree.getCurrentContentItem().setWaveformReference(DSRWaveformReferenceValue(UID_TwelveLeadECGWaveformStorage, "1.2.3.7.1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Composite) > 0);
    OFCHECK(tree.getCurrentContentItem().setCompositeReference(DSRCompositeReferenceValue(UID_EncapsulatedPDFStorage, "1.2.3.8.1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image) > 0);
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Image) > 0);
    OFCHECK(tree.getCurrentContentItem().setImageReference(DSRImageReferenceValue(UID_MRImageStorage, "1.2.3.4.1")).good());
    OFCHECK(tree.addContentItem(DSRTypes::RT_contains, DSRTypes::VT_Text) > 0);
    /* collect all referenced objects */
    OFCHECK_EQUAL_ONCE(tree.collectReferencedCompositeObjects(objectList), 5);
    OFCHECK_EQUAL(objectList.size(), 5);
    /* check the referenced objects (in the order of their occurrence) */
    OFListConstIterator(DSRCompositeReferenceValue) iter = objectList.begin();
    OFCHECK(*iter == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.1"));
    OFCHECK(*(++iter) == DSRCompositeReferenceValue(UID_GrayscaleSoftcopyPresentationStateStorage, "1.2.3.5.1"));
    OFCHECK(*(++iter) == DSRCompositeReferenceValue(UID_RealWorldValueMappingStorage, "1.2.3.6.1"));
    OFCHECK(*(++iter) == DSRCompositeReferenceValue(UID_TwelveLeadECGWaveformStorage, "1.2.3.7.1"));
    OFCHECK(*(++iter) == DSRCompositeReferenceValue(UID_EncapsulatedPDFStorage, "1.2.3.8.1"));
    /* existing entries are considered when checking for duplicates */
    OFCHECK_EQUAL_ONCE(tree.collectReferencedCompositeObjects(objectList), 0);
    OFCHECK_EQUAL(objectList.size(), 5);
    /* the method is also available for templates (with or without searching into
     * the included sub-templates) */
    SRTestRootTemplateWithImage templ;
    OFCHECK_EQUAL_ONCE(templ.collectReferencedCompositeObjects(objectList, OFFalse /*searchIntoSubTemplates*/), 0);
    OFCHECK_EQUAL_ONCE(templ.collectReferencedCompositeObjects(objectList), 1);
    OFCHECK_EQUAL(objectList.size(), 6);
    OFCHECK(objectList.back() == DSRCompositeReferenceValue(UID_CTImageStorage, "1.2.3.4.9"));
}


OFTEST(dcmsr_templateWithByReferenceRelationship)
{
    /* first, create an almost empty "Planar ROI Measurements" (TID 1410) */
    SRTestTemplate1410 templ;
    /* insert sub-template with by-reference relationship */
    OFCHECK(templ.isExtensible());
    OFCHECK(templ.insertExtraTemplate(SRTestTemplate1501(), DSRTypes::AM_afterCurrent, DSRTypes::RT_contains).good());
    /* then, go to the source content item of the by-reference relationship */
    OFCHECK(templ.gotoNamedNode(DSRCodedEntryValue("09876", "99TEST", "Some other Measurement")) > 0);
    /* check whether the correct content item has been found */
    OFCHECK(templ.getCurrentContentItem().getValueType() == DSRTypes::VT_Num);
    /* and, finally, check whether the by-reference relationship is still valid */
    OFCHECK(templ.updateByReferenceRelationships().good());
    OFCHECK(templ.gotoChild() > 0);
    OFCHECK(templ.getCurrentContentItem().getValueType() == DSRTypes::VT_byReference);
    OFCHECK(templ.getCurrentContentItem().getReferencedNodeID() > 0);
    const DSRDocumentTreeNode *treeNode = templ.getTree().getCurrentNode();
    if (treeNode != NULL)
    {
        if (treeNode->getValueType() == DSRTypes::VT_byReference)
        {
            const DSRByReferenceTreeNode *node = OFstatic_cast(const DSRByReferenceTreeNode *, treeNode);
            OFCHECK_EQUAL(node->getReferencedContentItem(), "1.3.1");
        }
    } else
        OFCHECK_FAIL("could not get read-only access to current node");
}


OFTEST(dcmsr_nestedTemplateWithByReferenceRelationship)
{
    DSRDocument doc;
    /* first, create a sub-template with included sub-template */
    SRTestTemplate1410with1501 subTempl;
    OFCHECK_EQUAL(subTempl.countNodes(), 4);
    OFCHECK_EQUAL(subTempl.countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 7);
    /* then, create a root template with a CONTAINER content item */
    SRTestRootTemplate rootTempl;
    OFCHECK_EQUAL(rootTempl.countNodes(), 1);
    /* insert the sub-template into it */
    OFCHECK(rootTempl.isExtensible());
    OFCHECK(rootTempl.insertExtraTemplate(subTempl).good());
    OFCHECK_EQUAL(rootTempl.countNodes(), 5);
    OFCHECK_EQUAL(rootTempl.countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 8);
    /* check whether the by-reference relationship is still valid */
    OFCHECK(rootTempl.updateByReferenceRelationships(OFTrue /*includedTemplates*/).good());
    DSRIncludedTemplateNodeCursor cursor;
    if (rootTempl.getTree().getCursorToRootNode(cursor))
    {
        do {
            const DSRDocumentTreeNode *treeNode = cursor.getNode();
            if (treeNode != NULL)
            {
                if (treeNode->getValueType() == DSRTypes::VT_byReference)
                {
                    const DSRByReferenceTreeNode *node = OFstatic_cast(const DSRByReferenceTreeNode *, treeNode);
                    OFCHECK_EQUAL(node->getReferencedContentItem(), "1.1.3.1.1");
                }
            }
        } while (cursor.iterate());
    }
    /* and, finally, set its content as the document tree */
    OFCHECK(doc.setTreeFromRootTemplate(rootTempl, OFTrue /*expandTree*/).good());
    OFCHECK_EQUAL(doc.getTree().countNodes(), 8);
}


OFTEST(dcmsr_repeatedTemplateWithByReferenceRelationship)
{
    /* create a root template that includes the same sub-template twice:
     *   1          CONTAINER (root)
     *   1.1        included TID 1501: CONTAINER
     *   1.1.1.1    contains NUM
     *   1.1.1.2    contains NUM
     *   1.1.1.2.1  inferred from 1.1.1.1
     *   1.2        included TID 1501: (same content items as above)
     *   1.3        contains TEXT
     *   1.4        contains TEXT
     *   1.4.1      inferred from 1.3
     */
    SRTestRootTemplateWith1501Twice templ;
    OFCHECK_EQUAL(templ.countNodes(OFTrue /*searchIntoSubTemplates*/, OFFalse /*countIncludedTemplateNodes*/), 12);
    /* the node IDs of the target content items are identical, so the first one is referenced */
    OFCHECK(templ.updateByReferenceRelationships(OFTrue /*includedTemplates*/).good());
    size_t count = 0;
    DSRIncludedTemplateNodeCursor cursor;
    if (templ.getTree().getCursorToRootNode(cursor))
    {
        do {
            const DSRDocumentTreeNode *treeNode = cursor.getNode();
            if ((treeNode != NULL) && (treeNode->getValueType() == DSRTypes::VT_byReference))
            {
                const DSRByReferenceTreeNode *node = OFstatic_cast(const DSRByReferenceTreeNode *, treeNode);
                OFCHECK_EQUAL(node->getReferencedContentItem(), (count < 2) ? "1.1.1.1" : "1.3");
                OFCHECK(node->hasValidValue());
                ++count;
            }
        } while (cursor.iterate());
    }
    OFCHECK_EQUAL(count, 3);
}


OFTEST(dcmsr_countChildNodesInTemplates)
{
    /* create a root template with two included sub-templates (see above):
     *   1      CONTAINER (root)
     *   1.1    included TID 1003: PNAME
     *   1.2    included TID 1410: CONTAINER
     *   1.2.1  contains TEXT
     *   1.2.2  contains UIDREF
     */
    SRTestTemplate1500 templ;
    DSRIncludedTemplateNodeCursor cursor;
    if (templ.getTree().getCursorToRootNode(cursor))
    {
        /* the included template nodes and their content items are counted */
        OFCHECK_EQUAL(cursor.countChildNodes(), 6);
        OFCHECK_EQUAL(cursor.countChildNodes(OFFalse /*searchIntoSub*/), 2);
        /* the first included template consists of a single content item */
        OFCHECK(cursor.gotoChild() > 0);
        OFCHECK_EQUAL(cursor.countChildNodes(), 1);
        OFCHECK_EQUAL(cursor.countChildNodes(OFFalse /*searchIntoSub*/), 1);
        /* the second one consists of a CONTAINER with two child nodes */
        OFCHECK(cursor.gotoNext() > 0);
        OFCHECK_EQUAL(cursor.countChildNodes(), 3);
        OFCHECK_EQUAL(cursor.countChildNodes(OFFalse /*searchIntoSub*/), 1);
        OFCHECK(cursor.gotoChild() > 0);
        OFCHECK_EQUAL(cursor.countChildNodes(), 2);
        OFCHECK_EQUAL(cursor.countChildNodes(OFFalse /*searchIntoSub*/), 2);
    } else
        OFCHECK_FAIL("could not get cursor to root node");
}
