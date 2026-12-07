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
 *  Purpose: test program for class snprintf_buf
 *
 */


#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/oflog/helpers/snprintf.h"
#include "dcmtk/oflog/helpers/loglog.h"
#include "dcmtk/oflog/tstring.h"

#include <cstdarg>

using dcmtk::log4cplus::tchar;
using dcmtk::log4cplus::tstring;
using dcmtk::log4cplus::helpers::snprintf_buf;
using dcmtk::log4cplus::helpers::LogLog;


// helper function for calling snprintf_buf::print_va_list()
static tchar const *printVaList(snprintf_buf &buf, tchar const *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    tchar const *result = buf.print_va_list(fmt, args);
    va_end(args);
    return result;
}


OFTEST(oflog_snprintf_buf)
{
    snprintf_buf buf;
    // short messages
    OFCHECK(tstring(buf.print(DCMTK_LOG4CPLUS_TEXT("%s-%d"), DCMTK_LOG4CPLUS_TEXT("abc"), 42)) == DCMTK_LOG4CPLUS_TEXT("abc-42"));
    OFCHECK(tstring(printVaList(buf, DCMTK_LOG4CPLUS_TEXT("%d/%d"), 1, 2)) == DCMTK_LOG4CPLUS_TEXT("1/2"));
    // empty format string
    OFCHECK(tstring(printVaList(buf, DCMTK_LOG4CPLUS_TEXT(""))).empty());
    // NULL format string is treated like an empty one
    OFCHECK(tstring(printVaList(buf, NULL)).empty());
#ifndef DCMTK_OFLOG_UNICODE
    // a character conversion error (depending on the locale) must not result
    // in an endless loop (suppress the expected error message on the console)
    LogLog::getLogLog()->setQuietMode(true);
    OFCHECK(buf.print("%ls", L"\x00e4") != NULL);
    LogLog::getLogLog()->setQuietMode(false);
#endif
}


OFTEST(oflog_snprintf_buf_long)
{
    // messages around and above the size of the initial buffer (512 characters),
    // which can hold at most 510 characters (output length plus terminating null)
    const size_t lengths[] = {500, 509, 510, 511, 512, 513, 1000, 2000, 100000};
    for (size_t i = 0; i < sizeof(lengths) / sizeof(lengths[0]); ++i)
    {
        const tstring str(lengths[i], DCMTK_LOG4CPLUS_TEXT('x'));
        // use a new buffer for each call (the buffer only grows)
        snprintf_buf buf1;
        OFCHECK(tstring(printVaList(buf1, DCMTK_LOG4CPLUS_TEXT("%s"), str.c_str())) == str);
        // the arguments must be evaluated correctly when the buffer is resized
        snprintf_buf buf2;
        const tstring result = buf2.print(DCMTK_LOG4CPLUS_TEXT("<%s|%d>"), str.c_str(), 42);
        OFCHECK_EQUAL(result.length(), lengths[i] + 5);
        OFCHECK(result == DCMTK_LOG4CPLUS_TEXT("<") + str + DCMTK_LOG4CPLUS_TEXT("|42>"));
    }
    // reuse the same buffer for messages with increasing length
    snprintf_buf buf;
    for (size_t i = 0; i < sizeof(lengths) / sizeof(lengths[0]); ++i)
    {
        const tstring str(lengths[i], DCMTK_LOG4CPLUS_TEXT('y'));
        OFCHECK(tstring(buf.print(DCMTK_LOG4CPLUS_TEXT("%s"), str.c_str())) == str);
    }
}
