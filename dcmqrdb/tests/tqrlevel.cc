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
 *  Module:  dcmqrdb
 *
 *  Author:  Michael Onken
 *
 *  Purpose: test program for handling of the QueryRetrieveLevel (0008,0052)
 *           in the index database handle (C-FIND / C-MOVE).
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmqrdb/dcmqrdbi.h"
#include "dcmtk/dcmqrdb/dcmqrdbs.h"
#include "dcmtk/dcmnet/dcmlayer.h"

/* Create a unique, empty storage directory for the index database handle,
 * named after the given temporary file. The caller must keep that file until
 * the directory is no longer used: the first name OFTempFile tries depends
 * on the current time only, so tests running in parallel (e.g. "ctest -j")
 * would get the same name and share the directory once the file is deleted.
 * Returns an empty string on failure.
 */
static OFString createStorageDir(const OFTempFile& temp)
{
    if (temp.getStatus().bad())
        return OFString();
    OFString dir = temp.getFilename();
    dir += "_qrdb";
    if (OFStandard::createDirectory(dir, dir).bad())
        return OFString();
    return dir;
}

/* Remove the index file from the temporary storage area (the now empty
 * directory is left to the system's temp-directory housekeeping).
 */
static void deleteIndexFile(const OFString& storageDir)
{
    OFString indexFile = storageDir;
    indexFile += PATH_SEPARATOR;
    indexFile += DBINDEXFILE;
    OFStandard::deleteFile(indexFile);
}

/* Fill a generous chunk of the stack below the current frame with a non-zero
 * pattern. This models the "warm" stack of a real server that has already
 * handled prior requests: the never-NUL-terminated "level" buffer inside
 * startFindRequest() then reuses these non-zero bytes, so the buggy
 * upper-casing loop runs past the array end (caught by AddressSanitizer).
 * Without this priming, a clean process happens to leave those bytes zeroed
 * and the overflow stays dormant.
 */
static void dirtyStack()
{
    /* the "level" buffer lives roughly 11 KB into startFindRequest()'s frame */
    volatile unsigned char scratch[16384];
    for (size_t i = 0; i < sizeof(scratch); ++i)
        scratch[i] = OFstatic_cast(unsigned char, 0xAB);
}

/* Feed the given QueryRetrieveLevel value into startFindRequest() and make
 * sure the call returns in a defined manner (i.e. without reading or writing
 * past the internal fixed-size "level" buffer). This is the regression test
 * for the stack buffer overflow triggered by an oversized (0008,0052).
 */
static void runFind(const char *levelValue)
{
    dirtyStack();

    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;

    OFCondition cond;
    DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), -1, -1, cond);
    OFCHECK(cond.good());
    if (cond.bad()) return;

    DcmDataset ds;
    OFCHECK(ds.putAndInsertString(DCM_QueryRetrieveLevel, levelValue).good());

    DcmQueryRetrieveDatabaseStatus status;
    /* The actual point of the test: this must not overflow "level".
     * Under AddressSanitizer the former code triggers a stack-buffer-overflow
     * here; with the fix the call simply returns a defined condition.
     */
    handle.startFindRequest(UID_FINDStudyRootQueryRetrieveInformationModel, &ds, &status);

    deleteIndexFile(storageDir);
}

/* Fill the given dataset with a C-FIND/C-MOVE identifier. The Accession
 * Number is sorted before the QueryRetrieveLevel, so the handle has already
 * put it into its request list when it gets to the level.
 */
static void fillIdentifier(DcmDataset& ds, const char *levelValue)
{
    OFCHECK(ds.putAndInsertString(DCM_AccessionNumber, "4711").good());
    OFCHECK(ds.putAndInsertString(DCM_QueryRetrieveLevel, levelValue).good());
    OFCHECK(ds.putAndInsertString(DCM_StudyInstanceUID, "1.2.276.0.7230010.3.1").good());
}

OFTEST(dcmqrdb_oversizedQueryRetrieveLevel)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* 60 bytes of 'a' -- longer than the 50-byte internal "level" buffer.
     * Before the fix this caused an out-of-bounds read+write while
     * upper-casing the (never NUL-terminated) buffer contents.
     */
    char oversized[61];
    memset(oversized, 'a', 60);
    oversized[60] = '\0';
    runFind(oversized);
}

OFTEST(dcmqrdb_lowercaseQueryRetrieveLevel)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* A regular, lower-case level must still be accepted: the handle
     * upper-cases it internally before comparing against "STUDY".
     */
    runFind("study");
}

/* Test for the cleanup of a C-FIND request that is rejected because of an
 * invalid Query/Retrieve Level.
 *
 * The test sends the same C-FIND request with the level "INVALID" twice to
 * one database handle, followed by a valid C-MOVE and a valid C-FIND request.
 * It checks that both invalid requests are rejected with the status "unable
 * to process" and that the two valid requests are processed normally
 * afterwards (status "success", since the database is empty).
 *
 * Before the fix, a rejected request left the list of the request keys read
 * so far in the handle. This list was leaked when the next C-FIND request
 * was started (reported by a leak checker only), and the next C-MOVE request
 * crashed with a NULL pointer dereference when it appended its own keys.
 */
OFTEST(dcmqrdb_invalidQueryRetrieveLevelFind)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create an empty index database in a temporary storage area */
    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;
    {
        /* the handle only lives in this block, so it is destroyed (and checked
         * for leaks) before the index file is removed
         */
        OFCondition cond;
        DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), -1, -1, cond);
        OFCHECK(cond.good());
        if (cond.bad()) return;

        /* two identifiers that only differ in the Query/Retrieve Level */
        const char *findModel = UID_FINDStudyRootQueryRetrieveInformationModel;
        const char *moveModel = UID_MOVEStudyRootQueryRetrieveInformationModel;
        DcmDataset invalid, valid;
        fillIdentifier(invalid, "INVALID");
        fillIdentifier(valid, "STUDY");
        DcmQueryRetrieveDatabaseStatus status;

        /* Send the invalid C-FIND request twice: an unknown level is rejected.
         * Nothing of the rejected request may be left behind: the request list
         * built so far used to be leaked as soon as the next C-FIND request
         * was started on the same handle.
         */
        OFCHECK(handle.startFindRequest(findModel, &invalid, &status).bad());
        OFCHECK_EQUAL(status.status(), STATUS_FIND_Failed_UnableToProcess);
        OFCHECK(handle.startFindRequest(findModel, &invalid, &status).bad());
        OFCHECK_EQUAL(status.status(), STATUS_FIND_Failed_UnableToProcess);

        /* Send a valid C-MOVE request: it is processed normally. A C-MOVE
         * request that followed on the same handle used to append its keys
         * to the list of the rejected request through a NULL pointer.
         */
        OFCHECK(handle.startMoveRequest(moveModel, &valid, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Success);

        /* send a valid C-FIND request: the handle still works, there is no
         * match since the database is empty
         */
        OFCHECK(handle.startFindRequest(findModel, &valid, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Success);
    }

    /* clean up */
    deleteIndexFile(storageDir);
}

/* Test for the cleanup of a C-MOVE request that is rejected because of an
 * invalid Query/Retrieve Level (C-GET requests take the same code path).
 *
 * The test sends the same C-MOVE request with the level "INVALID" twice to
 * one database handle, followed by a valid C-MOVE request. It checks that
 * both invalid requests are rejected with the status "unable to process" and
 * that the valid request is processed normally afterwards (status "success",
 * since the database is empty).
 *
 * Before the fix, a rejected request leaked the value of the level (reported
 * by a leak checker only) and left the list of the request keys read so far
 * in the handle, so the second request crashed with a NULL pointer
 * dereference when it appended its own keys.
 */
OFTEST(dcmqrdb_invalidQueryRetrieveLevelMove)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create an empty index database in a temporary storage area */
    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;
    {
        /* the handle only lives in this block, so it is destroyed (and checked
         * for leaks) before the index file is removed
         */
        OFCondition cond;
        DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), -1, -1, cond);
        OFCHECK(cond.good());
        if (cond.bad()) return;

        /* two identifiers that only differ in the Query/Retrieve Level */
        const char *moveModel = UID_MOVEStudyRootQueryRetrieveInformationModel;
        DcmDataset invalid, valid;
        fillIdentifier(invalid, "INVALID");
        fillIdentifier(valid, "STUDY");
        DcmQueryRetrieveDatabaseStatus status;

        /* Send the invalid C-MOVE request twice: an unknown level is rejected.
         * This used to leak the value of the level and to leave the request
         * list built so far in the handle, so the second request dereferenced
         * a NULL pointer.
         */
        OFCHECK(handle.startMoveRequest(moveModel, &invalid, &status).bad());
        OFCHECK_EQUAL(status.status(), STATUS_MOVE_Failed_UnableToProcess);
        OFCHECK(handle.startMoveRequest(moveModel, &invalid, &status).bad());
        OFCHECK_EQUAL(status.status(), STATUS_MOVE_Failed_UnableToProcess);

        /* send a valid C-MOVE request: the handle still works, there is no
         * match since the database is empty
         */
        OFCHECK(handle.startMoveRequest(moveModel, &valid, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Success);
    }

    /* clean up */
    deleteIndexFile(storageDir);
}

#ifndef WITH_OPENSSL

// This dummy function creates a dependency on libdcmnet that is required when compiling
// on NetBSD with libwrap support enabled and OpenSSL support disabled. Otherwise there
// would be a linker error complaining about unresolved symbols allow_severity and deny_severity.

DcmTransportLayer *tscuscptls_dummyFunction()
{
  return new DcmTransportLayer();
}

#endif
