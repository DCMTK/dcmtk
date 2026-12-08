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
 *  Purpose: test program for the synchronization primitives
 *
 */


#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/oflog/thread/syncprim.h"

#include <cstring>
#include <stdexcept>

#if defined(DCMTK_LOG4CPLUS_USE_PTHREADS)
#include <pthread.h>
#include <signal.h>

using dcmtk::log4cplus::thread::Semaphore;


// signal handler that does nothing
extern "C" void ignoreSignal(int /* signum */)
{
}


// data passed to the helper thread
struct ThreadData
{
    pthread_t mainThread;
    Semaphore *semaphore;
};


// helper thread that first interrupts the main thread and then releases the semaphore
extern "C" void *interruptAndUnlock(void *arg)
{
    ThreadData *data = OFstatic_cast(ThreadData *, arg);
    OFStandard::milliSleep(200);
    pthread_kill(data->mainThread, SIGUSR1);
    OFStandard::milliSleep(200);
    data->semaphore->unlock();
    return NULL;
}
#endif


OFTEST(oflog_semaphore)
{
#if defined(DCMTK_LOG4CPLUS_USE_PTHREADS)
    // install a signal handler without SA_RESTART, so that sem_wait() is interrupted
    struct sigaction action;
    struct sigaction oldAction;
    memset(&action, 0, sizeof(action));
    action.sa_handler = ignoreSignal;
    sigemptyset(&action.sa_mask);
    sigaction(SIGUSR1, &action, &oldAction);
    Semaphore semaphore(1, 0);
    ThreadData data;
    data.mainThread = pthread_self();
    data.semaphore = &semaphore;
    pthread_t thread;
    if (pthread_create(&thread, NULL, interruptAndUnlock, &data) == 0)
    {
        // waiting for the semaphore must not be aborted by the signal
        OFBool locked = OFFalse;
        try
        {
            semaphore.lock();
            locked = OFTrue;
        }
        catch (STD_NAMESPACE runtime_error const &)
        {
        }
        OFCHECK(locked);
        pthread_join(thread, NULL);
    } else
        OFCHECK_FAIL("Could not create helper thread");
    sigaction(SIGUSR1, &oldAction, NULL);
#elif defined(DCMTK_LOG4CPLUS_SINGLE_THREADED)
    OFTEST_LOG_SKIPPED("thread");
#endif
}
