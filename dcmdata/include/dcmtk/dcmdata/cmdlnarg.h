/*
 *
 *  Copyright (C) 1994-2026, OFFIS e.V.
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
 *  Author:  Andrew Hewett
 *
 *  Purpose: Provide prototype of command line argument gathering routine
 *  for OS environments which cannot pass arguments on the command line.
 *
 */

#ifndef CMDLNARG_H
#define CMDLNARG_H

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dcdefine.h"

// include this file in doxygen documentation

/** @file cmdlnarg.h
 *  @brief function for gathering command line arguments
 */

/** this function is called at the beginning of main() and prepares the command line
 *  arguments and the standard output streams. Currently, the command line arguments
 *  are not modified, and only on Windows, the standard output streams are changed
 *  (depending on the compile-time settings).
 *  MT level: Thread unsafe!
 *  @param argc the argc parameter of main() is passed in this parameter
 *  @param argv the argv parameter of main() is passed in this parameter
 *  @param progname program name
 */
DCMTK_DCMDATA_EXPORT void prepareCmdLineArgs(int& argc, char** argv, const char* progname = "aProgram");

#ifdef HAVE_WINDOWS_H

/** this function is called at the beginning of main() and prepares the command line
 *  arguments and the standard output streams. Currently, the command line arguments
 *  are not modified, and only on Windows, the standard output streams are changed
 *  (depending on the compile-time settings).
 *  MT level: Thread unsafe!
 *  This is a Windows-specific version supporting the wide character encoding (UTF-16).
 *  @remark this method is only available if DCMTK is compiled on Windows
 *  Operating Systems (defining HAVE_WINDOWS_H)
 *  @param argc the argc parameter of main() is passed in this parameter (not used)
 *  @param argv the argv parameter of main() is passed in this parameter (not used)
 *  @param progname program name (not used)
 */
DCMTK_DCMDATA_EXPORT void prepareCmdLineArgs(int& argc, wchar_t** argv, const char* progname = "aProgram");

#endif  // HAVE_WINDOWS_H

#endif
