/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class TID1003_PersonObserverIdentifyingAttributes_Value
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/tid1003.h"
#include "dcmtk/dcmsr/codes/dcm.h"

#include "dcmtk/dcmdata/dcvrut.h"


// helper macros for checking the return value of API calls
#define CHECK_RESULT(call) if (result.good()) result = call
#define STORE_RESULT(call) result = call


TID1003_PersonObserverIdentifyingAttributes_Value::TID1003_PersonObserverIdentifyingAttributes_Value(const OFString &personName)
  : PersonName(personName),
    LoginName(),
    OrganizationName(),
    OrganizationRole(),
    ProcedureRole()
{
}


OFCondition TID1003_PersonObserverIdentifyingAttributes_Value::setLoginName(const OFString &loginName,
                                                                            const OFBool check)
{
    OFCondition result = EC_Normal;
    /* an empty value is used to reset the attribute */
    if (check && !loginName.empty())
    {
        /* same check as for a TEXT content item (character set is unknown) */
        result = DcmUnlimitedText::checkStringValue(loginName, "UNKNOWN");
    }
    if (result.good())
        LoginName = loginName;
    return result;
}


OFCondition TID1003_PersonObserverIdentifyingAttributes_Value::setOrganizationName(const OFString &organizationName,
                                                                                   const OFBool check)
{
    OFCondition result = EC_Normal;
    /* an empty value is used to reset the attribute */
    if (check && !organizationName.empty())
    {
        /* same check as for a TEXT content item (character set is unknown) */
        result = DcmUnlimitedText::checkStringValue(organizationName, "UNKNOWN");
    }
    if (result.good())
        OrganizationName = organizationName;
    return result;
}


OFCondition TID1003_PersonObserverIdentifyingAttributes_Value::setOrganizationRole(const CID7452_OrganizationalRole &organizationRole,
                                                                                   const OFBool check)
{
    /* an empty value is used to reset the attribute */
    const OFCondition result = check ? organizationRole.checkSelectedValue() : EC_Normal;
    if (result.good())
        OrganizationRole = organizationRole.getSelectedValue();
    return result;
}


OFCondition TID1003_PersonObserverIdentifyingAttributes_Value::setProcedureRole(const CID7453_PerformingRole &procedureRole,
                                                                                const OFBool check)
{
    /* an empty value is used to reset the attribute */
    const OFCondition result = check ? procedureRole.checkSelectedValue() : EC_Normal;
    if (result.good())
        ProcedureRole = procedureRole.getSelectedValue();
    return result;
}


OFCondition TID1003_PersonObserverIdentifyingAttributes_Value::addContentItems(DSRDocumentSubTree &subTree,
                                                                               const OFBool check) const
{
    OFCondition result;
    /* TID 1003 (Person Observer Identifying Attributes) Row 1 */
    STORE_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_PName, CODE_DCM_PersonObserverName));
    CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(PersonName, check));
    CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1003 - Row 1"));
    /* TID 1003 (Person Observer Identifying Attributes) Row 1a */
    if (!LoginName.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_PersonObserverLoginName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(LoginName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1003 - Row 1a"));
    }
    /* TID 1003 (Person Observer Identifying Attributes) Row 2 */
    if (!OrganizationName.empty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Text, CODE_DCM_PersonObserverOrganizationName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setStringValue(OrganizationName, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1003 - Row 2"));
    }
    /* TID 1003 (Person Observer Identifying Attributes) Row 3 */
    if (!OrganizationRole.isEmpty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Code, CODE_DCM_PersonObserverRoleInTheOrganization, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setCodeValue(OrganizationRole, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1003 - Row 3"));
    }
    /* TID 1003 (Person Observer Identifying Attributes) Row 4 */
    if (!ProcedureRole.isEmpty())
    {
        CHECK_RESULT(subTree.addContentItem(DSRTypes::RT_hasObsContext, DSRTypes::VT_Code, CODE_DCM_PersonObserverRoleInThisProcedure, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setCodeValue(ProcedureRole, check));
        CHECK_RESULT(subTree.getCurrentContentItem().setAnnotationText("TID 1003 - Row 4"));
    }
    return result;
}
