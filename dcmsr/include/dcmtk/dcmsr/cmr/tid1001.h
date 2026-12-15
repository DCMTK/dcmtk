/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class TID1001_ObservationContext
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_TID1001_H
#define CMR_TID1001_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrstpl.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/cid7445.h"
#include "dcmtk/dcmsr/cmr/cid7452.h"
#include "dcmtk/dcmsr/cmr/cid7453.h"
#include "dcmtk/dcmsr/cmr/tid1002.h"

#include "dcmtk/ofstd/ofdeprec.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of DCMR Template:
 *  TID 1001 - Observation Context (and included templates 1002-1004).
 *  Each observer is described by a separate instance of TID 1002 (Observer Context),
 *  which is included as TID 1001 - Row 1 (VM 1-n).  The observers are added in the
 *  order of the method calls.  The nodes of the included template TID 1002 are
 *  annotated with "TID 1001 - Row 1", the content items of the included templates
 *  are annotated as described there.
 ** @note Please note that the included templates 1005-1010 are not yet supported.
 */
class DCMTK_CMR_EXPORT TID1001_ObservationContext
  : public DSRSubTemplate
{

  public:

    /** type used for storing and managing a list of device participating roles.
     *  @deprecated This type is only used by a deprecated method.  Each list entry is a
     *    complete context group object, i.e. copying it also copies the extended coded
     *    entries (if any).  Use the class DeviceObserver instead, which stores only the
     *    selected coded entries.
     */
    OFdeprecated_msg("use DeviceObserver::addProcedureRole() instead")
    typedef OFList<CID7445_DeviceParticipatingRole> DeviceParticipatingRolesList;

    /// type used for storing the identifying attributes of a person observer
    typedef TID1002_ObserverContext::PersonObserver PersonObserver;

    /// type used for storing the identifying attributes of a device observer
    typedef TID1002_ObserverContext::DeviceObserver DeviceObserver;

    /** default constructor
     */
    TID1001_ObservationContext();

    /** clear internal member variables.
     *  Also see notes on the clear() method of the base class.
     */
    virtual void clear();

    /** check whether the current internal state is valid.
     *  That means, check whether the base class is valid, whether at least one observer
     *  has been added and whether the current instance of the included template TID 1002
     *  (Observer Context) is either empty or valid.
     ** @return OFTrue if valid, OFFalse otherwise
     */
    virtual OFBool isValid() const;

    /** get observer context of this template as defined by TID 1002 (Observer Context),
     *  i.e.\ the current instance of TID 1001 - Row 1.
     *  The current instance is the most recently added one.  It is added to the tree of
     *  this template by addObserverContext() or when the first observer is added, i.e.
     *  before that, it does not contribute any content items.  Further instances can be
     *  added by calling addObserverContext().
     ** @return reference to internally managed SR template (current instance)
     */
    inline TID1002_ObserverContext &getObserverContext() const
    {
        return *OFstatic_cast(TID1002_ObserverContext *, ObserverContext.get());
    }

    /** add an instance of TID 1002 (Observer Context) as an included template to this
     *  template (TID 1001 - Row 1).  If no instance has been added so far, the current
     *  instance is added as the first content item of this template.  Otherwise, a new
     *  instance is created and added after the last one.  Access to the current
     *  instance is available through getObserverContext().
     ** @param  checkEmpty  by default, it is checked whether the current instance of
     *                      TID 1002 is empty, and thus no new instance is created.
     *                      Setting this parameter to OFFalse disables this check and
     *                      always creates and adds a new instance of this sub-template.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addObserverContext(const OFBool checkEmpty = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being "Person".
     *  This also includes the content items from TID 1003 (Person Observer Identifying
     *  Attributes).  See addPersonObserver(const PersonObserver &, const OFBool) for
     *  details.
     ** @param  personName        name of human observer that created the observations
     *                            (VR=PN, mandatory)
     *  @param  organizationName  organization or institution with which the human observer
     *                            is affiliated for the context of the current observation
     *                            (VR=UT, optional)
     *  @param  organizationRole  organizational role of human observer for the context of
     *                            the current observation (optional)
     *  @param  procedureRole     procedural role of human observer for the context of the
     *                            current observation (optional)
     *  @param  check             if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addPersonObserver(const OFString &personName,
                                  const OFString &organizationName = "",
                                  const CID7452_OrganizationalRole &organizationRole = CID7452_OrganizationalRole(),
                                  const CID7453_PerformingRole &procedureRole = CID7453_PerformingRole(),
                                  const OFBool check = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being "Person".
     *  This also includes the content items from TID 1003 (Person Observer Identifying
     *  Attributes).  Therefore, addObserverContext() is called and the observer is set
     *  in the current instance of TID 1002.  If the current instance is not empty, a
     *  new instance is created, i.e. a previously set observer is never replaced.
     ** @param  observer  identifying attributes of the person observer, i.e. of the
     *                    human observer that created the observations
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addPersonObserver(const PersonObserver &observer,
                                  const OFBool check = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being "Device".
     *  This also includes the content items from TID 1004 (Device Observer Identifying
     *  Attributes).  See addDeviceObserver(const DeviceObserver &, const OFBool) for
     *  details.
     *  @deprecated This method is deprecated and will be removed in the future.
     *    Please use addDeviceObserver(const DeviceObserver &, const OFBool) instead,
     *    which is easier to use and avoids copying the context group objects in
     *    'procedureRoles' (including any extended coded entries).
     ** @param  deviceUID         unique identifier of automated device that created the
     *                            observations (VR=UI, mandatory)
     *  @param  deviceName        institution-provided identifier of automated device that
     *                            created the observations (VR=UT, optional)
     *  @param  manufacturer      manufacturer of automated device that created the
     *                            observations (VR=UT, optional)
     *  @param  modelName         manufacturer-provided model name of automated device that
     *                            created the observations (VR=UT, optional)
     *  @param  serialNumber      manufacturer-provided serial number of automated device
     *                            that created the observations (VR=UT, optional)
     *  @param  physicalLocation  location of automated device that created the observations
     *                            whilst the observations were being made (VR=UT,
     *                            optional)
     *  @param  procedureRoles    the roles played by a device in a procedure (optional,
     *                            multiple values allowed)
     *  @param  stationAEtitle    application entity title of the device (VR=UT, optional)
     *  @param  check             if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFdeprecated_msg("use addDeviceObserver(const DeviceObserver &, const OFBool) instead")
    OFCondition addDeviceObserver(const OFString &deviceUID,
                                  const OFString &deviceName = "",
                                  const OFString &manufacturer = "",
                                  const OFString &modelName = "",
                                  const OFString &serialNumber = "",
                                  const OFString &physicalLocation = "",
                                  const OFList<CID7445_DeviceParticipatingRole> &procedureRoles = OFList<CID7445_DeviceParticipatingRole>(),
                                  const OFString &stationAEtitle = "",
                                  const OFBool check = OFTrue);

    /** add content items for TID 1002 (Observer Context) with Observer Type being "Device".
     *  This also includes the content items from TID 1004 (Device Observer Identifying
     *  Attributes).  Therefore, addObserverContext() is called and the observer is set
     *  in the current instance of TID 1002.  If the current instance is not empty, a
     *  new instance is created, i.e. a previously set observer is never replaced.
     ** @param  observer  identifying attributes of the device observer, i.e. of the
     *                    automated device that created the observations
     *  @param  check     if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addDeviceObserver(const DeviceObserver &observer,
                                  const OFBool check = OFTrue);

    /** add content items for TID 1005 (Procedure Context)
     ** @return always returns EC_NotYetImplemented since this methods has not been implemented yet
     */
    OFCondition addProcedureContext();

    /** add content items for TID 1006 (Subject Context), and included TID 1007-1010
     ** @return always returns EC_NotYetImplemented since this methods has not been implemented yet
     */
    OFCondition addSubjectContext();


  private:

    // shared pointer to included template "Observer Context" (TID 1002), current instance
    DSRSharedSubTemplate ObserverContext;

 // --- declaration of copy constructor and assignment operator

    TID1001_ObservationContext(const TID1001_ObservationContext &);
    TID1001_ObservationContext &operator=(const TID1001_ObservationContext &);
};


/*-------------------*
 *  type definition  *
 *-------------------*/

// define short name for the SR template class
typedef TID1001_ObservationContext CMR_TID1001;


#endif
