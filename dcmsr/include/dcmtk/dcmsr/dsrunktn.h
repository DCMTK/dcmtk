/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation are maintained by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRUnknownTreeNode
 *
 */


#ifndef DSRUNKTN_H
#define DSRUNKTN_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrdoctn.h"


// include this file in doxygen documentation

/** @file dsrunktn.h
 *  @brief definitions for class DSRUnknownTreeNode
 */


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class for content items with an unknown value type.
 *  This class is used internally, e.g. as a placeholder for content items that cannot be
 *  read because their value type is unknown or unsupported.  The value of such a content
 *  item is not stored, so it is never valid and cannot be written to a dataset.
 */
class DCMTK_DCMSR_EXPORT DSRUnknownTreeNode
  : public DSRDocumentTreeNode
{

  public:

    /** constructor
     ** @param  relationshipType  type of relationship to the parent tree node.  Should
     *                            not be DSRTypes::RT_invalid or DSRTypes::RT_isRoot.
     */
    DSRUnknownTreeNode(const E_RelationshipType relationshipType);

    /** copy constructor.
     *  Please note that the comments on the copy constructor of the base class
     *  DSRDocumentTreeNode apply.
     ** @param  node  tree node to be copied
     */
    DSRUnknownTreeNode(const DSRUnknownTreeNode &node);

    /** destructor
     */
    virtual ~DSRUnknownTreeNode();

    /** clone this tree node.
     *  Internally, the copy constructor is used, so the corresponding comments apply.
     ** @return copy of this tree node
     */
    virtual DSRUnknownTreeNode *clone() const;

    /** check whether the content item is valid.
     *  A content item with an unknown value type is never valid.
     ** @return always returns OFFalse
     */
    virtual OFBool isValid() const;

    /** check whether the value of the content item is valid.
     *  The value of a content item with an unknown value type is not stored, so it is
     *  never valid.
     ** @return always returns OFFalse
     */
    virtual OFBool hasValidValue() const;

    /** write content item in XML format.
     *  The value of a content item with an unknown value type is not stored, so it
     *  cannot be written.  Nothing is written to the output stream.
     ** @param  stream  output stream to which the XML document is written
     *  @param  flags   flag used to customize the output (see DSRTypes::XF_xxx)
     ** @return always returns SR_EC_UnknownValueType
     */
    virtual OFCondition writeXML(STD_NAMESPACE ostream &stream,
                                 const size_t flags) const;


  protected:

    /** write content item (value) to dataset.
     *  The value of a content item with an unknown value type is not stored, so it
     *  cannot be written.
     ** @param  dataset  DICOM dataset to which the content item should be written
     ** @return always returns SR_EC_UnknownValueType
     */
    virtual OFCondition writeContentItem(DcmItem &dataset) const;


  private:

 // --- declaration of default constructor and assignment operator

    DSRUnknownTreeNode();
    DSRUnknownTreeNode &operator=(const DSRUnknownTreeNode &);
};


#endif
