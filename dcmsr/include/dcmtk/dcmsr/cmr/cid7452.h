/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CID7452_OrganizationalRole
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 19:08:46 by J. Riesmeier
 *
 */


#ifndef CMR_CID7452_H
#define CMR_CID7452_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrctxgr.h"
#include "dcmtk/dcmsr/cmr/define.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Context Group:
 *  CID 7452 - Organizational Role.
 *  (type: extensible, version: 20170626)
 */
class DCMTK_CMR_EXPORT CID7452_OrganizationalRole
  : public DSRContextGroup
{

  public:

    /** types of organizational role
     */
    enum EnumType
    {
        /// (158965000,SCT,"Medical Practitioner")
        MedicalPractitioner,
        /// (309343006,SCT,"Physician")
        Physician,
        /// (128670,DCM,"Head of Radiology")
        HeadOfRadiology,
        /// (128671,DCM,"Chair of Protocol Committee")
        ChairOfProtocolCommittee,
        /// (128676,DCM,"Representative of Protocol Committee")
        RepresentativeOfProtocolCommittee,
        /// (128677,DCM,"Representative of Ethics Committee")
        RepresentativeOfEthicsCommittee,
        /// (128675,DCM,"Head of Cardiology")
        HeadOfCardiology,
        /// (128673,DCM,"Administrator of Radiology Department")
        AdministratorOfRadiologyDepartment,
        /// (106292003,SCT,"Nurse")
        Nurse,
        /// (159016003,SCT,"Radiologic Technologist")
        RadiologicTechnologist,
        /// (128674,DCM,"Lead Radiologic Technologist")
        LeadRadiologicTechnologist,
        /// (3430008,SCT,"Radiation Therapist")
        RadiationTherapist,
        /// (159016003,SCT,"Radiographer")
        Radiographer,
        /// (C1144859,UMLS,"Intern")
        Intern,
        /// (405277009,SCT,"Resident")
        Resident,
        /// (158971006,SCT,"Registrar")
        Registrar,
        /// (121088,DCM,"Fellow")
        Fellow,
        /// (405279007,SCT,"Attending")
        Attending,
        /// (309390008,SCT,"Consultant")
        Consultant,
        /// (C1441532,UMLS,"Consulting Physician")
        ConsultingPhysician,
        /// (415506007,SCT,"Scrub nurse")
        ScrubNurse,
        /// (304292004,SCT,"Surgeon")
        Surgeon,
        /// (121092,DCM,"Sonologist")
        Sonologist,
        /// (C1954848,UMLS,"Sonographer")
        Sonographer,
        /// (C2985483,UMLS,"Radiation Physicist")
        RadiationPhysicist,
        /// (C1708969,UMLS,"Medical Physicist")
        MedicalPhysicist,
        /// internal type used to mark the last entry
        last = MedicalPhysicist
    };

    /** (default) constructor
     ** @param  selectedValue  coded entry to be selected as the current value (optional).
     *                         Should be a valid code according to the DICOM definitions
     *                         for this context group, i.e. no checks are performed.
     *                         Call DSRContextGroup::checkSelectedValue() if needed.
     */
    CID7452_OrganizationalRole(const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** constructor
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     ** @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     */
    CID7452_OrganizationalRole(const EnumType selectedValue,
                               const OFBool enhancedEncodingMode = OFFalse);

    /** select a coded entry given by its type as the current value
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     *  @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectValue(const EnumType selectedValue,
                                    const OFBool enhancedEncodingMode = OFFalse);

  // --- static helper functions ---

    /** map a given type to the associated coded entry
     ** @param  value                 type that should be mapped to a coded entry
     *  @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     ** @return coded entry that is associated with the given type
     */
    static DSRCodedEntryValue getCodedEntry(const EnumType value,
                                            const OFBool enhancedEncodingMode = OFFalse);

  // --- reintroduce methods from base class

     using DSRContextGroup::selectValue;
     using DSRContextGroup::findCodedEntry;


  protected:

    /** print details on coded entries that are contained in this context group.
     *  See DSRCodedEntryValue::print() for details of the coded entry output.
     ** @param  stream  stream to which the output should be printed
     */
    virtual void printCodes(STD_NAMESPACE ostream &stream) const;

    /** search for a given coded entry in this context group
     ** @param  searchForCodedEntry   coded entry to be searched for
     *  @param  foundCodedEntry       pointer to variable that will store the coded entry
     *                                (if found and pointer is not NULL)
     *  @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     ** @return result of the search process, also defines the type of the entry
     */
    virtual OFCondition findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                       DSRCodedEntryValue *foundCodedEntry,
                                       const OFBool enhancedEncodingMode = OFFalse) const;

  // --- static helper function ---

    /** set the "Enhanced Encoding Mode" for a given coded entry
     ** @param  codedEntryValue  coded entry for which the enhanced encoding mode is set
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    static OFCondition setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue);
};


/*-------------------*
 *  type definition  *
 *-------------------*/

// define short name for the context group class
typedef CID7452_OrganizationalRole CMR_CID7452;


#endif
