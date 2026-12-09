/*
 *
 *  Copyright (C) 2017-2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    Open Connections GmbH
 *    Stau 33
 *    D-26122 Oldenburg, Germany
 *
 *
 *  Module:  dcmnet
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Test DcmSCP and DcmSCU classes (only certain aspects so far)
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#ifdef WITH_THREADS

#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/ofstd/oftimer.h"
#include "dcmtk/ofstd/ofrand.h"
#include "dcmtk/dcmnet/scp.h"
#include "dcmtk/dcmnet/scu.h"


/** SCP derived from DcmSCP in order to test two types of virtual methods:
 *  <ul>
 *    <li> Notifiers: Called for some events happening in DcmSCP. So far
 *    only the notifiers notifyConnectionTimeout() as and notifyAssociationTermination
 *    are tested</li>
 *    <li> Setters: Functions returning a value in order to enforce
 *    a specific DcmSCP behavior. So far, only stopAfterCurrentAssociation() and
 *    stopAfterConnectionTimeout() are tested.
 *  </ul>
 *  Additionally the SCP derives from OFThread in order to construct the
 *  test case (i.e. send data with SCU at the same time and check results).
 */
struct TestSCP: DcmSCP, OFThread
{

    /** Constructor
     */
    TestSCP() :
        DcmSCP(),
        m_listen_result(EC_NotYetImplemented), // value indicating "not set"
        m_set_stop_after_assoc(OFFalse),
        m_set_stop_after_timeout(OFFalse),
        m_set_reject_calling_host(OFFalse),
        m_stop_after_assoc_result(OFFalse),
        m_stop_after_timeout_result(OFFalse),
        m_notify_connection_timeout_result(OFFalse),
        m_notify_assoc_termination_result(OFFalse)
    {
    }

    /** Clear settings
     */
    void clear()
    {
        m_listen_result = EC_NotYetImplemented;
        m_set_stop_after_assoc = OFFalse;
        m_set_stop_after_timeout = OFFalse;
        m_set_reject_calling_host = OFFalse;
        m_stop_after_assoc_result = OFFalse;
        m_stop_after_timeout_result = OFFalse;
        m_notify_connection_timeout_result = OFFalse;
        m_notify_assoc_termination_result = OFFalse;
    }

    /** Overwrite method from DcmSCP in order to test feature to stop after current
     *  association.
     *  @return Returns value of m_set_stop_after_assoc
     */
    virtual OFBool stopAfterCurrentAssociation()
    {
        if (m_set_stop_after_assoc)
        {
            m_stop_after_assoc_result = OFTrue;
        }
        else
        {
            m_stop_after_assoc_result = OFFalse;
        }
        return m_set_stop_after_assoc;
    }

    /** Overwrite method from DcmSCP in order to test feature to stop after
    *   the SCP's connection timeout occurred in non-blocking mode.
    *   @return Returns value of m_set_stop_after_timeout
    */
    virtual OFBool stopAfterConnectionTimeout()
    {
        if (m_set_stop_after_timeout)
        {
            m_stop_after_timeout_result = OFTrue;
        }
        else
        {
            m_stop_after_timeout_result = OFFalse;
        }
        return m_stop_after_timeout_result;
    }

    /** Overwrite method from DcmSCP in order to test feature that SCP reports
     *  connection timeout in non-blocking mode.
     */
    virtual void notifyConnectionTimeout()
    {
        m_notify_connection_timeout_result = OFTrue;
    }

    /** Overwrite method from DcmSCP in order to test feature that SCP reports
     *  the termination of an association.
     */
    virtual void notifyAssociationTermination()
    {
        m_notify_assoc_termination_result = OFTrue;
    }

    /** Overwrite method from DcmSCP in order to test feature that SCP rejects
     *  a forbidden host.
     *  @param hostOrIP The host name or IP address to be checked
     */
    virtual OFBool checkCallingHostAccepted(const OFString& hostOrIP)
    {
        // In order to test this feature, we do not need to perform actual checking
        (void)hostOrIP;
        if (m_set_reject_calling_host)
        {
            m_calling_host_accepted = OFFalse;
            return OFFalse;
        }
        else
        {
            m_calling_host_accepted = OFTrue;
            return OFTrue;
        }
    }

    /// The result returned my SCP's listen() method
    OFCondition m_listen_result;
    /// If set, the SCP should stop after the currently running association
    OFBool m_set_stop_after_assoc;
    /// If set, the SCP should stop after TCP timeout occurred in non-blocking mode
    OFBool m_set_stop_after_timeout;
    /// If set, the SCP should not allow the calling host (whatever it is)
    OFBool m_set_reject_calling_host;
    /// Indicator whether related virtual function was called and returned accordingly
    OFBool m_stop_after_assoc_result;
    /// Indicator whether related virtual function was called and returned accordingly
    OFBool m_stop_after_timeout_result;
    /// Indicator whether the calling host was accepted
    OFBool m_calling_host_accepted;
    /// Indicator whether related virtual notifier function was called
    OFBool m_notify_connection_timeout_result;
    /// Indicator whether related virtual notifier function was called
    OFBool m_notify_assoc_termination_result;

    /** Method called by OFThread to start SCP operation. Starts acceptAssociations() loop of DcmSCP.
    */
    virtual void run()
    {
        m_listen_result = acceptAssociations();
    }

};

// -------------- End of class TestSCP -------------------------


/** Manually configure Verification SOP class on server
 *  @param cfg The SCP configuration to modify
 */
void configure_scp_for_echo(DcmSCPConfig& cfg, Uint16 listenPort, T_ASC_SC_ROLE roleOfRequestor = ASC_SC_ROLE_DEFAULT)
{
    cfg.setPort(listenPort);
    OFList<OFString> xfers;
    xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(cfg.addPresentationContext(UID_VerificationSOPClass, xfers, roleOfRequestor).good());
}


/** Send ECHO to SCP
 *  @param called_ae_title The Called AE Title to be used
 *  @param do_release  If OFTrue, SCU should release the association (otherwise
 *         we expect the SCP to do that)
 *  @param secs_after_echo Seconds to wait after sending echo
 */
void scu_sends_echo(
  const OFString& called_ae_title,
  const Uint16 port,
  const OFBool expect_assoc_reject = OFFalse,
  const OFBool do_release = OFTrue,
  const int secs_after_echo = 0,
  const int sec_before_echo = 2)
{
    // make sure server is up
    OFStandard::forceSleep(sec_before_echo);
    DcmSCU scu;
    scu.setAETitle("TEST_SCU");
    scu.setPeerAETitle(called_ae_title);
    scu.setPeerHostName("localhost");
    scu.setPeerPort(port);
    OFList<OFString> xfers;
    xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCondition result;
    OFCHECK_MSG((result = scu.addPresentationContext(UID_VerificationSOPClass, xfers)).good(), result.text());
    OFCHECK_MSG((result = scu.initNetwork()).good(), result.text());
    result = scu.negotiateAssociation();
    if (!expect_assoc_reject)
    {
        OFCHECK_MSG(result.good(), result.text());
        OFCHECK_MSG((result = scu.sendECHORequest(1)).good(), result.text());
        OFStandard::forceSleep(secs_after_echo);
        if (do_release)
        {
            OFCHECK_MSG((result = scu.releaseAssociation()).good(), result.text());
        }
    }
    else
    {
        OFCHECK_MSG(result == DUL_ASSOCIATIONREJECTED, "Association should have been rejected but was accepted instead");
    }
    return;
}


// Test case that checks whether server returns if it is configured to stop
// after current association
OFTEST_FLAGS(dcmnet_scp_stop_after_current_association, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    // Configure SCP for Verification and start it. First we check that the
    // server does *not* return after association without configuring it
    // accordingly
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);
    config.setAETitle("STOP_AFTER_ASSOC");
    config.setConnectionBlockingMode(DUL_BLOCK);
    OFCHECK(scp.openListenPort().good());
    const Uint16 port = config.getPort();
    scp.start();

    // Send ECHO, and wait to be sure SCP has time to exit
    scu_sends_echo("STOP_AFTER_ASSOC", port);
    // Make sure server would have time to return
    OFStandard::forceSleep(2);

    // Check whether all test variables have the correct values
    OFCHECK(scp.m_listen_result == EC_NotYetImplemented); // still listening
    OFCHECK(scp.m_stop_after_assoc_result == OFFalse);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue); // SCU released association

    // Tell SCP to stop after association and run SCU again
    scp.clear();
    scp.m_set_stop_after_assoc = OFTrue;
    scu_sends_echo("STOP_AFTER_ASSOC", port);
    OFStandard::forceSleep(2);

    // Check whether all test variables have the correct values
    OFCHECK(scp.m_listen_result == NET_EC_StopAfterAssociation);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue); // SCU released association

    scp.join();
}


// Test case that checks whether server returns with the correct error code if
// configured with an invalid configuration (here: no presentation contexts)
OFTEST_FLAGS(dcmnet_scp_fail_on_invalid_association_configuration, EF_Slow)
{
    // Configure SCP but do not add any presentation contexts
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    config.setPort(0);
    config.setAETitle("TEST_INVALID_CFG");
    config.setConnectionBlockingMode(DUL_NOBLOCK);
    // Ensure that if the server starts listen loop (it should not), the
    // related thread returns anyway.
    config.setConnectionTimeout(3);
    scp.m_set_stop_after_timeout = OFTrue;

    OFCHECK(scp.openListenPort() == NET_EC_InvalidSCPAssociationProfile);
}


// Test case that checks whether server checks for allowed/disallowed host
// names, i.e. it refuses the association in case the connecting host
// is not accepted by the related virtual method.
OFTEST_FLAGS(dcmnet_scp_fail_on_disallowed_host, EF_Slow)
{
    // Configure SCP for Verification
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);
    config.setAETitle("REJECT_HOST");
    config.setConnectionBlockingMode(DUL_BLOCK);
    // Make sure SCP always returns
    scp.m_set_stop_after_assoc = OFTrue;
    // Tell SCP to reject calling host
    scp.m_set_reject_calling_host = OFTrue;
    OFCHECK(scp.openListenPort().good());
    const Uint16 port = config.getPort();
    scp.start();

    scu_sends_echo("REJECT_HOST", port, OFTrue /* expect that association is being refused */);
    OFStandard::forceSleep(2);  // make sure server would have time to return

    // Check whether all test variables have the correct values
    OFCHECK(scp.m_listen_result == NET_EC_StopAfterAssociation);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue);
    // Check whether the calling host has been the reason for
    // refusing the association
    OFCHECK(scp.m_calling_host_accepted == OFFalse);
    scp.join();
}


// Test case that checks the SCP's builtin Verification support
// works and serves C-ECHO
OFTEST_FLAGS(dcmnet_scp_builtin_verification_support, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    // Configure SCP and enable built-in Verification SOP Class Handler
    TestSCP scp;
    scp.setEnableVerification();
    scp.getConfig().setPort(11112);
    DcmSCPConfig& config = scp.getConfig();
    config.setAETitle("TEST_BUILTIN_VER");
    config.setConnectionBlockingMode(DUL_BLOCK);
    // Make sure server stops after the SCU connection
    scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK(scp.openListenPort().good());
    const Uint16 port = config.getPort();
    scp.start();

    // Send echo and receive response
    scu_sends_echo("TEST_BUILTIN_VER", port);
    // make sure server would have time to return
    OFStandard::forceSleep(1);

    // Check whether all test variables have the correct values
    OFCHECK(scp.m_listen_result == NET_EC_StopAfterAssociation);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue); // SCU released association

    scp.join();
}


// Check whether SCP stops after provided timeout
OFTEST_FLAGS(dcmnet_scp_stop_after_timeout, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    // Configure SCP with Verification, and make sure it returns after
    // a timeout occurs, i.e. no connection is received. For testing, a connection
    // is performed, i.e. timeout occurs after that connection.
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);
    config.setAETitle("STOP_ON_TIMEOUT");
    config.setConnectionBlockingMode(DUL_NOBLOCK);
    config.setConnectionTimeout(5);
    scp.m_set_stop_after_timeout = OFTrue;
    OFCHECK(scp.openListenPort().good());
    const Uint16 port = config.getPort();
    scp.start();
    OFStandard::forceSleep(1);
    scu_sends_echo("STOP_ON_TIMEOUT", port);
    // Wait for server to return after connection has been served and timeout
    // has been reached
    scp.join();

    // Check whether all test variables have the correct values
    OFCHECK(scp.m_stop_after_assoc_result == OFFalse);
    OFCHECK(scp.m_stop_after_timeout_result == OFTrue);                 // timeout has been checked
    OFCHECK(scp.m_notify_connection_timeout_result == OFTrue);          // timeout notifier method has been called
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue);           // association ended
    OFCHECK(scp.m_listen_result == NET_EC_StopAfterConnectionTimeout);  // SCP returns, using specific return code
}


// Check whether SCP continues after timeout elapsed if timeout handler does
// not tell SCP to stop
OFTEST_FLAGS(dcmnet_scp_no_stop_wo_request_noblock, EF_Slow)
{
    // Configure SCP for Verification, set timeout but do not tell
    // SCP to stop after timeout occurs, and start SCP
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);

    config.setAETitle("NO_STOP_NOBLOCK");
    config.setConnectionBlockingMode(DUL_NOBLOCK);
    config.setConnectionTimeout(1);
    scp.m_set_stop_after_timeout = OFFalse;

    OFCHECK(scp.openListenPort().good());
    scp.start();

    // Check whether all test variables have the correct values, especially that
    // timeout occurred but did not lead to a stop
    OFStandard::forceSleep(5);
    OFCHECK(scp.m_listen_result == EC_NotYetImplemented);      // still listening
    OFCHECK(scp.m_stop_after_assoc_result == OFFalse);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFTrue); // Timeout occurred, but we did not stop
    OFCHECK(scp.m_notify_assoc_termination_result == OFFalse); // SCU released association

    // Stop (already tested in former test cases)
    scp.m_set_stop_after_timeout = OFTrue;
    scp.join();

}


// Check whether SCP does not stop without request in blocking mode
OFTEST_FLAGS(dcmnet_scp_no_stop_wo_request_block, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    // Configure SCP for Verification and to do not ask to exit for any reason
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);
    config.setAETitle("NO_STOP_BLOCK");
    config.setConnectionBlockingMode(DUL_BLOCK);
    OFCHECK(scp.openListenPort().good());
    const Uint16 port = config.getPort();
    scp.start();
    scu_sends_echo("NO_STOP_BLOCK", port);

    // Give some time to SCP so it could return
    OFStandard::forceSleep(3);

    // Check whether all test variables have the correct values
    // SCP did not return yet (check whether it is still connected)
    OFCHECK(scp.m_listen_result == EC_NotYetImplemented); // still listening
    OFCHECK(scp.m_stop_after_assoc_result == OFFalse);
    OFCHECK(scp.m_stop_after_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_connection_timeout_result == OFFalse);
    OFCHECK(scp.m_notify_assoc_termination_result == OFTrue);  // SCU released association

    // Stop (already tested in former test cases), therefore, send another ECHO
    scp.m_set_stop_after_assoc = OFTrue;
    scu_sends_echo("NO_STOP_BLOCK", port);
    scp.join();
}


// Check association termination notifier does not fire when there was no
// association at all
OFTEST_FLAGS(dcmnet_scp_no_term_notify_without_association, EF_Slow)
{
    // Configure SCP for Verification and tell it stop after 3 seconds.
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0);
    config.setAETitle("NO_TERM_WO_ASSOC");
    config.setConnectionBlockingMode(DUL_NOBLOCK);
    config.setConnectionTimeout(3);
    scp.m_set_stop_after_timeout = OFTrue;
    OFCHECK(scp.openListenPort().good());
    scp.start();
    scp.join();
    // Check whether all test variables have the correct values.
    OFCHECK(scp.m_stop_after_assoc_result == OFFalse);
    OFCHECK(scp.m_stop_after_timeout_result == OFTrue);
    OFCHECK(scp.m_notify_connection_timeout_result == OFTrue);
    OFCHECK(scp.m_notify_assoc_termination_result == OFFalse); // no notification
    OFCHECK(scp.m_listen_result == NET_EC_StopAfterConnectionTimeout); // SCP ran into timeout
}


// Verifies that DcmSCU setConnectionTimeout no longer changes the global dcmConnectionTimeout parameter
OFTEST(dcmnet_scu_setConectionTimeout_does_not_change_global_dcmConnectionTimeout_parameter)
{
    const Sint32 globalTimeout = dcmConnectionTimeout.get();

    DcmSCU scu;
    scu.setConnectionTimeout(globalTimeout + 1);

    OFCHECK(dcmConnectionTimeout.get() == globalTimeout);
}


// Verifies that DcmSCU getConnectionTimeout returns SCU connection timeout, not global timeout
OFTEST(dcmnet_scu_getConectionTimeout_returns_scu_tcp_connection_timeout)
{
    DcmSCU scu;
    scu.setConnectionTimeout(42);

    OFCHECK(scu.getConnectionTimeout() == 42);
}


/** Helper function for testing role selection, test "dcmnet_scp_role_selection".
 *  @param  r_req The role selection setting from the association requestor
 *  @param  r_acc The role selection setting configured for the association acceptor
 *  @param  expected_result The expected result of the role negotiation, i.e. what the
 *          acceptor will return to the client.
 *  @param  expect_assoc_reject If OFTrue, it is expected that the negotiation fails,
 *          default is OFFalse
 */
void test_role_selection(const T_ASC_SC_ROLE r_req,
                         const T_ASC_SC_ROLE r_acc,
                         const T_ASC_SC_ROLE expected_result,
                         const OFBool expect_assoc_reject = OFFalse,
                         const OFBool acceptDefaultInsteadOfSCP = OFFalse)
{
    // Make it possible to loop over roles, used for checking the
    // negotiated presentation contexts.
    static OFVector<T_ASC_SC_ROLE> roles;
    if (roles.empty())
    {
        roles.push_back(ASC_SC_ROLE_DEFAULT);
        roles.push_back(ASC_SC_ROLE_NONE);
        roles.push_back(ASC_SC_ROLE_SCP);
        roles.push_back(ASC_SC_ROLE_SCU);
        roles.push_back(ASC_SC_ROLE_SCUSCP);
    }

    // Configure SCP for Verification with the desired role, and start it
    TestSCP scp;
    DcmSCPConfig& config = scp.getConfig();
    configure_scp_for_echo(config, 0, r_acc);
    config.setAETitle("ACCEPTOR");
    config.setConnectionBlockingMode(DUL_NOBLOCK);
    config.setConnectionTimeout(4);
    config.setAlwaysAcceptDefaultRole(acceptDefaultInsteadOfSCP);
    OFCHECK(scp.openListenPort().good());
    scp.start();

    // Ensure server is up and listening
    OFStandard::forceSleep(1);

    // Configure SCP and run it against SCP with the desired role
    DcmSCU scu;
    scu.setPeerAETitle("ACCEPTOR");
    scu.setAETitle("REQUESTOR");
    scu.setPeerHostName("localhost");
    scu.setPeerPort(config.getPort());
    OFList<OFString> ts;
    ts.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(scu.addPresentationContext(UID_VerificationSOPClass, ts, r_req).good());
    OFCHECK(scu.initNetwork().good());
    if (!expect_assoc_reject)
        OFCHECK(scu.negotiateAssociation().good());
    else
    {
        OFCHECK(scu.negotiateAssociation() == DUL_ASSOCIATIONREJECTED);
    }
    // Loop over roles and check for each role whether has been negotiated or not.
    // Only a single role (the expected_result) should be successfully negotiated.
    OFVector<T_ASC_SC_ROLE>::iterator it = roles.begin();
    OFCondition result;
    while (it != roles.end())
    {
        T_ASC_PresentationContextID id = scu.findPresentationContextID(UID_VerificationSOPClass, UID_LittleEndianImplicitTransferSyntax, (*it));
        if ( ((*it) == expected_result) && !expect_assoc_reject)
        {
            if (id == 0)
            {
                OFCHECK_FAIL("Error while testing requestor role " << ASC_role2String(r_req)
                    << " versus acceptor role " << ASC_role2String(r_acc)
                    << ", expected result: " << ASC_role2String(expected_result) << ", but did not find related presentation context with that role");
            }
        }
        else
        {
            if (id != 0)
            {
                OFCHECK_FAIL("Error while testing requestor role " << ASC_role2String(r_req)
                    << " versus acceptor role " << ASC_role2String(r_acc)
                    << ", expected result: " << ASC_role2String(expected_result) << ", but found unexpected presentation context for role " << ASC_role2String(*it));
            }
        }
        it++;
    }
    scp.m_set_stop_after_assoc = OFTrue;
    scp.m_set_stop_after_timeout = OFTrue; // also handles the association rejection case
    // Only release association if we're connected (could happen we're not in case
    // of test failures of if expect_assoc_reject is true)
    if (scu.isConnected())
        OFCHECK(scu.releaseAssociation().good());
    scp.join();
}

// Test case that checks whether server returns after association if enabled
OFTEST_FLAGS(dcmnet_scp_role_selection, EF_Slow)
{
    // The following role selection behavior should be implemented and
    // is exercised in this test (copied from dul.h):
    //  *  +--------------------+------------------+---------+
    //  *  | Requestor Proposal | Acceptor Setting | Result  |
    //  *  +--------------------+------------------+---------+
    //  *  | SCU                | SCP              | NONE    |
    //  *  | SCU                | SCU              | SCU     |
    //  *  | SCU                | SCU/SCP          | SCU     |
    //  *  | SCU                | DEFAULT          | DEFAULT |
    //  *  | SCP                | SCP              | SCP     |
    //  *  | SCP                | SCU              | NONE    |
    //  *  | SCP                | SCU/SCP          | SCP     |
    //  *  | SCP                | DEFAULT          | DEFAULT |
    //  *  | SCU/SCP            | SCP              | SCP     |
    //  *  | SCU/SCP            | SCU              | SCU     |
    //  *  | SCU/SCP            | SCU/SCP          | SCU/SCP |
    //  *  | SCU/SCP            | DEFAULT          | DEFAULT |
    //  *  | DEFAULT            | SCP              | Reject  |
    //  *  | DEFAULT            | SCU              | DEFAULT |
    //  *  | DEFAULT            | SCU/SCP          | DEFAULT |
    //  *  | DEFAULT            | DEFAULT          | DEFAULT |
    //  *  +--------------------+------------------+---------+
    //
    //  The Reject case can be turned into returning DEFAULT role when
    //  setting a specific option also being tested below.

    test_role_selection(ASC_SC_ROLE_SCU, ASC_SC_ROLE_SCP,     ASC_SC_ROLE_NONE);
    test_role_selection(ASC_SC_ROLE_SCU, ASC_SC_ROLE_SCU,     ASC_SC_ROLE_SCU);
    test_role_selection(ASC_SC_ROLE_SCU, ASC_SC_ROLE_SCUSCP,  ASC_SC_ROLE_SCU);
    test_role_selection(ASC_SC_ROLE_SCU, ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_DEFAULT);

    test_role_selection(ASC_SC_ROLE_SCP, ASC_SC_ROLE_SCP,     ASC_SC_ROLE_SCP);
    test_role_selection(ASC_SC_ROLE_SCP, ASC_SC_ROLE_SCU,     ASC_SC_ROLE_NONE);
    test_role_selection(ASC_SC_ROLE_SCP, ASC_SC_ROLE_SCUSCP,  ASC_SC_ROLE_SCP);
    test_role_selection(ASC_SC_ROLE_SCP, ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_DEFAULT);
    test_role_selection(ASC_SC_ROLE_SCUSCP, ASC_SC_ROLE_SCP,     ASC_SC_ROLE_SCP);
    test_role_selection(ASC_SC_ROLE_SCUSCP, ASC_SC_ROLE_SCU,     ASC_SC_ROLE_SCU);
    test_role_selection(ASC_SC_ROLE_SCUSCP, ASC_SC_ROLE_SCUSCP,  ASC_SC_ROLE_SCUSCP);
    test_role_selection(ASC_SC_ROLE_SCUSCP, ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_DEFAULT);

    test_role_selection(ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_SCP,     ASC_SC_ROLE_NONE /* not evaluated */, OFTrue /* expect rejection */);
    // Repeat the test but this time work around faulty clients by also accepting Default role
    // instead of the originally configured SCP role.
    test_role_selection(ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_SCP,     ASC_SC_ROLE_DEFAULT, OFFalse, OFTrue);
    test_role_selection(ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_SCU,     ASC_SC_ROLE_DEFAULT);
    test_role_selection(ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_SCUSCP,  ASC_SC_ROLE_DEFAULT);
    test_role_selection(ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_DEFAULT, ASC_SC_ROLE_DEFAULT);

}

/** Test SCP that supports N-CREATE requests */
struct TestSCPWithMPPSSupport : TestSCP
{
    TestSCPWithMPPSSupport()
        : TestSCP()
    {
        DcmSCPConfig& config = getConfig();
        config.setAETitle("MPPS_SCP");
        config.setConnectionBlockingMode(DUL_NOBLOCK);
        config.setConnectionTimeout(10);
        config.setHostLookupEnabled(OFFalse);
        configure_scp_for_echo(config, 0);
        OFCHECK(openListenPort().good());
        m_portNum = config.getPort();
        OFList<OFString> xfers;
        xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
        OFCHECK(getConfig().addPresentationContext(UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
        OFCHECK(getConfig().addPresentationContext(UID_ModalityPerformedProcedureStepRetrieveSOPClass, xfers).good());
    }

    virtual ~TestSCPWithMPPSSupport()
    {
    }

    /** Overloads base class to add support for additional commands. */
    OFCondition handleIncomingCommand(T_DIMSE_Message* incomingMsg, const DcmPresentationContextInfo& presInfo) /* override */
    {
        if (incomingMsg->CommandField == DIMSE_N_CREATE_RQ)
            return OnNCREATERequest(incomingMsg->msg.NCreateRQ, presInfo.presentationContextID);

        if (incomingMsg->CommandField == DIMSE_N_SET_RQ)
            return OnNSETRequest(incomingMsg->msg.NSetRQ, presInfo.presentationContextID);

        if (incomingMsg->CommandField == DIMSE_N_GET_RQ)
            return OnNGETRequest(incomingMsg->msg.NGetRQ, presInfo.presentationContextID);

        if (incomingMsg->CommandField == DIMSE_N_ACTION_RQ)
            return OnNACTIONRequest(incomingMsg->msg.NActionRQ, presInfo.presentationContextID);

        return DcmSCP::handleIncomingCommand(incomingMsg, presInfo);
    }

    /** Called when client sends an N-CREATE request */
    OFCondition OnNCREATERequest(T_DIMSE_N_CreateRQ& createRq, const T_ASC_PresentationContextID presID)
    {
        DcmDataset* attrList = NULL;

        OFString affectedSOPClassUID;
        OFString affectedSOPInstanceUID;
        OFCondition result = ReceiveNCREATERequest(createRq, presID, attrList, affectedSOPClassUID, affectedSOPInstanceUID);
        if (result.bad())
            return result;

        unsigned short responseStatus = STATUS_N_Success;

        if (affectedSOPInstanceUID.empty())
            responseStatus = STATUS_N_InvalidAttributeValue;

        // Create a response dataset and populate it with the requested N-CREATE attributes
        DcmDataset respDataset = *attrList;

        result = respDataset.putAndInsertOFStringArray(DCM_SOPClassUID, affectedSOPClassUID);
        if (result.good())
            result = respDataset.putAndInsertOFStringArray(DCM_SOPInstanceUID, affectedSOPInstanceUID);

        if (result.bad())
            responseStatus = STATUS_N_ProcessingFailure;

        if (m_managedSopInstances.find(affectedSOPInstanceUID) != m_managedSopInstances.end()) {
            responseStatus = STATUS_N_DuplicateSOPInstance;
        }
        else {
            // Add dataset to the managed SOP instances.
            m_managedSopInstances.insert(OFMake_pair(affectedSOPInstanceUID, respDataset));
        }
        result = SendNCREATEResponse(presID, createRq.MessageID, affectedSOPClassUID, affectedSOPInstanceUID, &respDataset, responseStatus);
        delete attrList;
        return result;
    }

    OFCondition ReceiveNCREATERequest(T_DIMSE_N_CreateRQ& reqMessage,
        DUL_PRESENTATIONCONTEXTID presID,
        DcmDataset*& attrList,
        OFString& affectedSOPClassUID,
        OFString& affectedSOPInstanceUID)
    {
        T_ASC_PresentationContextID presIDdset;
        OFString tempStr;

        // Check if dataset is announced correctly
        if (reqMessage.DataSetType == DIMSE_DATASET_NULL) {
            return DIMSE_BADMESSAGE;
        }

        DcmDataset* dataset = OFnullptr;
        OFCondition cond = receiveDIMSEDataset(&presIDdset, &dataset);

        if (cond.bad()) {
            delete dataset;
            return DIMSE_BADDATA;
        }

        if (presIDdset != presID) {
            delete dataset;
            return makeDcmnetCondition(DIMSEC_INVALIDPRESENTATIONCONTEXTID,
                OF_error,
                "DIMSE: Presentation Contexts of Command and Data Set differ");
        }

        attrList = dataset;
        affectedSOPClassUID    = reqMessage.AffectedSOPClassUID;
        affectedSOPInstanceUID = reqMessage.AffectedSOPInstanceUID;

        return cond;
    }

    OFCondition SendNCREATEResponse(const T_ASC_PresentationContextID presID,
        const Uint16 messageID,
        const OFString& affectedSOPClassUID,
        const OFString& affectedSOPInstanceUID,
        DcmDataset* rspDataset,
        const Uint16 rspStatusCode)
    {
        OFCondition cond;

        // Send back response
        T_DIMSE_Message response;
        memset(OFreinterpret_cast(char*, &response), 0, sizeof(response));
        T_DIMSE_N_CreateRSP& createResponse         = response.msg.NCreateRSP;
        response.CommandField                       = DIMSE_N_CREATE_RSP;
        createResponse.MessageIDBeingRespondedTo    = messageID;
        createResponse.DimseStatus                  = rspStatusCode;

        //  Set (optional) fields
        createResponse.opts = O_NCREATE_AFFECTEDSOPCLASSUID | O_NCREATE_AFFECTEDSOPINSTANCEUID;
        OFStandard::strlcpy(createResponse.AffectedSOPClassUID, affectedSOPClassUID.c_str(), sizeof(createResponse.AffectedSOPClassUID));
        OFStandard::strlcpy(createResponse.AffectedSOPInstanceUID, affectedSOPInstanceUID.c_str(), sizeof(createResponse.AffectedSOPInstanceUID));

        if (rspDataset)
            createResponse.DataSetType = DIMSE_DATASET_PRESENT;
        else
            createResponse.DataSetType = DIMSE_DATASET_NULL;

        // Send response message with dataset back to SCU
        return sendDIMSEMessage(presID, &response, rspDataset);
    }

    /** Called when client sends an N-SET request */
    OFCondition OnNSETRequest(T_DIMSE_N_SetRQ& setRq, const T_ASC_PresentationContextID presID)
    {
        DcmDataset* modificationList = NULL;

        OFString requestedSOPClassUid;
        OFString requestedSOPInstanceUid;
        OFCondition result = ReceiveNSETRequest(setRq, presID, modificationList, requestedSOPClassUid, requestedSOPInstanceUid);
        if (result.bad())
            return result;

        unsigned short responseStatus = STATUS_N_Success;

        if (requestedSOPInstanceUid.empty())
            responseStatus = STATUS_N_InvalidAttributeValue;

        // Attempt to find a matching managed instance and update it with the modified values
        DcmDataset* attributeList = NULL;
        const OFMap<OFString, DcmDataset>::iterator instanceIt = m_managedSopInstances.find(requestedSOPInstanceUid);
        if (instanceIt == m_managedSopInstances.end()) {
            responseStatus = STATUS_N_InvalidSOPInstance;
        }
        else {
            UpdateDataset(*modificationList, instanceIt->second);
            attributeList = &instanceIt->second;
        }

        result = SendNSETResponse(presID, setRq.MessageID, requestedSOPClassUid, requestedSOPInstanceUid, attributeList, responseStatus);
        delete modificationList;
        return result;
    }

    OFCondition ReceiveNSETRequest(T_DIMSE_N_SetRQ& reqMessage,
                                   DUL_PRESENTATIONCONTEXTID presID,
                                   DcmDataset*& attrList,
                                   OFString& requestedSOPClassUID,
                                   OFString& requestedSOPInstanceUID)
    {
        T_ASC_PresentationContextID presIDdset;

        // Check if dataset is announced correctly
        if (reqMessage.DataSetType == DIMSE_DATASET_NULL) {
            return DIMSE_BADMESSAGE;
        }

        DcmDataset* dataset = OFnullptr;
        OFCondition cond = receiveDIMSEDataset(&presIDdset, &dataset);

        if (cond.bad()) {
            delete dataset;
            return DIMSE_BADDATA;
        }

        if (presIDdset != presID) {
            delete dataset;
            return makeDcmnetCondition(DIMSEC_INVALIDPRESENTATIONCONTEXTID,
                OF_error,
                "DIMSE: Presentation Contexts of Command and Data Set differ");
        }

        attrList = dataset;
        requestedSOPClassUID = reqMessage.RequestedSOPClassUID;
        requestedSOPInstanceUID = reqMessage.RequestedSOPInstanceUID;

        return cond;
    }

    OFCondition SendNSETResponse(const T_ASC_PresentationContextID presID,
        const Uint16 messageID,
        const OFString& affectedSOPClassUID,
        const OFString& affectedSOPInstanceUID,
        DcmDataset* rspDataset,
        const Uint16 rspStatusCode)
    {
        OFCondition cond;

        // Send back response
        T_DIMSE_Message response;
        memset(OFreinterpret_cast(char*, &response), 0, sizeof(response));
        T_DIMSE_N_SetRSP& setResponse           = response.msg.NSetRSP;
        response.CommandField                   = DIMSE_N_SET_RSP;
        setResponse.MessageIDBeingRespondedTo   = messageID;
        setResponse.DimseStatus                 = rspStatusCode;

        // Set (optional) fields
        setResponse.opts = O_NSET_AFFECTEDSOPCLASSUID | O_NSET_AFFECTEDSOPINSTANCEUID;
        OFStandard::strlcpy(setResponse.AffectedSOPClassUID, affectedSOPClassUID.c_str(), sizeof(setResponse.AffectedSOPClassUID));
        OFStandard::strlcpy(setResponse.AffectedSOPInstanceUID, affectedSOPInstanceUID.c_str(), sizeof(setResponse.AffectedSOPInstanceUID));

        if (rspDataset)
            setResponse.DataSetType = DIMSE_DATASET_PRESENT;
        else
            setResponse.DataSetType = DIMSE_DATASET_NULL;

        // Send response message with dataset back to SCU
        return sendDIMSEMessage(presID, &response, rspDataset);
    }

    /** Replaces or inserts values in destination dataset with values from source dataset */
    OFCondition UpdateDataset(DcmDataset& src, DcmDataset& dest)
    {
        const unsigned long N = src.getNumberOfValues();
        for (unsigned long i = 0; i < N; ++i) {
            const DcmElement* elem = src.getElement(i);
            OFCondition result = dest.insert(dynamic_cast<DcmElement*>(elem->clone()), /*replace*/ true);
            if (result.bad())
                return result;
        }
        return EC_Normal;
    }

    /** Called when client sends an N-GET request */
    OFCondition OnNGETRequest(T_DIMSE_N_GetRQ& getRq, const T_ASC_PresentationContextID presID)
    {
        OFList<DcmTagKey> requestedTags;
        OFCondition result = receiveNGETRequest(getRq, presID, requestedTags);
        if (result.bad())
            return result;

        const OFString requestedSOPClassUID    = getRq.RequestedSOPClassUID;
        const OFString requestedSOPInstanceUID = getRq.RequestedSOPInstanceUID;
        Uint16 responseStatus = STATUS_N_Success;
        DcmDataset filteredDataset;

        const OFMap<OFString, DcmDataset>::iterator instanceIt = m_managedSopInstances.find(requestedSOPInstanceUID);
        if (instanceIt == m_managedSopInstances.end())
        {
            responseStatus = STATUS_N_InvalidSOPInstance;
        }
        else if (requestedTags.empty())
        {
            // No Attribute Identifier List specified; all attributes are assumed (PS3.7 Section 10.1.2.1.5)
            filteredDataset = instanceIt->second;
        }
        else
        {
            // Return only the specifically requested attributes
            OFListConstIterator(DcmTagKey) tagIt = requestedTags.begin();
            for (; tagIt != requestedTags.end(); ++tagIt)
            {
                DcmElement* elem = OFnullptr;
                if (instanceIt->second.findAndGetElement(*tagIt, elem).good())
                    filteredDataset.insert(dynamic_cast<DcmElement*>(elem->clone()));
            }
        }

        DcmDataset* responseDataset = (responseStatus == STATUS_N_Success) ? &filteredDataset : OFnullptr;
        return sendNGETResponse(presID, getRq.MessageID, requestedSOPClassUID, requestedSOPInstanceUID,
                                responseStatus, responseDataset);
    }

    /** Handle an N-ACTION request sent by the SCU (dispatched from
     *  handleIncomingCommand()).
     *
     *  This is a deliberately minimal N-ACTION implementation whose only purpose
     *  is to give the DcmSCU N-ACTION code path (DcmSCU::sendACTIONRequest(), and
     *  in particular its dedicated Action Information / Action Reply loggers) a
     *  real peer to talk to. It does not implement any specific SOP class action
     *  semantics. The handler:
     *   -# receives the request together with its optional Action Information
     *      dataset via receiveACTIONRequest() (the dataset is accepted and then
     *      simply discarded; the Action Type ID is not evaluated),
     *   -# looks up the addressed SOP instance among the instances that were
     *      previously created on this SCP via N-CREATE (m_managedSopInstances),
     *   -# answers with STATUS_N_Success for a managed instance or
     *      STATUS_N_InvalidSOPInstance for an unknown one.
     *  The N-ACTION response is sent via sendACTIONResponse() and never carries
     *  an Action Reply dataset.
     *  @param  actionRq The received N-ACTION request command set.
     *  @param  presID   Presentation context ID the request arrived on.
     *  @return EC_Normal if the response was sent successfully, an error
     *          code otherwise (e.g. if receiving the request failed).
     */
    OFCondition OnNACTIONRequest(T_DIMSE_N_ActionRQ& actionRq, const T_ASC_PresentationContextID presID)
    {
        // Receive the command set plus the optional Action Information dataset.
        DcmDataset* reqDataset = OFnullptr;
        Uint16 actionTypeID = 0;
        OFCondition result = receiveACTIONRequest(actionRq, presID, reqDataset, actionTypeID);
        if (result.bad())
            return result;

        const OFString requestedSOPClassUID    = actionRq.RequestedSOPClassUID;
        const OFString requestedSOPInstanceUID = actionRq.RequestedSOPInstanceUID;
        Uint16 responseStatus = STATUS_N_Success;

        // Only accept the action for an instance that is actually managed,
        // i.e. one that was created earlier in the same association via N-CREATE.
        if (m_managedSopInstances.find(requestedSOPInstanceUID) == m_managedSopInstances.end())
            responseStatus = STATUS_N_InvalidSOPInstance;

        // The Action Information is not needed any further in this test SCP.
        delete reqDataset;
        // Acknowledge the action; an N-ACTION response carries no Action Reply here.
        return sendACTIONResponse(presID, actionRq.MessageID, requestedSOPClassUID,
                                  requestedSOPInstanceUID, responseStatus);
    }

    OFMap<OFString, DcmDataset> m_managedSopInstances;
    Uint16 m_portNum;
};

/// Holds basic SCU and SCP data for performing N-CREATE/N-SET tests
struct NCREATEFixture
{
    // Setup basic data and configure SCU
    NCREATEFixture() :
        scp(),
        mppsSCU(),
        affectedSopInstanceUid("2.2.2.2"),
        reqDataset(),
        createdInstance(NULL),
        presIDVerification(0),
        presIDMpps(0),
        presIDRetrieve(0)
    {
        scp.start();
        OFCHECK_MSG(scp.m_listen_result == EC_NotYetImplemented, OFString("SCP does not seem to listen and returns: ") + scp.m_listen_result.text());
        OFStandard::forceSleep(2);
        reqDataset.putAndInsertOFStringArray(DCM_StudyInstanceUID, "3.3.3.3");
        mppsSCU.setPeerAETitle("NCREATE_SCP");
        mppsSCU.setAETitle("NCREATE_SCU");
        mppsSCU.setPeerHostName("localhost");
        mppsSCU.setPeerPort(scp.m_portNum);
        mppsSCU.setConnectionTimeout(10);

        OFList<OFString> xfers;
        xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
        OFCHECK(mppsSCU.addPresentationContext(UID_VerificationSOPClass, xfers).good());
        OFCHECK(mppsSCU.addPresentationContext(UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
        OFCHECK(mppsSCU.addPresentationContext(UID_ModalityPerformedProcedureStepRetrieveSOPClass, xfers).good());
        OFCondition result;
        OFCHECK_MSG((result = mppsSCU.initNetwork()).good(), result.text());
        OFCHECK_MSG((result = mppsSCU.negotiateAssociation()).good(), result.text());
        presIDVerification = mppsSCU.findPresentationContextID(UID_VerificationSOPClass, UID_LittleEndianImplicitTransferSyntax);
        presIDMpps = mppsSCU.findPresentationContextID(UID_ModalityPerformedProcedureStepSOPClass, UID_LittleEndianImplicitTransferSyntax);
        presIDRetrieve = mppsSCU.findPresentationContextID(UID_ModalityPerformedProcedureStepRetrieveSOPClass, UID_LittleEndianImplicitTransferSyntax);
        OFCHECK(presIDVerification != 0);
        OFCHECK(presIDMpps != 0);
        OFCHECK(presIDRetrieve != 0);
    }

    virtual ~NCREATEFixture()
    {
        delete createdInstance;
        int result = scp.join();
        OFCHECK(result != OFThread::busy);
        OFStandard::forceSleep(2);
    }

    TestSCPWithMPPSSupport scp;
    DcmSCU mppsSCU;

    OFString affectedSopInstanceUid;
    DcmDataset reqDataset;
    DcmDataset* createdInstance;
    T_ASC_PresentationContextID presIDVerification;
    T_ASC_PresentationContextID presIDMpps;
    T_ASC_PresentationContextID presIDRetrieve;
};

OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_succeeds_when_optional_createdinstance_is_null, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NCREATEFixture fixture;

    Uint16 rspStatusCode = 0;
    OFCondition result = fixture.mppsSCU.sendNCREATERequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, &fixture.reqDataset, fixture.createdInstance, rspStatusCode);
    OFStandard::forceSleep(2);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_ncreateStatusString(rspStatusCode));
    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
    OFStandard::forceSleep(2);
}

OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_fails_when_affectedsopinstance_is_empty, EF_Slow)
{
    NCREATEFixture fixture;

    Uint16 rspStatusCode = 0;
    OFCondition result = fixture.mppsSCU.sendNCREATERequest(fixture.presIDMpps, "", &fixture.reqDataset, fixture.createdInstance, rspStatusCode);
    OFStandard::forceSleep(2);
    OFCHECK(result.bad());
    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_creates_instance_when_association_was_accepted, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NCREATEFixture fixture;

    Uint16 rspStatusCode = 0;
    OFCondition result = fixture.mppsSCU.sendNCREATERequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, &fixture.reqDataset, fixture.createdInstance, rspStatusCode);
    OFStandard::forceSleep(2);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_ncreateStatusString(rspStatusCode));

    if (fixture.createdInstance != NULL)
    {
        OFString receivedSopInstanceUid;
        OFCHECK(fixture.createdInstance->findAndGetOFString(DCM_SOPInstanceUID, receivedSopInstanceUid).good());
        OFCHECK(receivedSopInstanceUid == fixture.affectedSopInstanceUid);
    }
    else
    {
        OFCHECK_FAIL("No attribute list received in N-CREATE response");
    }

    OFMap<OFString, DcmDataset> instances = fixture.scp.m_managedSopInstances;
    OFCHECK(instances.find(fixture.affectedSopInstanceUid) != instances.end());
    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_succeeds_and_sets_responsestatuscode_from_scp_when_scp_sets_error_status, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NCREATEFixture fixture;
    Uint16 rspStatusCode = 0;
    OFCondition result = fixture.mppsSCU.sendNCREATERequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, &fixture.reqDataset, fixture.createdInstance, rspStatusCode);
    OFStandard::forceSleep(2);
    OFCHECK_MSG(result.good(), result.text());

    // Provoke duplicate SOP instance error
    delete fixture.createdInstance; // clean up old data
    fixture.createdInstance = NULL;
    OFCHECK_MSG((result = fixture.mppsSCU.sendNCREATERequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, &fixture.reqDataset, fixture.createdInstance, rspStatusCode)).good(), result.text());
    OFStandard::forceSleep(2);
    OFCHECK(rspStatusCode == STATUS_N_DuplicateSOPInstance);
    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

struct NSETFixture : NCREATEFixture
{
    NSETFixture()
        : modifiedAttributes(OFnullptr)
    {
        // Creates an instance that will be managed by the SCP
        Uint16 rspStatusCode = 0;
        OFCondition result = mppsSCU.sendNCREATERequest(presIDMpps, affectedSopInstanceUid, &reqDataset, createdInstance, rspStatusCode);
        OFCHECK(result.good());
        OFCHECK(rspStatusCode == STATUS_N_Success);

        // In this test, the N-SET modification is to add modality to the message
        OFCHECK(modificationList.putAndInsertOFStringArray(DCM_Modality, "US").good());
    }

    ~NSETFixture()
    {
        delete modifiedAttributes;
    }

    DcmDataset modificationList;
    DcmDataset* modifiedAttributes;
};

OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_fails_when_requestedsopinstance_is_empty, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NSETFixture fixture;

    Uint16 rspStatusCode = 0;
    DcmDataset* modifiedAttributes = OFnullptr;
    OFCondition result = fixture.mppsSCU.sendNSETRequest(fixture.presIDMpps, "", &fixture.modificationList, modifiedAttributes, rspStatusCode);
    OFCHECK(result.bad());

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_succeeds_and_modifies_instance_when_scp_has_instance, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NSETFixture fixture;

    Uint16 rspStatusCode = 0;

    // Use the affected SOP Instance UID from the N-CREATE request as requested SOP Instance UID for the N-SET request
    OFCondition result = fixture.mppsSCU.sendNSETRequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, &fixture.modificationList, fixture.modifiedAttributes, rspStatusCode);
    OFCHECK(result.good());

    if (fixture.modifiedAttributes != OFnullptr)
    {
        // Inspect the attribute list received from the server to check that the modality was set by the N-SET request
        OFString modifiedModality;
        OFCHECK(fixture.modifiedAttributes->findAndGetOFString(DCM_Modality, modifiedModality).good());
        OFCHECK(modifiedModality == "US");

        // And check that we updated the right instance
        OFString modifiedSopInstanceUid;
        OFCHECK(fixture.modifiedAttributes->findAndGetOFString(DCM_SOPInstanceUID, modifiedSopInstanceUid).good());
        OFCHECK(modifiedSopInstanceUid == fixture.affectedSopInstanceUid);
    }
    else
    {
        OFCHECK_FAIL("No attribute list received in N-SET response");
    }

    {
        OFString modifiedModality;

        // Make sure we did not cheat, and inspect also the managed SCP instance directly
        OFMap<OFString, DcmDataset> instances = fixture.scp.m_managedSopInstances;
        const OFMap<OFString, DcmDataset>::iterator instanceIt = instances.find(fixture.affectedSopInstanceUid);

        if (instanceIt != instances.end())
        {
            OFCHECK(instanceIt->second.findAndGetOFString(DCM_Modality, modifiedModality).good());
            OFCHECK(modifiedModality == "US");
        }
        else
        {
            OFCHECK_FAIL("Instance not found in SCP");
        }
    }

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_succeeds_and_sets_responsestatuscode_from_scp_when_scp_sets_error_status, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NSETFixture fixture;

    // In this test, the N-SET modification is to add modality to the message
    OFCHECK(fixture.modificationList.putAndInsertOFStringArray(DCM_Modality, "US").good());

    Uint16 rspStatusCode = 0;
    OFCondition result = fixture.mppsSCU.sendNSETRequest(fixture.presIDMpps, "1.2.3.4", &fixture.modificationList, fixture.modifiedAttributes, rspStatusCode);
    OFCHECK(result.good());
    OFCHECK(rspStatusCode == STATUS_N_InvalidSOPInstance);

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}


/// Fixture for N-GET tests: Re-use N-CREATE fixture to pre-created managed instance on the SCP.
struct NGETFixture : NCREATEFixture
{
    NGETFixture()
        : retrievedAttributes(OFnullptr)
    {
        mppsSCU.Logger.setEnabled(DcmSCU::TLogger::LOGGER_N_GET_RQ_IDENTIFIER_LIST, OFTrue);
        mppsSCU.Logger.setEnabled(DcmSCU::TLogger::LOGGER_N_GET_RSP_DATASET, OFTrue);

        // Pre-create an instance so the SCP has something to retrieve
        Uint16 rspStatusCode = 0;
        OFCondition result = mppsSCU.sendNCREATERequest(presIDRetrieve, affectedSopInstanceUid,
                                                        &reqDataset, createdInstance, rspStatusCode);
        OFCHECK_MSG(result.good(), result.text());
        OFCHECK(rspStatusCode == STATUS_N_Success);
    }

    ~NGETFixture()
    {
        delete retrievedAttributes;
    }

    DcmDataset* retrievedAttributes;
};

OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_fails_when_requestedsopinstance_is_empty, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NGETFixture fixture;

    Uint16 rspStatusCode = 0;
    OFList<DcmTagKey> tagList;
    OFCondition result = fixture.mppsSCU.sendNGETRequest(fixture.presIDRetrieve, "", tagList,
                                                         fixture.retrievedAttributes, rspStatusCode);
    OFCHECK(result.bad());

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_retrieves_all_attributes_when_list_is_empty, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NGETFixture fixture;

    Uint16 rspStatusCode = 0;
    OFList<DcmTagKey> tagList; // no Attribute Identifier List sent; all attributes assumed per PS3.7 10.1.2.1.5
    OFCondition result = fixture.mppsSCU.sendNGETRequest(fixture.presIDRetrieve, fixture.affectedSopInstanceUid,
                                                         tagList, fixture.retrievedAttributes, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_ngetStatusString(rspStatusCode));

    if (fixture.retrievedAttributes != OFnullptr)
    {
        OFString retrievedSopInstanceUid;
        OFCHECK(fixture.retrievedAttributes->findAndGetOFString(DCM_SOPInstanceUID, retrievedSopInstanceUid).good());
        OFCHECK(retrievedSopInstanceUid == fixture.affectedSopInstanceUid);

        OFString retrievedStudyUid;
        OFCHECK(fixture.retrievedAttributes->findAndGetOFString(DCM_StudyInstanceUID, retrievedStudyUid).good());
        OFCHECK(retrievedStudyUid == "3.3.3.3");
    }
    else
    {
        OFCHECK_FAIL("No attribute list received in N-GET response");
    }

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_retrieves_only_requested_attributes, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NGETFixture fixture;

    Uint16 rspStatusCode = 0;
    OFList<DcmTagKey> tagList;
    tagList.push_back(DCM_StudyInstanceUID); // request only this attribute

    OFCondition result = fixture.mppsSCU.sendNGETRequest(fixture.presIDRetrieve, fixture.affectedSopInstanceUid,
                                                         tagList, fixture.retrievedAttributes, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_ngetStatusString(rspStatusCode));

    if (fixture.retrievedAttributes != OFnullptr)
    {
        // The requested attribute must be present
        OFString retrievedStudyUid;
        OFCHECK(fixture.retrievedAttributes->findAndGetOFString(DCM_StudyInstanceUID, retrievedStudyUid).good());
        OFCHECK(retrievedStudyUid == "3.3.3.3");

        // An attribute that was not requested must be absent
        OFString retrievedSopInstanceUid;
        OFCHECK(fixture.retrievedAttributes->findAndGetOFString(DCM_SOPInstanceUID, retrievedSopInstanceUid).bad());
    }
    else
    {
        OFCHECK_FAIL("No attribute list received in N-GET response");
    }

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_sets_error_status_for_nonexistent_instance, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NGETFixture fixture;

    Uint16 rspStatusCode = 0;
    OFList<DcmTagKey> tagList;
    OFCondition result = fixture.mppsSCU.sendNGETRequest(fixture.presIDMpps, "9.9.9.9",
                                                         tagList, fixture.retrievedAttributes, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK(rspStatusCode == STATUS_N_InvalidSOPInstance);

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}


/** Fixture for the N-ACTION tests.
 *
 *  Builds on NCREATEFixture, which already opens the association and negotiates
 *  the Verification and MPPS presentation contexts. On top of that it prepares
 *  everything the N-ACTION tests need:
 *   -# It enables the two dedicated DcmSCU loggers for the N-ACTION Action
 *      Information (request) and Action Reply (response). LOGGER_N_ACTION_RQ_*
 *      is on by default, but both are set explicitly so the new logging code in
 *      DcmSCU::sendACTIONRequest() is always exercised when the tests run.
 *   -# It pre-creates a managed SOP instance on the SCP via N-CREATE, so that an
 *      N-ACTION addressed to that instance ("2.2.2.2") is accepted while any
 *      other instance UID is rejected.
 *   -# It prepares a small Action Information dataset (Modality) that is passed
 *      to sendACTIONRequest() and therefore both logged by the SCU and
 *      transmitted to the SCP.
 */
struct NACTIONFixture : NCREATEFixture
{
    NACTIONFixture()
    {
        // (1) Enable the dedicated loggers for the N-ACTION Action Information / Action Reply.
        mppsSCU.Logger.setEnabled(DcmSCU::TLogger::LOGGER_N_ACTION_RQ_ACTION_INFORMATION, OFTrue);
        mppsSCU.Logger.setEnabled(DcmSCU::TLogger::LOGGER_N_ACTION_RSP_ACTION_REPLY, OFTrue);

        // (2) Pre-create an instance so the SCP has a managed instance to act on.
        Uint16 rspStatusCode = 0;
        OFCondition result = mppsSCU.sendNCREATERequest(presIDRetrieve, affectedSopInstanceUid,
                                                        &reqDataset, createdInstance, rspStatusCode);
        OFCHECK_MSG(result.good(), result.text());
        OFCHECK(rspStatusCode == STATUS_N_Success);

        // (3) Action Information dataset that is logged and transmitted with the request.
        actionInformation.putAndInsertOFStringArray(DCM_Modality, "US");
    }

    /// Action Information sent with every N-ACTION request in these tests.
    DcmDataset actionInformation;
};

/** Local input validation: sendACTIONRequest() must reject an empty Requested
 *  SOP Instance UID before anything is sent on the wire. The call is expected to
 *  return an error (DIMSE_NULLKEY) and the SCP is never contacted, so no status
 *  code is produced. This exercises the early-exit guard in sendACTIONRequest().
 */
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_fails_when_requestedsopinstance_is_empty, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NACTIONFixture fixture;

    Uint16 rspStatusCode = 0;
    // Empty SOP Instance UID -> rejected locally, request never leaves the SCU.
    OFCondition result = fixture.mppsSCU.sendACTIONRequest(fixture.presIDMpps, "", 1,
                                                           &fixture.actionInformation, rspStatusCode);
    OFCHECK(result.bad());

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

/** Happy path / full N-ACTION round trip against the managed instance
 *  ("2.2.2.2") that the fixture created. The request and its Action Information
 *  dataset are sent to the SCP (this is the case that drives the new SCU Action
 *  Information logger), the SCP accepts the instance, and the SCU receives a
 *  STATUS_N_Success response. Verifies both the transport (result.good()) and
 *  the DIMSE status code returned by the SCP.
 */
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_succeeds_when_scp_has_instance, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NACTIONFixture fixture;

    Uint16 rspStatusCode = 0;
    // Address the instance the fixture created -> SCP answers with success.
    OFCondition result = fixture.mppsSCU.sendACTIONRequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, 1,
                                                           &fixture.actionInformation, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_nactionStatusString(rspStatusCode));

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

/** N-ACTION carrying no Action Information dataset. N-ACTION may legitimately be
 *  issued without a dataset (PS3.7 10.1.4), e.g. for parameterless actions. This
 *  is the counterpart to the success test above and covers the other branch of
 *  the new SCU logger: with a NULL request dataset it logs
 *  "N-ACTION request action information: none" instead of dumping a dataset, and
 *  the request goes out announcing DIMSE_DATASET_NULL. The SCP's dataset-less
 *  receive path is exercised too, and the managed instance is still answered
 *  with STATUS_N_Success.
 */
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_succeeds_without_dataset, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NACTIONFixture fixture;

    Uint16 rspStatusCode = 0;
    // No Action Information dataset (OFnullptr) -> logged as "none", sent without a dataset.
    OFCondition result = fixture.mppsSCU.sendACTIONRequest(fixture.presIDMpps, fixture.affectedSopInstanceUid, 1,
                                                           OFnullptr, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK_MSG(rspStatusCode == STATUS_N_Success, OFString("Status code is: ") + DU_nactionStatusString(rspStatusCode));

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}

/** Error-status path: an N-ACTION addressed to a SOP instance the SCP does not
 *  manage ("9.9.9.9") still completes normally on the wire (result.good()), but
 *  the SCP reports STATUS_N_InvalidSOPInstance. Confirms that a DIMSE-level error
 *  status is propagated back to the caller separately from the transport status.
 */
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_sets_error_status_for_nonexistent_instance, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NACTIONFixture fixture;

    Uint16 rspStatusCode = 0;
    // Unknown SOP Instance UID -> request succeeds but SCP rejects it by status.
    OFCondition result = fixture.mppsSCU.sendACTIONRequest(fixture.presIDMpps, "9.9.9.9", 1,
                                                           &fixture.actionInformation, rspStatusCode);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK(rspStatusCode == STATUS_N_InvalidSOPInstance);

    fixture.scp.m_set_stop_after_assoc = OFTrue;
    OFCHECK_MSG((result = fixture.mppsSCU.releaseAssociation()).good(), result.text());
}


// Test that setMaxNestingDepth/getMaxNestingDepth work on DcmSCP
OFTEST(dcmnet_scp_maxNestingDepth_getset)
{
    DcmSCP scp;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scp.getMaxNestingDepth(), 0);
    scp.setMaxNestingDepth(10);
    OFCHECK_EQUAL(scp.getMaxNestingDepth(), 10);
    scp.setMaxNestingDepth(-1);
    OFCHECK_EQUAL(scp.getMaxNestingDepth(), -1);
    scp.setMaxNestingDepth(0);
    OFCHECK_EQUAL(scp.getMaxNestingDepth(), 0);
}


// Test that setMaxNestingDepth/getMaxNestingDepth work on DcmSCU
OFTEST(dcmnet_scu_maxNestingDepth_getset)
{
    DcmSCU scu;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scu.getMaxNestingDepth(), 0);
    scu.setMaxNestingDepth(5);
    OFCHECK_EQUAL(scu.getMaxNestingDepth(), 5);
    scu.setMaxNestingDepth(-1);
    OFCHECK_EQUAL(scu.getMaxNestingDepth(), -1);
    scu.setMaxNestingDepth(0);
    OFCHECK_EQUAL(scu.getMaxNestingDepth(), 0);
}


/** Helper: build a DcmDataset with nested sequences to a given depth.
 *  @param depth number of nesting levels
 *  @param dset  output dataset (cleared before use)
 */
static void buildNestedDataset(Uint32 depth, DcmDataset& dset)
{
    dset.clear();
    DcmItem* currentItem = &dset;
    for (Uint32 i = 0; i < depth; ++i)
    {
        DcmSequenceOfItems* sq =
            new DcmSequenceOfItems(DCM_ReferencedSeriesSequence);
        currentItem->insert(sq);
        DcmItem* item = new DcmItem();
        sq->insert(item);
        currentItem = item;
    }
}


/** SCP that applies a nesting depth limit and records whether
 *  receiving the dataset succeeded or failed.
 */
struct NestingTestSCP : TestSCP
{
    NestingTestSCP(Sint32 maxNesting)
        : TestSCP()
        , m_receiveResult(EC_NotYetImplemented)
    {
        setMaxNestingDepth(maxNesting);
        DcmSCPConfig& config = getConfig();
        config.setAETitle("NESTING_SCP");
        config.setConnectionBlockingMode(DUL_NOBLOCK);
        config.setConnectionTimeout(10);
        config.setHostLookupEnabled(OFFalse);
        config.setPort(0);
        OFList<OFString> xfers;
        xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
        OFCHECK(config.addPresentationContext(
            UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
        OFCHECK(openListenPort().good());
        m_portNum = config.getPort();
    }

    OFCondition handleIncomingCommand(
        T_DIMSE_Message* incomingMsg,
        const DcmPresentationContextInfo& presInfo)
    {
        if (incomingMsg->CommandField == DIMSE_N_CREATE_RQ)
        {
            T_DIMSE_N_CreateRQ& req = incomingMsg->msg.NCreateRQ;
            if (req.DataSetType != DIMSE_DATASET_NULL)
            {
                DcmDataset* dataset = OFnullptr;
                T_ASC_PresentationContextID presIDdset;
                m_receiveResult =
                    receiveDIMSEDataset(&presIDdset, &dataset);
                /* send a response regardless of receive outcome */
                T_DIMSE_Message rsp;
                memset(&rsp, 0, sizeof(rsp));
                rsp.CommandField = DIMSE_N_CREATE_RSP;
                T_DIMSE_N_CreateRSP& createRsp = rsp.msg.NCreateRSP;
                createRsp.MessageIDBeingRespondedTo = req.MessageID;
                createRsp.DimseStatus = m_receiveResult.good()
                    ? STATUS_N_Success
                    : STATUS_N_ProcessingFailure;
                createRsp.DataSetType = DIMSE_DATASET_NULL;
                OFStandard::strlcpy(
                    createRsp.AffectedSOPClassUID,
                    req.AffectedSOPClassUID,
                    sizeof(createRsp.AffectedSOPClassUID));
                createRsp.opts = O_NCREATE_AFFECTEDSOPCLASSUID;
                sendDIMSEMessage(
                    presInfo.presentationContextID, &rsp, NULL);
                delete dataset;
            }
            return EC_Normal;
        }
        return DcmSCP::handleIncomingCommand(incomingMsg, presInfo);
    }

    /// Result of receiveDIMSEDataset() for the last request
    OFCondition m_receiveResult;
    /// Port the SCP is listening on
    Uint16 m_portNum;
};


// Test that SCP's nesting depth limit rejects deeply nested data
// received over the network
OFTEST_FLAGS(dcmnet_scp_maxNestingDepth_rejects_deep, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NestingTestSCP scp(3);
    scp.m_set_stop_after_assoc = OFTrue;
    scp.start();
    OFStandard::forceSleep(1);

    // SCU sends a dataset with 4 levels of nesting (exceeds limit 3)
    DcmSCU scu;
    scu.setAETitle("NESTING_SCU");
    scu.setPeerAETitle("NESTING_SCP");
    scu.setPeerHostName("localhost");
    scu.setPeerPort(scp.m_portNum);
    OFList<OFString> xfers;
    xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(scu.addPresentationContext(
        UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
    OFCHECK(scu.initNetwork().good());
    OFCHECK(scu.negotiateAssociation().good());

    DcmDataset reqDataset;
    buildNestedDataset(4, reqDataset);
    T_ASC_PresentationContextID presID = scu.findPresentationContextID(
        UID_ModalityPerformedProcedureStepSOPClass,
        UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(presID != 0);
    Uint16 rspStatus = 0;
    DcmDataset* rspDataset = NULL;
    scu.sendNCREATERequest(presID, "1.2.3.4.5",
        &reqDataset, rspDataset, rspStatus);
    delete rspDataset;
    if (scu.isConnected())
        scu.releaseAssociation();
    OFStandard::forceSleep(2);
    scp.join();

    // Verify SCP saw the nesting depth error
    OFCHECK(scp.m_receiveResult == DIMSE_RECEIVEFAILED);
}


// Test that SCP's nesting depth limit accepts data within the limit
OFTEST_FLAGS(dcmnet_scp_maxNestingDepth_accepts_shallow, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    NestingTestSCP scp(3);
    scp.m_set_stop_after_assoc = OFTrue;
    scp.start();
    OFStandard::forceSleep(1);

    // SCU sends a dataset with 3 levels of nesting (at the limit)
    DcmSCU scu;
    scu.setAETitle("NESTING_SCU");
    scu.setPeerAETitle("NESTING_SCP");
    scu.setPeerHostName("localhost");
    scu.setPeerPort(scp.m_portNum);
    OFList<OFString> xfers;
    xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(scu.addPresentationContext(
        UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
    OFCHECK(scu.initNetwork().good());
    OFCHECK(scu.negotiateAssociation().good());

    DcmDataset reqDataset;
    buildNestedDataset(3, reqDataset);
    T_ASC_PresentationContextID presID = scu.findPresentationContextID(
        UID_ModalityPerformedProcedureStepSOPClass,
        UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(presID != 0);
    Uint16 rspStatus = 0;
    DcmDataset* rspDataset = NULL;
    OFCondition result = scu.sendNCREATERequest(presID, "1.2.3.4.5",
        &reqDataset, rspDataset, rspStatus);
    OFCHECK_MSG(result.good(), result.text());
    OFCHECK(rspStatus == STATUS_N_Success);
    delete rspDataset;
    if (scu.isConnected())
        OFCHECK(scu.releaseAssociation().good());
    OFStandard::forceSleep(2);
    scp.join();

    // Verify SCP successfully received the dataset
    OFCHECK(scp.m_receiveResult.good());
}


// Test that setMaxElementLength/getMaxElementLength work on DcmSCP
OFTEST(dcmnet_scp_maxElementLength_getset)
{
    DcmSCP scp;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scp.getMaxElementLength(), 0);
    scp.setMaxElementLength(1024);
    OFCHECK_EQUAL(scp.getMaxElementLength(), 1024);
    scp.setMaxElementLength(0);
    OFCHECK_EQUAL(scp.getMaxElementLength(), 0);
}


// Test that setMaxElementLength/getMaxElementLength work on DcmSCU
OFTEST(dcmnet_scu_maxElementLength_getset)
{
    DcmSCU scu;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scu.getMaxElementLength(), 0);
    scu.setMaxElementLength(2048);
    OFCHECK_EQUAL(scu.getMaxElementLength(), 2048);
    scu.setMaxElementLength(0);
    OFCHECK_EQUAL(scu.getMaxElementLength(), 0);
}


// Test that setIncrementalLoadThreshold/getIncrementalLoadThreshold work on DcmSCP
OFTEST(dcmnet_scp_incrementalLoadThreshold_getset)
{
    DcmSCP scp;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scp.getIncrementalLoadThreshold(), 0);
    scp.setIncrementalLoadThreshold(1048576);
    OFCHECK_EQUAL(scp.getIncrementalLoadThreshold(), 1048576);
    scp.setIncrementalLoadThreshold(-1);
    OFCHECK_EQUAL(scp.getIncrementalLoadThreshold(), -1);
    scp.setIncrementalLoadThreshold(0);
    OFCHECK_EQUAL(scp.getIncrementalLoadThreshold(), 0);
}


// Test that setIncrementalLoadThreshold/getIncrementalLoadThreshold work on DcmSCU
OFTEST(dcmnet_scu_incrementalLoadThreshold_getset)
{
    DcmSCU scu;
    // Default must be 0 (use compile-time default)
    OFCHECK_EQUAL(scu.getIncrementalLoadThreshold(), 0);
    scu.setIncrementalLoadThreshold(1048576);
    OFCHECK_EQUAL(scu.getIncrementalLoadThreshold(), 1048576);
    scu.setIncrementalLoadThreshold(-1);
    OFCHECK_EQUAL(scu.getIncrementalLoadThreshold(), -1);
    scu.setIncrementalLoadThreshold(0);
    OFCHECK_EQUAL(scu.getIncrementalLoadThreshold(), 0);
}


/** Helper: build a DcmDataset containing a single OB element of the
 *  given length (filled with 'A').
 *  @param length value length of the element in bytes
 *  @param dset   output dataset (cleared before use)
 */
static void buildLargeElementDataset(Uint32 length, DcmDataset& dset)
{
    dset.clear();
    Uint8* buf = new Uint8[length];
    memset(buf, 'A', length);
    OFCHECK(dset.putAndInsertUint8Array(DCM_EncapsulatedDocument, buf, length).good());
    delete[] buf;
}


/** SCP that applies an element length limit and records whether
 *  receiving the dataset succeeded or failed.
 */
struct ElementLengthTestSCP : TestSCP
{
    ElementLengthTestSCP(Uint32 maxElementLength)
        : TestSCP()
        , m_receiveResult(EC_NotYetImplemented)
    {
        setMaxElementLength(maxElementLength);
        DcmSCPConfig& config = getConfig();
        config.setAETitle("ELEMLEN_SCP");
        config.setConnectionBlockingMode(DUL_NOBLOCK);
        config.setConnectionTimeout(10);
        config.setHostLookupEnabled(OFFalse);
        config.setPort(0);
        OFList<OFString> xfers;
        xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
        OFCHECK(config.addPresentationContext(
            UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
        OFCHECK(openListenPort().good());
        m_portNum = config.getPort();
    }

    OFCondition handleIncomingCommand(
        T_DIMSE_Message* incomingMsg,
        const DcmPresentationContextInfo& presInfo)
    {
        if (incomingMsg->CommandField == DIMSE_N_CREATE_RQ)
        {
            T_DIMSE_N_CreateRQ& req = incomingMsg->msg.NCreateRQ;
            if (req.DataSetType != DIMSE_DATASET_NULL)
            {
                DcmDataset* dataset = OFnullptr;
                T_ASC_PresentationContextID presIDdset;
                m_receiveResult =
                    receiveDIMSEDataset(&presIDdset, &dataset);
                /* send a response regardless of receive outcome */
                T_DIMSE_Message rsp;
                memset(&rsp, 0, sizeof(rsp));
                rsp.CommandField = DIMSE_N_CREATE_RSP;
                T_DIMSE_N_CreateRSP& createRsp = rsp.msg.NCreateRSP;
                createRsp.MessageIDBeingRespondedTo = req.MessageID;
                createRsp.DimseStatus = m_receiveResult.good()
                    ? STATUS_N_Success
                    : STATUS_N_ProcessingFailure;
                createRsp.DataSetType = DIMSE_DATASET_NULL;
                OFStandard::strlcpy(
                    createRsp.AffectedSOPClassUID,
                    req.AffectedSOPClassUID,
                    sizeof(createRsp.AffectedSOPClassUID));
                createRsp.opts = O_NCREATE_AFFECTEDSOPCLASSUID;
                sendDIMSEMessage(
                    presInfo.presentationContextID, &rsp, NULL);
                delete dataset;
            }
            return EC_Normal;
        }
        return DcmSCP::handleIncomingCommand(incomingMsg, presInfo);
    }

    /// Result of receiveDIMSEDataset() for the last request
    OFCondition m_receiveResult;
    /// Port the SCP is listening on
    Uint16 m_portNum;
};


/** Helper: run one N-CREATE against an ElementLengthTestSCP.
 *  @param scp         the SCP under test (started by this helper)
 *  @param elementLength value length of the OB element the SCU sends
 */
static void runElementLengthTransfer(ElementLengthTestSCP& scp, Uint32 elementLength)
{
    scp.m_set_stop_after_assoc = OFTrue;
    scp.start();
    OFStandard::forceSleep(1);

    DcmSCU scu;
    scu.setAETitle("ELEMLEN_SCU");
    scu.setPeerAETitle("ELEMLEN_SCP");
    scu.setPeerHostName("localhost");
    scu.setPeerPort(scp.m_portNum);
    OFList<OFString> xfers;
    xfers.push_back(UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(scu.addPresentationContext(
        UID_ModalityPerformedProcedureStepSOPClass, xfers).good());
    OFCHECK(scu.initNetwork().good());
    OFCHECK(scu.negotiateAssociation().good());

    DcmDataset reqDataset;
    buildLargeElementDataset(elementLength, reqDataset);
    T_ASC_PresentationContextID presID = scu.findPresentationContextID(
        UID_ModalityPerformedProcedureStepSOPClass,
        UID_LittleEndianImplicitTransferSyntax);
    OFCHECK(presID != 0);
    Uint16 rspStatus = 0;
    DcmDataset* rspDataset = NULL;
    scu.sendNCREATERequest(presID, "1.2.3.4.5",
        &reqDataset, rspDataset, rspStatus);
    delete rspDataset;
    if (scu.isConnected())
        scu.releaseAssociation();
    OFStandard::forceSleep(2);
    scp.join();
}


// Test that SCP's element length limit rejects an element larger than
// the limit received over the network
OFTEST_FLAGS(dcmnet_scp_maxElementLength_rejects_large, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    ElementLengthTestSCP scp(1024);

    // SCU sends a dataset with a 2048 byte element (exceeds limit 1024)
    runElementLengthTransfer(scp, 2048);

    // Verify SCP saw the element length error
    OFCHECK(scp.m_receiveResult == DIMSE_RECEIVEFAILED);
}


// Test that SCP's element length limit accepts an element within the limit
OFTEST_FLAGS(dcmnet_scp_maxElementLength_accepts_within, EF_Slow)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    ElementLengthTestSCP scp(2048);

    // SCU sends a dataset with a 2048 byte element (exactly at the limit)
    runElementLengthTransfer(scp, 2048);

    // Verify SCP successfully received the dataset
    OFCHECK(scp.m_receiveResult.good());
}


#else // WITH_THREADS

// without thread support, the tests only report that they have been skipped
OFTEST_FLAGS(dcmnet_scp_stop_after_current_association, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_fail_on_invalid_association_configuration, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_fail_on_disallowed_host, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_builtin_verification_support, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_stop_after_timeout, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_no_stop_wo_request_noblock, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_no_stop_wo_request_block, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_no_term_notify_without_association, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scu_setConectionTimeout_does_not_change_global_dcmConnectionTimeout_parameter) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scu_getConectionTimeout_returns_scu_tcp_connection_timeout) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_role_selection, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_succeeds_when_optional_createdinstance_is_null, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_fails_when_affectedsopinstance_is_empty, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_creates_instance_when_association_was_accepted, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNCREATERequest_succeeds_and_sets_responsestatuscode_from_scp_when_scp_sets_error_status, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_fails_when_requestedsopinstance_is_empty, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_succeeds_and_modifies_instance_when_scp_has_instance, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNSETRequest_succeeds_and_sets_responsestatuscode_from_scp_when_scp_sets_error_status, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_fails_when_requestedsopinstance_is_empty, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_retrieves_all_attributes_when_list_is_empty, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_retrieves_only_requested_attributes, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendNGETRequest_sets_error_status_for_nonexistent_instance, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_fails_when_requestedsopinstance_is_empty, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_succeeds_when_scp_has_instance, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_succeeds_without_dataset, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scu_sendACTIONRequest_sets_error_status_for_nonexistent_instance, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scp_maxNestingDepth_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scu_maxNestingDepth_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_maxNestingDepth_rejects_deep, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_maxNestingDepth_accepts_shallow, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scp_maxElementLength_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scu_maxElementLength_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scp_incrementalLoadThreshold_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST(dcmnet_scu_incrementalLoadThreshold_getset) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_maxElementLength_rejects_large, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }
OFTEST_FLAGS(dcmnet_scp_maxElementLength_accepts_within, EF_Slow) { OFTEST_LOG_SKIPPED("thread"); }

#endif // WITH_THREADS
