/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CID7011_RejectedForQualityReason
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:23:55 by J. Riesmeier
 *
 */


#ifndef CMR_CID7011_H
#define CMR_CID7011_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrctxgr.h"
#include "dcmtk/dcmsr/cmr/define.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Context Group:
 *  CID 7011 - Rejected for Quality Reason.
 *  (type: extensible, version: 20020904)
 */
class DCMTK_CMR_EXPORT CID7011_RejectedForQualityReason
  : public DSRContextGroup
{

  public:

    /** types of rejected for quality reason
     */
    enum EnumType
    {
        /// (111207,DCM,"Image artifact(s)")
        ImageArtifacts,
        /// (111208,DCM,"Grid artifact(s)")
        GridArtifacts,
        /// (111209,DCM,"Positioning")
        Positioning,
        /// (111210,DCM,"Motion blur")
        MotionBlur,
        /// (111211,DCM,"Under exposed")
        UnderExposed,
        /// (111212,DCM,"Over exposed")
        OverExposed,
        /// (111213,DCM,"No image")
        NoImage,
        /// (111214,DCM,"Detector artifact(s)")
        DetectorArtifacts,
        /// (111215,DCM,"Artifact(s) other than grid or detector artifact")
        ArtifactsOtherThanGridOrDetectorArtifact,
        /// (111216,DCM,"Mechanical failure")
        MechanicalFailure,
        /// (111217,DCM,"Electrical failure")
        ElectricalFailure,
        /// (111218,DCM,"Software failure")
        SoftwareFailure,
        /// (111219,DCM,"Inappropriate image processing")
        InappropriateImageProcessing,
        /// (111220,DCM,"Other failure")
        OtherFailure,
        /// (111221,DCM,"Unknown failure")
        UnknownFailure,
        /// (113026,DCM,"Double exposure")
        DoubleExposure,
        /// internal type used to mark the last entry
        last = DoubleExposure
    };

    /** (default) constructor
     ** @param  selectedValue  coded entry to be selected as the current value (optional).
     *                         Should be a valid code according to the DICOM definitions
     *                         for this context group, i.e. no checks are performed.
     *                         Call DSRContextGroup::checkSelectedValue() if needed.
     */
    CID7011_RejectedForQualityReason(const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** constructor
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     ** @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     */
    CID7011_RejectedForQualityReason(const EnumType selectedValue,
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

    /** get keyword of the given type.
     *  The keyword is the name of the enumerated value, which is derived from the code
     *  meaning by DCMTK (there are no official keywords for codes in the DICOM standard
     *  yet).  It can be used for selecting a coded entry by name, e.g. in a command line
     *  tool.
     ** @param  value  type for which the keyword is requested
     ** @return keyword of the given type, empty string if the type is invalid
     */
    static const char *getKeyword(const EnumType value);

    /** find type for the given keyword (see getKeyword())
     ** @param  keyword  keyword to be searched for (case-sensitive)
     *  @param  value    variable in which the type is stored (if found)
     ** @return status, EC_Normal if found, SR_EC_KeywordNotInContextGroup otherwise
     */
    static OFCondition findKeyword(const OFString &keyword,
                                   EnumType &value);

  // --- reintroduce methods from base class

     using DSRContextGroup::selectValue;
     using DSRContextGroup::findCodedEntry;
     using DSRContextGroup::getKeyword;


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
typedef CID7011_RejectedForQualityReason CMR_CID7011;


#endif
