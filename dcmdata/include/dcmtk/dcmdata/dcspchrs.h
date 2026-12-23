/*
 *
 *  Copyright (C) 2011-2026, OFFIS e.V.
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
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Class for supporting the Specific Character Set attribute
 *
 */


#ifndef DCSPCHRS_H
#define DCSPCHRS_H

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/ofchrenc.h"
#include "dcmtk/ofstd/ofdeprec.h"
#include "dcmtk/ofstd/ofmap.h"
#include "dcmtk/dcmdata/dcdefine.h"


// forward declaration
class DcmItem;


/** A class for managing and converting between different DICOM character sets.
 *  The conversion relies on the OFCharacterEncoding class, which again relies
 *  on an underlying character encoding library (e.g. oficonv or libiconv).
 *  @note Please note that a current limitation is that only a single value is
 *    allowed for the destination character set (i.e. no code extensions).  Of
 *    course, for the source character set, also multiple values are supported.
 */
class DCMTK_DCMDATA_EXPORT DcmSpecificCharacterSet
{

  public:

    /** constructor.  Initializes the member variables.
     */
    DcmSpecificCharacterSet();

    /** destructor
     */
    virtual ~DcmSpecificCharacterSet();

    /** clear the internal state.  This also forgets about the currently
     *  selected character sets, so selectCharacterSet() has to be called again
     *  before a string can be converted with convertString().
     */
    virtual void clear();

    /** query whether selectCharacterSet() has successfully been called for this
     *  object, i.e.\ whether convertString() may be called.
     *  @return OFTrue if selectCharacterSet() was successfully called before,
     *    OFFalse if not (or clear() has been called in the meantime).
     */
    virtual explicit operator OFBool() const;

    /** query whether selectCharacterSet() has <b>not</b> been called before,
     *  i.e.\ convertString() would fail.
     *  @return OFTrue if selectCharacterSet() must be called before using
     *    convertString(), OFFalse if it has already been called.
     */
    virtual OFBool operator!() const;

    /** get currently selected source DICOM character set(s).  Please note that
     *  the returned string can contain multiple values (defined terms separated
     *  by a backslash) if code extension techniques are used.  Furthermore,
     *  the returned string is always normalized, i.e. leading and trailing
     *  spaces have been removed.
     *  @return currently selected source DICOM character set(s) or an empty
     *    string if none is selected (identical to ASCII, which is the default)
     */
    virtual const OFString &getSourceCharacterSet() const;

    /** get currently selected destination DICOM character set.  Please note
     *  that the returned string, which contains a defined term, is always
     *  normalized, i.e. leading and trailing spaces have been removed.
     *  @return currently selected destination DICOM character set or an empty
     *    string if none is selected (identical to ASCII, which is the default)
     */
    virtual const OFString &getDestinationCharacterSet() const;

    /** get currently selected destination encoding, i.e.\ the name of the
     *  character set as used by the underlying character encoding library for
     *  the conversion.  If code extension techniques are used to switch between
     *  different character encodings, the main/default encoding is returned.
     *  @return currently selected destination encoding or an empty string if
     *    none is selected
     */
    virtual const OFString &getDestinationEncoding() const;

    /** @copydoc OFCharacterEncoding::getConversionFlags()
     */
    virtual unsigned getConversionFlags() const;

    /** @copydoc OFCharacterEncoding::setConversionFlags()
     */
    virtual OFCondition setConversionFlags(const unsigned flags);

    /** select DICOM character sets for the input and output string, between
     *  which subsequent calls of convertString() convert.  The defined terms
     *  for a particular character set can be found in the DICOM standard, e.g.
     *  "ISO_IR 100" for ISO 8859-1 (Latin 1) or "ISO_IR 192" for Unicode in
     *  UTF-8.  An empty string denotes the default character repertoire, which
     *  is ASCII (7-bit).  If multiple values are given for 'fromCharset'
     *  (separated by a backslash) code extension techniques are used and
     *  escape sequences may be encountered in the source string to switch
     *  between the specified character sets.
     *  @param  fromCharset  name of the source character set(s) used for the
     *                       input string as given in the DICOM attribute
     *                       Specific Character Set (0008,0005).  Leading and
     *                       trailing spaces are removed automatically (if
     *                       present).
     *  @param  toCharset    name of the destination character set used for the
     *                       output string.  Only a single value is permitted
     *                       (no code extensions).  Leading and trailing spaces
     *                       are removed automatically (if present).  The
     *                       default value is "ISO_IR 192" (Unicode in UTF-8).
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectCharacterSet(const OFString &fromCharset,
                                           const OFString &toCharset = "ISO_IR 192");

    /** select DICOM character sets for the input and output string, between
     *  which subsequent calls of convertString() convert.  The source
     *  character set is determined from the DICOM element Specific Character
     *  Set (0008,0005) stored in the given dataset/item.  The defined terms
     *  for the destination character set can be found in the DICOM standard,
     *  e.g. "ISO_IR 100" for ISO 8859-1 (Latin 1) or "ISO_IR 192" for Unicode
     *  in UTF-8.  An empty string denotes the default character repertoire,
     *  which is ASCII (7-bit).  If multiple values are found in the Specific
     *  Character Set element of the given 'dataset' (separated by a backslash)
     *  code extension techniques are used and escape sequences may be
     *  encountered in the source string to switch between the specified
     *  character sets.
     *  @param  dataset    DICOM dataset or item from which the source character
     *                     set should be retrieved.  If the data element
     *                     Specific Character Set (0008,0005) is empty or
     *                     missing, the default character set (i.e. ASCII) is
     *                     used.
     *  @param  toCharset  name of the destination character set used for the
     *                     the output string.  Only a single value is permitted
     *                     (no code extensions).  Leading and trailing spaces
     *                     are removed automatically (if present).  The default
     *                     value is "ISO_IR 192" (Unicode in UTF-8).
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectCharacterSet(DcmItem &dataset,
                                           const OFString &toCharset = "ISO_IR 192");

    /** convert the given string from the selected source character set(s) to
     *  the selected destination character set.  That means selectCharacterSet()
     *  has to be called prior to this method.
     *  @note The conversion code does not perform a thorough validation of the
     *    string.  For example, characters that are permitted in the source
     *    character set but forbidden in DICOM (such as byte positions 0x80-0x9F
     *    in ISO_IR 100) may be converted without warning or error.
     *  @param  fromString  input string to be converted (using the currently
     *                      selected source character set)
     *  @param  toString    reference to variable where the converted string
     *                      (using the currently selected destination character
     *                      set) is stored.  If an error occurs, the portion of
     *                      the string that has already been converted is stored.
     *  @param  delimiters  optional string of characters that are regarded as
     *                      delimiters, i.e. when found the character set is
     *                      switched back to the default.  CR, LF, FF and HT are
     *                      always regarded as delimiters (see DICOM PS 3.5).
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition convertString(const OFString &fromString,
                                      OFString &toString,
                                      const OFString &delimiters = "");

    /** convert the given string from the selected source character set(s) to
     *  the selected destination character set.  That means selectCharacterSet()
     *  has to be called prior to this method.  Since the length of the input
     *  string has to be specified explicitly, the string can contain more than
     *  one NULL byte.
     *  @note The conversion code does not perform a thorough validation of the
     *    string.  For example, characters that are permitted in the source
     *    character set but forbidden in DICOM (such as byte positions 0x80-0x9F
     *    in ISO_IR 100) may be converted without warning or error.
     *  @param  fromString  input string to be converted (using the currently
     *                      selected character set)
     *  @param  fromLength  length of the input string (number of bytes without
     *                      the trailing NULL byte)
     *  @param  toString    reference to variable where the converted string
     *                      (using the currently selected destination character
     *                      set) is stored.  If an error occurs, the portion of
     *                      the string that has already been converted is stored.
     *  @param  delimiters  optional string of characters that are regarded as
     *                      delimiters, i.e. when found the character set is
     *                      switched back to the default.  CR, LF, FF and HT are
     *                      always regarded as delimiters (see DICOM PS 3.5).
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition convertString(const char *fromString,
                                      const size_t fromLength,
                                      OFString &toString,
                                      const OFString &delimiters = "");

    // --- static helper functions ---

    /** check whether the underlying character set conversion library is
     *  available.  If not, no conversion between different character sets will
     *  be possible.
     *  @return OFTrue if the character set conversion is available, OFFalse
     *    otherwise
     */
    static OFBool isConversionAvailable();

    /** check whether the given specific character set is valid according to the
     *  DICOM standard.  This means that there is either a single defined term
     *  without code extensions (e.g. "ISO_IR 100") or that there are multiple
     *  defined terms with code extensions (e.g. "\\ISO 2022 IR 87"), where the
     *  first one is allowed to be empty and none of them is used more than once.
     *  This method does not require an underlying character encoding library.
     *  @param  charset  specific character set value(s) to be checked, multiple
     *                   values are separated by a backslash
     *  @return OFTrue if the character set is valid (or empty), OFFalse otherwise
     */
    static OFBool isValidCharacterSet(const OFString &charset);

    /** check whether the given specific character set is supported as the source
     *  character set for a conversion, i.e.\ whether selectCharacterSet() is
     *  expected to succeed.  In contrast to isValidCharacterSet(), this depends
     *  on the underlying character encoding library.  Usually, the result is
     *  determined without accessing this library, so it is not checked whether
     *  additional files that might be required for the conversion are available.
     *  @note If the iconv function of the C standard library is used, the
     *    supported character sets depend on the platform.  In this case,
     *    selectCharacterSet() is called in order to determine the result, which
     *    might also cause messages to be output to the logger.
     *  @param  charset  specific character set value(s) to be checked, multiple
     *                   values are separated by a backslash
     *  @return OFTrue if the character set is supported, OFFalse otherwise (also
     *    if no character encoding library is available)
     */
    static OFBool isSupportedCharacterSet(const OFString &charset);

    /** check whether the two given specific character sets have the same meaning,
     *  even if they are written differently.  If there are multiple values, an
     *  empty first one means "ISO 2022 IR 6".  The value "ISO_IR 6", which is not
     *  a defined term in DICOM, is treated like an empty string, i.e. as ASCII.
     *  The order of multiple values is regarded as significant.  It is not checked
     *  whether the character sets are valid, see isValidCharacterSet().
     *  This method does not require an underlying character encoding library.
     *  @param  charset1  specific character set value(s) to be compared, multiple
     *                    values are separated by a backslash
     *  @param  charset2  specific character set value(s) to be compared with
     *  @return OFTrue if both character sets are the same, OFFalse otherwise
     */
    static OFBool isSameCharacterSet(const OFString &charset1,
                                     const OFString &charset2);

    /** check whether the given string contains any characters that are not part
     *  of the DICOM default character repertoire (ASCII) when interpreted with
     *  the given specific character set.  This applies to all 8-bit characters
     *  and to escape sequences, which are used for code extension techniques.
     *  If the (first) value of the character set is "ISO_IR 13" or "ISO 2022
     *  IR 13", this also applies to the byte values of the backslash and tilde
     *  since they represent the yen sign and overline.  This method does not
     *  require an underlying character encoding library.
     *  @note The string should only consist of a single value.  Otherwise, the
     *    backslash that separates multiple values might also be reported.
     *  @param  value    character string to be checked (single value)
     *  @param  charset  specific character set value(s) used for this string,
     *                   an empty string means that no value is specified
     *  @return OFTrue if any non-ASCII characters are found, OFFalse otherwise
     */
    static OFBool containsNonASCIICharacters(const OFString &value,
                                             const OFString &charset);

    /** check whether the multi-byte characters of the given specific character
     *  set may contain bytes that look like ASCII, i.e.\ with the highest bit
     *  cleared.  Such a byte must not be mistaken for an ASCII character, e.g.
     *  for a backslash that is used as a delimiter.  This currently applies to
     *  the Chinese character sets "GBK" and "GB18030" only.  With UTF-8, the
     *  highest bit of all bytes that belong to a non-ASCII character is set.
     *  @note Character sets with code extensions, which might also use 7-bit
     *    codes for multi-byte characters, are not considered by this method.
     *  @param  charset  specific character set value to be checked (single value)
     *  @return OFTrue if multi-byte characters may contain bytes that look like
     *    ASCII, OFFalse otherwise
     */
    static OFBool usesASCIIBytesInMultiByteCharacters(const OFString &charset);

    /** check whether the multi-byte characters of the given specific character
     *  set may contain bytes that look like ASCII
     *  @deprecated Please use usesASCIIBytesInMultiByteCharacters() instead.
     *  @param  charset  specific character set value to be checked
     *  @return OFTrue if the above check is true, OFFalse otherwise
     */
    OFdeprecated_msg("use usesASCIIBytesInMultiByteCharacters() instead")
    static OFBool isNonASCIIConformMultiByteSingleValueCharacterSet(const OFString &charset);

    /** count characters in given string, which uses the given specific character
     *  set.  This is needed e.g. for checking the maximum length of a value, which
     *  is specified in characters and not in bytes for most of the VRs that are
     *  affected by the character set.  Escape sequences, which are used for code
     *  extension techniques, are not counted (see DICOM PS 3.5 Section 6.2).
     *  The string is not converted to another character set.  Therefore, this
     *  method does not require an underlying character encoding library.
     *  @note For multi-byte characters, it is only checked whether the sequence of
     *    bytes is valid, but not whether the character is defined.  It is also not
     *    checked whether the character sets that are referred to by the escape
     *    sequences have been declared.
     *  @param  value       character string to be checked.  In case of multiple
     *                      values, the backslash is counted as a character.
     *  @param  charset     specific character set value(s) used for this string,
     *                      multiple values are separated by a backslash.  An empty
     *                      string means that no value is specified (i.e. ASCII).
     *  @param  count       reference to variable where the number of characters is
     *                      stored (0 in case of error)
     *  @param  delimiters  optional string of characters that are regarded as
     *                      delimiters, i.e. when found the character set is
     *                      switched back to the default.  CR, LF, FF and HT are
     *                      always regarded as delimiters (see DICOM PS 3.5).
     *  @return status, EC_Normal if successful, EC_InvalidCharacter if there are
     *    non-ASCII characters but no character set is specified,
     *    EC_InvalidCharacterEncoding if there is an invalid sequence of bytes,
     *    or another error code (e.g. if the character set is unknown)
     */
    static OFCondition countCharactersInString(const OFString &value,
                                               const OFString &charset,
                                               size_t &count,
                                               const OFString &delimiters = "");

    /** count characters in given UTF-8 string and return the resulting number
     *  of so-called "code points".  If the given string is not a valid UTF-8 string,
     *  0 is returned.
     *  @deprecated Please use countCharactersInString() with "ISO_IR 192" instead.
     *  @param  utf8String  character string with UTF-8 encoding
     *  @return number of characters (code points) in given UTF-8 string
     */
    OFdeprecated_msg("use countCharactersInString() instead")
    static size_t countCharactersInUTF8String(const OFString &utf8String);

    /** compare two strings that might use different specific character sets.
     *  If possible, both strings are converted to UTF-8 before they are compared,
     *  which requires an underlying character encoding library.  No conversion is
     *  needed for strings that only consist of ASCII characters.  If at least one of
     *  the strings cannot be converted, e.g. because its character set is missing or
     *  invalid or because there is no such library, the given bytes are compared:
     *  - If the bytes are the same, the text is regarded as the same, unless both
     *    character sets are valid but different.
     *  - If the bytes are different, the text is regarded as different, but only if
     *    both strings use the same valid character set without code extensions.
     *
     *  In all other cases, the result would not be reliable, so an error is returned.
     *  @note The strings are not normalized, i.e. any padding should be removed by
     *    the caller.  Also, characters that look the same but are represented by
     *    different code points in Unicode are regarded as different.
     *  @param  string1     first string to be compared
     *  @param  charset1    specific character set value(s) used for the first
     *                      string, an empty string means that no value is specified
     *  @param  string2     second string to be compared
     *  @param  charset2    specific character set value(s) used for the second
     *                      string, an empty string means that no value is specified
     *  @param  sameText    reference to variable where the result is stored.  OFTrue
     *                      if both strings represent the same text, OFFalse otherwise
     *                      (also in case of error).
     *  @param  delimiters  optional string of characters that are regarded as
     *                      delimiters (in both strings), i.e. when found the
     *                      character set is switched back to the default.  This is
     *                      needed for person names and multiple values.  CR, LF, FF
     *                      and HT are always regarded as delimiters (see DICOM
     *                      PS 3.5).
     *  @return status, EC_Normal if the strings could be compared, an error code
     *    otherwise (i.e. if it is unknown whether the text is the same)
     */
    static OFCondition compareStrings(const OFString &string1,
                                      const OFString &charset1,
                                      const OFString &string2,
                                      const OFString &charset2,
                                      OFBool &sameText,
                                      const OFString &delimiters = "");


  protected:

    /** determine the destination character encoding (as used by the underlying
     *  character encoding library) from the given DICOM defined term (specific
     *  character set), and set the member variables accordingly.
     *  @param  toCharset  name of the destination character set used for the
     *                     output string
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition determineDestinationEncoding(const OFString &toCharset);

    /** select a particular DICOM character set without code extensions for
     *  subsequent conversions.  The corresponding DICOM defined term for the
     *  source character set is determined from the member variable
     *  'SourceCharacterSet'.
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectCharacterSetWithoutCodeExtensions();

    /** select a particular DICOM character set with code extensions for
     *  subsequent conversions.  The corresponding DICOM defined terms for the
     *  source character set are determined from the member variable
     *  'SourceCharacterSet'.
     *  @param  sourceVM  value multiplicity of the member variable
     *                    'SourceCharacterSet'.  Usually, this value has
     *                    already been determined by the calling method.
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectCharacterSetWithCodeExtensions(const unsigned long sourceVM);

    /** convert the given string from the selected source character set (without
     *  code extensions) to the selected destination character set
     *  @param  fromString  input string to be converted
     *  @param  fromLength  length of the input string (in bytes)
     *  @param  toString    reference to variable where to store the converted
     *                      string
     *  @param  delimiters  string of characters regarded as delimiters
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition convertStringWithoutCodeExtensions(const char *fromString,
                                                           const size_t fromLength,
                                                           OFString &toString,
                                                           const OFString &delimiters);

    /** convert the given string from the selected source character set(s) to
     *  the selected destination character set.  This method supports code
     *  extension techniques according to ISO 2022 for the input string.
     *  @param  fromString     input string to be converted
     *  @param  fromLength     length of the input string (in bytes)
     *  @param  toString       reference to variable where to store the
     *                         converted string
     *  @param  delimiters     string of characters regarded as delimiters
     *  @param  hasEscapeChar  flag indicating wether the input string contains
     *                         one or more escape characters (ESC)
     *  @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition convertStringWithCodeExtensions(const char *fromString,
                                                        const size_t fromLength,
                                                        OFString &toString,
                                                        const OFString &delimiters,
                                                        const OFBool hasEscapeChar);

    /** check whether the given string contains at least one escape character
     *  (ESC), because it is used for code extension techniques like ISO 2022
     *  @param  strValue   input string to be checked for any escape character
     *  @param  strLength  length of the input string
     *  @return OFTrue if an escape character has been found, OFFalse otherwise
     */
    virtual OFBool checkForEscapeCharacter(const char *strValue,
                                           const size_t strLength) const;

    /** convert given string to octal format, i.e.\ all non-ASCII and control
     *  characters are converted to their octal representation.  The total
     *  length of the string is always limited to a particular maximum (see
     *  implementation).  If the converted string would be longer, it is
     *  cropped and "..." is appended to indicate this cropping.
     *  @param  strValue   input string to be converted and possibly cropped
     *  @param  strLength  length of the input string
     *  @return resulting string in octal format
     */
    virtual OFString convertToLengthLimitedOctalString(const char *strValue,
                                                       const size_t strLength) const;


  private:

    /// type definition of a map storing the identifier (key) of a character
    /// set and the associated character set converter
    typedef OFMap<OFString, OFCharacterEncoding> T_EncodingConvertersMap;

    // private undefined copy constructor
    DcmSpecificCharacterSet(const DcmSpecificCharacterSet &);

    // private undefined assignment operator
    DcmSpecificCharacterSet &operator=(const DcmSpecificCharacterSet &);

    /// selected source character set(s) based on one or more DICOM defined terms
    OFString SourceCharacterSet;

    /// selected destination character set based on a single DICOM defined term
    OFString DestinationCharacterSet;

    /// selected destination encoding based on names supported by the underlying
    /// character encoding library
    OFString DestinationEncoding;

    /// character encoding converter
    OFCharacterEncoding DefaultEncodingConverter;

    /// map of character set conversion descriptors
    /// (only used if multiple character sets are needed)
    T_EncodingConvertersMap EncodingConverters;
};


#endif
