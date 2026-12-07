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
 *  Purpose: test program for the appender classes
 *
 */


#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/oflog/appender.h"
#include "dcmtk/oflog/asyncap.h"
#include "dcmtk/oflog/hierarchy.h"
#include "dcmtk/oflog/logger.h"
#include "dcmtk/oflog/helpers/loglog.h"
#include "dcmtk/oflog/helpers/property.h"

#include <fstream>

using dcmtk::log4cplus::Appender;
using dcmtk::log4cplus::Hierarchy;
using dcmtk::log4cplus::Logger;
using dcmtk::log4cplus::SharedAppenderPtr;
using dcmtk::log4cplus::helpers::LogLog;
using dcmtk::log4cplus::helpers::Properties;
using dcmtk::log4cplus::spi::InternalLoggingEvent;


// appender that counts how often it is closed
class CountingAppender : public Appender
{
  public:
    CountingAppender() : closeCount(0) {}
    ~CountingAppender() { destructorImpl(); }
    virtual void close() { ++closeCount; closed = true; }
    int closeCount;
  protected:
    virtual void append(const InternalLoggingEvent & /* event */) {}
};


OFTEST(oflog_appender_close)
{
    CountingAppender *appender = new CountingAppender();
    SharedAppenderPtr appenderPtr(appender);
    Hierarchy hierarchy;
    // attach the same appender to three different loggers
    hierarchy.getRoot().addAppender(appenderPtr);
    hierarchy.getInstance(DCMTK_LOG4CPLUS_TEXT("dcmtk.test1")).addAppender(appenderPtr);
    hierarchy.getInstance(DCMTK_LOG4CPLUS_TEXT("dcmtk.test2")).addAppender(appenderPtr);
    // the appender should only be closed once
    hierarchy.shutdown();
    OFCHECK_EQUAL(appender->closeCount, 1);
    OFCHECK(appender->isClosed());
}


OFTEST(oflog_async_appender)
{
#ifndef DCMTK_LOG4CPLUS_SINGLE_THREADED
    using dcmtk::log4cplus::AsyncAppender;
    // missing "Appender" property (suppress the expected error message on the console)
    Properties props1;
    LogLog::getLogLog()->setQuietMode(true);
    AsyncAppender *appender1 = new AsyncAppender(props1);
    SharedAppenderPtr appenderPtr1(appender1);
    LogLog::getLogLog()->setQuietMode(false);
    // closing the appender (once or twice) must not crash
    appender1->close();
    OFCHECK(appender1->isClosed());
    appender1->close();
    // file appender without immediate flush attached to two loggers
    OFTempFile tempFile;
    if (tempFile.getStatus().good())
    {
        Properties props2;
        props2.setProperty(DCMTK_LOG4CPLUS_TEXT("Appender"), DCMTK_LOG4CPLUS_TEXT("log4cplus::FileAppender"));
        props2.setProperty(DCMTK_LOG4CPLUS_TEXT("Appender.File"), DCMTK_LOG4CPLUS_C_STR_TO_TSTRING(tempFile.getFilename()));
        props2.setProperty(DCMTK_LOG4CPLUS_TEXT("Appender.ImmediateFlush"), DCMTK_LOG4CPLUS_TEXT("false"));
        SharedAppenderPtr appenderPtr2(new AsyncAppender(props2));
        {
            Hierarchy hierarchy;
            Logger logger = hierarchy.getInstance(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"));
            logger.addAppender(appenderPtr2);
            logger.setAdditivity(false);
            hierarchy.getRoot().addAppender(appenderPtr2);
            for (int i = 0; i < 10; ++i)
                logger.forcedLog(dcmtk::log4cplus::ERROR_LOG_LEVEL, DCMTK_LOG4CPLUS_TEXT("test message"));
            // the appender is closed twice, all log events must be written to the file
            hierarchy.shutdown();
        }
        OFCHECK(appenderPtr2->isClosed());
        STD_NAMESPACE ifstream file(tempFile.getFilename());
        STD_NAMESPACE string line;
        int count = 0;
        while (STD_NAMESPACE getline(file, line))
            ++count;
        OFCHECK_EQUAL(count, 10);
    } else
        OFCHECK_FAIL("Could not create temporary file: " << tempFile.getStatus().text());
#endif
}
