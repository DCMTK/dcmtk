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
 *  Purpose: test program for the socket appender
 *
 */



#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/oflog/socketap.h"
#include "dcmtk/oflog/helpers/loglog.h"
#include "dcmtk/oflog/helpers/sockbuff.h"
#include "dcmtk/oflog/spi/logevent.h"

#include <stdexcept>

using dcmtk::log4cplus::DCMTK_LOG4CPLUS_MAX_MESSAGE_SIZE;
using dcmtk::log4cplus::helpers::LogLog;
using dcmtk::log4cplus::helpers::SocketBuffer;
using dcmtk::log4cplus::helpers::convertToBuffer;
using dcmtk::log4cplus::spi::InternalLoggingEvent;


// helper function that checks whether the conversion of a log event with the given message fails
static OFBool convertFails(const dcmtk::log4cplus::tstring &message)
{
    OFBool result = OFFalse;
    SocketBuffer buffer(DCMTK_LOG4CPLUS_MAX_MESSAGE_SIZE - sizeof(unsigned int));
    InternalLoggingEvent event(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::ERROR_LOG_LEVEL, message, NULL, 0);
    try
    {
        convertToBuffer(buffer, event, DCMTK_LOG4CPLUS_TEXT("server"));
    }
    catch (STD_NAMESPACE runtime_error const &)
    {
        result = OFTrue;
    }
    return result;
}


OFTEST(oflog_socket_buffer_overflow)
{
    // suppress the expected error messages on the console
    LogLog::getLogLog()->setQuietMode(true);
    // writing beyond the end of the buffer must fail
    SocketBuffer buffer(6);
    buffer.appendInt(1);
    buffer.appendShort(2);
    OFCHECK_EQUAL(buffer.getSize(), 6);
    OFBool failed = OFFalse;
    try
    {
        buffer.appendByte(3);
    }
    catch (STD_NAMESPACE runtime_error const &)
    {
        failed = OFTrue;
    }
    OFCHECK(failed);
    OFCHECK_EQUAL(buffer.getSize(), 6);
    // a log event with a short message fits into a socket message,
    // but a log event with an overlong message does not
    OFCHECK(!convertFails(DCMTK_LOG4CPLUS_TEXT("short message")));
    OFCHECK(convertFails(dcmtk::log4cplus::tstring(DCMTK_LOG4CPLUS_MAX_MESSAGE_SIZE, DCMTK_LOG4CPLUS_TEXT('x'))));
    LogLog::getLogLog()->setQuietMode(false);
}
