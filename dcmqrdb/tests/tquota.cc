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
 *  Purpose: test program for the quota mechanism of the index database
 *           handle (deletion of the oldest study or of the oldest images
 *           of a study), for the replacement of a duplicate instance and
 *           for retrieve requests that are not processed to the end.
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcfilefo.h"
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
    dir += "_qrquota";
    if (OFStandard::createDirectory(dir, dir).bad())
        return OFString();
    return dir;
}

/* Write a minimal Secondary Capture object with the given UIDs into the
 * storage area and register it in the index database.
 */
static OFBool storeInstance(
    DcmQueryRetrieveIndexDatabaseHandle& handle,
    const OFString& studyUID,
    const OFString& instanceUID,
    OFString& fileName)
{
    char buffer[MAXPATHLEN+1];
    if (handle.makeNewStoreFileName(UID_SecondaryCaptureImageStorage,
        instanceUID.c_str(), buffer, sizeof(buffer)).bad()) return OFFalse;
    fileName = buffer;

    DcmFileFormat fileformat;
    DcmDataset *dset = fileformat.getDataset();
    dset->putAndInsertOFStringArray(DCM_PatientName, "QUOTA^TEST");
    dset->putAndInsertOFStringArray(DCM_PatientID, "QUOTA");
    dset->putAndInsertOFStringArray(DCM_SOPClassUID, UID_SecondaryCaptureImageStorage);
    dset->putAndInsertOFStringArray(DCM_SOPInstanceUID, instanceUID);
    dset->putAndInsertOFStringArray(DCM_StudyInstanceUID, studyUID);
    dset->putAndInsertOFStringArray(DCM_SeriesInstanceUID, studyUID + ".1");
    dset->putAndInsertOFStringArray(DCM_Modality, "OT");
    if (fileformat.saveFile(fileName, EXS_LittleEndianExplicit).bad()) return OFFalse;

    DcmQueryRetrieveDatabaseStatus status;
    return handle.storeRequest(UID_SecondaryCaptureImageStorage,
        instanceUID.c_str(), fileName.c_str(), &status).good();
}

OFTEST(dcmqrdb_quotaDeletesOnlySelectedStudy)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;

    OFCondition cond;
    /* room for two studies only, so storing a third one evicts the oldest */
    DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), 2, 1048576, cond);
    OFCHECK(cond.good());
    if (cond.bad()) return;

    /* The Study Instance UID of the second study starts with the Study
     * Instance UID of the first one. This relation occurs naturally whenever
     * the last UID component is an unpadded counter (".1" and ".10").
     */
    const OFString studyA = "1.2.276.0.7230010.3.1.2.1787205428.1";
    const OFString studyB = "1.2.276.0.7230010.3.1.2.1787205428.10";
    const OFString studyC = "1.2.276.0.7230010.3.1.2.1787205428.2";

    OFString fileA, fileB, fileC;
    OFCHECK(storeInstance(handle, studyA, studyA + ".1.1", fileA));
    OFCHECK(storeInstance(handle, studyB, studyB + ".1.1", fileB));
    OFCHECK(OFStandard::fileExists(fileA));
    OFCHECK(OFStandard::fileExists(fileB));

    /* No descriptor entry is left for the third study, so the oldest study
     * (study A) is deleted to make room for it. Study B must survive: before
     * the fix it was removed as well, because its UID has the UID of study A
     * as a prefix.
     */
    OFCHECK(storeInstance(handle, studyC, studyC + ".1.1", fileC));
    OFCHECK(!OFStandard::fileExists(fileA));
    OFCHECK(OFStandard::fileExists(fileB));
    OFCHECK(OFStandard::fileExists(fileC));

    /* clean up */
    OFStandard::deleteFile(fileB);
    OFStandard::deleteFile(fileC);
    OFString indexFile = storageDir;
    indexFile += PATH_SEPARATOR;
    indexFile += DBINDEXFILE;
    OFStandard::deleteFile(indexFile);
}

OFTEST(dcmqrdb_quotaDeletesOldestImagesOfStudy)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;

    /* all instance UIDs have the same length, so all files have the same size */
    const OFString study = "1.2.276.0.7230010.3.1.2.1787205428.3";
    OFString files[4];
    size_t imageSize = 0;
    OFCondition cond;

    /* store the first image with a large per-study limit to learn its size */
    {
        DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), 2, 1048576, cond);
        OFCHECK(cond.good());
        if (cond.bad()) return;
        OFCHECK(storeInstance(handle, study, study + ".1.1", files[0]));
        imageSize = OFStandard::getFileSize(files[0]);
    }
    OFCHECK(imageSize > 0);
    if (imageSize == 0) return;

    /* room for two images of the study, but not for three */
    DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), 2,
        OFstatic_cast(long, imageSize * 5 / 2), cond);
    OFCHECK(cond.good());
    if (cond.bad()) return;
    OFCHECK(storeInstance(handle, study, study + ".1.2", files[1]));
    OFCHECK(OFStandard::fileExists(files[0]));
    OFCHECK(OFStandard::fileExists(files[1]));

    /* Each further image causes exactly one older image to be deleted. The
     * order among images recorded within the same second is undefined, so
     * only the number of remaining files is checked. The second round also
     * checks that the study descriptor was kept in sync with the index.
     */
    for (int i = 2; i < 4; ++i)
    {
        char suffix[16];
        OFStandard::snprintf(suffix, sizeof(suffix), ".1.%d", i + 1);
        OFCHECK(storeInstance(handle, study, study + suffix, files[i]));
        OFCHECK(OFStandard::fileExists(files[i]));
        int remaining = 0;
        for (int j = 0; j <= i; ++j)
            if (OFStandard::fileExists(files[j])) ++remaining;
        OFCHECK_EQUAL(remaining, 2);
    }

    /* clean up */
    for (int i = 0; i < 4; ++i)
        if (OFStandard::fileExists(files[i])) OFStandard::deleteFile(files[i]);
    OFString indexFile = storageDir;
    indexFile += PATH_SEPARATOR;
    indexFile += DBINDEXFILE;
    OFStandard::deleteFile(indexFile);
}

OFTEST(dcmqrdb_duplicateInstanceReplacesFile)
{
    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;

    OFCondition cond;
    DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), 2, 1048576, cond);
    OFCHECK(cond.good());
    if (cond.bad()) return;

    /* storing the same SOP Instance again removes the old record and file */
    const OFString study = "1.2.276.0.7230010.3.1.2.1787205428.5";
    OFString file1, file2;
    OFCHECK(storeInstance(handle, study, study + ".1.1", file1));
    OFCHECK(storeInstance(handle, study, study + ".1.1", file2));
    OFCHECK(file1 != file2);
    OFCHECK(!OFStandard::fileExists(file1));
    OFCHECK(OFStandard::fileExists(file2));

    /* clean up */
    OFStandard::deleteFile(file2);
    OFString indexFile = storageDir;
    indexFile += PATH_SEPARATOR;
    indexFile += DBINDEXFILE;
    OFStandard::deleteFile(indexFile);
}

/* Test for retrieve (C-MOVE/C-GET) requests that are not processed to the
 * end, i.e. the caller does not fetch all matches. dcmqrscp does this, e.g.,
 * if the move destination is unknown or the association is lost.
 *
 * The test stores three instances of one study and then
 *  - starts a C-MOVE request for this study and, without fetching any match,
 *    starts the same request again,
 *  - fetches one match of the second request and checks that two matches
 *    remain, i.e. that the second request is not affected by the first one,
 *  - cancels the request and checks that no further match is returned,
 *  - starts the request a third time and destroys the database handle while
 *    all three matches are pending.
 *
 * Before the fix, the handle leaked the pending matches when the next request
 * was started and when it was destroyed (reported by a leak checker only),
 * and fetching a match after the cancel request crashed with a NULL pointer
 * dereference.
 */
OFTEST(dcmqrdb_abandonedMoveRequest)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    /* create an empty index database in a temporary storage area */
    OFTempFile temp;
    OFString storageDir = createStorageDir(temp);
    OFCHECK(!storageDir.empty());
    if (storageDir.empty()) return;

    const OFString study = "1.2.276.0.7230010.3.1.2.1787205428.6";
    OFString files[3];
    {
        /* the handle only lives in this block, so it is destroyed (and checked
         * for leaks) before the files are removed
         */
        OFCondition cond;
        DcmQueryRetrieveIndexDatabaseHandle handle(storageDir.c_str(), 2, 1048576, cond);
        OFCHECK(cond.good());
        if (cond.bad()) return;

        /* store three instances of the same study */
        for (int i = 0; i < 3; ++i)
        {
            char suffix[16];
            OFStandard::snprintf(suffix, sizeof(suffix), ".1.%d", i + 1);
            OFCHECK(storeInstance(handle, study, study + suffix, files[i]));
        }

        /* identifier of a C-MOVE request that matches all three instances,
         * and the variables that receive the result of nextMoveResponse()
         */
        const char *moveModel = UID_MOVEStudyRootQueryRetrieveInformationModel;
        DcmDataset query;
        OFCHECK(query.putAndInsertString(DCM_QueryRetrieveLevel, "STUDY").good());
        OFCHECK(query.putAndInsertOFStringArray(DCM_StudyInstanceUID, study).good());
        DcmQueryRetrieveDatabaseStatus status;
        DIC_UI sopClass, sopInstance;
        char fileName[MAXPATHLEN + 1];
        unsigned short remaining = 0;

        /* Start the request twice without fetching the matches of the first
         * one, then fetch one match. A caller does not always fetch all matches
         * of a retrieve request. The remaining matches used to be leaked when
         * the next request was started. The second request is not affected by
         * the first one: two of its three matches remain.
         */
        OFCHECK(handle.startMoveRequest(moveModel, &query, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Pending);
        OFCHECK(handle.startMoveRequest(moveModel, &query, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Pending);
        OFCHECK(handle.nextMoveResponse(sopClass, sizeof(sopClass), sopInstance,
            sizeof(sopInstance), fileName, sizeof(fileName), &remaining, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Pending);
        OFCHECK_EQUAL(remaining, 2);

        /* cancel the request and try to fetch another match: nothing is
         * pending after a cancel request, so the status is "success"
         */
        OFCHECK(handle.cancelMoveRequest(&status).good());
        OFCHECK(handle.nextMoveResponse(sopClass, sizeof(sopClass), sopInstance,
            sizeof(sopInstance), fileName, sizeof(fileName), &remaining, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Success);

        /* start the request again: the handle is destroyed at the end of this
         * block while all matches of this request are pending
         */
        OFCHECK(handle.startMoveRequest(moveModel, &query, &status).good());
        OFCHECK_EQUAL(status.status(), STATUS_Pending);
    }

    /* clean up */
    for (int i = 0; i < 3; ++i)
        OFStandard::deleteFile(files[i]);
    OFString indexFile = storageDir;
    indexFile += PATH_SEPARATOR;
    indexFile += DBINDEXFILE;
    OFStandard::deleteFile(indexFile);
}

#ifndef WITH_OPENSSL

// This dummy function creates a dependency on libdcmnet that is required when compiling
// on NetBSD with libwrap support enabled and OpenSSL support disabled. Otherwise there
// would be a linker error complaining about unresolved symbols allow_severity and deny_severity.

DcmTransportLayer *tquota_dummyFunction()
{
  return new DcmTransportLayer();
}

#endif
