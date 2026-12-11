/*
 *
 *  Copyright (C) 2009-2026, OFFIS e.V.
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
 *  Author:  Uli Schlachter
 *
 *  Purpose: test program for DIMSE_dumpMessage() and DIMSE_freeMessage()
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/dcmdata/dcvrui.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmnet/dimse.h"


OFTEST(dcmnet_dimseDump_nullByte)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char expected[] = "===================== INCOMING DIMSE MESSAGE ====================\nMessage Type                  : C-ECHO RQ\nMessage ID                    : 42\nData Set                      : present\n-----------------------------------------------------------------(fffe,e000) na (Item with explicit length #=1)          #   0, 1 Item\n(0000,1000) UI [1.2\0]                                   #   4, 1 AffectedSOPInstanceUID\n(fffe,e00d) na (ItemDelimitationItem for re-encoding)   #   0, 0 ItemDelimitationItem\n======================= END DIMSE MESSAGE =======================";
    OFString result;
    T_DIMSE_C_EchoRQ rq = { 42, "1.2.3\0", DIMSE_DATASET_PRESENT };

    dcmEnableAutomaticInputDataCorrection.set(OFFalse);
    DcmUniqueIdentifier* id = new DcmUniqueIdentifier(DCM_AffectedSOPInstanceUID);
    id->putString("1.2\0", 4);
    dcmEnableAutomaticInputDataCorrection.set(OFTrue);

    DcmItem item;
    OFCondition cond = item.insert(id);
    OFCHECK(cond.good());

    // There was a bug in DIMSE_dumpMessage() where the \0-byte caused the
    // message to be cut off. This is what we are testing for.
    DIMSE_dumpMessage(result, rq, DIMSE_INCOMING, &item, 0);
    OFCHECK_EQUAL(result, OFString(expected, sizeof(expected) - 1));
}


// Checks that DIMSE_freeMessage() frees the Attribute Identifier List of an
// N-GET-RQ (as allocated by DIMSE_receiveCommand()), resets the pointer and the
// count, can be called more than once and leaves other types of messages alone.
OFTEST(dcmnet_dimseFreeMessage)
{
    T_DIMSE_Message msg;
    memset(&msg, 0, sizeof(msg));
    msg.CommandField = DIMSE_N_GET_RQ;
    msg.msg.NGetRQ.ListCount = 4;
    msg.msg.NGetRQ.AttributeIdentifierList = OFstatic_cast(DIC_US *, malloc(4 * sizeof(DIC_US)));
    OFCHECK(msg.msg.NGetRQ.AttributeIdentifierList != NULL);
    DIMSE_freeMessage(&msg);
    OFCHECK(msg.msg.NGetRQ.AttributeIdentifierList == NULL);
    OFCHECK_EQUAL(msg.msg.NGetRQ.ListCount, 0);
    // a second call must not free the list again
    DIMSE_freeMessage(&msg);
    OFCHECK(msg.msg.NGetRQ.AttributeIdentifierList == NULL);
    // other messages are not modified
    memset(&msg, 0, sizeof(msg));
    msg.CommandField = DIMSE_C_ECHO_RQ;
    msg.msg.CEchoRQ.MessageID = 42;
    DIMSE_freeMessage(&msg);
    OFCHECK_EQUAL(msg.msg.CEchoRQ.MessageID, 42);
    // NULL is accepted
    DIMSE_freeMessage(NULL);
}
