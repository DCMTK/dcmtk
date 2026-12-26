/*
 *
 *  Copyright (C) 2002-2026, OFFIS e.V.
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
 *  Module:  ofstd
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for class OFStandard
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/offile.h"
#include "dcmtk/ofstd/oftempf.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"

BEGIN_EXTERN_C
#ifdef HAVE_SYS_SOCKET_H
#include <sys/socket.h>
#endif
#ifdef HAVE_NETDB_H
#include <netdb.h>
#endif
#include <sys/stat.h>        /* for chmod() */
END_EXTERN_C

#ifdef HAVE_WINDOWS_H
#include <winsock2.h>
#endif

#define OFFILENAME_TO_OFSTRING(filename) \
    OFString(OFSTRING_GUARD(filename.getCharPointer()))

static void checkExists(const OFString& input, OFBool pathExists,
        OFBool fileExists, OFBool dirExists)
{
    OFBool path = OFStandard::pathExists(input);
    OFBool file = OFStandard::fileExists(input);
    OFBool dir  = OFStandard::dirExists(input);

    if (pathExists != path)
        OFCHECK_FAIL("pathExists(\"" << input << "\"): expected: " << pathExists << ", got: " << path);
    if (fileExists != file)
        OFCHECK_FAIL("fileExists(\"" << input << "\"): expected: " << fileExists << ", got: " << file);
    if (dirExists != dir)
        OFCHECK_FAIL("dirExists(\"" << input << "\"): expected: " << dirExists << ", got: " << dir);
}

static void checkPathHandling(const OFString& input, const OFString& normalized,
        const OFString& combined, const OFString& file = "file")
{
    OFString result;
    OFString slashFile;
    slashFile = PATH_SEPARATOR;
    slashFile += "file";
#ifdef _WIN32
    OFString slashFile2;
    slashFile2 = '/';
    slashFile2 += "file";
#endif

    OFStandard::normalizeDirName(result, input);
    OFCHECK_EQUAL(result, normalized);

    OFStandard::combineDirAndFilename(result, input, file);
    OFCHECK_EQUAL(result, combined);

    OFStandard::combineDirAndFilename(result, input, PATH_SEPARATOR + file);
    OFCHECK_EQUAL(result, slashFile);

#ifdef _WIN32
    OFStandard::combineDirAndFilename(result, input, '/' + file);
    OFCHECK_EQUAL(result, slashFile2);
#endif

}

OFTEST(ofstd_testPaths_normalizeAndCombine)
{
    OFString result;
    OFString sourceRoot;
    OFString input;
    OFString normalized;
    OFString combined;
    OFString pathSeparator;

    pathSeparator += PATH_SEPARATOR;
    sourceRoot = ".." + pathSeparator + "..";

    normalized = sourceRoot;
    input = normalized + pathSeparator;
    combined = input + "file";

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // Trailing slashes shouldn't matter
    input += pathSeparator + pathSeparator + pathSeparator;

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // Now check a non-existent file
    normalized = sourceRoot + pathSeparator + "does_not_exist";
    input = normalized;
    combined = input + pathSeparator + "file";

    checkExists(input, OFFalse, OFFalse, OFFalse);
    checkPathHandling(input, normalized, combined);

    // Check the working dir handling
    input = normalized = ".";
    combined = "." + pathSeparator + "file";

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // How is the empty string treated?
    input = "";

    checkExists(input, OFFalse, OFFalse, OFFalse);
    checkPathHandling(input, normalized, combined);

    // Check what happens to "///"
    normalized = pathSeparator;
    input = pathSeparator + pathSeparator + pathSeparator;
    combined = normalized + "file";

    // No checkExists() since Windows doesn't have "/"
    checkPathHandling(input, normalized, combined);

    // TODO FIXME
    // These tests have problems. They assume that they are run from the
    // source dir, but with cmake they are usually run from elsewhere.
#if 0
    // Now let's check if the ofstd dir exists
    normalized = sourceRoot + pathSeparator + "ofstd";
    input = normalized;
    combined = input + pathSeparator + "file";

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // There should be a INSTALL file somewhere
    normalized = sourceRoot + pathSeparator + "INSTALL";
    input = normalized;
    combined = input + pathSeparator + "file";

    checkExists(input, OFTrue, OFTrue, OFFalse);
    checkPathHandling(input, normalized, combined);
#endif

    // Now come some special tests for combineDirAndFilename
    input = pathSeparator + pathSeparator + "caesar" + pathSeparator + "share";
    OFStandard::combineDirAndFilename(result, input, "file");
    OFCHECK_EQUAL(result, input + pathSeparator + "file");

    OFStandard::combineDirAndFilename(result, input, pathSeparator + "file");
    OFCHECK_EQUAL(result, pathSeparator + "file");

    OFStandard::combineDirAndFilename(result, "", "file");
    OFCHECK_EQUAL(result, "." + pathSeparator + "file");

    OFStandard::combineDirAndFilename(result, "", "file", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, "file");

    OFStandard::combineDirAndFilename(result, "", ".");
    OFCHECK_EQUAL(result, ".");

    OFStandard::combineDirAndFilename(result, "..", ".");
    OFCHECK_EQUAL(result, "..");

    OFStandard::combineDirAndFilename(result, "", "");
    OFCHECK_EQUAL(result, ".");

    OFStandard::combineDirAndFilename(result, "", "", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, "");

    // hidden files/directories start with a "." (on Unix systems)
    OFStandard::combineDirAndFilename(result, "", ".hidden", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, ".hidden");

#ifdef _WIN32
    // now some special cases for Windows, where both slash and backslash are
    // supported as path separators
    pathSeparator = '/';
    sourceRoot = ".." + pathSeparator + "..";

    normalized = sourceRoot;
    input = normalized + pathSeparator;
    combined = normalized + PATH_SEPARATOR + "file";

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // Trailing slashes shouldn't matter
    input += pathSeparator + pathSeparator + pathSeparator;

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // Now check a non-existent file
    normalized = sourceRoot + pathSeparator + "does_not_exist";
    input = normalized;
    combined = input + PATH_SEPARATOR + "file";

    checkExists(input, OFFalse, OFFalse, OFFalse);
    checkPathHandling(input, normalized, combined);

    // Check the working dir handling
    input = normalized = ".";
    combined = ".";
    combined += PATH_SEPARATOR;
    combined += "file";

    checkExists(input, OFTrue, OFFalse, OFTrue);
    checkPathHandling(input, normalized, combined);

    // Check what happens to "///"
    normalized = pathSeparator;
    input = pathSeparator + pathSeparator + pathSeparator;
    combined = normalized + "file";

    // No checkExists() since Windows doesn't have "/"
    checkPathHandling(input, normalized, combined);

    // Now come some special tests for combineDirAndFilename
    input = pathSeparator + pathSeparator + "caesar" + pathSeparator + "share";
    OFStandard::combineDirAndFilename(result, input, "file");
    OFCHECK_EQUAL(result, input + PATH_SEPARATOR + "file");

    OFStandard::combineDirAndFilename(result, input, pathSeparator + "file");
    OFCHECK_EQUAL(result, pathSeparator + "file");

    combined = ".";
    combined += PATH_SEPARATOR;
    combined += "file";
    OFStandard::combineDirAndFilename(result, "", "file");
    OFCHECK_EQUAL(result, combined);

    OFStandard::combineDirAndFilename(result, "", "file", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, "file");

    OFStandard::combineDirAndFilename(result, "", ".");
    OFCHECK_EQUAL(result, ".");

    OFStandard::combineDirAndFilename(result, "..", ".");
    OFCHECK_EQUAL(result, "..");

    OFStandard::combineDirAndFilename(result, "", "");
    OFCHECK_EQUAL(result, ".");

    OFStandard::combineDirAndFilename(result, "", "", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, "");

    // hidden files/directories start with a "." (on Unix systems)
    OFStandard::combineDirAndFilename(result, "", ".hidden", OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(result, ".hidden");
#endif
}

OFTEST(ofstd_testPaths_getDirNameAndFilename)
{
    OFString result;
    OFString pathSeparator;

    pathSeparator += PATH_SEPARATOR;

    // Check getDirNameFromPath()
    OFStandard::getDirNameFromPath(result, "dirname" + pathSeparator + "filename");
    OFCHECK_EQUAL(result, "dirname");
    OFStandard::getDirNameFromPath(result, pathSeparator + "dirname" + pathSeparator);
    OFCHECK_EQUAL(result, pathSeparator + "dirname");
    OFStandard::getDirNameFromPath(result, "dirname");
    OFCHECK_EQUAL(result, "dirname");
    OFStandard::getDirNameFromPath(result, "dirname", OFFalse /*assumeDirName*/);
    OFCHECK_EQUAL(result, "");
#ifdef _WIN32
    // on Windows, we also check paths containing '/' as a path separator,
    // as well as mixed paths containing both separators
    OFStandard::getDirNameFromPath(result, "dirname/filename");
    OFCHECK_EQUAL(result, "dirname");
    OFStandard::getDirNameFromPath(result, "dirname/dirname" + pathSeparator +"filename");
    OFCHECK_EQUAL(result, "dirname/dirname");
    OFStandard::getDirNameFromPath(result, "dirname" + pathSeparator + "dirname/filename");
    OFCHECK_EQUAL(result, "dirname" + pathSeparator + "dirname");
    OFStandard::getDirNameFromPath(result, "/dirname/");
    OFCHECK_EQUAL(result, "/dirname");
#endif

    // Check getFilenameFromPath()
    OFStandard::getFilenameFromPath(result, "dirname" + pathSeparator + "filename");
    OFCHECK_EQUAL(result, "filename");
    OFStandard::getFilenameFromPath(result, pathSeparator + "dirname" + pathSeparator);
    OFCHECK_EQUAL(result, "");
    OFStandard::getFilenameFromPath(result, pathSeparator + "filename");
    OFCHECK_EQUAL(result, "filename");
    OFStandard::getFilenameFromPath(result, "filename");
    OFCHECK_EQUAL(result, "filename");
    OFStandard::getFilenameFromPath(result, "filename", OFFalse /*assumeFilename*/);
    OFCHECK_EQUAL(result, "");

    // Check that an object without a filename is accepted
    OFFilename name("filename");
    OFCHECK(OFStandard::getDirNameFromPath(name, OFFilename()).isEmpty());
    OFCHECK(OFStandard::getDirNameFromPath(name, OFFilename(), OFFalse /*assumeDirName*/).isEmpty());
    OFCHECK(OFStandard::getFilenameFromPath(name, OFFilename()).isEmpty());
    OFCHECK(OFStandard::getFilenameFromPath(name, OFFilename(), OFFalse /*assumeFilename*/).isEmpty());
}

OFTEST(ofstd_OFStandard_createDirectory)
{
    // an empty directory name is reported as an error
    OFCHECK(OFStandard::createDirectory("", "").bad());
    OFCHECK(OFStandard::createDirectory(OFFilename(), OFFilename()).bad());
    // a directory that already exists is not
    OFCHECK(OFStandard::createDirectory(".", "").good());
    // a directory cannot be created below a file
    OFTempFile temp;
    OFCHECK(temp.getStatus().good());
    OFCHECK(OFStandard::createDirectory(OFString(temp.getFilename()) + PATH_SEPARATOR + "dirname", "").bad());
}

OFTEST(ofstd_OFStandard_deleteDirectory)
{
    const OFString dirName("delete_test_dir");
    const OFString subDirName = dirName + PATH_SEPARATOR + "sub_dir";
    OFCHECK(OFStandard::createDirectory(subDirName, "").good());
    // a directory that is not empty cannot be deleted
    OFCHECK(!OFStandard::deleteDirectory(dirName));
    OFCHECK(OFStandard::dirExists(subDirName));
    OFCHECK(OFStandard::deleteDirectory(subDirName));
    OFCHECK(!OFStandard::dirExists(subDirName));
    OFCHECK(OFStandard::deleteDirectory(dirName));
    OFCHECK(!OFStandard::dirExists(dirName));
    // the directory does not exist anymore
    OFCHECK(!OFStandard::deleteDirectory(dirName));
    OFCHECK(!OFStandard::deleteDirectory(""));
    OFCHECK(!OFStandard::deleteDirectory(OFFilename()));
    // a file is not deleted
    OFTempFile temp;
    OFCHECK(temp.getStatus().good());
    OFCHECK(!OFStandard::deleteDirectory(temp.getFilename()));
    OFCHECK(OFStandard::fileExists(temp.getFilename()));
}

OFTEST(ofstd_testPaths_wideChars)
{
#if defined(WIDE_CHAR_FILE_IO_FUNCTIONS) && defined(_WIN32)
    OFFilename result;

    // a path separator as the third character does not make an absolute path
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", L"ab/file")), "dir\\ab/file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", L"ab\\file")), "dir\\ab\\file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", L"c:/file")), "c:/file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", L"c:\\file")), "c:\\file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", L"/file")), "/file");
    OFCHECK(result.usesWideChars());

    // if only one of the names uses wide characters, the other one is converted
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", "\303\244.dcm")), "dir\\\303\244.dcm");
    OFCHECK(result.usesWideChars());
    OFCHECK(wcscmp(result.getWideCharPointer(), L"dir\\\u00e4.dcm") == 0);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, "dir", L"file")), "dir\\file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", "c:\\file")), "c:\\file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::combineDirAndFilename(result, L"dir", "")), "dir");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, L"\u00e4", ".dcm")), "\303\244.dcm");
    OFCHECK(result.usesWideChars());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, "\303\244", L".dcm")), "\303\244.dcm");
    OFCHECK(result.usesWideChars());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, OFFilename(), L".dcm")), ".dcm");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, L"c:\\root", "c:\\root\\path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "\\path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "c:\\root", L"c:\\root\\path", OFFalse /*allowLeadingPathSeparator*/).good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, L"c:\\root", "c:\\other").bad());
    OFCHECK(OFStandard::removeRootDirFromPathname(result, L"c:\\root", L"c:\\rootdir\\path").bad());
    OFCHECK(OFStandard::removeRootDirFromPathname(result, L"c:\\", L"c:\\path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, L"c:\\root", L"c:\\root/path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "/path");

    // also check the functions that access the file system
    OFFile file;
    OFList<OFFilename> fileList;
    OFCHECK(OFStandard::createDirectory(L"wide_test_dir", "").good());
    OFCHECK(OFStandard::createDirectory(L"wide_test_dir\\sub_dir", "wide_test_dir").good());
    OFCHECK(OFStandard::dirExists("wide_test_dir\\sub_dir"));
    OFCHECK(file.fopen(OFFilename(L"wide_test_dir\\\u00e4.dcm"), "wb"));
    file.fclose();
    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(L"wide_test_dir", fileList, "*.dcm", "", OFFalse /*recurse*/), 1u);
    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(L"wide_test_dir", fileList, "*.txt", "", OFFalse /*recurse*/), 0u);
    fileList.clear();
    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively("wide_test_dir", fileList, L"\u00e4*.dcm", "", OFFalse /*recurse*/), 1u);
    OFCHECK(!fileList.empty() && fileList.front().usesWideChars());
    OFCHECK(OFStandard::renameFile(L"wide_test_dir\\\u00e4.dcm", "wide_test_dir\\\303\266.dcm"));
    OFCHECK(OFStandard::fileExists(L"wide_test_dir\\\u00f6.dcm"));
    OFCHECK(OFStandard::deleteFile(L"wide_test_dir\\\u00f6.dcm"));
    // with the prefix "\\?\", the first components cannot be created, so the root directory has to be skipped
    wchar_t *currentDir = _wgetcwd(NULL, 0);
    OFFilename rootDir, newDir;
    OFStandard::appendFilenameExtension(rootDir, L"\\\\?\\", currentDir);
    OFStandard::combineDirAndFilename(newDir, rootDir, L"wide_test_dir\\new_dir");
    OFCHECK(OFStandard::createDirectory(newDir.getCharPointer(), rootDir).good());
    OFCHECK(OFStandard::dirExists(L"wide_test_dir\\new_dir"));
    free(currentDir);
    OFCHECK(OFStandard::deleteDirectory(L"wide_test_dir\\new_dir"));
    OFCHECK(OFStandard::deleteDirectory(L"wide_test_dir\\sub_dir"));
    OFCHECK(OFStandard::deleteDirectory(L"wide_test_dir"));
#else
    OFTEST_LOG_SKIPPED("wide character file I/O");
#endif
}

OFTEST(ofstd_OFStandard_isReadWriteable)
{
    // TODO FIXME
    // Same as above, this assumes that it's called from the source dir which
    // isn't necessarily true with cmake.
#if 0
    OFCHECK_EQUAL(OFStandard::isReadable("tofstd.cc"), OFTrue);
    OFCHECK_EQUAL(OFStandard::isWriteable("tofstd.cc"), OFTrue);
#endif
    OFCHECK_EQUAL(OFStandard::isReadable("does_not_exist"), OFFalse);
    OFCHECK_EQUAL(OFStandard::isWriteable("does_not_exist"), OFFalse);
}

OFTEST(ofstd_OFStandard_dirExists)
{
    OFTempFile temp;
    OFCHECK(temp.getStatus().good());
    OFCHECK(OFStandard::dirExists("."));
    OFCHECK(!OFStandard::dirExists(temp.getFilename()));
    OFCHECK(!OFStandard::dirExists("does_not_exist"));
    OFCHECK(!OFStandard::dirExists(""));

#ifdef HAVE_WINDOWS_H
    OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE("read permission of directories cannot be removed on Windows");
#else
    // a directory without read permission also exists, and sub-directories can be created
    // (this check always succeeds for the superuser)
    const OFString dirName("unreadable_test_dir");
    const OFString subDirName = dirName + PATH_SEPARATOR + "sub_dir";
    OFCHECK(OFStandard::createDirectory(dirName, "").good());
    OFCHECK_EQUAL(chmod(dirName.c_str(), S_IWUSR | S_IXUSR), 0);
    OFCHECK(OFStandard::dirExists(dirName));
    OFCHECK(!OFStandard::fileExists(dirName));
    OFCHECK(OFStandard::createDirectory(subDirName, "").good());
    OFCHECK(OFStandard::dirExists(subDirName));
    OFCHECK(OFStandard::deleteDirectory(subDirName));
    OFCHECK(OFStandard::deleteDirectory(dirName));
#endif
}

OFTEST(ofstd_OFStandard_searchDirectoryRecursively)
{
    const OFString dirName("search_test_dir");
    const OFString subDirName = dirName + PATH_SEPARATOR + "sub_dir";
    const OFString filename = subDirName + PATH_SEPARATOR + "file.dcm";
    OFList<OFFilename> fileList;
    OFFile file;
    OFCHECK(OFStandard::createDirectory(subDirName, "").good());
    OFCHECK(file.fopen(filename, "wb"));
    file.fclose();

    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(dirName, fileList, "", ""), 1u);
    OFCHECK(!fileList.empty() && (OFFILENAME_TO_OFSTRING(fileList.front()) == filename));
    fileList.clear();
    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(dirName, fileList, "", "", OFFalse /*recurse*/), 0u);
    OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively("does_not_exist", fileList, "", ""), 0u);

#ifdef HAVE_WINDOWS_H
    OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE("read permission of directories cannot be removed on Windows");
#else
    // a directory that cannot be opened is added to the list (instead of the files in it)
    OFCHECK_EQUAL(chmod(subDirName.c_str(), S_IWUSR | S_IXUSR), 0);
    if (OFStandard::isReadable(subDirName))
        OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE("read permission is not required for the superuser");
    else
    {
        OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(dirName, fileList, "", ""), 1u);
        OFCHECK(!fileList.empty() && (OFFILENAME_TO_OFSTRING(fileList.front()) == subDirName));
        fileList.clear();
        OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(subDirName, fileList, "", ""), 1u);
        OFCHECK(!fileList.empty() && (OFFILENAME_TO_OFSTRING(fileList.front()) == subDirName));
        fileList.clear();
        OFCHECK_EQUAL(OFStandard::searchDirectoryRecursively(dirName, fileList, "", "", OFFalse /*recurse*/), 0u);
    }
#endif

    OFCHECK(OFStandard::deleteFile(filename));
    OFCHECK(OFStandard::deleteDirectory(subDirName));
    OFCHECK(OFStandard::deleteDirectory(dirName));
}

OFTEST(ofstd_OFStandard_getFileSize)
{
    const char data[] = "0123456789";
    const size_t dataLen = 10;
    OFTempFile temp;
    if (temp.getStatus().bad())
    {
        OFCHECK_FAIL("Could not create temporary file: " << temp.getStatus().text());
        return;
    }
    OFCHECK_EQUAL(OFStandard::getFileSize(temp.getFilename()), 0u);

    OFFile file;
    OFCHECK(file.fopen(temp.getFilename(), "wb"));
    OFCHECK_EQUAL(file.fwrite(data, 1, dataLen), dataLen);
    file.fclose();
    OFCHECK_EQUAL(OFStandard::getFileSize(temp.getFilename()), dataLen);

    // a file that does not exist and an empty filename are reported as 0 bytes
    OFCHECK_EQUAL(OFStandard::getFileSize("does_not_exist"), 0u);
    OFCHECK_EQUAL(OFStandard::getFileSize(""), 0u);
}

OFTEST(ofstd_OFStandard_appendFilenameExtension)
{
    OFFilename result;
    const char *nullPtr = NULL;

    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, "file", ".ext")), "file.ext");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, "", ".ext")), ".ext");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, "file", "")), "file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, "file", nullPtr)), "file");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, nullPtr, "")), "");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(OFStandard::appendFilenameExtension(result, nullPtr, nullPtr)), "");
}

OFTEST(ofstd_OFStandard_removeRootDirFromPathname)
{
    OFFilename result;
    const char *nullPtr = NULL;

    OFString testPath = "/root";
    testPath += PATH_SEPARATOR;
    testPath += "path";
    OFString resultPath;
    resultPath += PATH_SEPARATOR;
    resultPath += "path";

    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", testPath, OFTrue /*allowLeadingPathSeparator*/).good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), resultPath);
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", testPath, OFFalse /*allowLeadingPathSeparator*/).good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "path");

    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", "/no_root/path").bad());
    OFCHECK(result.isEmpty());
    // the prefix has to consist of complete directory names
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", "/rootdir/path").bad());
    OFCHECK(result.isEmpty());
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", "/root").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "");
    testPath = "root";
    testPath += PATH_SEPARATOR;
    OFCHECK(OFStandard::removeRootDirFromPathname(result, testPath, testPath + "path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "path");
    testPath = PATH_SEPARATOR;
    OFCHECK(OFStandard::removeRootDirFromPathname(result, testPath, testPath + "path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "", "/root/path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "/root/path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", "").bad());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "", "").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, nullPtr, "/path").good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(result), "/path");
    OFCHECK(OFStandard::removeRootDirFromPathname(result, "/root", nullPtr).bad());
    OFCHECK_EQUAL(result.getCharPointer(), nullPtr);
    OFCHECK(OFStandard::removeRootDirFromPathname(result, nullPtr, nullPtr).good());
}

OFTEST(ofstd_testPaths_sameObject)
{
    // the result may be stored in the same object as one of the input parameters
    OFString expected = "dirname";
    expected += PATH_SEPARATOR;
    expected += "filename";

    OFFilename name("filename");
    OFStandard::combineDirAndFilename(name, "dirname", name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFStandard::combineDirAndFilename(name, "dirname", PATH_SEPARATOR + expected);
    OFStandard::combineDirAndFilename(name, "other", name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), PATH_SEPARATOR + expected);
    name.set("dirname");
    OFStandard::combineDirAndFilename(name, name, "filename");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFStandard::combineDirAndFilename(name, "", name, OFTrue /*allowEmptyDirName*/);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFCHECK(OFStandard::removeRootDirFromPathname(name, "", name).good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFStandard::appendFilenameExtension(name, name, ".ext");
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected + ".ext");
    OFStandard::getFilenameFromPath(name, name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), "filename.ext");
    name.set(expected);
    OFStandard::getDirNameFromPath(name, name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), "dirname");
    OFStandard::normalizeDirName(name, name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), "dirname");

#if defined(WIDE_CHAR_FILE_IO_FUNCTIONS) && defined(_WIN32)
    name.set(L"filename");
    OFStandard::combineDirAndFilename(name, L"dirname", name);
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFCHECK(OFStandard::removeRootDirFromPathname(name, L"", name).good());
    OFCHECK_EQUAL(OFFILENAME_TO_OFSTRING(name), expected);
    OFCHECK(name.usesWideChars());
#else
    OFTEST_LOG_PARTIALLY_SKIPPED("wide character file I/O");
#endif
}

OFTEST(ofstd_OFStandard_sanitizeAETitle)
{
    // Pure-ASCII alphanumeric is preserved.
    OFString s = "MY_AE_42";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "MY_AE_42");

    // Dots, colons, dashes, '@' are part of the allow list.
    s = "AE.TITLE:1@host-1";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "AE.TITLE:1@host-1");

    // Path separators map to underscores.
    s = "../etc/passwd";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, ".._etc_passwd");

    // Backslash is replaced (Windows path separator).
    s = "..\\secret";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, ".._secret");

    // Shell metacharacters are replaced.
    s = "AE;rm -rf /";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "AE_rm -rf _");

    // Control characters (including NUL inside the string) are replaced.
    OFString withNul;
    withNul.append("AB", 2);
    withNul.append(1, '\0');
    withNul.append("CD", 2);
    OFStandard::sanitizeAETitle(withNul);
    OFCHECK_EQUAL(withNul, OFString("AB_CD"));

    // High-range bytes (>= 0x7F) are replaced.
    OFString withHigh;
    withHigh.append("AE", 2);
    withHigh.append(1, '\xff');
    OFStandard::sanitizeAETitle(withHigh);
    OFCHECK_EQUAL(withHigh, OFString("AE_"));

    // A surrounding quotation-mark pair is preserved (storescp behaviour).
    s = "\"../bad\"";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "\".._bad\"");

    // Empty string and length-1 string are handled without crashing.
    s = "";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "");
    s = "/";
    OFStandard::sanitizeAETitle(s);
    OFCHECK_EQUAL(s, "_");
}

OFTEST(ofstd_OFStandard_sanitizeFilename)
{
    // Alphanumerics and the allow-listed punctuation ('-', '.') are preserved.
    OFString s = "IMG-001.dcm";
    OFStandard::sanitizeFilename(s);
    OFCHECK_EQUAL(s, "IMG-001.dcm");

    // Path separators map to underscores.
    s = "../etc/passwd";
    OFStandard::sanitizeFilename(s);
    OFCHECK_EQUAL(s, ".._etc_passwd");

    // Backslash (Windows path separator) is replaced.
    s = "..\\secret";
    OFStandard::sanitizeFilename(s);
    OFCHECK_EQUAL(s, ".._secret");

    // Regression: an embedded NUL byte must be replaced like any other control
    // character. Previously the "c != 0" guard let it fall through to
    // sanitized_filename_charset[0 - 32], an out-of-bounds read 32 bytes before
    // the table. This is reachable over the network: a C-STORE whose
    // StudyInstanceUID contains an embedded NUL reaches sanitizeFilename intact
    // (DcmByteString preserves embedded NULs via length-based extraction).
    OFString withNul;
    withNul.append("1.2.3", 5);
    withNul.append(1, '\0');
    withNul.append("4", 1);
    OFStandard::sanitizeFilename(withNul);
    OFCHECK_EQUAL(withNul, OFString("1.2.3_4"));

    // High-range bytes (>= 0x7F) are replaced.
    OFString withHigh;
    withHigh.append("AB", 2);
    withHigh.append(1, '\xff');
    OFStandard::sanitizeFilename(withHigh);
    OFCHECK_EQUAL(withHigh, OFString("AB_"));

    // Empty string and length-1 string are handled without crashing.
    s = "";
    OFStandard::sanitizeFilename(s);
    OFCHECK_EQUAL(s, "");
    s = "/";
    OFStandard::sanitizeFilename(s);
    OFCHECK_EQUAL(s, "_");
}

/* check that OFStandard::stringToSint64(), stringToUint64() and stringToInteger() convert
 * valid numbers, respect the given range (or the range of the given type) and base, report
 * the end of the number and reject values that are out of range (including negative values
 * for the unsigned variants) */
OFTEST(ofstd_OFStandard_stringToNumber)
{
    Sint64 s = 42;
    Uint64 u = 42;
    const char *end = NULL;
    /* full 64-bit range */
    OFCHECK(OFStandard::stringToSint64("-9223372036854775808", s));
    OFCHECK_EQUAL(s, OFnumeric_limits<Sint64>::min());
    OFCHECK(OFStandard::stringToSint64("9223372036854775807", s));
    OFCHECK_EQUAL(s, OFnumeric_limits<Sint64>::max());
    OFCHECK(OFStandard::stringToUint64("18446744073709551615", u));
    OFCHECK_EQUAL(u, OFnumeric_limits<Uint64>::max());
    /* values that do not fit into 64 bits, the result variable is not modified */
    s = 42;
    u = 42;
    OFCHECK(!OFStandard::stringToSint64("-9223372036854775809", s));
    OFCHECK(!OFStandard::stringToSint64("9223372036854775808", s));
    OFCHECK(!OFStandard::stringToUint64("18446744073709551616", u));
    OFCHECK_EQUAL(s, 42);
    OFCHECK_EQUAL(u, 42);
    /* user-defined range */
    OFCHECK(OFStandard::stringToSint64("-32768", s, -32768, 32767));
    OFCHECK_EQUAL(s, -32768);
    OFCHECK(!OFStandard::stringToSint64("-32769", s, -32768, 32767));
    OFCHECK(!OFStandard::stringToSint64("32768", s, -32768, 32767));
    OFCHECK(OFStandard::stringToUint64("65535", u, 65535));
    OFCHECK_EQUAL(u, 65535);
    OFCHECK(!OFStandard::stringToUint64("65536", u, 65535));
    /* negative numbers are rejected for unsigned values, also if they would wrap around */
    OFCHECK(!OFStandard::stringToUint64("-1", u));
    OFCHECK(!OFStandard::stringToUint64("  -1", u));
    OFCHECK(!OFStandard::stringToUint64("-18446744073709551615", u));
    OFCHECK(OFStandard::stringToUint64("-0", u));
    OFCHECK_EQUAL(u, 0);
    /* leading whitespace, plus sign and trailing characters */
    OFCHECK(OFStandard::stringToSint64(" +12abc", s, -100, 100, 10, &end));
    OFCHECK_EQUAL(s, 12);
    OFCHECK_EQUAL(OFString(end), "abc");
    OFCHECK(OFStandard::stringToUint64(" +34 ", u, 100, 10, &end));
    OFCHECK_EQUAL(u, 34);
    OFCHECK_EQUAL(OFString(end), " ");
    /* hexadecimal numbers */
    OFCHECK(OFStandard::stringToUint64("ffff,0010", u, 0xffff, 16, &end));
    OFCHECK_EQUAL(u, 0xffff);
    OFCHECK_EQUAL(OFString(end), ",0010");
    OFCHECK(OFStandard::stringToUint64("0x7F", u, 0xff, 16));
    OFCHECK_EQUAL(u, 0x7f);
    OFCHECK(!OFStandard::stringToUint64("10000", u, 0xffff, 16));
    OFCHECK(OFStandard::stringToSint64("-ff", s, -255, 255, 16));
    OFCHECK_EQUAL(s, -255);
    /* no number at all, the end pointer is not modified */
    end = NULL;
    OFCHECK(!OFStandard::stringToSint64(NULL, s));
    OFCHECK(!OFStandard::stringToSint64("", s));
    OFCHECK(!OFStandard::stringToSint64("abc", s, -100, 100, 10, &end));
    OFCHECK(!OFStandard::stringToUint64(NULL, u));
    OFCHECK(!OFStandard::stringToUint64(" ", u));
    OFCHECK(!OFStandard::stringToUint64("-", u, 100, 10, &end));
    OFCHECK(end == NULL);
    /* range is derived from the given integer type */
    Sint8 s8 = 42;
    Uint8 u8 = 42;
    Sint16 s16 = 42;
    Uint16 u16 = 42;
    Sint32 s32 = 42;
    Uint32 u32 = 42;
    OFCHECK(OFStandard::stringToInteger("-128", s8));
    OFCHECK_EQUAL(s8, OFnumeric_limits<Sint8>::min());
    OFCHECK(OFStandard::stringToInteger("ff", u8, 16));
    OFCHECK_EQUAL(u8, OFnumeric_limits<Uint8>::max());
    OFCHECK(OFStandard::stringToInteger("-32768", s16));
    OFCHECK_EQUAL(s16, OFnumeric_limits<Sint16>::min());
    OFCHECK(OFStandard::stringToInteger("65535", u16));
    OFCHECK_EQUAL(u16, OFnumeric_limits<Uint16>::max());
    OFCHECK(OFStandard::stringToInteger("2147483647", s32));
    OFCHECK_EQUAL(s32, OFnumeric_limits<Sint32>::max());
    OFCHECK(OFStandard::stringToInteger("4294967295", u32));
    OFCHECK_EQUAL(u32, OFnumeric_limits<Uint32>::max());
    OFCHECK(OFStandard::stringToInteger("-9223372036854775808", s));
    OFCHECK_EQUAL(s, OFnumeric_limits<Sint64>::min());
    OFCHECK(OFStandard::stringToInteger("18446744073709551615", u));
    OFCHECK_EQUAL(u, OFnumeric_limits<Uint64>::max());
    OFCHECK(OFStandard::stringToInteger("ffff,0010", u16, 16, &end));
    OFCHECK_EQUAL(u16, 0xffff);
    OFCHECK_EQUAL(OFString(end), ",0010");
    /* values that do not fit into the type, the result variable is not modified */
    s8 = 42;
    u8 = 42;
    OFCHECK(!OFStandard::stringToInteger("128", s8));
    OFCHECK(!OFStandard::stringToInteger("-129", s8));
    OFCHECK(!OFStandard::stringToInteger("100", u8, 16));
    OFCHECK(!OFStandard::stringToInteger("-1", u8));
    OFCHECK_EQUAL(s8, 42);
    OFCHECK_EQUAL(u8, 42);
    OFCHECK(!OFStandard::stringToInteger("32768", s16));
    OFCHECK(!OFStandard::stringToInteger("65536", u16));
    OFCHECK(!OFStandard::stringToInteger("-2147483649", s32));
    OFCHECK(!OFStandard::stringToInteger("4294967296", u32));
    OFCHECK(!OFStandard::stringToInteger("9223372036854775808", s));
    OFCHECK(!OFStandard::stringToInteger("18446744073709551616", u));
}

OFTEST(ofstd_safeSubtractAddMult)
{
  // --------------- Subtraction ----------------

  unsigned int a = 1;
  unsigned int b = 2;
  // check whether underflow occurs (it should)
  OFCHECK(OFStandard::safeSubtract(a, b, a) == OFFalse);
  // check whether a has not been modified
  OFCHECK_EQUAL(a, 1);

  a = OFnumeric_limits<unsigned int>::max();
  b = OFnumeric_limits<unsigned int>::max()-1;
  // check whether no underflow occurred (it shouldn't)
  OFCHECK(OFStandard::safeSubtract(a, b, a) == OFTrue);
  // check whether the result a was computed as expected
  OFCHECK_EQUAL(a, 1);

  // --------------- Addition ----------------

  a = OFnumeric_limits<unsigned int>::max()-1;
  b = OFnumeric_limits<unsigned int>::max()-1;
  // check whether overflow occurred (it should)
  OFCHECK(OFStandard::safeAdd(a, b, a) == OFFalse);
  // check whether a has not been modified
  OFCHECK_EQUAL(a, OFnumeric_limits<unsigned int>::max()-1);

  b = 1; // a still equals max-1
  // check whether no overflow occurred (it shouldn't)
  OFCHECK(OFStandard::safeAdd(a, b, a) == OFTrue);
  // check whether the result a was computed as expected.
  // dividing and then multiplying by 2 is required since max may be an
  // odd number so that max/2 is rounded to the floor number.
  OFCHECK_EQUAL(a, OFnumeric_limits<unsigned int>::max());

  // --------------- Multiplication ----------------
  a = OFnumeric_limits<unsigned int>::max() / 2;
  // check whether overflow occurred (it should)
  OFCHECK( OFStandard::safeMult(a, OFstatic_cast(unsigned int, 3), a) == OFFalse);
  // check whether no overflow occurred (it shouldn't)
  OFCHECK_EQUAL(a, OFnumeric_limits<unsigned int>::max() / 2);

  b = 2; // a still equals max / 2
  OFCHECK( OFStandard::safeMult(a, b, a) == OFTrue);
  if ( (OFnumeric_limits<unsigned int>::max() %2 == 1) )
      OFCHECK_EQUAL(a+1, OFnumeric_limits<unsigned int>::max());
  else
      OFCHECK_EQUAL(a, OFnumeric_limits<unsigned int>::max());

  // --------------- Multiplication of types narrower than "int" ----------------
  // these are promoted to (signed) "int" before being multiplied, so the product
  // has to be checked in advance in order to avoid undefined behaviour

  Uint16 c = OFnumeric_limits<Uint16>::max();
  // check whether overflow occurred (it should): 65535 * 65535 exceeds "int"
  OFCHECK( OFStandard::safeMult(c, c, c) == OFFalse);
  // check whether c has not been modified
  OFCHECK_EQUAL(c, OFnumeric_limits<Uint16>::max());

  c = 256;
  // check whether overflow occurred (it should): 65536 does not fit into Uint16
  OFCHECK( OFStandard::safeMult(c, c, c) == OFFalse);
  OFCHECK_EQUAL(c, 256);

  c = 255;
  // check whether no overflow occurred (it shouldn't): 255 * 257 = 65535
  OFCHECK( OFStandard::safeMult(c, OFstatic_cast(Uint16, 257), c) == OFTrue);
  OFCHECK_EQUAL(c, OFnumeric_limits<Uint16>::max());

  Uint8 d = OFnumeric_limits<Uint8>::max();
  // check whether overflow occurred (it should): 255 * 255 does not fit into Uint8
  OFCHECK( OFStandard::safeMult(d, d, d) == OFFalse);
  OFCHECK_EQUAL(d, OFnumeric_limits<Uint8>::max());

  d = 15;
  // check whether no overflow occurred (it shouldn't): 15 * 17 = 255
  OFCHECK( OFStandard::safeMult(d, OFstatic_cast(Uint8, 17), d) == OFTrue);
  OFCHECK_EQUAL(d, OFnumeric_limits<Uint8>::max());
}

OFTEST(ofstd_snprintf)
{
  // This test tests whether OFStandard::snprintf() properly "cuts"
  // the formatted output string based on the given buffer size
  // and whether it returns the correct return value, i.e.
  // the number of characters that SHOULD have been written.
  // We only exercise this for a formatted integer and not
  // for all other possible types of arguments

  char buf[10]; // a buffer for 10 characters (including terminating NUL)
  const char *s = "987654321"; // a 10 character string (including terminating NUL)
  int i = 12345;
  int count = 0;
  OFString zero;
  OFString one = "1";
  OFString two = "12";
  OFString three = "123";
  OFString four = "1234";
  OFString five = "12345";

  // initialize buffer with a zero terminated string
  // that is definitely not what we expect
  memcpy(buf, s, 10);

  // snprintf() into the buffer, check result and return value
  count = OFStandard::snprintf(buf, 1, "%i", i);
  OFCHECK((count == 5) && (zero ==  buf));

  // repeat the same with increasing buffer size...
  memcpy(buf, s, 10);
  count = OFStandard::snprintf(buf, 2, "%i", i);
  OFCHECK((count == 5) && (one ==  buf));

  memcpy(buf, s, 10);
  count = OFStandard::snprintf(buf, 3, "%i", i);
  OFCHECK((count == 5) && (two ==  buf));

  memcpy(buf, s, 10);
  count = OFStandard::snprintf(buf, 4, "%i", i);
  OFCHECK((count == 5) && (three ==  buf));

  memcpy(buf, s, 10);
  count = OFStandard::snprintf(buf, 5, "%i", i);
  OFCHECK((count == 5) && (four ==  buf));

  // ...until finally the formatted string fits completely into the buffer.
  memcpy(buf, s, 10);
  count = OFStandard::snprintf(buf, 10, "%i", i);
  OFCHECK((count == 5) && (five ==  buf));
}

OFTEST(ofstd_gethostnamebyaddress)
{
  char buf[] = { 127, 0 , 0, 1 };
  OFString hostname = OFStandard::getHostnameByAddress(buf, 4, AF_INET);
  // most platforms will return "localhost", Cygwin will return the real hostname
  OFCHECK(hostname != "127.0.0.1");
}
