/*
 *
 *  Copyright (C) 2003-2026, OFFIS e.V.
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRKeyObjectSelectionDocumentConstraintChecker
 *
 */


#ifndef DSRKEYCC_H
#define DSRKEYCC_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsriodcc.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class for checking the relationship content constraints of the Key Object
 *  Selection Document IOD.
 *  According to DICOM PS 3.3: "The document shall be constructed from TID 2010
 *  (Key Object Selection) invoked at the root node."
 */
class DCMTK_DCMSR_EXPORT DSRKeyObjectSelectionDocumentConstraintChecker
  : public DSRIODConstraintChecker
{

  public:

    /** default constructor
     */
    DSRKeyObjectSelectionDocumentConstraintChecker();

    /** destructor
     */
    virtual ~DSRKeyObjectSelectionDocumentConstraintChecker();

    /** check whether by-reference relationships are allowed for this SR IOD
     ** @return always returns OFFalse, i.e. by-reference relationships are not allowed
     */
    virtual OFBool isByReferenceAllowed() const;

    /** check whether this SR IOD requires template support
     ** @return always returns OFTrue, i.e. template support is required
     */
    virtual OFBool isTemplateSupportRequired() const;

    /** check whether the template constraints of this SR IOD are checked by a dedicated
     *  IOD class (see DSRKeyObjectSelectionDocumentIOD)
     ** @return always returns OFTrue, i.e. the template constraints are checked by a
     *          dedicated IOD class
     */
    virtual OFBool isTemplateCheckedByIODClass() const;

    /** get name of the dedicated IOD class that checks the template constraints of this
     *  SR IOD
     ** @return always returns "DSRKeyObjectSelectionDocumentIOD"
     */
    virtual const char *getIODClassName() const;

    /** get identifier and mapping resource of the root template
     ** @param  templateIdentifier  identifier of the root template
     *  @param  mappingResource     mapping resource that defines the root template
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition getRootTemplateIdentification(OFString &templateIdentifier,
                                                      OFString &mappingResource) const;

    /** get the associated document type of the SR IOD
     ** @return document type (DSRTypes::DT_KeyObjectSelectionDocument)
     */
    virtual E_DocumentType getDocumentType() const;

    /** check whether the specified content relationship is allowed for this IOD
     ** @param  sourceValueType   value type of the source content item to be checked
     *  @param  relationshipType  type of relationship between source and target item
     *  @param  targetValueType   value type of the target content item to be checked
     *  @param  byReference       optional flag indicating whether the node/relationship
     *                            should be added by-value (default) or by-reference
     ** @return OFTrue if content relationship is allowed, OFFalse otherwise
     */
    virtual OFBool checkContentRelationship(const E_ValueType sourceValueType,
                                            const E_RelationshipType relationshipType,
                                            const E_ValueType targetValueType,
                                            const OFBool byReference = OFFalse) const;

    /** check whether the specified root concept name is allowed/supported for this IOD.
     *  The document title "Manifest with Description" (from CID 7010) is not yet
     *  supported.  Please note that it is not checked whether the concept name is
     *  contained in CID 7010 (Key Object Selection Document Title), since this is done by
     *  the dedicated IOD class DSRKeyObjectSelectionDocumentIOD (see
     *  isTemplateCheckedByIODClass()).
     ** @param  conceptName  coded entry specifying the concept name of the root content
     *                       item to be checked
     ** @return status, EC_Normal if the root concept name is valid and supported,
     *          an error code otherwise
     */
    virtual OFCondition checkRootConceptName(const DSRCodedEntryValue &conceptName) const;
};


#endif
