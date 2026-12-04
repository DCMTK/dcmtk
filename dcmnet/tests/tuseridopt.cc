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
 *  Purpose: tests for class DcmUserIdentityOptions
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofconapp.h"
#include "dcmtk/ofstd/offile.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/dcmnet/useridopt.h"
#include "dcmtk/dcmnet/assoc.h"
#include "dcmtk/dcmnet/cond.h"
#include "dcmtk/dcmnet/dcuserid.h"


/* Add the user identity options to a fresh command line, parse the given
 * arguments (without program name, at most 8) and evaluate them.
 */
static void parseOptions(DcmUserIdentityOptions& opts, const int argc, const char *args[])
{
    OFConsoleApplication app("tuseridopt");
    OFCommandLine cmd;
    opts.addUserIdentityCommandlineOptions(cmd);
    char *argv[9];
    argv[0] = OFconst_cast(char *, "tuseridopt");
    for (int i = 0; i < argc; ++i)
        argv[i + 1] = OFconst_cast(char *, args[i]);
    const OFCommandLine::E_ParseStatus status = cmd.parseLine(argc + 1, argv);
    OFCHECK((status == OFCommandLine::PS_Normal) || (status == OFCommandLine::PS_NoArguments));
    opts.parseArguments(app, cmd);
}

/* Create a temporary file with the given number of bytes (all 'x').
 * Returns OFFalse if the file could not be created.
 */
static OFBool writeFile(const OFTempFile& temp, const size_t size)
{
    if (temp.getStatus().bad())
        return OFFalse;
    OFFile file;
    if (!file.fopen(temp.getFilename(), "wb"))
        return OFFalse;
    const OFString content(size, 'x');
    const OFBool result = (file.fwrite(content.c_str(), 1, size) == size);
    file.fclose();
    return result;
}

/* Configure an association request from the given options and return the
 * identity type, the content of the primary field and whether a positive
 * response was requested. Returns OFFalse if configuring fails.
 */
static OFBool configureRequest(DcmUserIdentityOptions& opts,
                               T_ASC_UserIdentityNegotiationMode& mode,
                               OFString& primField,
                               OFBool& posResponse)
{
    T_ASC_Parameters *params = NULL;
    OFCHECK(ASC_createAssociationParameters(&params, ASC_DEFAULTMAXPDU, dcmConnectionTimeout.get()).good());
    const OFBool result = opts.configureUserIdentityRequest(params).good();
    UserIdentityNegotiationSubItemRQ *rq = NULL;
    ASC_getUserIdentRQ(params, &rq);
    mode = ASC_USER_IDENTITY_NONE;
    primField.clear();
    posResponse = OFFalse;
    if (rq != NULL)
    {
        mode = rq->getIdentityType();
        char *buf = NULL;
        Uint16 len = 0;
        rq->getPrimField(buf, len);
        if (buf != NULL)
            primField.assign(buf, len);
        delete[] buf;
        posResponse = rq->isPosResponseRequested();
    }
    OFCHECK(ASC_destroyAssociationParameters(&params).good());
    return result;
}

/* Check that user name and password from the command line end up in the
 * user identity sub-item of the association request.
 */
OFTEST(dcmnet_userIdentityOptions_userPassword)
{
    DcmUserIdentityOptions opts;
    const char *args[] = { "--user", "foo", "--password", "bar", "--pos-response" };
    parseOptions(opts, 5, args);
    OFCHECK(opts.userIdentityRequested());

    T_ASC_Parameters *params = NULL;
    OFCHECK(ASC_createAssociationParameters(&params, ASC_DEFAULTMAXPDU, dcmConnectionTimeout.get()).good());
    OFCHECK(opts.configureUserIdentityRequest(params).good());
    UserIdentityNegotiationSubItemRQ *rq = NULL;
    ASC_getUserIdentRQ(params, &rq);
    OFCHECK(rq != NULL);
    if (rq != NULL)
    {
        OFCHECK_EQUAL(rq->getIdentityType(), ASC_USER_IDENTITY_USER_PASSWORD);
        OFCHECK(rq->isPosResponseRequested());
        char *buf = NULL;
        Uint16 len = 0;
        rq->getPrimField(buf, len);
        OFCHECK_EQUAL(OFString(buf, len), "foo");
        delete[] buf;
        buf = NULL;
        rq->getSecField(buf, len);
        OFCHECK_EQUAL(OFString(buf, len), "bar");
        delete[] buf;
    }
    OFCHECK(ASC_destroyAssociationParameters(&params).good());
}

/* Check that no user identity sub-item is created without any of the user
 * identity options.
 */
OFTEST(dcmnet_userIdentityOptions_none)
{
    DcmUserIdentityOptions opts;
    parseOptions(opts, 0, NULL);
    OFCHECK(!opts.userIdentityRequested());
    T_ASC_UserIdentityNegotiationMode mode;
    OFString primField;
    OFBool posResponse;
    OFCHECK(configureRequest(opts, mode, primField, posResponse));
    OFCHECK_EQUAL(mode, ASC_USER_IDENTITY_NONE);
}

/* Check that the Kerberos, SAML or JWT file is read completely, and that
 * empty, missing and too large (more than 65535 bytes) files are rejected.
 */
OFTEST(dcmnet_userIdentityOptions_identityFile)
{
    T_ASC_UserIdentityNegotiationMode mode;
    OFString primField;
    OFBool posResponse;

    // a JWT file of maximum size is read completely
    OFTempFile maxFile;
    OFCHECK(writeFile(maxFile, 65535));
    DcmUserIdentityOptions jwtOpts;
    const char *jwtArgs[] = { "--jwt", maxFile.getFilename() };
    parseOptions(jwtOpts, 2, jwtArgs);
    OFCHECK(configureRequest(jwtOpts, mode, primField, posResponse));
    OFCHECK_EQUAL(mode, ASC_USER_IDENTITY_JWT);
    OFCHECK_EQUAL(primField.length(), OFstatic_cast(size_t, 65535));
    OFCHECK(!posResponse);

    // a larger file is rejected instead of being truncated
    OFTempFile bigFile;
    OFCHECK(writeFile(bigFile, 65536));
    DcmUserIdentityOptions bigOpts;
    const char *bigArgs[] = { "--kerberos", bigFile.getFilename() };
    parseOptions(bigOpts, 2, bigArgs);
    OFCHECK(!configureRequest(bigOpts, mode, primField, posResponse));
    OFCHECK_EQUAL(mode, ASC_USER_IDENTITY_NONE);

    // an empty file is rejected
    OFTempFile emptyFile;
    OFCHECK(writeFile(emptyFile, 0));
    DcmUserIdentityOptions emptyOpts;
    const char *emptyArgs[] = { "--saml", emptyFile.getFilename() };
    parseOptions(emptyOpts, 2, emptyArgs);
    OFCHECK(!configureRequest(emptyOpts, mode, primField, posResponse));

    // a missing file is rejected
    OFString missingFile = maxFile.getFilename();
    missingFile += ".missing";
    DcmUserIdentityOptions missingOpts;
    const char *missingArgs[] = { "--kerberos", missingFile.c_str() };
    parseOptions(missingOpts, 2, missingArgs);
    OFCHECK(!configureRequest(missingOpts, mode, primField, posResponse));
}

/* Check that a missing user identity response is only accepted if no
 * positive response was requested, for all user identity types.
 */
OFTEST(dcmnet_userIdentityOptions_checkResponse)
{
    OFTempFile identFile;
    OFCHECK(writeFile(identFile, 10));
    const char *modes[][2] = {
        { "--user", "foo" },
        { "--kerberos", identFile.getFilename() },
        { "--saml", identFile.getFilename() },
        { "--jwt", identFile.getFilename() }
    };
    for (size_t i = 0; i < 4; ++i)
    {
        // without positive response requested, no response is fine
        DcmUserIdentityOptions noRspOpts;
        const char *noRspArgs[] = { modes[i][0], modes[i][1] };
        parseOptions(noRspOpts, 2, noRspArgs);
        T_ASC_Parameters *params = NULL;
        OFCHECK(ASC_createAssociationParameters(&params, ASC_DEFAULTMAXPDU, dcmConnectionTimeout.get()).good());
        OFCHECK(noRspOpts.checkUserIdentityResponse(params).good());

        // with positive response requested, a response is required
        DcmUserIdentityOptions rspOpts;
        const char *rspArgs[] = { modes[i][0], modes[i][1], "--pos-response" };
        parseOptions(rspOpts, 3, rspArgs);
        OFCHECK(rspOpts.checkUserIdentityResponse(params) == ASC_USERIDENTIFICATIONFAILED);
        OFCHECK(ASC_setIdentAC(params, NULL, 0).good());
        OFCHECK(rspOpts.checkUserIdentityResponse(params).good());
        OFCHECK(ASC_destroyAssociationParameters(&params).good());
    }
}
