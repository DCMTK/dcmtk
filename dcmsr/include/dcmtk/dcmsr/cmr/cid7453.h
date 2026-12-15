/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CID7453_PerformingRole
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 19:08:46 by J. Riesmeier
 *
 */


#ifndef CMR_CID7453_H
#define CMR_CID7453_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrctxgr.h"
#include "dcmtk/dcmsr/cmr/define.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Context Group:
 *  CID 7453 - Performing Role.
 *  (type: extensible, version: 20180326)
 */
class DCMTK_CMR_EXPORT CID7453_PerformingRole
  : public DSRContextGroup
{

  public:

    /** types of performing role
     */
    enum EnumType
    {
        /// (121094,DCM,"Performing")
        Performing,
        /// (C1709880,UMLS,"Referring")
        Referring,
        /// (121096,DCM,"Requesting")
        Requesting,
        /// (121097,DCM,"Recording")
        Recording,
        /// (121098,DCM,"Verifying")
        Verifying,
        /// (121099,DCM,"Assisting")
        Assisting,
        /// (413854007,SCT,"Circulating Nurse")
        CirculatingNurse,
        /// (121101,DCM,"Standby")
        Standby,
        /// (113850,DCM,"Irradiation Authorizing")
        IrradiationAuthorizing,
        /// (113851,DCM,"Irradiation Administering")
        IrradiationAdministering,
        /// (C28747,NCIt,"Reader")
        Reader,
        /// (129001,DCM,"Eligibility Reader")
        EligibilityReader,
        /// (C96561,NCIt,"Adjudicator")
        Adjudicator,
        /// (C54634,NCIt,"Reviewer")
        Reviewer,
        /// (129002,DCM,"Designator")
        Designator,
        /// (129003,DCM,"Image Quality Controller")
        ImageQualityController,
        /// (129004,DCM,"Results Quality Controller")
        ResultsQualityController,
        /// internal type used to mark the last entry
        last = ResultsQualityController
    };

    /** (default) constructor
     ** @param  selectedValue  coded entry to be selected as the current value (optional).
     *                         Should be a valid code according to the DICOM definitions
     *                         for this context group, i.e. no checks are performed.
     *                         Call DSRContextGroup::checkSelectedValue() if needed.
     */
    CID7453_PerformingRole(const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** constructor
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     ** @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     */
    CID7453_PerformingRole(const EnumType selectedValue,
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
typedef CID7453_PerformingRole CMR_CID7453;


#endif
