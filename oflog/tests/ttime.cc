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
 *  Module: oflog
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose: test program for the time helper class
 *
 */



#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/oflog/helpers/timehelp.h"

#include <clocale>
#include <ctime>
#include <stdexcept>

using dcmtk::log4cplus::helpers::Time;


#ifndef __NetBSD__
// helper function that checks whether "%p" results in an empty string in the current locale
static OFBool emptyAmPm()
{
    char buffer[16];
    const time_t t = 0;
    return strftime(buffer, sizeof(buffer), "%p", gmtime(&t)) == 0;
}
#endif


OFTEST(oflog_formatted_time)
{
    // 1970-01-01 00:00:00.123456 UTC
    const Time t(0, 123456);
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("%Y-%m-%d %H:%M:%S"), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT("1970-01-01 00:00:00"));
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("%H:%M:%S.%q"), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT("00:00:00.123"));
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("%Q"), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT("123.456"));
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("%%"), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT("%"));
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT(" "), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT(" "));
    OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT(""), true /* gmtime */).empty());
}


OFTEST(oflog_formatted_time_empty_result)
{
#ifndef __NetBSD__
    // 1970-01-01 00:00:00 UTC
    const Time t(0);
    // "%p" results in an empty string in some locales (e.g. German),
    // the check is skipped if none of these locales is available
    const char *oldLocale = setlocale(LC_TIME, NULL);
    const OFString savedLocale = (oldLocale != NULL) ? oldLocale : "C";
    if (((setlocale(LC_TIME, "de_DE.UTF-8") != NULL) || (setlocale(LC_TIME, "de_DE") != NULL) || (setlocale(LC_TIME, "German") != NULL)) && emptyAmPm())
    {
        try
        {
            OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("%p"), true /* gmtime */).empty());
            OFCHECK(t.getFormattedTime(DCMTK_LOG4CPLUS_TEXT("[%p]"), true /* gmtime */) == DCMTK_LOG4CPLUS_TEXT("[]"));
        }
        catch (STD_NAMESPACE runtime_error const &)
        {
            OFCHECK_FAIL("Unexpected exception for empty result of strftime()");
        }
    }
    setlocale(LC_TIME, savedLocale.c_str());
#else
    // this test crashed on NetBSD (presumably in strftime() for "%p" in a German locale)
    OFTEST_LOG_SKIPPED_BECAUSE("strftime() might crash for \"%p\" on this platform");
#endif
}
