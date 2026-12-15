/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class TID1002_ObserverContext
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_TID1002_H
#define CMR_TID1002_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrstpl.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/tid1003.h"
#include "dcmtk/dcmsr/cmr/tid1004.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Template:
 *  TID 1002 - Observer Context (and included templates 1003 and 1004).
 *  All added content items are annotated with a text in the format "TID 100x - Row [n]".
 *  An instance of this class describes a single observer, i.e. either a person or a
 *  device.  Since this template can be included multiple times by other templates
 *  (e.g. TID 1001 - Row 1 with VM 1-n), further observers are described by further
 *  instances of this class.  The content item 'Observer Type' (Row 1) is always
 *  added, i.e. also for a person observer where it is optional.
 ** @note Please note that the optional included template TID 1015 (Person Observer
 *        Description) is not yet supported.  Also see the notes on the classes for
 *        TID 1003 and TID 1004.
 */
class DCMTK_CMR_EXPORT TID1002_ObserverContext
  : public DSRSubTemplate
{

  public:

    /// type used for storing the identifying attributes of a person observer
    typedef TID1003_PersonObserverIdentifyingAttributes_Value PersonObserver;

    /// type used for storing the identifying attributes of a device observer
    typedef TID1004_DeviceObserverIdentifyingAttributes_Value DeviceObserver;

    /** default constructor
     */
    TID1002_ObserverContext();

    /** check whether this template describes a person observer, i.e.\ 'Observer Type'
     *  is "Person" (TID 1002 - Row 1 and 2)
     ** @return OFTrue if a person observer is described, OFFalse otherwise
     */
    OFBool isPersonObserver() const;

    /** check whether this template describes a device observer, i.e.\ 'Observer Type'
     *  is "Device" (TID 1002 - Row 1 and 3)
     ** @return OFTrue if a device observer is described, OFFalse otherwise
     */
    OFBool isDeviceObserver() const;

    /** set content items for TID 1002 (Observer Context) with Observer Type being
     *  "Person".  This also includes the content items from TID 1003 (Person Observer
     *  Identifying Attributes).  Any previously set observer is replaced, but only if
     *  all content items could be created successfully.
     ** @param  observer  identifying attributes of the person observer, i.e. of the
     *                    human observer that created the observations
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setPersonObserver(const PersonObserver &observer,
                                  const OFBool check = OFTrue);

    /** set content items for TID 1002 (Observer Context) with Observer Type being
     *  "Device".  This also includes the content items from TID 1004 (Device Observer
     *  Identifying Attributes).  Any previously set observer is replaced, but only if
     *  all content items could be created successfully.
     ** @param  observer  identifying attributes of the device observer, i.e. of the
     *                    automated device that created the observations
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setDeviceObserver(const DeviceObserver &observer,
                                  const OFBool check = OFTrue);


  protected:

    /** replace the content of this template by the given subtree
     ** @param  subTree    subtree with the content items of the observer.  The memory
     *                     is taken over by this template, i.e. it is deleted when no
     *                     longer needed (also if an error occurs).
     *  @param  listEntry  index of the entry in the node list that is used to store
     *                     the type of the observer
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition replaceObserver(DSRDocumentSubTree *subTree,
                                const size_t listEntry);
};


/*-------------------*
 *  type definition  *
 *-------------------*/

// define short name for the SR template class
typedef TID1002_ObserverContext CMR_TID1002;


#endif
