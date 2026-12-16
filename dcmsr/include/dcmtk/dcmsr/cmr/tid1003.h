/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class TID1003_PersonObserverIdentifyingAttributes_Value
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_TID1003_H
#define CMR_TID1003_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdocst.h"
#include "dcmtk/dcmsr/dsrcodvl.h"

#include "dcmtk/dcmsr/cmr/define.h"
#include "dcmtk/dcmsr/cmr/cid7452.h"
#include "dcmtk/dcmsr/cmr/cid7453.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Implementation of the values of the DCMR Template:
 *  TID 1003 - Person Observer Identifying Attributes.
 *  In contrast to other classes implementing a template, this class does not manage a
 *  document subtree but only stores the values of the content items, which are added to
 *  the subtree of another template (e.g. TID 1002 - Observer Context) by calling
 *  addContentItems().  All added content items are annotated with a text in the format
 *  "TID 1003 - Row [n]".
 *  The values passed to the setter methods are checked (if enabled) and again when the
 *  content items are created.  An empty value resets the respective attribute.
 ** @note Please note that the optional content item TID 1003 - Row 5 (Identifier within
 *        Person Observer's Role) is not yet supported.
 */
class DCMTK_CMR_EXPORT TID1003_PersonObserverIdentifyingAttributes_Value
{

  public:

    /** constructor
     ** @param  personName  name of the human observer that created the observations
     *                      (VR=PN, mandatory, TID 1003 - Row 1).  The value is only
     *                      checked when the content items are created.
     */
    explicit TID1003_PersonObserverIdentifyingAttributes_Value(const OFString &personName);

    /** get name of the human observer (TID 1003 - Row 1)
     ** @return name of the human observer
     */
    inline const OFString &getPersonName() const
    {
        return PersonName;
    }

    /** get login name of the human observer (TID 1003 - Row 1a)
     ** @return login name of the human observer (empty if not set)
     */
    inline const OFString &getLoginName() const
    {
        return LoginName;
    }

    /** get name of the organization (TID 1003 - Row 2)
     ** @return name of the organization (empty if not set)
     */
    inline const OFString &getOrganizationName() const
    {
        return OrganizationName;
    }

    /** get role in the organization (TID 1003 - Row 3)
     ** @return role in the organization (empty if not set)
     */
    inline const DSRCodedEntryValue &getOrganizationRole() const
    {
        return OrganizationRole;
    }

    /** get role in this procedure (TID 1003 - Row 4)
     ** @return role in this procedure (empty if not set)
     */
    inline const DSRCodedEntryValue &getProcedureRole() const
    {
        return ProcedureRole;
    }

    /** set login name of the human observer, which can be used to search a local user
     *  registry to obtain more information about the observer (TID 1003 - Row 1a)
     ** @param  loginName  login name of the observer (VR=UT, might be empty)
     *  @param  check      if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setLoginName(const OFString &loginName,
                             const OFBool check = OFTrue);

    /** set organization or institution with which the human observer is affiliated for
     *  the context of the current observation (TID 1003 - Row 2)
     ** @param  organizationName  name of the organization (VR=UT, might be empty)
     *  @param  check             if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setOrganizationName(const OFString &organizationName,
                                    const OFBool check = OFTrue);

    /** set organizational role of the human observer for the context of the current
     *  observation (TID 1003 - Row 3)
     ** @param  organizationRole  role in the organization (might be empty)
     *  @param  check             if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setOrganizationRole(const CID7452_OrganizationalRole &organizationRole,
                                    const OFBool check = OFTrue);

    /** set procedural role of the human observer for the context of the current
     *  observation (TID 1003 - Row 4)
     ** @param  procedureRole  role in this procedure (might be empty)
     *  @param  check          if enabled, check value for validity before setting it
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition setProcedureRole(const CID7453_PerformingRole &procedureRole,
                                 const OFBool check = OFTrue);

    /** add content items for the stored values to the given subtree.
     *  The content items are added with relationship type "HAS OBS CONTEXT" after the
     *  current content item of the subtree, i.e. on the same level (or as the first one
     *  if the subtree is empty).  This means, they are only appended to the end if the
     *  current content item is the last one on its level.  Content items are only added
     *  for non-empty values.  Afterwards, the cursor points to the last added content
     *  item.  In case of error, the content items that have already been added are not
     *  removed, so it is recommended to pass a new, empty subtree.
     ** @param  subTree  subtree to which the content items are added
     *  @param  check    if enabled, check values for validity before setting them
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    OFCondition addContentItems(DSRDocumentSubTree &subTree,
                                const OFBool check = OFTrue) const;


  private:

    /// name of the human observer (TID 1003 - Row 1)
    OFString PersonName;
    /// login name of the human observer (TID 1003 - Row 1a)
    OFString LoginName;
    /// name of the organization (TID 1003 - Row 2)
    OFString OrganizationName;
    /// role in the organization (TID 1003 - Row 3)
    DSRCodedEntryValue OrganizationRole;
    /// role in this procedure (TID 1003 - Row 4)
    DSRCodedEntryValue ProcedureRole;
};


/*-------------------*
 *  type definition  *
 *-------------------*/

// define short name for the SR template value class
typedef TID1003_PersonObserverIdentifyingAttributes_Value CMR_TID1003_Value;


#endif
