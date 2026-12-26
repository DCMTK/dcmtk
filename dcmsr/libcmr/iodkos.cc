/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class DSRKeyObjectSelectionDocumentIOD
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/iodkos.h"
#include "dcmtk/dcmsr/cmr/logger.h"

#include "dcmtk/dcmdata/dcdeftag.h"


DSRKeyObjectSelectionDocumentIOD::DSRKeyObjectSelectionDocumentIOD()
  : DSRBaseIOD(DT_KeyObjectSelectionDocument),
    TemplateContent(),
    TemplateContentStatus(empty),
    ConsistencyChecker(new DSRConsistencyChecker())
{
}


DSRKeyObjectSelectionDocumentIOD::~DSRKeyObjectSelectionDocumentIOD()
{
}


void DSRKeyObjectSelectionDocumentIOD::clear()
{
    DSRDocument::clear();
    TemplateContent.clear();
    TemplateContentStatus = empty;
    /* forget the values of all objects that have been added */
    if (ConsistencyChecker)
        ConsistencyChecker->clear();
}


OFBool DSRKeyObjectSelectionDocumentIOD::isValid()
{
    /* the template constraints are not covered by the document tree */
    return DSRBaseIOD::isValid() && (!hasTemplateContent() || TemplateContent.isValid());
}


OFBool DSRKeyObjectSelectionDocumentIOD::isSynchronized() const
{
    return (TemplateContentStatus == synchronized);
}


OFBool DSRKeyObjectSelectionDocumentIOD::hasTemplateContent() const
{
    return !TemplateContent.isEmpty();
}


OFCondition DSRKeyObjectSelectionDocumentIOD::createNewDocument(const CID7010_KeyObjectSelectionDocumentTitle &title,
                                                                const OFBool check)
{
    /* clear the template content in any case */
    TemplateContent.clear();
    TemplateContentStatus = empty;
    /* create a new SOP Instance (also clears the document) */
    OFCondition result = DSRDocument::createNewDocument(DT_KeyObjectSelectionDocument);
    if (result.good())
    {
        /* create the root CONTAINER with the given title (TID 2010 - Row 1) */
        result = TemplateContent.createNewKeyObjectSelection(title, check);
        if (result.good())
            TemplateContentStatus = modified;
    }
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::read(DcmItem &dataset,
                                                   const size_t flags)
{
    OFCondition result = EC_Normal;
    /* the template content is never read (not yet supported) */
    TemplateContent.clear();
    TemplateContentStatus = empty;
    /* check the document type first (if possible), in order to avoid reading other documents */
    OFString sopClassUID;
    getStringValueFromDataset(dataset, DCM_SOPClassUID, sopClassUID);
    const E_DocumentType documentType = sopClassUIDToDocumentType(sopClassUID);
    if ((documentType != DT_invalid) && (documentType != DT_KeyObjectSelectionDocument))
    {
        DCMSR_CMR_ERROR("Cannot read " << documentTypeToReadableName(documentType) << ", Key Object Selection Document expected");
        clear();
        result = SR_IOD_EC_WrongDocumentType;
    } else {
        /* unknown SOP Class UIDs are reported by the base class */
        result = DSRDocument::read(dataset, flags);
        if (result.good())
            checkDocumentTitleOfDocumentTree();
    }
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::readXML(const OFString &filename,
                                                      const size_t flags)
{
    /* the template content is never read (not yet supported) */
    TemplateContent.clear();
    TemplateContentStatus = empty;
    /* the document type can only be checked after the XML document has been read */
    OFCondition result = DSRDocument::readXML(filename, flags);
    if (result.good())
    {
        const E_DocumentType documentType = getDocumentType();
        if (documentType != DT_KeyObjectSelectionDocument)
        {
            DCMSR_CMR_ERROR("Cannot read " << documentTypeToReadableName(documentType) << ", Key Object Selection Document expected");
            DSRDocument::clear();
            result = SR_IOD_EC_WrongDocumentType;
        } else
            checkDocumentTitleOfDocumentTree();
    }
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::write(DcmItem &dataset,
                                                    DcmStack *markedItems)
{
    /* transfer the template content to the document tree (if needed) */
    OFCondition result = updateDocumentTree();
    if (result.good())
    {
        /* all referenced objects (and no others) have to be listed in the evidence */
        result = checkEvidence();
        if (result.good())
            result = DSRDocument::write(dataset, markedItems);
        else
            DCMSR_CMR_ERROR("Cannot write Key Object Selection Document (" << result.text() << ")");
    }
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::writeXML(STD_NAMESPACE ostream &stream,
                                                       const size_t flags)
{
    /* transfer the template content to the document tree (if needed) */
    OFCondition result = updateDocumentTree();
    if (result.good())
        result = DSRDocument::writeXML(stream, flags);
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::print(STD_NAMESPACE ostream &stream,
                                                    const size_t flags)
{
    /* transfer the template content to the document tree (if needed) */
    OFCondition result = updateDocumentTree();
    if (result.good())
        result = DSRDocument::print(stream, flags);
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::renderHTML(STD_NAMESPACE ostream &stream,
                                                         const size_t flags,
                                                         const char *styleSheet,
                                                         const char *urlPrefix)
{
    /* transfer the template content to the document tree (if needed) */
    OFCondition result = updateDocumentTree();
    if (result.good())
        result = DSRDocument::renderHTML(stream, flags, styleSheet, urlPrefix);
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::addObjectReference(DcmItem &dataset,
                                                                 const TID2010_KeyObjectSelection::ReferencedObjectType objectType,
                                                                 const OFBool check)
{
    DSRSOPInstanceReferenceList &evidence = getCurrentRequestedProcedureEvidence();
    OFCondition result = EC_Normal;
    /* check whether the object belongs to the patient of this document (among other things) */
    if (ConsistencyChecker)
        result = ConsistencyChecker->checkConsistency(*this, dataset);
    /* add the object to the evidence (with Study and Series Instance UID) */
    if (result.good())
        result = evidence.addItem(dataset, check);
    /* remember whether the object was already listed in the evidence (e.g. referenced twice) */
    const OFBool listedInEvidence = (result == SR_EC_SOPInstanceAlreadyReferenced);
    if (result.good())
    {
        /* add the reference to the template content (TID 2010 - Row 8, 9 or 10) */
        OFString sopClassUID, sopInstanceUID;
        /* use the values from the evidence, i.e. do not read them again from the dataset */
        evidence.getSOPClassUID(sopClassUID);
        evidence.getSOPInstanceUID(sopInstanceUID);
        result = TemplateContent.addObjectReference(DSRCompositeReferenceValue(sopClassUID, sopInstanceUID, OFFalse /*check*/), objectType, check);
        if (result.good())
        {
            /* the template content is not modified if an identical reference already exists */
            if (result != CMR_EC_DuplicateObjectReference)
                TemplateContentStatus = modified;
            /* remember values that are needed for checking further objects */
            if (ConsistencyChecker)
                ConsistencyChecker->registerObject(dataset);
        }
        else if (!listedInEvidence)
        {
            /* undo the first step, i.e. nothing is added if one of the steps fails */
            evidence.removeItem();
        }
    }
    return result;
}


void DSRKeyObjectSelectionDocumentIOD::setConsistencyChecker(DSRUniqueConsistencyChecker checker)
{
    ConsistencyChecker = OFmove(checker);
}


void DSRKeyObjectSelectionDocumentIOD::restoreDefaultConsistencyChecker()
{
    ConsistencyChecker.reset(new DSRConsistencyChecker());
}


void DSRKeyObjectSelectionDocumentIOD::disableConsistencyChecker()
{
    ConsistencyChecker.reset();
}


TID2010_KeyObjectSelection &DSRKeyObjectSelectionDocumentIOD::getTemplateContent()
{
    /* any modification is possible, so regard the template content as modified */
    TemplateContentStatus = modified;
    return TemplateContent;
}


// protected methods

OFCondition DSRKeyObjectSelectionDocumentIOD::updateDocumentTree()
{
    OFCondition result = EC_Normal;
    /* only transfer the template content if needed, e.g. not after reading a document */
    if ((TemplateContentStatus == modified) && hasTemplateContent())
    {
        DCMSR_CMR_DEBUG("Transferring template content (TID 2010) to document tree");
        /* expand the included templates (if any), since they cannot be written otherwise,
         * but do not check the template content, since the document might be incomplete */
        result = DSRDocument::setTreeFromRootTemplate(TemplateContent, OFTrue /*expandTree*/, OFFalse /*checkTemplate*/);
        if (result.good())
            TemplateContentStatus = synchronized;
        else
            DCMSR_CMR_ERROR("Cannot transfer template content (TID 2010) to document tree (" << result.text() << ")");
    }
    return result;
}


OFCondition DSRKeyObjectSelectionDocumentIOD::checkDocumentTitle(const DSRCodedEntryValue &documentTitle,
                                                                 const OFBool reportWarnings) const
{
    OFCondition result = EC_Normal;
    /* the document title should be a code from CID 7010 (which is extensible) */
    if (CID7010_KeyObjectSelectionDocumentTitle().findCodedEntry(documentTitle).bad())
    {
        if (reportWarnings)
            DCMSR_CMR_WARN("Found document title " << documentTitle << " not contained in CID 7010 (Key Object Selection Document Title)");
        result = SR_EC_UnsupportedRootConceptName;
    }
    return result;
}


// private methods

void DSRKeyObjectSelectionDocumentIOD::checkDocumentTitleOfDocumentTree()
{
    DSRDocumentTree &tree = DSRDocument::getTree();
    /* the document title is the concept name of the root node */
    if (tree.gotoRoot() > 0)
    {
        DCMSR_CMR_DEBUG("Checking document title against CID 7010 (Key Object Selection Document Title)");
        checkDocumentTitle(tree.getCurrentContentItem().getConceptName(), OFTrue /*reportWarnings*/);
    }
}
