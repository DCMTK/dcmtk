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
 *  Purpose: test program for the filter classes
 *
 */


#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/oflog/spi/filter.h"
#include "dcmtk/oflog/spi/logevent.h"
#include "dcmtk/oflog/helpers/property.h"

using dcmtk::log4cplus::helpers::Properties;
using namespace dcmtk::log4cplus::spi;


OFTEST(oflog_filter_accept_on_match)
{
    const InternalLoggingEvent warnEvent(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::WARN_LOG_LEVEL, DCMTK_LOG4CPLUS_TEXT("test message"), __FILE__, __LINE__);
    const InternalLoggingEvent infoEvent(DCMTK_LOG4CPLUS_TEXT("dcmtk.test"), dcmtk::log4cplus::INFO_LOG_LEVEL, DCMTK_LOG4CPLUS_TEXT("other message"), __FILE__, __LINE__);
    // the property "AcceptOnMatch" is missing, so the default value (true) should be used
    Properties props1;
    props1.setProperty(DCMTK_LOG4CPLUS_TEXT("LogLevelToMatch"), DCMTK_LOG4CPLUS_TEXT("WARN"));
    const LogLevelMatchFilter filter1(props1);
    OFCHECK_EQUAL(filter1.decide(warnEvent), ACCEPT);
    OFCHECK_EQUAL(filter1.decide(infoEvent), NEUTRAL);
    Properties props2;
    props2.setProperty(DCMTK_LOG4CPLUS_TEXT("LogLevelMin"), DCMTK_LOG4CPLUS_TEXT("WARN"));
    props2.setProperty(DCMTK_LOG4CPLUS_TEXT("LogLevelMax"), DCMTK_LOG4CPLUS_TEXT("FATAL"));
    const LogLevelRangeFilter filter2(props2);
    OFCHECK_EQUAL(filter2.decide(warnEvent), ACCEPT);
    OFCHECK_EQUAL(filter2.decide(infoEvent), DENY);
    Properties props3;
    props3.setProperty(DCMTK_LOG4CPLUS_TEXT("StringToMatch"), DCMTK_LOG4CPLUS_TEXT("test"));
    const StringMatchFilter filter3(props3);
    OFCHECK_EQUAL(filter3.decide(warnEvent), ACCEPT);
    OFCHECK_EQUAL(filter3.decide(infoEvent), NEUTRAL);
    // explicitly setting "AcceptOnMatch" to false should still work
    props1.setProperty(DCMTK_LOG4CPLUS_TEXT("AcceptOnMatch"), DCMTK_LOG4CPLUS_TEXT("false"));
    const LogLevelMatchFilter filter4(props1);
    OFCHECK_EQUAL(filter4.decide(warnEvent), DENY);
    props2.setProperty(DCMTK_LOG4CPLUS_TEXT("AcceptOnMatch"), DCMTK_LOG4CPLUS_TEXT("false"));
    const LogLevelRangeFilter filter5(props2);
    OFCHECK_EQUAL(filter5.decide(warnEvent), NEUTRAL);
    props3.setProperty(DCMTK_LOG4CPLUS_TEXT("AcceptOnMatch"), DCMTK_LOG4CPLUS_TEXT("false"));
    const StringMatchFilter filter6(props3);
    OFCHECK_EQUAL(filter6.decide(warnEvent), DENY);
}
