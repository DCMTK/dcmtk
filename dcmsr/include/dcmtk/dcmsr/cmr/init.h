/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Header file for class CMR_ContentMappingResource
 *
 *  Author: Joerg Riesmeier
 *
 */


#ifndef CMR_INIT_H
#define CMR_INIT_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/define.h"

#include "dcmtk/ofstd/ofdeprec.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** General purpose class hiding global functions used for the "Content Mapping Resource"
 *  (CMR) from the global namespace.
 *  All functions are static and can, therefore, be accessed without creating an instance
 *  of this class.
 */
class DCMTK_CMR_EXPORT CMR_ContentMappingResource
{

  public:

    /** initialize \e all supported context groups of the "Content Mapping Resource"
     *  explicitly
     *  @deprecated There is no need to call this method anymore.
     *  @note The lists of standard coded entries are constant tables, so there is
     *    nothing to initialize.
     */
    OFdeprecated_msg("there is no need to call this method anymore")
    static void initializeAllContextGroups();

    /** cleanup \e all supported context groups of the "Content Mapping Resource"
     *  @deprecated There is no need to call this method anymore.
     *  @note The lists of standard coded entries are constant tables, so there is
     *    nothing to clean up.
     */
    OFdeprecated_msg("there is no need to call this method anymore")
    static void cleanupAllContextGroups();
};

#endif
