/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CID42_NumericValueQualifier
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 19:08:45 by J. Riesmeier
 *
 */


#ifndef CMR_CID42_H
#define CMR_CID42_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrctxgr.h"
#include "dcmtk/dcmsr/cmr/define.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Context Group:
 *  CID 42 - Numeric Value Qualifier.
 *  (type: extensible, version: 20020114)
 */
class DCMTK_CMR_EXPORT CID42_NumericValueQualifier
  : public DSRContextGroup
{

  public:

    /** types of numeric value qualifier
     */
    enum EnumType
    {
        /// (114000,DCM,"Not a number"), included from CID 43
        NotANumber,
        /// (114001,DCM,"Negative Infinity"), included from CID 43
        NegativeInfinity,
        /// (114002,DCM,"Positive Infinity"), included from CID 43
        PositiveInfinity,
        /// (114003,DCM,"Divide by zero"), included from CID 43
        DivideByZero,
        /// (114004,DCM,"Underflow"), included from CID 43
        Underflow,
        /// (114005,DCM,"Overflow"), included from CID 43
        Overflow,
        /// (114006,DCM,"Measurement failure"), included from CID 43
        MeasurementFailure,
        /// (114008,DCM,"Calculation failure"), included from CID 43
        CalculationFailure,
        /// (114009,DCM,"Value out of range"), included from CID 43
        ValueOutOfRange,
        /// (114007,DCM,"Measurement not attempted"), included from CID 44
        MeasurementNotAttempted,
        /// (114010,DCM,"Value unknown"), included from CID 44
        ValueUnknown,
        /// (114011,DCM,"Value indeterminate"), included from CID 44
        ValueIndeterminate,
        /// internal type used to mark the last entry
        last = ValueIndeterminate
    };

    /** (default) constructor
     ** @param  selectedValue  coded entry to be selected as the current value (optional).
     *                         Should be a valid code according to the DICOM definitions
     *                         for this context group, i.e. no checks are performed.
     *                         Call DSRContextGroup::checkSelectedValue() if needed.
     */
    CID42_NumericValueQualifier(const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** constructor
     ** @param  selectedValue         type mapped to a coded entry that is selected as the
     *                                current value
     ** @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     */
    CID42_NumericValueQualifier(const EnumType selectedValue,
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
typedef CID42_NumericValueQualifier CMR_CID42;


#endif
