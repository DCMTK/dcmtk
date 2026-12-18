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
 *    classes: DSRIODConstraintChecker
 *
 */


#ifndef DSRIODCC_H
#define DSRIODCC_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrtypes.h"
#include "dcmtk/dcmsr/dsrcodvl.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class for checking the relationship content constraints of an SR IOD (abstract)
 */
class DCMTK_DCMSR_EXPORT DSRIODConstraintChecker
  : public DSRTypes
{

  public:

    /** default constructor
     */
    DSRIODConstraintChecker();

    /** destructor
     */
    virtual ~DSRIODConstraintChecker();

    /** check whether by-reference relationships are allowed for this SR IOD (abstract)
     ** @return OFTrue if by-reference relationships are allowed, OFFalse otherwise
     */
    virtual OFBool isByReferenceAllowed() const = 0;

    /** check whether this SR IOD requires template support (abstract)
     ** @return OFTrue if template support is required, OFFalse otherwise
     */
    virtual OFBool isTemplateSupportRequired() const = 0;

    /** check whether the template constraints of this SR IOD are checked by a dedicated
     *  IOD class.  Such a class is derived from DSRBaseIOD and part of the submodule
     *  "cmr", since it requires the template and context group classes from there.
     ** @return OFTrue if the template constraints are checked by a dedicated IOD class,
     *          OFFalse otherwise (default)
     */
    virtual OFBool isTemplateCheckedByIODClass() const;

    /** get name of the dedicated IOD class that checks the template constraints of this
     *  SR IOD (see isTemplateCheckedByIODClass())
     ** @return name of the dedicated IOD class, empty string if there is none (default)
     */
    virtual const char *getIODClassName() const;

    /** get identifier and mapping resource of the root template (if any)
     ** @param  templateIdentifier  identifier of the root template (empty if none)
     *  @param  mappingResource     mapping resource that defines the root template
     *                              (empty if none, but not if 'templateIdentifier'
     *                              is non-empty)
     ** @return status, EC_Normal if successful, SR_EC_NoRootTemplate if the IOD does
     *          not prescribe a particular root template (i.e. none, or one of several
     *          templates may be used), an error code otherwise
     */
    virtual OFCondition getRootTemplateIdentification(OFString &templateIdentifier,
                                                      OFString &mappingResource) const = 0;

    /** get the associated document type of the SR IOD (abstract)
     ** @return document type (see DSRTypes::E_DocumentType)
     */
    virtual E_DocumentType getDocumentType() const = 0;

    /** check whether the specified content relationship is allowed for this IOD (abstract)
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
                                            const OFBool byReference = OFFalse) const = 0;

    /** check whether the specified root concept name is allowed/supported for this IOD.
     *  This base class only checks whether the concept name code is not empty.
     ** @param  conceptName  coded entry specifying the concept name of the root content
     *                       item to be checked
     ** @return status, EC_Normal if the root concept name is valid and supported,
     *          an error code otherwise
     */
    virtual OFCondition checkRootConceptName(const DSRCodedEntryValue &conceptName) const;


  protected:

    /** check whether a given concept name is equal to the expected code.
     *  The code meaning is not used for this check.  If the concept name has a coding
     *  scheme version but the expected code has none, the default version of the coding
     *  scheme is used for the comparison (see DSRTypes::getDefaultCodingSchemeVersion()).
     ** @param  conceptName   coded entry specifying the concept name to be checked
     *  @param  expectedCode  code that is expected as the concept name
     ** @return OFTrue if the concept name is equal to the expected code, OFFalse otherwise
     */
    static OFBool isExpectedConceptName(const DSRCodedEntryValue &conceptName,
                                        const DSRBasicCodedEntry &expectedCode);
};


#endif
