/*
 *
 *  Copyright (C) 2026, OFFIS e.V.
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
 *  Module:  dcmnet
 *
 *  Author:  Michael Onken
 *
 *  Purpose:
 *    classes: DcmUserIdentityOptions
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/dcmnet/useridopt.h"
#include "dcmtk/dcmnet/assoc.h"
#include "dcmtk/dcmnet/cond.h"
#include "dcmtk/dcmnet/diutil.h"
#include "dcmtk/ofstd/ofconapp.h"
#include "dcmtk/ofstd/offile.h"
#include "dcmtk/ofstd/ofvector.h"


DcmUserIdentityOptions::DcmUserIdentityOptions()
: opt_identMode(ASC_USER_IDENTITY_NONE)
, opt_user()
, opt_password()
, opt_identFile()
, opt_identResponse(OFFalse)
{
}


DcmUserIdentityOptions::~DcmUserIdentityOptions()
{
}


void DcmUserIdentityOptions::addUserIdentityCommandlineOptions(OFCommandLine& cmd)
{
    cmd.addSubGroup("user identity negotiation:");
      cmd.addOption("--user",           "-usr", 1, "[u]ser name: string",
                                                   "authenticate using user name u");
      cmd.addOption("--password",       "-pwd", 1, "[p]assword: string (only with --user)",
                                                   "authenticate using password p");
      cmd.addOption("--empty-password", "-epw",    "send empty password (only with --user)");
      cmd.addOption("--kerberos",       "-kt",  1, "[f]ilename: string",
                                                   "read kerberos ticket from file f");
      cmd.addOption("--saml",                   1, "[f]ilename: string",
                                                   "read SAML request from file f");
      cmd.addOption("--jwt",                    1, "[f]ilename: string",
                                                   "read JWT data from file f");
      cmd.addOption("--pos-response",   "-rsp",    "expect positive response");
}


void DcmUserIdentityOptions::parseArguments(OFConsoleApplication& app, OFCommandLine& cmd)
{
    cmd.beginOptionBlock();
    if (cmd.findOption("--user"))
    {
        app.checkValue(cmd.getValue(opt_user));
        opt_identMode = ASC_USER_IDENTITY_USER;
    }
    if (cmd.findOption("--kerberos"))
    {
        app.checkValue(cmd.getValue(opt_identFile));
        opt_identMode = ASC_USER_IDENTITY_KERBEROS;
    }
    if (cmd.findOption("--saml"))
    {
        app.checkValue(cmd.getValue(opt_identFile));
        opt_identMode = ASC_USER_IDENTITY_SAML;
    }
    if (cmd.findOption("--jwt"))
    {
        app.checkValue(cmd.getValue(opt_identFile));
        opt_identMode = ASC_USER_IDENTITY_JWT;
    }
    cmd.endOptionBlock();
    cmd.beginOptionBlock();
    if (cmd.findOption("--password"))
    {
        app.checkDependence("--password", "--user", opt_identMode == ASC_USER_IDENTITY_USER);
        app.checkValue(cmd.getValue(opt_password));
        opt_identMode = ASC_USER_IDENTITY_USER_PASSWORD;
    }
    if (cmd.findOption("--empty-password"))
    {
        app.checkDependence("--empty-password", "--user", opt_identMode == ASC_USER_IDENTITY_USER);
        opt_password = "";
        opt_identMode = ASC_USER_IDENTITY_USER_PASSWORD;
    }
    cmd.endOptionBlock();
    if (cmd.findOption("--pos-response"))
    {
        app.checkDependence("--pos-response", "--user, --kerberos, --saml or --jwt", opt_identMode != ASC_USER_IDENTITY_NONE);
        opt_identResponse = OFTrue;
    }
}


OFBool DcmUserIdentityOptions::userIdentityRequested() const
{
    return (opt_identMode != ASC_USER_IDENTITY_NONE);
}


OFCondition DcmUserIdentityOptions::configureUserIdentityRequest(T_ASC_Parameters *params)
{
    OFCondition cond = EC_Normal;
    switch (opt_identMode)
    {
        case ASC_USER_IDENTITY_NONE:
            // nothing to do
            break;
        case ASC_USER_IDENTITY_USER:
            cond = ASC_setIdentRQUserOnly(params, opt_user, opt_identResponse);
            break;
        case ASC_USER_IDENTITY_USER_PASSWORD:
            cond = ASC_setIdentRQUserPassword(params, opt_user, opt_password, opt_identResponse);
            break;
        case ASC_USER_IDENTITY_KERBEROS:
        case ASC_USER_IDENTITY_SAML:
        case ASC_USER_IDENTITY_JWT:
        {
            OFFile identFile;
            if (!identFile.fopen(opt_identFile.c_str(), "rb"))
            {
                OFString openerror;
                identFile.getLastErrorString(openerror);
                DCMNET_ERROR("Unable to open Kerberos, SAML or JWT file: " << openerror);
                return EC_IllegalCall;
            }
            // read the file without determining its size first, so that pipes
            // can also be used. One byte more than the maximum length of the
            // user identity value (65535 bytes) is read to detect larger files.
            OFVector<char> buf(65536);
            const size_t bytesRead = identFile.fread(&buf[0], 1, buf.size());
            if (identFile.error())
            {
                DCMNET_ERROR("Unable to read Kerberos, SAML or JWT file: "
                    << OFStandard::getLastSystemErrorCode().message());
                return EC_IllegalCall;
            }
            if (bytesRead == 0)
            {
                DCMNET_ERROR("Unable to read Kerberos, SAML or JWT file: File is empty");
                return EC_IllegalCall;
            }
            if (bytesRead > 65535)
            {
                DCMNET_ERROR("Kerberos, SAML or JWT file is larger than 65535 bytes");
                return EC_IllegalCall;
            }
            // casting to Uint16 is safe since the length has been checked above
            if (opt_identMode == ASC_USER_IDENTITY_KERBEROS)
                cond = ASC_setIdentRQKerberos(params, &buf[0], OFstatic_cast(Uint16, bytesRead), opt_identResponse);
            else if (opt_identMode == ASC_USER_IDENTITY_SAML)
                cond = ASC_setIdentRQSaml(params, &buf[0], OFstatic_cast(Uint16, bytesRead), opt_identResponse);
            else // JWT
                cond = ASC_setIdentRQJwt(params, &buf[0], OFstatic_cast(Uint16, bytesRead), opt_identResponse);
            break;
        }
        default:
            cond = EC_IllegalCall;
            break;
    }
    if (cond.bad())
    {
        OFString temp_str;
        DCMNET_ERROR(DimseCondition::dump(temp_str, cond));
    }
    return cond;
}


OFCondition DcmUserIdentityOptions::checkUserIdentityResponse(T_ASC_Parameters *params) const
{
    if (params == NULL)
        return ASC_NULLKEY;

    /* So far it is only checked whether a requested, positive response was
       actually received */

    // In case we sent no user identity request, there are no checks at all
    if ((opt_identMode == ASC_USER_IDENTITY_NONE) || (!opt_identResponse))
        return EC_Normal;

    // If positive response was requested, we expect a corresponding response
    // (for all user identity types)
    UserIdentityNegotiationSubItemAC *rsp = NULL;
    ASC_getUserIdentAC(params, &rsp);
    if (rsp == NULL)
    {
        DCMNET_ERROR("User Identity Negotiation failed: Positive response requested but none received");
        return ASC_USERIDENTIFICATIONFAILED;
    }
    return EC_Normal;
}
