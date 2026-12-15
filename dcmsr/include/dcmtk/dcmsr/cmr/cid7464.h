/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CID7464_GeneralRegionOfInterestMeasurementModifier
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 19:08:47 by J. Riesmeier
 *
 */


#ifndef CMR_CID7464_H
#define CMR_CID7464_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrctxgr.h"
#include "dcmtk/dcmsr/cmr/define.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Context Group:
 *  CID 7464 - General Region of Interest Measurement Modifier.
 *  (type: extensible, version: 20121101)
 */
class DCMTK_CMR_EXPORT CID7464_GeneralRegionOfInterestMeasurementModifier
  : public DSRContextGroup
{

  public:

    /** types of general region of interest measurement modifier
     */
    enum EnumType
    {
        /// (56851009,SCT,"Maximum"), included from CID 3488
        Maximum,
        /// (255605001,SCT,"Minimum"), included from CID 3488
        Minimum,
        /// (373098007,SCT,"Mean"), included from CID 3488
        Mean,
        /// (386136009,SCT,"Standard Deviation")
        StandardDeviation,
        /// (255619001,SCT,"Total")
        Total,
        /// (373099004,SCT,"Median")
        Median,
        /// (373100007,SCT,"Mode")
        Mode,
        /// (126031,DCM,"Peak Value Within ROI")
        PeakValueWithinROI,
        /// (C0681921,UMLS,"Coefficient of Variance")
        CoefficientOfVariance,
        /// (126051,DCM,"Skewness")
        Skewness,
        /// (126052,DCM,"Kurtosis")
        Kurtosis,
        /// (C1711260,UMLS,"Variance")
        Variance,
        /// (C2347976,UMLS,"Root Mean Square")
        RootMeanSquare,
        /// internal type used to mark the last entry
        last = RootMeanSquare
    };

    /** (default) constructor
     ** @param  selectedValue  coded entry to be selected as the current value (optional).
     *                         Should be a valid code according to the DICOM definitions
     *                         for this context group, i.e. no checks are performed.
     *                         Call DSRContextGroup::checkSelectedValue() if needed.
     */
    CID7464_GeneralRegionOfInterestMeasurementModifier(const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** constructor
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     ** @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     */
    CID7464_GeneralRegionOfInterestMeasurementModifier(const EnumType selectedValue,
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
typedef CID7464_GeneralRegionOfInterestMeasurementModifier CMR_CID7464;


#endif
