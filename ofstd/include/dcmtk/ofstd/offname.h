/*
 *
 *  Copyright (C) 2012-2026, OFFIS e.V.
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
 *  Purpose: class for managing filenames (incl. wide character support)
 *
 */

#ifndef OFFNAME_H
#define OFFNAME_H

#include "dcmtk/config/osconfig.h"
#include "dcmtk/ofstd/oftypes.h"    /* for class OFBool */
#include "dcmtk/ofstd/ofstring.h"   /* for class OFString */
#include "dcmtk/ofstd/ofstream.h"   /* for class ostream */
#include "dcmtk/ofstd/ofdeprec.h"   /* for OFdeprecated_msg */

#include <cstring>
#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
#include <cwchar>
#include <atomic>
#endif

// include this file in doxygen documentation

/** @file offname.h
 *  @brief definitions for class OFFilename
 */


// forward declarations
class OFpath;

/** class for managing filenames consisting either of conventional (8-bit) or
 *  wide (e.g.\ 16-bit) characters.  The wide character support is currently
 *  Windows-specific because most other operating systems use UTF-8, which is
 *  compatible with conventional 8-bit character strings.
 */
class DCMTK_OFSTD_EXPORT OFFilename
{
public:
  /** default constructor
   */
  OFFilename();

  /** constructor expecting a conventional character string
   *  @param filename filename to be stored (8-bit characters, e.g. UTF-8)
   *  @param convert  convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  OFFilename(const char *filename,
             const OFBool convert = OFFalse);

  /** constructor expecting a character string as an OFString instance
   *  @param filename filename to be stored (8-bit characters, e.g. UTF-8)
   *  @param convert  convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  OFFilename(const OFString &filename,
             const OFBool convert = OFFalse);

  /** constructor expecting an OFpath instance
   *  @param path    OFpath instance storing a filename in native format
   *    (currently, identical to an 8-bit character string)
   *  @param convert convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  OFFilename(const OFpath &path,
             const OFBool convert = OFFalse);

#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
  /** constructor expecting a wide character string
   *  @remark This constructor is only available if DCMTK is compiled on Windows
   *    Operating Systems with wide chars enabled (defining _WIN32 as well as
   *    WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
   *  @note The given filename is converted to UTF-8 encoding on demand, see
   *    getCharPointer()
   *  @param filename filename to be stored (e.g. 16-bit characters)
   */
  OFFilename(const wchar_t *filename);

  /** constructor expecting a wide character string
   *  @remark This constructor is only available if DCMTK is compiled on Windows
   *    Operating Systems with wide chars enabled (defining _WIN32 as well as
   *    WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
   *  @deprecated Please use OFFilename(const wchar_t*) instead.
   *  @note The parameter 'convert' has no effect since the given filename is
   *    converted to UTF-8 encoding on demand, see getCharPointer()
   *  @param filename filename to be stored (e.g. 16-bit characters)
   *  @param convert  not used
   */
  OFdeprecated_msg("use OFFilename(const wchar_t*) instead")
  OFFilename(const wchar_t *filename,
             const OFBool convert);
#endif

  /** copy constructor
   *  @param arg filename object to be copied
   */
  OFFilename(const OFFilename &arg);

  /** destructor. Frees memory.
   */
  ~OFFilename();

  /** assignment operator
   *  @param arg filename object to be copied
   *  @return reference to this filename object
   */
  OFFilename &operator=(const OFFilename &arg);

  /** clear currently stored filename
   */
  void clear();

  /** fast, non-throwing swap function. The time complexity of this function
   *  is constant.
   *  @param arg filename object to swap with
   */
  void swap(OFFilename &arg);

  /** check whether this object stores an empty filename
   *  @return OFTrue if the filename is empty, OFFalse otherwise
   */
  OFBool isEmpty() const;

  /** check whether this object stores a wide character filename
   *  @return OFTrue if the filename uses wide characters, OFFalse otherwise
   */
  inline OFBool usesWideChars() const
  {
#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
    return (wfilename_ != NULL);
#else
    return OFFalse;
#endif
  }

  /** get stored filename consisting of conventional characters.
   *  If only a wide character filename is stored, it is converted to UTF-8 encoding
   *  when this method is called for the first time.  The returned pointer is valid
   *  until the filename is changed or this object is destroyed.
   *  @return filename (might be NULL if none is stored)
   */
#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
  const char *getCharPointer() const;
#else
  inline const char *getCharPointer() const
  {
    return filename_;
  }
#endif

#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
  /** get stored filename consisting of wide characters
   *  @remark This method is only available if DCMTK is compiled on Windows
   *    Operating Systems with wide chars enabled (defining _WIN32 as well as
   *    WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
   *  @return wide char filename (might be NULL if none is stored)
   */
  inline const wchar_t *getWideCharPointer() const
  {
    return wfilename_;
  }
#endif

  /** check whether the standard input or output streams should be used by
   *  comparing the filename with "-"
   *  @return OFTrue if stdin or stdout should be used, OFFalse otherwise
   */
  OFBool isStandardStream() const
  {
    OFBool result = OFFalse;
#if defined(WIDE_CHAR_FILE_IO_FUNCTIONS) && defined(_WIN32)
    if (usesWideChars())
    {
      result = (wcscmp(getWideCharPointer(), L"-") == 0);
    } else
#endif
    if (getCharPointer() != NULL)
    {
      result = (strcmp(getCharPointer(), "-") == 0);
    }
    return result;
  }

  /** replace currently stored filename by given value
   *  @param filename filename to be stored (8-bit characters, e.g. UTF-8)
   *  @param convert  convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  void set(const char *filename,
           const OFBool convert = OFFalse);

  /** replace currently stored filename by given value
   *  @param filename filename to be stored (8-bit characters, e.g. UTF-8)
   *  @param convert  convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  void set(const OFString &filename,
           const OFBool convert = OFFalse);

  /** replace currently stored filename by given value
   *  @param path    OFpath instance storing a filename in native format
   *    (currently, identical to an 8-bit character string)
   *  @param convert convert given filename from UTF-8 to wide character encoding
   *    (e.g. for file access).  Only works on Windows systems with wide chars enabled.
   */
  void set(const OFpath &path,
           const OFBool convert = OFFalse);

#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
  /** replace currently stored filename by given value
   *  @remark This method is only available if DCMTK is compiled on Windows
   *    Operating Systems with wide chars enabled (defining _WIN32 as well as
   *    WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
   *  @note The given filename is converted to UTF-8 encoding on demand, see
   *    getCharPointer()
   *  @param filename filename to be stored (e.g. 16-bit characters)
   */
  void set(const wchar_t *filename);

  /** replace currently stored filename by given value
   *  @remark This method is only available if DCMTK is compiled on Windows
   *    Operating Systems with wide chars enabled (defining _WIN32 as well as
   *    WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
   *  @deprecated Please use set(const wchar_t*) instead.
   *  @note The parameter 'convert' has no effect since the given filename is
   *    converted to UTF-8 encoding on demand, see getCharPointer()
   *  @param filename filename to be stored (e.g. 16-bit characters)
   *  @param convert  not used
   */
  OFdeprecated_msg("use set(const wchar_t*) instead")
  void set(const wchar_t *filename,
           const OFBool convert);
#endif

private:
#if (defined(WIDE_CHAR_FILE_IO_FUNCTIONS) || defined(WIDE_CHAR_MAIN_FUNCTION)) && defined(_WIN32)
  /// filename consisting of conventional characters (8-bit, e.g. UTF-8).
  /// If NULL, it is created on demand from the wide character filename.
  mutable std::atomic<char *> filename_;
  /// filename consisting of wide characters (e.g. 16-bit on Windows)
  /// @remark This member is only available if DCMTK is compiled on Windows
  ///   Operating Systems with wide chars enabled (defining _WIN32 as well as
  ///   WIDE_CHAR_FILE_IO_FUNCTIONS or WIDE_CHAR_MAIN_FUNCTION).
  wchar_t *wfilename_;
#else
  /// filename consisting of conventional characters (8-bit, e.g. UTF-8)
  char *filename_;
#endif
};

/** swap function for OFFilename class. The time complexity of this function
 *  is constant.
 *  @param lhs left-hand side filename
 *  @param rhs right-hand side filename
 */
inline void swap(OFFilename &lhs, OFFilename &rhs)
{
  lhs.swap(rhs);
}

/** output filename to the given stream.
 *  Only the string of conventional characters (e.g. ASCII or UTF-8) is printed since
 *  we do not expect the output stream (console or logger) to support wide characters.
 *  @param stream output stream
 *  @param filename OFFilename object to print
 *  @return reference to the output stream
 */
DCMTK_OFSTD_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const OFFilename &filename);

#endif
