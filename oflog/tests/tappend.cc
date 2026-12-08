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
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/oflog/appender.h"
#include "dcmtk/oflog/asyncap.h"
#include "dcmtk/oflog/fileap.h"
#include "dcmtk/oflog/hierarchy.h"
#include "dcmtk/oflog/logger.h"
#include "dcmtk/oflog/helpers/loglog.h"
#include "dcmtk/oflog/helpers/property.h"
#include "dcmtk/oflog/spi/logevent.h"

#include <cstdlib>
#include <ctime>
#include <fstream>

using dcmtk::log4cplus::Appender;
using dcmtk::log4cplus::DailyRollingFileAppender;
using dcmtk::log4cplus::DailyRollingFileSchedule;
using dcmtk::log4cplus::FileAppender;
using dcmtk::log4cplus::Hierarchy;
using dcmtk::log4cplus::Logger;
using dcmtk::log4cplus::RollingFileAppender;
using dcmtk::log4cplus::SharedAppenderPtr;
using dcmtk::log4cplus::helpers::LogLog;
using dcmtk::log4cplus::helpers::Properties;
using dcmtk::log4cplus::helpers::Time;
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


// daily rolling file appender providing access to the next rollover time
class TestDailyRollingFileAppender : public DailyRollingFileAppender
{
  public:
    TestDailyRollingFileAppender(const char *filename)
      : DailyRollingFileAppender(DCMTK_LOG4CPLUS_C_STR_TO_TSTRING(filename)) {}
    // close the file without a rollover (which would rename the file)
    ~TestDailyRollingFileAppender() { FileAppender::close(); }
    Time next(DailyRollingFileSchedule sch, const Time &t)
    {
        schedule = sch;
        return calculateNextRolloverTime(t);
    }
};


// helper function that converts a local time to class Time
static Time localTime(int year, int month, int day, int hour, int minute, int second, int isdst = -1)
{
    struct tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = second;
    t.tm_isdst = isdst;
    return Time(mktime(&t));
}


#ifndef _WIN32
// helper function that reads the content of a file
static STD_NAMESPACE string readFile(const OFString &filename)
{
    STD_NAMESPACE ifstream file(filename.c_str());
    STD_NAMESPACE string content;
    STD_NAMESPACE getline(file, content, '\0');
    return content;
}
#endif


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
#else
    OFTEST_LOG_SKIPPED("thread");
#endif
}


OFTEST(oflog_daily_rolling_file_appender)
{
    using namespace dcmtk::log4cplus;
    OFTempFile tempFile;
    if (tempFile.getStatus().good())
    {
        TestDailyRollingFileAppender appender(tempFile.getFilename());
        // the next rollover time is the start of the next period (and not
        // simply the given time plus the duration of the period)
        const Time t1 = localTime(2026, 3, 15, 13, 45, 30);   /* Sunday */
        OFCHECK(appender.next(MONTHLY, t1) == localTime(2026, 4, 1, 0, 0, 0));
        OFCHECK(appender.next(WEEKLY, t1) == localTime(2026, 3, 16, 0, 0, 0));
        OFCHECK(appender.next(DAILY, t1) == localTime(2026, 3, 16, 0, 0, 0));
        OFCHECK(appender.next(TWICE_DAILY, t1) == localTime(2026, 3, 16, 0, 0, 0));
        OFCHECK(appender.next(HOURLY, t1) == localTime(2026, 3, 15, 14, 0, 0));
        OFCHECK(appender.next(MINUTELY, t1) == localTime(2026, 3, 15, 13, 46, 0));
        const Time t2 = localTime(2026, 3, 16, 9, 10, 0);     /* Monday */
        OFCHECK(appender.next(WEEKLY, t2) == localTime(2026, 3, 23, 0, 0, 0));
        OFCHECK(appender.next(TWICE_DAILY, t2) == localTime(2026, 3, 16, 12, 0, 0));
        const Time t3 = localTime(2026, 12, 31, 23, 59, 59);
        OFCHECK(appender.next(MONTHLY, t3) == localTime(2027, 1, 1, 0, 0, 0));
        OFCHECK(appender.next(DAILY, t3) == localTime(2027, 1, 1, 0, 0, 0));
        OFCHECK(appender.next(MINUTELY, t3) == localTime(2027, 1, 1, 0, 0, 0));
        // the start of a period is not part of the previous period
        OFCHECK(appender.next(DAILY, localTime(2026, 3, 16, 0, 0, 0)) == localTime(2026, 3, 17, 0, 0, 0));
#ifndef _WIN32
        // daylight saving time (in Germany from 2026-03-29 to 2026-10-25)
        const char *oldTZ = getenv("TZ");
        const OFString savedTZ = (oldTZ != NULL) ? oldTZ : "";
        setenv("TZ", "Europe/Berlin", 1 /* overwrite */);
        tzset();
        // these checks also succeed if the time zone database is not available
        OFCHECK(appender.next(DAILY, localTime(2026, 3, 29, 0, 0, 0)) == localTime(2026, 3, 30, 0, 0, 0));
        OFCHECK(appender.next(DAILY, localTime(2026, 10, 25, 12, 0, 0)) == localTime(2026, 10, 26, 0, 0, 0));
        OFCHECK(appender.next(MONTHLY, localTime(2026, 6, 15, 12, 0, 0)) == localTime(2026, 7, 1, 0, 0, 0));
        // all other checks require the time zone database (e.g. package "tzdata"),
        // otherwise the local time is UTC and there is no daylight saving time
        struct tm summer;
        localTime(2026, 7, 1, 12, 0, 0).localtime(&summer);
        if (summer.tm_isdst > 0)
        {
            // the hour from 2:00 to 3:00 is skipped when daylight saving time starts
            OFCHECK(appender.next(HOURLY, localTime(2026, 3, 29, 1, 30, 0)) == localTime(2026, 3, 29, 3, 0, 0));
            // the hour from 2:00 to 3:00 is repeated when daylight saving time ends
            const Time t4 = localTime(2026, 10, 25, 2, 30, 0, 1 /* DST */);
            OFCHECK(appender.next(HOURLY, t4) == t4 + Time(30 * 60));
            const Time t5 = localTime(2026, 10, 25, 2, 30, 0, 0 /* no DST */);
            OFCHECK(appender.next(HOURLY, t5) == t5 + Time(30 * 60));
        } else
            OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE("time zone database not available");
        if (oldTZ != NULL)
            setenv("TZ", savedTZ.c_str(), 1 /* overwrite */);
        else
            unsetenv("TZ");
        tzset();
#endif
    } else
        OFCHECK_FAIL("Could not create temporary file: " << tempFile.getStatus().text());
}


OFTEST(oflog_rolling_file_appender_lock_file)
{
#ifndef _WIN32
    // on Windows, a file cannot be renamed while it is still opened by another appender
    OFTempFile tempFile;
    if (tempFile.getStatus().good())
    {
        const OFString filename = tempFile.getFilename();
        const OFString backupFilename = filename + ".1";
        const OFString lockFilename = filename + ".lock";
        Properties props;
        props.setProperty(DCMTK_LOG4CPLUS_TEXT("File"), DCMTK_LOG4CPLUS_C_STR_TO_TSTRING(filename.c_str()));
        props.setProperty(DCMTK_LOG4CPLUS_TEXT("MaxFileSize"), DCMTK_LOG4CPLUS_TEXT("200KB"));
        props.setProperty(DCMTK_LOG4CPLUS_TEXT("MaxBackupIndex"), DCMTK_LOG4CPLUS_TEXT("1"));
        props.setProperty(DCMTK_LOG4CPLUS_TEXT("UseLockFile"), DCMTK_LOG4CPLUS_TEXT("true"));
        // the first appender rolls over the file after this (long) log event
        const dcmtk::log4cplus::tstring longMessage(210 * 1024, DCMTK_LOG4CPLUS_TEXT('x'));
        {
            // two appenders writing to the same file (e.g. in different processes)
            SharedAppenderPtr appender1(new RollingFileAppender(props));
            SharedAppenderPtr appender2(new RollingFileAppender(props));
            appender1->doAppend(InternalLoggingEvent(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::ERROR_LOG_LEVEL, longMessage, NULL, 0));
            // the second appender should notice this and write to the new file
            appender2->doAppend(InternalLoggingEvent(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::ERROR_LOG_LEVEL, DCMTK_LOG4CPLUS_TEXT("second message"), NULL, 0));
            appender1->doAppend(InternalLoggingEvent(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::ERROR_LOG_LEVEL, DCMTK_LOG4CPLUS_TEXT("third message"), NULL, 0));
            appender1->close();
            appender2->close();
        }
        OFCHECK_EQUAL(readFile(filename), "ERROR - second message\nERROR - third message\n");
        OFCHECK_EQUAL(readFile(backupFilename).size(), longMessage.size() + 9);
        OFStandard::deleteFile(backupFilename);
        OFStandard::deleteFile(lockFilename);
    } else
        OFCHECK_FAIL("Could not create temporary file: " << tempFile.getStatus().text());
#endif
}
