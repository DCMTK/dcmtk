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
#include "dcmtk/oflog/appender.h"
#include "dcmtk/oflog/hierarchy.h"
#include "dcmtk/oflog/logger.h"

using dcmtk::log4cplus::Appender;
using dcmtk::log4cplus::Hierarchy;
using dcmtk::log4cplus::SharedAppenderPtr;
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
