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
 *  Purpose: main test program
 *
 */


#include "dcmtk/config/osconfig.h"

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"

OFTEST_REGISTER(oflog_appender_close);
OFTEST_REGISTER(oflog_async_appender);
OFTEST_REGISTER(oflog_daily_rolling_file_appender);
OFTEST_REGISTER(oflog_filter_accept_on_match);
OFTEST_REGISTER(oflog_formatted_time);
OFTEST_REGISTER(oflog_formatted_time_empty_result);
OFTEST_REGISTER_IF(NOT_WINDOWS, oflog_rolling_file_appender_lock_file);
OFTEST_REGISTER_IF(NOT_WINDOWS, oflog_semaphore);
OFTEST_REGISTER(oflog_snprintf_buf);
OFTEST_REGISTER(oflog_snprintf_buf_long);
OFTEST_REGISTER(oflog_socket_buffer_overflow);
OFTEST_REGISTER(oflog_socket_buffer_read_string);

OFTEST_MAIN("oflog")
