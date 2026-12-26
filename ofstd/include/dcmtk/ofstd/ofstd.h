/*
 *
 *  Copyright (C) 2000-2026, OFFIS e.V.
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
 *  Author:  Joerg Riesmeier, Marco Eichelberg
 *
 *  Purpose: Class for various helper functions
 *
 */


#ifndef OFSTD_H
#define OFSTD_H

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/oflist.h"     /* for class OFList */
#include "dcmtk/ofstd/ofstring.h"   /* for class OFString */
#include "dcmtk/ofstd/oftypes.h"    /* for OFBool */
#include "dcmtk/ofstd/oftraits.h"   /* for OFenable_if, ... */
#include "dcmtk/ofstd/ofcond.h"     /* for OFCondition */
#include "dcmtk/ofstd/oflimits.h"   /* for OFnumeric_limits<T>::max() */
#include "dcmtk/ofstd/oferror.h"

#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cstdarg>

BEGIN_EXTERN_C
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#include <sys/types.h>  /* for size_t */
#ifdef HAVE_SYS_PARAM_H
#include <sys/param.h>  /* for __FreeBSD_version macro on FreeBSD */
#endif
END_EXTERN_C

// include this file in doxygen documentation

/** @file ofstd.h
 *  @brief definitions for class OFStandard
 */

/* Check if we are using glibc in a version where readdir() is known to be
 * thread-safe and where readdir_r() is deprecated.
 * Android uses a different libc implementation but also guarantees that
 * readdir() is thread-safe and marks readdir_r() as deprecated.
 */
#if (defined(__GLIBC__) && (((__GLIBC__ == 2) && (__GLIBC_MINOR__ >= 24)) || (__GLIBC__ >= 3))) || defined(__ANDROID__) || (defined(__FreeBSD_version) && (__FreeBSD_version >= 1200000))
#define READDIR_IS_THREADSAFE
#endif

/*------------------------*
 *  forward declarations  *
 *------------------------*/

class OFFilename;
class OFSockAddr;

/*---------------------*
 *  class declaration  *
 *---------------------*/

/** A class for various helper functions.
 *  This class is used to comprise a number of "global" helper functions.
 */
class DCMTK_OFSTD_EXPORT OFStandard
{

 public:

    // --- type definitions ---

    /** Markup language mode
     */
    enum E_MarkupMode
    {
        /// HTML (Hyper Text Markup Language)
        MM_HTML,
        /// HTML 3.2 (Hyper Text Markup Language)
        MM_HTML32,
        /// XHTML (Extensible Hyper Text Markup Language)
        MM_XHTML,
        /// XML (Extensible Markup Language)
        MM_XML
    };

    class OFGroup;
    class OFPasswd;

    // --- string functions ---

    /** This function copies up to size - 1 characters from the NUL-
     *  terminated string src to dst, NUL-terminating the result. It is
     *  designed to be a safer, more consistent, and less error-prone
     *  replacement for strncpy(3). strlcpy takes the full size of the
     *  buffer (not just the length) and guarantees to NUL-terminate the
     *  result (as long as size is larger than 0). Note that you should
     *  include a byte for the NUL in size. Also note that strlcpy only
     *  operates on true C strings, i. e. src must be NUL-terminated.
     *  @param dst destination buffer of size siz, must not be NULL
     *  @param src source string, must not be NULL
     *  @param siz size of destination buffer
     *  @return the total length of the string the function tried to
     *    create, i.e. strlen(src).  While this may seem somewhat
     *    confusing it was done to make truncation detection simple.
     */
    static inline size_t strlcpy(char *dst, const char *src, size_t siz)
    {
#ifdef HAVE_STRLCPY
      return ::strlcpy(dst, src, siz);
#else
      return my_strlcpy(dst, src, siz);
#endif
    }

    /** This function appends the NUL-terminated string src to the end of
     *  dst. It will append at most size - strlen(dst) - 1 bytes, NUL-
     *  terminating the result. It is designed to be a safer, more
     *  consistent, and less error-prone replacement for strncat(3).
     *  strlcat takes the full size of the buffer (not just the length) and
     *  guarantees to NUL-terminate the result (as long as size is larger
     *  than 0). Note that you should include a byte for the NUL in size.
     *  Also note that strlcat only operates on true C strings, i. e. dst
     *  and src must be NUL-terminated.
     *  @param dst destination buffer of size siz, must not be NULL
     *  @param src source string, must not be NULL
     *  @param siz size of destination buffer
     *  @return the total length of the string the function tried to
     *    create, i.e. the initial length of dst plus the length of src.
     *    While this may seem somewhat confusing it was done to make
     *    truncation detection simple.
     */
    static inline size_t strlcat(char *dst, const char *src, size_t siz)
    {
#ifdef HAVE_STRLCAT
      return ::strlcat(dst, src, siz);
#else
      return my_strlcat(dst, src, siz);
#endif
    }

    /** Standard C99 formatted string output function.
     *  This is an implementation of the snprintf(3) function as defined in the
     *  C99 standard. Like all functions of the  printf() family, it produces
     *  output according to a format string. Output is written to the character
     *  array passed as parameter str. The function never writes more than size
     *  bytes and guarantees that the result will be NUL terminated, although
     *  it may be truncated if the buffer provided is too small.
     *  @param str string buffer to write to
     *  @param size size of string buffer, in bytes
     *  @param format printf() format string
     *  @param ... parameters to be formatted
     *  @return number of characters that have been written (if the buffer is
     *    large enough) or the number of characters that would have been
     *    written (if the buffer is too small), in both cases not including
     *    the final NUL character.
     */
    static int snprintf(char *str, size_t size, const char *format, ...);

    /** Standard C99 formatted string output function.
     *  This is an implementation of the snprintf(3) function as defined in the
     *  C99 standard. Like all functions of the  printf() family, it produces
     *  output according to a format string. Output is written to the character
     *  array passed as parameter str. The function never writes more than size
     *  bytes and guarantees that the result will be NUL terminated, although
     *  it may be truncated if the buffer provided is too small.
     *  @param str string buffer to write to
     *  @param size size of string buffer, in bytes
     *  @param format printf() format string
     *  @param ap parameters to be formatted
     *  @return number of characters that have been written (if the buffer is
     *    large enough) or the number of characters that would have been
     *    written (if the buffer is too small), in both cases not including
     *    the final NUL character.
     */
    static int vsnprintf(char *str, size_t size, const char *format, va_list ap);

    /** convert a given error code to a string. This function wraps the various
     *  approaches found on different systems. Internally, the standard function
     *  strerror() or strerror_r() is used.
     *  @param errnum error code to be converted
     *  @param buf buffer which is used to store the result string (if supported)
     *  @param buflen size if the buffer in bytes
     *  @return pointer to string describing the error code. Please note that depending
     *     on the implementation of the function used, the result may or may not be a
     *     pointer to buf. The return value can also be NULL if the buffer is invalid.
     */
    static const char *strerror(const int errnum,
                                char *buf,
                                const size_t buflen);

    /** returns the upper-case version of a given string
     *  @param result string variable in which the result is stored
     *  @param value string value to be converted to upper case
     *  @return reference to the resulting string (same as 'result')
     */
    static OFString &toUpper(OFString &result,
                             const OFString &value);

    /** returns the upper-case version of a given string.
     *  NB: This function changes the parameter 'value'.
     *  @param value string value to be converted to upper case
     *  @return reference to the resulting string (same as 'value')
     */
    static OFString &toUpper(OFString &value);

    /** returns the lower-case version of a given string
     *  @param result string variable in which the result is stored
     *  @param value string value to be converted to lower case
     *  @return reference to the resulting string (same as 'result')
     */
    static OFString &toLower(OFString &result,
                             const OFString &value);

    /** returns the lower-case version of a given string.
     *  NB: This function changes the parameter 'value'.
     *  @param value string value to be converted to lower case
     *  @return reference to the resulting string (same as 'value')
     */
    static OFString &toLower(OFString &value);

    // --- file system functions ---

    /** check whether the given path exists.
     *  This function does not distinguish files from directories (use 'fileExists()'
     *  or 'directoryExists()' if required).
     *  @param pathName name of the path to be checked. This path name may contain
     *    wide characters if support enabled. Since there are various constructors
     *    for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @return OFTrue if path exists, OFFalse otherwise
     */
    static OFBool pathExists(const OFFilename &pathName);

    /** check whether the given file exists.
     *  This function also checks that the specified path points to file and not to
     *  a directory (or the like).
     *  @param fileName name of the file to be checked. This filename may contain wide
     *    characters if support enabled. Since there are various constructors for the
     *    OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @return OFTrue if file exists, OFFalse otherwise
     */
    static OFBool fileExists(const OFFilename &fileName);

    /** check whether the given directory exists.
     *  This function also checks that the specified path points to directory and
     *  not to a file (or the like).
     *  @param dirName name of the directory to be checked. This directory name may
     *    contain wide characters if support enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *"
     *    can also be passed directly to this parameter.
     *  @return OFTrue if directory exists, OFFalse otherwise
     */
    static OFBool dirExists(const OFFilename &dirName);

    /** check whether the given path is readable.
     *  This function works for both files and directories.
     *  @param pathName name of the path to be checked. This path name may contain
     *    wide characters if support enabled. Since there are various constructors
     *    for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @return OFTrue if path is readable, OFFalse otherwise
     */
    static OFBool isReadable(const OFFilename &pathName);

    /** check whether the given path is writeable.
     *  This function works for both files and directories.
     *  @param pathName name of the path to be checked. This path name may contain
     *    wide characters if support enabled. Since there are various constructors
     *    for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @return OFTrue if path is writeable, OFFalse otherwise
     */
    static OFBool isWriteable(const OFFilename &pathName);

    /** get directory name component from given path name.
     *  Extracts the substring before the last path separator. If there is no path
     *  separator in the given path name, the value of 'pathName' is returned by
     *  default; if 'assumeDirName' is OFFalse, an empty string is returned.
     *  NB: This function neither checks whether the given 'pathName' exists nor
     *      whether the resulting name points to a valid or existing directory.
     *  @note This method is provided for reasons of backward compatibility. Internally,
     *    the following method (OFFilename version) is used.
     *  @param result string variable in which the resulting directory name is stored
     *  @param pathName path name from which the directory name should be extracted
     *  @param assumeDirName assume that there always is a directory name in 'pathName'
     *  @return reference to the resulting directory name (same as 'result')
     */
    static OFString &getDirNameFromPath(OFString &result,
                                        const OFString &pathName,
                                        const OFBool assumeDirName = OFTrue);

    /** get directory name component from given path name.
     *  Extracts the substring before the last path separator. If there is no path
     *  separator in the given path name, the value of 'pathName' is returned by
     *  default; if 'assumeDirName' is OFFalse, an empty string is returned.
     *  NB: This function neither checks whether the given 'pathName' exists nor
     *      whether the resulting name points to a valid or existing directory.
     *  @param result string variable in which the resulting directory name is stored.
     *    This name may contain wide characters if support is enabled and 'pathName'
     *    contains wide characters. In any case, the resulting string is also available
     *    with UTF-8 encoding (8-bit).
     *  @param pathName path name from which the directory name should be extracted.
     *    This name may contain wide characters if support is enabled. Since there are
     *    various constructors for the OFFilename class, a "char *", "OFString" or
     *    "wchar_t *" can also be passed directly to this parameter.
     *  @param assumeDirName assume that there always is a directory name in 'pathName'
     *  @return reference to the resulting directory name (same as 'result')
     */
    static OFFilename &getDirNameFromPath(OFFilename &result,
                                          const OFFilename &pathName,
                                          const OFBool assumeDirName = OFTrue);

    /** get file name component from given path name.
     *  Extracts the substring after the last path separator. If there is no path
     *  separator in the given path name, the value of 'pathName' is returned by
     *  default; if 'assumeFilename' is OFFalse, an empty string is returned.
     *  NB: This function neither checks whether the given 'pathName' exists nor
     *      whether the resulting name points to a valid or existing file.
     *  @note This method is provided for reasons of backward compatibility.
     *    Internally, the following method (OFFilename version) is used.
     *  @param result string variable in which the resulting file name is stored
     *  @param pathName path name from which the file name should be extracted
     *  @param assumeFilename assume that there always is a file name in 'pathName'
     *  @return reference to the resulting file name (same as 'result')
     */
    static OFString &getFilenameFromPath(OFString &result,
                                         const OFString &pathName,
                                         const OFBool assumeFilename = OFTrue);

    /** get file name component from given path name.
     *  Extracts the substring after the last path separator. If there is no path
     *  separator in the given path name, the value of 'pathName' is returned by
     *  default; if 'assumeFilename' is OFFalse, an empty string is returned.
     *  NB: This function neither checks whether the given 'pathName' exists nor
     *      whether the resulting name points to a valid or existing file.
     *  @param result string variable in which the resulting file name is stored.
     *    This name may contain wide characters if support is enabled and 'pathName'
     *    contains wide characters. In any case, the resulting string is also available
     *    with UTF-8 encoding (8-bit).
     *  @param pathName path name from which the file name should be extracted.
     *    This name may contain wide characters if support is enabled. Since there
     *    are various constructors for the OFFilename class, a "char *", "OFString"
     *    or "wchar_t *" can also be passed directly to this parameter.
     *  @param assumeFilename assume that there always is a file name in 'pathName'
     *  @return reference to the resulting file name (same as 'result')
     */
    static OFFilename &getFilenameFromPath(OFFilename &result,
                                           const OFFilename &pathName,
                                           const OFBool assumeFilename = OFTrue);

    /** normalize the given directory name.
     *  Removes trailing path separators from the directory name. If the resulting
     *  directory name is an empty string and the flag 'allowEmptyDirName' is OFFalse
     *  the directory name is set to "." (current directory). If the resulting directory
     *  name is "." and the flag 'allowEmptyDirName' is OFTrue the directory name is set
     *  to an empty string.
     *  @note This method is provided for reasons of backward compatibility. Internally,
     *    the following method (OFFilename version) is used.
     *  @param result string variable in which the resulting directory name is stored
     *  @param dirName directory name to be normalized
     *  @param allowEmptyDirName flag indicating whether an empty directory name is allowed
     *  @return reference to the resulting directory name (same as 'result')
     */
    static OFString &normalizeDirName(OFString &result,
                                      const OFString &dirName,
                                      const OFBool allowEmptyDirName = OFFalse);

    /** normalize the given directory name.
     *  Removes trailing path separators from the directory name. If the resulting
     *  directory name is an empty string and the flag 'allowEmptyDirName' is OFFalse
     *  the directory name is set to "." (current directory). If the resulting directory
     *  name is "." and the flag 'allowEmptyDirName' is OFTrue the directory name is set
     *  to an empty string.
     *  @param result string variable in which the resulting directory name is stored.
     *    This name may contain wide characters if support is enabled and 'dirName'
     *    contains wide characters. In any case, the resulting string is also available
     *    with UTF-8 encoding (8-bit).
     *  @param dirName directory name to be normalized. This name may contain wide
     *    characters if support is enabled. Since there are various constructors for the
     *    OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @param allowEmptyDirName flag indicating whether an empty directory name is allowed
     *  @return reference to the resulting directory name (same as 'result')
     */
    static OFFilename &normalizeDirName(OFFilename &result,
                                        const OFFilename &dirName,
                                        const OFBool allowEmptyDirName = OFFalse);

    /** combine the given directory and file name.
     *  Normalizes the directory name and appends the file name (with a path separator)
     *  if not empty. If both 'dirName' and 'fileName' are empty strings and the flag
     *  'allowEmptyDirName' is OFFalse the resulting path name is set to "." (current
     *  directory). If 'dirName' is "." and the flag 'allowEmptyDirName' is OFTrue an
     *  empty directory name is used.
     *  NB: This function neither checks whether the given 'dirName' exists nor whether
     *      the resulting path name points to a valid or existing file name. Furthermore,
     *      the value of 'dirName' is ignored if 'fileName' starts with a path separator.
     *  @note This method is provided for reasons of backward compatibility. Internally,
     *    the following method (OFFilename version) is used.
     *  @param result string variable in which the resulting path name is stored
     *  @param dirName directory name to be combined with the file name
     *  @param fileName file name to be combined with the directory name
     *  @param allowEmptyDirName flag indicating whether an empty directory name is allowed
     *  @return reference to the resulting path name (same as 'result')
     */
    static OFString &combineDirAndFilename(OFString &result,
                                           const OFString &dirName,
                                           const OFString &fileName,
                                           const OFBool allowEmptyDirName = OFFalse);

    /** combine the given directory and file name.
     *  Normalizes the directory name and appends the file name (with a path separator)
     *  if not empty. If both 'dirName' and 'fileName' are empty strings and the flag
     *  'allowEmptyDirName' is OFFalse the resulting path name is set to "." (current
     *  directory). If 'dirName' is "." and the flag 'allowEmptyDirName' is OFTrue an
     *  empty directory name is used.
     *  NB: This function neither checks whether the given 'dirName' exists nor whether
     *      the resulting path name points to a valid or existing file name. Furthermore,
     *      the value of 'dirName' is ignored if 'fileName' starts with a path separator.
     *  @param result string variable in which the resulting path name is stored. This
     *    name may contain wide characters if support is enabled and 'dirName' or
     *    'fileName' contains wide characters. In any case, the resulting string is also
     *    available with UTF-8 encoding (8-bit).
     *  @param dirName directory name to be combined with the file name. This name may
     *    contain wide characters if support is enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *" can
     *    also be passed directly to this parameter.
     *  @param fileName file name to be combined with the directory name. This name may
     *    also contain wide characters. If only one of the two names contains wide
     *    characters, the other one is converted (from UTF-8).
     *  @param allowEmptyDirName flag indicating whether an empty directory name is allowed
     *  @return reference to the resulting path name (same as 'result')
     */
    static OFFilename &combineDirAndFilename(OFFilename &result,
                                             const OFFilename &dirName,
                                             const OFFilename &fileName,
                                             const OFBool allowEmptyDirName = OFFalse);

    /** remove root directory prefix from given path name.
     *  In case 'pathName' starts with 'rootDir', the common prefix is removed.
     *  Otherwise, an empty string is returned (or a cleared OFFilename in case of error).
     *  The prefix has to consist of complete directory names, i.e. "/root" is not
     *  regarded as a prefix of "/rootdir/file".
     *  @param result string variable in which the resulting path name is stored.
     *    This name may contain wide characters if support is enabled and 'rootDir' or
     *    'pathName' contains wide characters. In any case, the resulting string is
     *    also available with UTF-8 encoding (8-bit).
     *  @param rootDir name of the root directory to be removed. This name may contain
     *    wide characters if support is enabled. Since there are various constructors for
     *    the OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @param pathName path name from which the root directory (prefix) is removed.
     *    This name may also contain wide characters. If only one of the two names
     *    contains wide characters, the other one is converted (from UTF-8).
     *  @param allowLeadingPathSeparator flag indicating whether a leading path separator
     *    is allowed for the resulting path name (automatically removed otherwise)
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    static OFCondition removeRootDirFromPathname(OFFilename &result,
                                                 const OFFilename &rootDir,
                                                 const OFFilename &pathName,
                                                 const OFBool allowLeadingPathSeparator = OFTrue);

    /** append a filename extension to the given filename
     *  @param result string variable in which the resulting filename is stored.
     *    This name may contain wide characters if support is enabled and 'fileName' or
     *    'fileExtension' contains wide characters. In any case, the resulting string is
     *    also available with UTF-8 encoding (8-bit).
     *  @param fileName filename to which the extension should be appended. This name
     *    may contain wide characters if support is enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *"
     *    can also be passed directly to this parameter.
     *  @param fileExtension filename extension to be appended (e.g. ".bak"). This
     *    name may also contain wide characters. If only one of the two names contains
     *    wide characters, the other one is converted (from UTF-8).
     *  @return reference to the resulting path name (same as 'result')
     */
    static OFFilename &appendFilenameExtension(OFFilename &result,
                                               const OFFilename &fileName,
                                               const OFFilename &fileExtension);

    /** scan a given directory (recursively) and add all filenames found to a list.
     *  If a directory exists but cannot be opened on a Unix system (e.g. because of missing
     *  read permission), its name is added to the list, so that this is noticed when trying
     *  to read the "file".
     *  @note This method is provided for reasons of backward compatibility. Internally,
     *    the following method (OFFilename version) is used.
     *  @param directory name of the directory to be scanned
     *  @param fileList list to which the filenames are added. Please note that the list
     *    is not not cleared automatically before new entries are added.
     *  @param pattern optional wildcard pattern used to match the filenames against.
     *    By default all files match. In order to work under Unix the system function
     *    fnmatch() is required.
     *  @param dirPrefix optional prefix added to the directory name.
     *    This prefix will, however, not be part of the filenames added to the list.
     *  @param recurse flag indicating whether to search recursively (default) or not
     *  @return number of new files added to the list
     */
    static size_t searchDirectoryRecursively(const OFString &directory,
                                             OFList<OFString> &fileList,
                                             const OFString &pattern = "",
                                             const OFString &dirPrefix = "",
                                             const OFBool recurse = OFTrue);

    /** scan a given directory (recursively) and add all filenames found to a list.
     *  If a directory exists but cannot be opened on a Unix system (e.g. because of missing
     *  read permission), its name is added to the list, so that this is noticed when trying
     *  to read the "file".
     *  @param directory name of the directory to be scanned. This name may contain
     *    wide characters if support is enabled. Since there are various constructors
     *    for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also be
     *    passed directly to this parameter.
     *  @param fileList list to which the filenames are added. These names may contain
     *    wide characters if support is enabled and 'directory', 'pattern' or 'dirPrefix'
     *    contains wide characters. In any case, the resulting string is also available with
     *    UTF-8 encoding (8-bit). Please note that the list is not cleared automatically
     *    before new entries are added.
     *  @param pattern wildcard pattern used to match the filenames against. This pattern
     *    may also contain wide characters. If only some of the names passed to this method
     *    contain wide characters, the other ones are converted (from UTF-8).
     *    An empty pattern matches all files. In order to work under Unix the system
     *    function fnmatch() is required.
     *  @param dirPrefix prefix added to the directory name. This name may also contain
     *    wide characters (see 'pattern').
     *    This prefix will, however, not be part of the filenames added to the list.
     *  @param recurse flag indicating whether to search recursively (default) or not
     *  @return number of new files added to the list
     */
    static size_t searchDirectoryRecursively(const OFFilename &directory,
                                             OFList<OFFilename> &fileList,
                                             const OFFilename &pattern,
                                             const OFFilename &dirPrefix,
                                             const OFBool recurse = OFTrue);

    /** create a directory (including sub-directories) if it does not yet exist.  In other
     *  words, this function creates directories recursively, i.e. with all sub-components.
     *  @param dirName name of the directory to be created. This name may contain wide
     *    characters if support is enabled. Since there are various constructors for the
     *    OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @param rootDir optional name of a root directory (prefix of 'dirName') that already
     *    exists and that can, therefore, be skipped during the creation of sub-directories.
     *    This name may also contain wide characters. If only one of the two names
     *    contains wide characters, the other one is converted (from UTF-8).
     *  @return status, EC_Normal if successful (directory created or already exists), an
     *    error code otherwise
     */
    static OFCondition createDirectory(const OFFilename &dirName,
                                       const OFFilename &rootDir);

    /** delete given directory from filesystem. This is only possible if the directory is
     *  empty, i.e. neither files nor sub-directories are deleted automatically.
     *  @param dirName name of the directory to delete. This name may contain wide
     *    characters if support is enabled. Since there are various constructors for the
     *    OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @return OFTrue if deleting the directory was successful, OFFalse otherwise. On most
     *    systems, the 'errno' variable is also set to a system-specific error code in case
     *    of failure.
     */
    static OFBool deleteDirectory(const OFFilename &dirName);

    /** copy an existing file to a new file
     *  @param sourceFilename name of the existing file (including directory) to be copied.
     *    This filename may contain wide characters if support enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @param destFilename name of the new file (including directory) to be created as a copy.
     *    This filename may contain wide characters if support enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @return OFTrue if copying the file was successful, OFFalse otherwise. On most systems,
     *    the 'errno' variable is also set to a system-specific error code in case of failure.
     */
    static OFBool copyFile(const OFFilename &sourceFilename,
                           const OFFilename &destFilename);

    /** delete given file from filesystem
     *  @param filename name of the file (including directory) to delete. This filename may
     *    contain wide characters if support enabled. Since there are various constructors
     *    for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @return OFTrue if deleting the file was successful, OFFalse otherwise. On most systems,
     *    the 'errno' variable is also set to a system-specific error code in case of failure.
     */
    static OFBool deleteFile(const OFFilename &filename);

    /** change name of a given file
     *  @param oldFilename current name of the file (including directory) to be renamed.
     *    This filename may contain wide characters if support enabled. Since there are various
     *    constructors for the OFFilename class, a "char *", "OFString" or "wchar_t *" can also
     *    be passed directly to this parameter.
     *  @param newFilename new name of the file (including directory), i.e. after renaming.
     *    This filename may also contain wide characters. If only one of the two filenames
     *    contains wide characters, the other one is converted (from UTF-8).
     *  @return OFTrue if changing the name was successful, OFFalse otherwise. On most systems,
     *    the 'errno' variable is also set to a system-specific error code in case of failure.
     */
    static OFBool renameFile(const OFFilename &oldFilename,
                             const OFFilename &newFilename);

    /** determine size of given file (in bytes)
     *  @param filename name of the file to be checked. This filename may contain wide
     *    characters if support enabled. Since there are various constructors for the
     *    OFFilename class, a "char *", "OFString" or "wchar_t *" can also be passed
     *    directly to this parameter.
     *  @return size of the file in bytes (0 in case of error). If the size cannot be
     *    represented as a size_t value, e.g. a size of 4 GiB or more on a system where
     *    size_t is only 32 bits wide, the maximum value of size_t is returned.
     */
    static size_t getFileSize(const OFFilename &filename);

    // --- other functions ---

    /** check whether conversion to a HTML/XML mnenonic string is required.
     *  This check can be performed before convertToMarkupStream() or convertToMarkupString()
     *  is called in order to speed up the process in case the conversion is not required.
     ** @param sourceString source string to be checked.  May contain one or more NULL bytes.
     *  @param convertNonASCII convert non-ASCII characters (< #32 and >= #127) to numeric
     *    value (@&@#nnn;) if OFTrue
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return OFTrue if markup conversion is required, OFFalse otherwise
     */
    static OFBool checkForMarkupConversion(const OFString &sourceString,
                                           const OFBool convertNonASCII = OFFalse,
                                           const size_t maxLength = 0);

    /** convert character string to a HTML/XHTML/XML mnenonic stream.
     *  Characters with special meaning for HTML/XHTML/XML (e.g. '<' and '&') are replaced by the
     *  corresponding mnenonics (e.g. "&lt;" and "&amp;").  If flag 'convertNonASCII' is OFTrue,
     *  all characters < #32 and >= #127 are also converted (useful if only HTML 3.2 is supported
     *  which does not allow to specify the character set).  In HTML 3.2 mode, the quotation mark
     *  (\") is converted to "&#34;" instead of "&quot;" because the latter entity is not defined.
     *  In HTML mode, the apostrophe sign (') is converted to "&#39;" instead of "&apos;" for the
     *  same reason.
     *  @note This method might create invalid character entity references, such as "&#27;" for ESC,
     *    if contained in the 'sourceString'.  An XML document with such character entities cannot
     *    be parsed by most XML parsers.  However, removing them from the output stream would also
     *    be no option.
     ** @param out stream used for the HTML/XHTML/XML mnenonic output
     *  @param sourceString source string to be converted.  May contain one or more NULL bytes.
     *  @param convertNonASCII convert non-ASCII characters (< # 32 and >= #127) to numeric value
     *    (@&@#nnn;) if OFTrue.  This might lead to invalid XML character entity references.
     *  @param markupMode convert to HTML, HTML 3.2, XHTML or XML markup.
     *    LF and CR are encoded as "&#10;" and "&#13;" in XML mode, the flag 'newlineAllowed'
     *    has no meaning in this case.
     *  @param newlineAllowed optional flag indicating whether newlines are allowed or not.
     *    If they are allowed, the text "<br>" (HTML) or "<br />" (XHTML) is used, "&para;"
     *    otherwise.  The following combinations are accepted: LF, CR, LF CR, CF LF.
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return status, always returns EC_Normal
     */
    static OFCondition convertToMarkupStream(STD_NAMESPACE ostream &out,
                                             const OFString &sourceString,
                                             const OFBool convertNonASCII = OFFalse,
                                             const E_MarkupMode markupMode = MM_XML,
                                             const OFBool newlineAllowed = OFFalse,
                                             const size_t maxLength = 0);

    /** convert character string to a HTML/XHTML/XML mnenonic string.
     *  Characters with special meaning for HTML/XHTML/XML (e.g. '<' and '&') are replaced by the
     *  corresponding mnenonics (e.g. "&lt;" and "&amp;").  If flag 'convertNonASCII' is OFTrue,
     *  all characters < #32 and >= #127 are also converted (useful if only HTML 3.2 is supported
     *  which does not allow to specify the character set).  In HTML 3.2 mode, the quotation mark
     *  (\") is converted to "&#34;" instead of "&quot;" because the latter entity is not defined.
     *  In HTML mode, the apostrophe sign (') is converted to "&#39;" instead of "&apos;" for the
     *  same reason.
     *  @note This method might create invalid character entity references, such as "&#27;" for ESC,
     *    if contained in the 'sourceString'.  An XML document with such character entities cannot
     *    be parsed by most XML parsers.  However, removing them from the 'markupString' would also
     *    be no option.
     ** @param sourceString source string to be converted.  May also contain one or more NULL bytes.
     *  @param markupString reference to character string where the result should be stored
     *  @param convertNonASCII convert non-ASCII characters (< # 32 and >= #127) to numeric value
     *    (@&@#nnn;) if OFTrue.  This might lead to invalid XML character entity references.
     *  @param markupMode convert to HTML, HTML 3.2, XHTML or XML markup string.
     *    LF and CR are encoded as "&#10;" and "&#13;" in XML mode, the flag 'newlineAllowed'
     *    has no meaning in this case.
     *  @param newlineAllowed optional flag indicating whether newlines are allowed or not.
     *    If they are allowed, the text "<br>" (HTML) or "<br />" (XHTML) is used, "&para;"
     *    otherwise.  The following combinations are accepted: LF, CR, LF CR, CF LF.
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return reference to resulting 'markupString' (might be empty if 'sourceString' was empty)
     */
    static const OFString &convertToMarkupString(const OFString &sourceString,
                                                 OFString &markupString,
                                                 const OFBool convertNonASCII = OFFalse,
                                                 const E_MarkupMode markupMode = MM_XML,
                                                 const OFBool newlineAllowed = OFFalse,
                                                 const size_t maxLength = 0);

    /** check whether conversion to an octal format is required.
     *  This check can be performed before convertToOctalStream() or convertToOctalString()
     *  is called in order to speed up the process in case the conversion is not required.
     ** @param sourceString source string to be checked.  May contain one or more NULL bytes.
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return OFTrue if markup conversion is required, OFFalse otherwise
     */
    static OFBool checkForOctalConversion(const OFString &sourceString,
                                          const size_t maxLength = 0);

    /** convert character string to an octal format stream.
     *  All non-ASCII and control characters (code < #32 and >= #127) are converted to their
     *  octal representation, i.e. to '\\ooo' where 'ooo' are the three octal digits of the
     *  character.  All other characters are output as is.  See section 6.1.2.3 in DICOM PS 3.5.
     ** @param out stream used for the output
     *  @param sourceString source string to be converted.  May contain one or more NULL bytes.
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return status, always returns EC_Normal
     */
    static OFCondition convertToOctalStream(STD_NAMESPACE ostream &out,
                                            const OFString &sourceString,
                                            const size_t maxLength = 0);

    /** convert character string to an octal format string.
     *  All non-ASCII and control characters (code < #32 and >= #127) are converted to their
     *  octal representation, i.e. to '\\ooo' where 'ooo' are the three octal digits of the
     *  character.  All other characters are output as is.  See section 6.1.2.3 in DICOM PS 3.5.
     ** @param sourceString source string to be converted.  May contain one or more NULL bytes.
     *  @param octalString reference to character string where the result should be stored
     *  @param maxLength maximum number of characters from the source string to be converted.
     *    A value of 0 means all characters.
     ** @return reference to resulting 'octalString' (might be empty if 'sourceString' was empty)
     */
    static const OFString &convertToOctalString(const OFString &sourceString,
                                                OFString &octalString,
                                                const size_t maxLength = 0);

    /** encode binary data according to "Base64" as described in RFC 2045 (MIME).
     *  Basic algorithm: groups of 3 bytes from the binary input are coded as groups of 4 bytes in
     *  the textual output.  The input data is 'padded' with zeros to create a length that is an
     *  even multiple of 3.  A special character ('=') is used to denote padding so that the output
     *  can be decoded back to its exact size.
     *  If the input data is NULL an error code (EC_IllegalParameter) is returned.
     ** @param out output stream used for the Base64 encoded data
     *  @param data buffer with binary data to be encoded
     *  @param length length of the input data buffer (in bytes)
     *  @param width maximum number of characters per line in the output stream
     *    (default: 0 = no line breaks, typical for MIME = 72)
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    static OFCondition encodeBase64(STD_NAMESPACE ostream &out,
                                    const unsigned char *data,
                                    const size_t length,
                                    const size_t width = 0);

    /** encode binary data according to "Base64" as described in RFC 2045 (MIME).
     *  Basic algorithm: groups of 3 bytes from the binary input are coded as groups of 4 bytes in
     *  the textual output.  The input data is 'padded' with zeros to create a length that is an
     *  even multiple of 3.  A special character ('=') is used to denote padding so that the output
     *  can be decoded back to its exact size.
     *  If the input data is NULL an empty string is returned.
     ** @param data buffer with binary data to be encoded
     *  @param length length of the input data buffer (in bytes)
     *  @param result reference to resulting string variable (Base64 encoded)
     *  @param width maximum number of characters per line in the output string
     *    (default: 0 = no line breaks, typical for MIME = 72)
     ** @return reference to the resulting string
     */
    static const OFString &encodeBase64(const unsigned char *data,
                                        const size_t length,
                                        OFString &result,
                                        const size_t width = 0);

    /** decode "Base64" encoded string.
     *  Any character that does not belong to the Base64 alphabet (0..9, A..Z, a..z, + and /) is
     *  ignored when decoding the input string.  This is especially true for line breaks which are
     *  usually contained in MIME (RFC 2045) encoded streams (see above).  The first occurrence of
     *  a '=' character is taken as evidence that the end of the data has been reached.
     *  NB: The memory buffer in which the binary output is stored is allocated inside this function
     *      and has to to be freed (using "delete[]") by the caller!  Do not pass a pointer to an
     *      already allocated buffer to this function, the caller does not know the exact size anyway.
     ** @param data Base64 encoded input data (possibly padded with '=' at the end)
     *  @param result receives pointer to resulting buffer with binary data. Set to NULL if an error
     *    occurred or the input data is empty.
     ** @return length of the resulting binary data (0 if an error occurred, in this case the buffer
     *    is deleted internally)
     */
    static size_t decodeBase64(const OFString &data,
                               unsigned char *&result);

    /** converts a signed integer number from its ASCII representation to a
     *  64-bit integer and checks that it lies within the given range.  Unlike
     *  sscanf(), this function never lets a value that is too large or too
     *  small wrap around silently.  Leading whitespace and any characters
     *  following the number are ignored.
     *  @param str character string to be converted (might be NULL)
     *  @param val variable in which the result is stored (unchanged in case
     *    of error)
     *  @param minVal minimum value permitted
     *  @param maxVal maximum value permitted
     *  @param base numerical base of the number, e.g. 10 for decimal or 16
     *    for hexadecimal numbers (the latter with an optional "0x" prefix)
     *  @param endPtr if not NULL, receives a pointer to the first character
     *    following the number (unchanged in case of error)
     *  @return OFTrue if successful, OFFalse if the string does not start
     *    with a number or if the number is out of range
     */
    static OFBool stringToSint64(const char *str,
                                 Sint64 &val,
                                 const Sint64 minVal = OFnumeric_limits<Sint64>::min(),
                                 const Sint64 maxVal = OFnumeric_limits<Sint64>::max(),
                                 const int base = 10,
                                 const char **endPtr = NULL);

    /** converts an unsigned integer number from its ASCII representation to
     *  a 64-bit integer and checks that it does not exceed the given maximum.
     *  Unlike sscanf(), this function never lets a value that is too large
     *  wrap around silently, and it rejects negative numbers.  Leading
     *  whitespace and any characters following the number are ignored.
     *  @param str character string to be converted (might be NULL)
     *  @param val variable in which the result is stored (unchanged in case
     *    of error)
     *  @param maxVal maximum value permitted
     *  @param base numerical base of the number, e.g. 10 for decimal or 16
     *    for hexadecimal numbers (the latter with an optional "0x" prefix)
     *  @param endPtr if not NULL, receives a pointer to the first character
     *    following the number (unchanged in case of error)
     *  @return OFTrue if successful, OFFalse if the string does not start
     *    with a number or if the number is out of range
     */
    static OFBool stringToUint64(const char *str,
                                 Uint64 &val,
                                 const Uint64 maxVal = OFnumeric_limits<Uint64>::max(),
                                 const int base = 10,
                                 const char **endPtr = NULL);

#ifdef DOXYGEN
    /** converts an integer number from its ASCII representation to the given
     *  integer type and checks that it lies within the value range of this
     *  type.  This is a convenience function for stringToSint64() and
     *  stringToUint64(), which are used for signed and unsigned types,
     *  respectively.  See these functions for details.
     *  @tparam T the type of the resulting value, e.g. Uint16.  Must be an
     *    integer type, i.e. OFnumeric_limits<T>::is_integer must be OFTrue.
     *  @param str character string to be converted (might be NULL)
     *  @param val variable in which the result is stored (unchanged in case
     *    of error)
     *  @param base numerical base of the number, e.g. 10 for decimal or 16
     *    for hexadecimal numbers (the latter with an optional "0x" prefix)
     *  @param endPtr if not NULL, receives a pointer to the first character
     *    following the number (unchanged in case of error)
     *  @return OFTrue if successful, OFFalse if the string does not start
     *    with a number or if the number does not fit into the given type
     */
    template<typename T>
    static OFBool stringToInteger(const char *str,
                                  T &val,
                                  const int base = 10,
                                  const char **endPtr = NULL);
#else
    template<typename T>
    static OFTypename OFenable_if
    <
        OFnumeric_limits<T>::is_integer && OFnumeric_limits<T>::is_signed,
        OFBool
    >::type stringToInteger(const char *str,
                            T &val,
                            const int base = 10,
                            const char **endPtr = NULL)
    {
        Sint64 value = 0;
        if (!stringToSint64(str, value, OFnumeric_limits<T>::min(), OFnumeric_limits<T>::max(), base, endPtr))
            return OFFalse;
        val = OFstatic_cast(T, value);
        return OFTrue;
    }

    template<typename T>
    static OFTypename OFenable_if
    <
        OFnumeric_limits<T>::is_integer && !OFnumeric_limits<T>::is_signed,
        OFBool
    >::type stringToInteger(const char *str,
                            T &val,
                            const int base = 10,
                            const char **endPtr = NULL)
    {
        Uint64 value = 0;
        if (!stringToUint64(str, value, OFnumeric_limits<T>::max(), base, endPtr))
            return OFFalse;
        val = OFstatic_cast(T, value);
        return OFTrue;
    }
#endif

    /** converts a floating-point number from an ASCII
     *  decimal representation to internal double-precision format.
     *  Unlike the atof() function defined in Posix, this implementation
     *  is not affected by a locale setting, the radix character is always
     *  assumed to be '.'. This implementation never modifies errno.
     *  It does handle "NaN" and "Inf" (case insensitive; following
     *  characters are ignored). A return code indicates whether or not
     *  a successful conversion could be performed.
     *  Very large numbers that cannot be represented as a double will
     *  cause the success value to be set to false, unless the old
     *  implementation is enabled through the ENABLE_OLD_OFSTD_ATOF_IMPLEMENTATION
     *  macro, in which case HUGE_VAL and success will be returned.
     *  @param s
     *    A decimal ASCII floating-point number, optionally preceded by white
     *    space. Must have form "-I.FE-X", where I is the integer part of the
     *    mantissa, F is the fractional part of the mantissa, and X is the
     *    exponent.  Either of the signs may be "+", "-", or omitted.  Either I
     *    or F may be omitted, or both.  The decimal point isn't necessary
     *    unless F is present. The "E" may actually be an "e".  E and X may both
     *    be omitted (but not just one).
     *  @param success pointer to return status code, may be NULL.
     *    if present, a status code is stored in the variable pointed to by this
     *    parameter.  The status is OFTrue if a conversion could be performed
     *    and OFFalse if the string does not have the expected format.
     *  @return
     *    floating-point equivalent of string.
     *    If a terminating character is found before any floating-point
     *    digits, then zero is returned.
     */
     static double atof(const char *s,
                        OFBool *success = NULL);

     /** formats a floating-point number into an ASCII string.
      *  This function works similar to sprintf(), except that this
      *  implementation is not affected by a locale setting.
      *  The radix character is always '.'.
      *  This implementation guarantees that the given string size
      *  is always respected by using strlcpy to copy the formatted
      *  string into the target buffer.
      *  @param target pointer to target string buffer
      *  @param targetSize size of target string buffer
      *  @param value double value to be formatted
      *  @param flags processing flags. Any of the flags defined below
      *    can be combined by bit-wise or.
      *  @param width width from format (%8d), or 0
      *  @param precision precision from format (%.3d),
      *    -1 for default precision,
      *    -2, when used with default "%g" format, causes the shortest
      *        string to be created that can be converted back
      *        to a double equalling "value". With "%e" or "%f" format,
      *        prints default precision.
      */
     static void ftoa(char *target,
                      size_t targetSize,
                      double value,
                      unsigned int flags = 0,
                      int width = 0,
                      int precision = -1);

     /** @name ftoa() processing flags.
      *  These flags can be combined by bit-wise or.
      */
     ///@{

     /// Use scientific format (equivalent to %e or %E in printf),
     /// instead of the default, which is equivalent to %g or %G.
     /// If both ftoa_format_e and ftoa_format_f are specified,
     /// ftoa_format_e format is used.
     static const unsigned int ftoa_format_e;

     /// Use fixed format (equivalent to %f or %F in printf),
     /// instead of the default, which is equivalent to %g or %G
     /// If both ftoa_format_e and ftoa_format_f are specified,
     /// ftoa_format_e format is used.
     static const unsigned int ftoa_format_f;

     /// Use an uppercase 'E' letter (like %E, %F or %G in printf)
     static const unsigned int ftoa_uppercase;

     /// convert value to alternate form. The result will always contain
     /// a decimal point, even if no digits follow the point.
     static const unsigned int ftoa_alternate;

     /// left-justify number be within the field
     static const unsigned int ftoa_leftadj;

     /// pad with zeroes instead of blanks
     static const unsigned int ftoa_zeropad;

     ///@}

    /** makes the current process sleep until seconds seconds have
     *  elapsed or a signal arrives which is not ignored
     *  @param seconds number of seconds to sleep
     *  @return zero if the requested time has elapsed, or the number of seconds
     *    left to sleep
     */
    static inline unsigned int sleep(unsigned int seconds)
    {
#if defined(HAVE_SLEEP) && !defined(HAVE_WINDOWS_H)
      // we only use this call if HAVE_WINDOWS_H is undefined because
      // MinGW has sleep() but no prototype
      return ::sleep(seconds);
#else
      return my_sleep(seconds);
#endif
    }

    /** makes the current process sleep until the given number of milliseconds
     *  have elapsed or a signal which is not ignored arrives
     *  @param millisecs number of milliseconds to sleep
     */
    static void milliSleep(unsigned int millisecs);

    /** Determines the identification of the running process.
     *  @return the process ID of the currently running process.
     */
    static long getProcessID();

    /** check whether the addition of two 32-bit integers yields in an overflow
     *  @param summand1 first integer value to be added
     *  @param summand2 second integer value to be added
     *  @return OFTrue if an overflow occurred during the addition, OFFalse otherwise
     */
    static inline OFBool check32BitAddOverflow(const Uint32 summand1,
                                               const Uint32 summand2)
    {
      return (0xffffffff - summand1 < summand2);
    }

    /** check whether subtraction is safe (i.e.\ no underflow occurs) and if so,
     *  perform it (i.e.\ compute minuend-subtrahend=difference). Only works for
     *  unsigned types.
     *  @param minuend number to subtract from
     *  @param subtrahend number to subtract from minuend
     *  @param difference difference, if subtraction is safe, otherwise the
     *    parameter value is not touched by the function
     *  @return OFTrue if subtraction is safe and could be performed, OFFalse
     *   otherwise
     */
    template <typename T>
    static OFBool
    safeSubtract(T minuend, T subtrahend, T& difference)
    {
        assert(!OFnumeric_limits<T>::is_signed);
        if (minuend < subtrahend) {
            return OFFalse;
        } else {
            difference = minuend - subtrahend;
            return OFTrue;
        }
    }

    /** check whether addition is safe (i.e.\ no overflow occurs) and if so,
     *  perform it (i.e.\ compute a+b=sum). Only works for unsigned types.
     *  @param a first number to add
     *  @param b second number to add
     *  @param sum resulting sum of both numbers, if addition is safe, otherwise
     *    parameter value is not touched by the function
     *  @return OFTrue if addition is safe and could be performed, OFFalse
     *    otherwise
     */
    template <typename T>
    static OFBool
    safeAdd(T a, T b, T& sum)
    {
        assert(!OFnumeric_limits<T>::is_signed);
        if ((OFnumeric_limits<T>::max)() - a < b) {
            return OFFalse;
        } else {
            sum = a + b;
            return OFTrue;
        }
    }

    /** check whether multiplication is safe (i.e.\ no overflow occurs) and if so,
     *  perform it (i.e.\ compute a*b=product). Only works for unsigned types.
     *  @param a first number to multiply
     *  @param b second number to multiply
     *  @param product resulting product of both numbers, if multiplication is
     *    safe, otherwise parameter value is not touched by the function
     *  @return OFTrue if multiplication is safe and could be performed, OFFalse
     *    otherwise
     */
    template <typename T>
    static OFBool safeMult(T a, T b, T& product)
    {
        assert(!OFnumeric_limits<T>::is_signed);
        /* check before multiplying (like safeAdd() does): computing the product first
         * and dividing afterwards would be undefined behaviour for types that are
         * narrower than "int", since both operands are then promoted to (signed) "int"
         * and the product can exceed its range, e.g. 65535 * 65535 for Uint16
         */
        if ((a != 0) && (b > (OFnumeric_limits<T>::max)() / a)) {
            return OFFalse;
        }
        product = OFstatic_cast(T, a * b);
        return OFTrue;
    }

#ifdef DOXYGEN
    /** checks if a string only contains valid decimal digits, i.e.\ 0-9.
     *  @tparam Count the number of characters (bytes) to check.
     *  @param string a pointer to a character array to check.
     *  @return OFTrue if all characters are valid decimal digits, OFFalse
     *    if at least one non-digit character is encountered.
     */
    template<size_t Count>
    static OFBool checkDigits(const char* string);

    /** extracts digits from a string and converts them to the given integer
     *  number type.
     *  The result is similar to calling atoi, but extractDigits does not
     *  verify all characters are digits and does not require zero terminated
     *  strings. It is meant to be used in conjunction with
     *  OFStandard::checkDigits(). extractDigits does not handle sign
     *  characters ('+' and '-').
     *  @tparam T the type of the resulting value, e.g. unsigned int. Must
     *    be a valid integer type, i.e. OFnumeric_limits<T>::is_integer must
     *    be OFTrue.
     *  @tparam Count the number of digits to extract. Must be greater zero
     *    and less or equal to OFnumeric_limits<T>::digits10
     *  @tparam string a pointer to a character array to extract digits from.
     *  @return a value of type T that is equivalent to the number represented
     *    by the digits.
     *  @details
     *  @warning The results are unspecified if the given string contains
     *    non-digit characters.
     */
    template<typename T,size_t Count>
    static T extractDigits(const char*);
#else
    template<size_t Count>
    static OFTypename OFenable_if<!Count,OFBool>::type
    checkDigits(const char* /*string*/)
    {
        return OFTrue;
    }

    template<size_t Count>
    static OFTypename OFenable_if<!!Count,OFBool>::type
    checkDigits(const char* string)
    {
        return *string >= '0' && *string <= '9' &&
            checkDigits<Count-1>( string + 1 );
    }

    template<typename T,size_t Count>
    static OFTypename OFenable_if
    <
        OFnumeric_limits<T>::is_integer && Count == 1,
        T
    >::type extractDigits(const char* string)
    {
        return *string - '0';
    }

    template<typename T,size_t Count>
    static OFTypename OFenable_if
    <
        OFnumeric_limits<T>::is_integer && ( Count > 1 ) &&
             OFstatic_cast(size_t, OFnumeric_limits<T>::digits10) >= Count,
        T
    >::type extractDigits(const char* string)
    {
        return extractDigits<T,Count-1>( string ) * 10
            + extractDigits<T,1>( string + Count - 1 );
    }
#endif

    /** An utility function that finds a substring within a string that does
     *  not contain leading and trailing spaces and null bytes, effectively
     *  trimming the string without unnecessary copies.
     *  @param pBegin a reference to a pointer to the beginning of the string.
     *  @param pEnd a reference to a pointer to the end of the string (the
     *    first byte behind the string).
     *  @details
     *  @pre pBegin <= pEnd
     *  @details
     *  trimString() increments pBegin and decrements pEnd until either both
     *  point to a non-null and non-space character (the position after it in
     *  case of pEnd) or both become equal (in case the string only contains
     *  spaces and null bytes).
     */
    static void trimString( const char*& pBegin, const char*& pEnd );

    /** An utility function that finds a substring within a string that does
     *  not contain leading and trailing spaces and null bytes, effectively
     *  trimming the string without unnecessary copies.
     *  @param str a reference to a pointer to the beginning of the string.
     *  @param size a reference to a size_t variable containing the number of
     *    bytes in the string referenced by str.
     *  @details
     *  This overload is implemented using the other overload of the function
     *  operating on two character pointers.
     */
    static void trimString( const char*& str, size_t& size );

    /** This function performs a reverse DNS lookup of a hostname.
     *  The parameters are identical to those passed to gethostbyaddr().
     *  If the lookup fails, an empty string is returned.
     *  @param addr IP address, actually a pointer to a struct in_addr or a struct in6_addr object
     *  @param len length of the struct pointed to by addr
     *  @param type address type, either AF_INET or AF_INET6
     *  @return hostname for the IP address
     */
    static OFString getHostnameByAddress(const char* addr, int len, int type);

    /** This function performs a DNS lookup of an IP address based on a hostname.
     *  If a DNS lookup yields multiple IP addresses, only the first one is returned.
     *  @param name hostname
     *  @param protocolFamily AF_INET for IPv4, AF_INET6 for IPv6 or AF_UNSPEC for both
     *  @param result a OFSockAddr instance in which the result is stored
     */
    static void getAddressByHostname(const char *name, int protocolFamily, OFSockAddr& result);

    /** Thread-safe version of getgrnam.
     *  @param name the group name.
     *  @return a OFStandard::OFGroup object.
     */
    static OFGroup getGrNam( const char* name );

    /** Thread-safe version of getpwnam.
     *  @param name the username.
     *  @return a OFStandard::OFPasswd object.
     */
    static OFPasswd getPwNam( const char* name );

    /** On Posix-like platform, this method executes setuid(getuid()),
     *  which causes the application to revert from root privileges to
     *  those of the calling user when the program is installed as
     *  setuid root. DCMTK command line tools that open a socket for
     *  incoming DICOM network connections will call this method immediately
     *  after opening the socket. Since DICOM by default operates on
     *  port 104, which on Posix platforms requires root privileges to open,
     *  this ensures that the socket can be opened, yet operation continues
     *  with the (hopefully) limited rights of the calling user.
     *  On non-Posix platforms, this method does nothing and returns success.
     *
     *  @return success or failure. This method can fail if the kernel has
     *    been configured to only permit a certain number of processes
     *    to be created for each user, and the calling user already has the
     *    maximum number of processes running. In this case, the application
     *    should terminate since otherwise it would continue to run with
     *    full root privileges.
     */
    static OFCondition dropPrivileges();

    /** Retrieve the name of the user that started the current process.
     *  @return the user name as an OFString value.
     */
    static OFString getUserName();

    /** Retrieve the local domain name, e.g.\ 'localhost'.
     *  @return the host name as an OFString value.
     */
    static OFString getHostName();

    /** Initialize the network API (if necessary), e.g.\ Winsock.
     *  Calls the appropriate network initialization routines for the current
     *  platform, e.g. WSAStartup().
     *  @note This function must be called by an application before any
     *    network related functions are used, be it listening on a socket or
     *    just retrieving the current host name. Not all platforms require
     *    calling a network initialization routine, therefore testing if it
     *    works to determine if this method must be called is not an option
     *    -- just always ensure to call it at program startup if the
     *    application does something network related!
     */
    static void initializeNetwork();

    /** Shutdown the network API (if necessary), e.g.\ Winsock.
     *  Calls the appropriate network shutdown routines to free used resources
     *  (e.g. WSACleanup()).
     */
    static void shutdownNetwork();

    /** Retrieve the last operating system error code that was emitted in the
     *  calling thread.
     *  The current implementation uses errno on POSIX-like platforms and
     *  GetLastError() on Windows.
     *  @return the last error code as OFerror_code object.
     */
    static OFerror_code getLastSystemErrorCode();

    /** Retrieve the last network specific error code that was emitted in the
     *  calling thread.
     *  The current implementation uses errno on POSIX-like platforms and
     *  WSAGetLastError() on Windows.
     *  @return the last error code as OFerror_code object.
     */
    static OFerror_code getLastNetworkErrorCode();

   /** Method that ensures that the current thread is actually sleeping for the
    *  defined number of seconds (at least).
    *  The problem with the regular sleep() function called from
    *  OFStandard::sleep is that it might be interrupted by signals or a
    *  network timeout (depending on the operating system). This methods
    *  re-executes OFStandard's sleep method until the desired number of
    *  seconds have elapsed.
    *  @param seconds The number of seconds to sleep (at least)
    */
    static void forceSleep(Uint32 seconds);

    /** sanitize a filename (NOT a path name!) by replacing all path
     *  separators with underscores. This avoids possible path traversal
     *  vulnerabilities if malformed data read from file or received over
     *  a network is used as part of a filename.
     *  @param fname filename to be sanitized
     */
    static void sanitizeFilename(OFString& fname);

    /** sanitize a filename (NOT a path name!) by replacing all path
     *  separators with underscores. This avoids possible path traversal
     *  vulnerabilities if malformed data read from file or received over
     *  a network is used as part of a filename.
     *  @param fname filename to be sanitized
     */
    static void sanitizeFilename(char *fname);

    /** sanitize a DICOM Application Entity Title for safe use as a
     *  substitution value in a filename or in a command line that will
     *  be passed to a shell.
     *
     *  This method maps each byte through an allow list: ASCII letters,
     *  digits, space and the characters '-', '.', ':', '@', '_' are kept
     *  unchanged; every other byte (including path separators '/' and
     *  '\\', NUL, control characters, shell metacharacters and bytes
     *  outside the printable ASCII range) is replaced by '_'.
     *
     *  The aetitle string is expected to be already trimmed (i.e. without
     *  leading or trailing whitespace). Surrounding quotation marks, if
     *  present, are preserved unchanged (the first and last byte are not
     *  rewritten) so that quoted AE titles intended for shell command
     *  substitution remain quoted.
     *
     *  This sanitization is sufficient for preventing shell injection in
     *  contexts where the AE title is substituted into an already quoted
     *  command-line argument, and for preventing path separators from
     *  appearing in filenames. It is NOT sufficient to prevent path
     *  traversal on its own, because the character '.' is kept and the
     *  sequence "..", which is a path-relative parent reference on most
     *  operating systems, is therefore not removed. Callers that
     *  substitute the result into a filesystem path must reject or
     *  collapse such sequences explicitly.
     *
     *  Note: this function is also used by the wlmscpfs application as
     *  the basis of its filesystem-path-component validation (an AE title
     *  is accepted only if sanitizeAETitle() would not change it, in
     *  addition to an explicit dot rejection). Widening the allow list
     *  below therefore widens the set of AE titles accepted as worklist
     *  directory names; any change to it must consider that downstream
     *  effect.
     *
     *  @param aetitle Application Entity Title to be sanitized in place.
     */
    static void sanitizeAETitle(OFString& aetitle);

    /** retrieve the name of the default directory for support data.
     *  On Windows, this method resolves environment variables such as
     *  \%PROGRAMDATA% in the path, on Posix platforms it just returns
     *  DEFAULT_SUPPORT_DATA_DIR.
     *  @return name of the default directory for support data
     */
    static OFString getDefaultSupportDataDir();

    /** retrieve the name of the default directory for configuration files.
     *  On Windows, this method resolves environment variables such as
     *  \%PROGRAMDATA% in the path, on Posix platforms it just returns
     *  DEFAULT_CONFIGURATION_DIR.
     *  @return name of the default directory for configuration files
     */
    static OFString getDefaultConfigurationDir();

    /** check if the character is a whitespace character assuming the C locale.
     *  The standard ::isspace function is locale-dependent, which is slow and
     *  may lead to surprising behavior.  Further, it is undefined for char
     *  values -127 to 0, requiring the caller to cast the argument to unsigned
     *  char.
     *  @param ch the character to check
     *  @return true if the character is a whitespace character, false otherwise
     */
    static bool isspace(char ch);


 private:

    /** private implementation of strlcpy. Called when strlcpy
     *  is not available in the standard library.
     *  @param dst destination buffer of size siz, must not be NULL
     *  @param src source string, must not be NULL
     *  @param siz size of destination buffer
     *  @return the total length of the string the function tried to
     *    create, i.e. strlen(src)
     */
    static size_t my_strlcpy(char *dst, const char *src, size_t siz);

    /** private implementation of strlcat. Called when strlcat
     *  is not available in the standard library.
     *  @param dst destination buffer of size siz, must not be NULL
     *  @param src source string, must not be NULL
     *  @param siz size of destination buffer
     *  @return the total length of the string the function tried to
     *    create, i.e. the initial length of dst plus the length of src
     */
    static size_t my_strlcat(char *dst, const char *src, size_t siz);

    /** makes the current process sleep until seconds seconds have
     *  elapsed or a signal arrives which is not ignored
     *  @param seconds number of seconds to sleep
     *  @return zero if the requested time has elapsed, or the number of seconds left to sleep
     */
    static unsigned int my_sleep(unsigned int seconds);
};

/** simple but thread safe random number generator. The interface is derived
 *  from the Posix rand_r function. Uses a multiplicative congruential
 *  random-number generator with period 2**32 that returns successive
 *  pseudo-random numbers in the range of 0 to OFrandr_max (0x7fffffff).
 *  @param seed pointer to seed of random number generator, must not be NULL.
 *  @return pseudo-random number in the range of 0 to OFrandr_max.
 */
int DCMTK_OFSTD_EXPORT OFrand_r(unsigned int &seed);

/// maximum value that can be returned by OFrand_r()
extern DCMTK_OFSTD_EXPORT const unsigned int OFrandr_max;

#endif
