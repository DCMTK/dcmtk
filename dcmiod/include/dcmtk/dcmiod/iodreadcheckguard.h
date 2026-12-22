/*
 *
 *  Copyright (C) 2026, Open Connections GmbH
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
 *  Module: dcmiod
 *
 *  Author: Michael Onken
 *
 *  Purpose: Class for temporarily disabling value checks while reading
 *
 */

#ifndef IODREADCHECKGUARD_H
#define IODREADCHECKGUARD_H

#include "dcmtk/config/osconfig.h" // include OS configuration first

#include "dcmtk/dcmiod/ioddef.h"
#include "dcmtk/ofstd/oftypes.h"

/** Disables the check of attribute values while reading IODs, modules, macros
 *  and functional groups, for as long as the guard object exists. This makes
 *  reading faster, in particular for objects with many frames. Example:
 *  @code
 *  {
 *      DcmIODReadCheckGuard guard(OFFalse);
 *      result = EctEnhancedCT::loadFile("ct.dcm", ct); // does not check values
 *  }
 *  // values are checked again from here on
 *  @endcode
 *  Without any guard, values are checked. The result of these checks is only
 *  reported to the logger, i.e. the same data is read with and without them.
 *
 *  The guard only affects the check whether a value conforms to its Value
 *  Representation (including character set and maximum length) and to the Value
 *  Multiplicity. Missing or empty mandatory attributes and a wrong number of
 *  items in a sequence are still reported. Writing is not affected at all.
 *
 *  The guard is only effective in the thread that created it, i.e. other
 *  threads can read at the same time with checks enabled. FGInterface hands the
 *  setting over to the threads it starts for reading. Guards can be nested:
 *  values are only checked if all existing guards of the thread permit it, so an
 *  inner guard never enables checks that have been disabled by an outer one.
 *  Always create the guard as a local variable, since guards must be destroyed
 *  in reverse order of their creation and by the thread that created them.
 */
class DCMTK_DCMIOD_EXPORT DcmIODReadCheckGuard
{
public:
    /** Constructor, applies the given setting to the current thread
     *  @param  checkValues If OFFalse, values are not checked while reading. If
     *          OFTrue, the current setting is kept.
     *  @note   Explicit to avoid that an OFBool is implicitly converted to a guard.
     */
    explicit DcmIODReadCheckGuard(const OFBool checkValues);

    /** Destructor, restores the setting that was active before
     */
    ~DcmIODReadCheckGuard();

    /** Returns whether values are currently checked while reading
     *  @return OFTrue if values are checked in the current thread, OFFalse otherwise
     */
    static OFBool checkValues();

private:
    /// Setting that was active when this guard was created
    const OFBool m_previous;

    /** Private undefined copy constructor, guards cannot be copied
     *  @param  rhs The guard to be copied
     */
    DcmIODReadCheckGuard(const DcmIODReadCheckGuard& rhs);

    /** Private undefined assignment operator, guards cannot be assigned
     *  @param  rhs The guard to be assigned
     *  @return Reference to this guard
     */
    DcmIODReadCheckGuard& operator=(const DcmIODReadCheckGuard& rhs);
};

#endif // IODREADCHECKGUARD_H
