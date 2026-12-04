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

#ifndef USERIDOPT_H
#define USERIDOPT_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/ofcond.h"       /* for OFCondition */
#include "dcmtk/ofstd/ofstring.h"     /* for OFString */
#include "dcmtk/dcmnet/dcuserid.h"    /* for T_ASC_UserIdentityNegotiationMode */
#include "dcmtk/dcmnet/dndefine.h"    /* for DCMTK_DCMNET_EXPORT */

class OFConsoleApplication;
class OFCommandLine;
struct T_ASC_Parameters;

/** A class that handles the command line options for User Identity
 *  Negotiation used by DCMTK applications acting as association requestor.
 *  DcmUserIdentityOptions adds the related command line options, parses and
 *  evaluates them, sets up the User Identity Negotiation sub-item of the
 *  association request and checks the association acceptor's response.
 */
class DCMTK_DCMNET_EXPORT DcmUserIdentityOptions
{
public:

    /// Constructor
    DcmUserIdentityOptions();

    /// Destructor
    virtual ~DcmUserIdentityOptions();

    /** Add the command line options for User Identity Negotiation as a
     *  separate sub-group to the current group of the given command line.
     *  @param cmd a reference to an OFCommandLine object used to parse
     *    the command line arguments given to the calling application
     */
    virtual void addUserIdentityCommandlineOptions(OFCommandLine& cmd);

    /** Parse and evaluate the given command line arguments.
     *  @param app a reference to an OFConsoleApplication object used in the
     *    calling application
     *  @param cmd a reference to an OFCommandLine object used to parse
     *    the command line arguments given to the calling application
     */
    virtual void parseArguments(OFConsoleApplication& app, OFCommandLine& cmd);

    /** Returns true if User Identity Negotiation was requested, false otherwise.
     *  Caller must ensure that parseArguments() has been run before this method.
     *  @return true if User Identity Negotiation was requested, false otherwise
     */
    virtual OFBool userIdentityRequested() const;

    /** Set up the User Identity Negotiation sub-item of the association
     *  request based on the evaluated command line arguments. For Kerberos,
     *  SAML and JWT, the related file is read, which must not be larger than
     *  65535 bytes. Does nothing if User Identity Negotiation was not
     *  requested. Errors are reported to the logger.
     *  @param params the association parameters to be filled
     *  @return EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition configureUserIdentityRequest(T_ASC_Parameters *params);

    /** Check the User Identity Negotiation response received from the
     *  association acceptor. So far, it is only checked whether a positive
     *  response was received if it has been requested. Errors are reported
     *  to the logger.
     *  @param params the association parameters of the accepted association
     *  @return EC_Normal if successful or no check was needed, an error code
     *    otherwise
     */
    virtual OFCondition checkUserIdentityResponse(T_ASC_Parameters *params) const;

protected:

    /// User Identity Negotiation mode
    T_ASC_UserIdentityNegotiationMode opt_identMode;

    /// user name
    OFString opt_user;

    /// password
    OFString opt_password;

    /// name of the file containing the Kerberos ticket, SAML assertion or JWT
    OFString opt_identFile;

    /** denotes whether we ask for an explicit server response for our
     *  identity negotiation request and only continue if this positive
     *  response is provided by the SCP
     */
    OFBool opt_identResponse;

private:

    /// private undefined copy constructor
    DcmUserIdentityOptions(const DcmUserIdentityOptions&);

    /// private undefined assignment operator
    DcmUserIdentityOptions& operator=(const DcmUserIdentityOptions&);
};

#endif // USERIDOPT_H
