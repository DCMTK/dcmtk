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
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: Definition of the class DcmTagWithName
 *
 */


#ifndef DCTAGNAM_H
#define DCTAGNAM_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/ofstring.h"
#include "dcmtk/dcmdata/dctag.h"

// include this file in doxygen documentation

/** @file dctagnam.h
 *  @brief definitions for class DcmTagWithName
 */

/** helper class to print the attribute name and tag of a DcmTag.
 *  The output is either written to an ostream using operator<<, appended to a
 *  string using operator+= or returned as a string, e.g. "PatientName (0010,0010)"
 *  for a public attribute, "CSAImageHeaderType (0029,1008)" for a private attribute
 *  (if the private creator identifier is given and the private data dictionary is
 *  loaded) or "Unknown Tag & Data (0011,1000)" if the attribute is not found in the
 *  data dictionary.  This is particularly useful for log messages.  The attribute
 *  name is looked up in the data dictionary when the object is created.
 */
class DCMTK_DCMDATA_EXPORT DcmTagWithName
{
  public:
    /** constructor
     *  @param tag attribute tag (incl. private creator identifier, if any)
     */
    explicit DcmTagWithName(const DcmTag &tag);

    /** constructor
     *  @param akey attribute tag key
     *  @param privCreator private creator identifier (optional, for private tags)
     */
    explicit DcmTagWithName(const DcmTagKey &akey, const char *privCreator = NULL);

    /** get the attribute tag key
     *  @return reference to the attribute tag key
     */
    const DcmTagKey &getTagKey() const
    {
      return tagKey;
    }

    /** get the attribute name, i.e. without the tag (see class description)
     *  @return reference to the attribute name
     */
    const OFString &getTagName() const
    {
      return tagName;
    }

    /** get the attribute name and tag as a string, e.g.\ "PatientName (0010,0010)"
     *  or "Unknown Tag & Data (0011,1000)" (see class description for details).
     *  This is an alternative to operator<< and operator+=.
     *  @return string with the attribute name and tag
     */
    OFString toString() const;

    // allow access to the attribute name and tag
    friend DCMTK_DCMDATA_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const DcmTagWithName &obj);
    friend DCMTK_DCMDATA_EXPORT OFString &operator+=(OFString &str, const DcmTagWithName &obj);

  private:

    /// attribute tag key
    DcmTagKey tagKey;

    /// attribute name (looked up in the data dictionary when the object is created)
    OFString tagName;
};


/** print the attribute name and tag of a DcmTag to an ostream,
 *  e.g. "PatientName (0010,0010)" or "Unknown Tag & Data (0011,1000)"
 *  (see class DcmTagWithName for details)
 *  @param stream stream to print to
 *  @param obj object with the attribute name and tag to be printed
 *  @return the stream argument
 */
DCMTK_DCMDATA_EXPORT STD_NAMESPACE ostream &operator<<(STD_NAMESPACE ostream &stream, const DcmTagWithName &obj);

/** append the attribute name and tag of a DcmTag to a string,
 *  e.g. "PatientName (0010,0010)" or "Unknown Tag & Data (0011,1000)"
 *  (see class DcmTagWithName for details)
 *  @param str string to append to
 *  @param obj object with the attribute name and tag to be appended
 *  @return the string argument
 */
DCMTK_DCMDATA_EXPORT OFString &operator+=(OFString &str, const DcmTagWithName &obj);


#endif /* !DCTAGNAM_H */
