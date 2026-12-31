/*
 *
 *  Copyright (C) 2011-2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This code is inspired by quicktest.
 *    Copyright (C) 2005-2008
 *    Tyler Streeter (http://www.tylerstreeter.net)
 *      http://quicktest.sourceforge.net
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  ofstd
 *
 *  Author:  Uli Schlachter
 *
 *  Purpose: Provide a test framework for the toolkit
 *
 */


#ifndef OFTEST_H
#define OFTEST_H

#include "dcmtk/config/osconfig.h"
#include "dcmtk/ofstd/ofconapp.h"   /* for OFCommandLine */
#include "dcmtk/ofstd/ofconsol.h"   /* for CERR */
#include "dcmtk/ofstd/oflist.h"     /* for class OFList */
#include "dcmtk/ofstd/ofstream.h"   /* for class OFOStringStream */
#include "dcmtk/ofstd/ofstring.h"   /* for class OFString */
#include "dcmtk/ofstd/oftypes.h"    /* for OFBool */

/** @def OFTEST_LOG_VERBOSE(msg)
 *  Output a message with details on the execution of the tests. This macro is
 *  used internally by OFTestManager and should not be used in test cases.
 *  The message is reported to the logger "dcmtk.test" with log level INFO. If
 *  OFTEST_OFSTD_ONLY is defined, it is output to the standard output stream
 *  instead, but only if the option "--verbose" is given.
 *  @param msg message to be output, can be composed with the operator<<
 */

// see file documentation below for the macros that have an effect on this header
#ifdef OFTEST_OFSTD_ONLY

#define OFTEST_LOG_VERBOSE(msg) do { \
    if (verbose_) \
        COUT << msg << OFendl; \
} while (0)

#ifdef OFTEST_INCLUDE_IPC_OPTION
extern const char *appName;
extern void ipc_client(Uint32 port);
#endif

#else

#include "dcmtk/dcmdata/dcuid.h"    /* for dcmtk version name */
#include "dcmtk/oflog/oflog.h"

static OFLogger testLogger = OFLog::getLogger("dcmtk.test");

#define OFTEST_LOG_VERBOSE(msg) OFLOG_INFO(testLogger, msg)

#endif

/** Output a warning in the same format as the other warnings of the test
 *  framework, i.e.\ independent of the current log level (always visible).
 *  The message is output as a single string since CERR is unbuffered, i.e. other
 *  output could otherwise appear in the middle of the message (e.g. in CTest).
 *  In order to report that a test case is skipped, use OFTEST_LOG_SKIPPED() or
 *  one of the related macros instead.
 *  @param msg message to be output, can be composed with the operator<<
 */
#define OFTEST_LOG_WARN(msg) do { \
    OFOStringStream oss___; \
    oss___ << "WARNING: " << msg << "\n" << OFStringStream_ends; \
    OFSTRINGSTREAM_GETOFSTRING(oss___, str___) \
    CERR << str___; \
} while (0)

/** @file oftest.h
 *  @brief simple framework for writing and running test cases
 *
 *  The following macros can be defined before including this header file:
 *  - \c OFTEST_OFSTD_ONLY has to be defined if the macros from dcmdata (and
 *    possibly the logger from oflog) are not accessible, i.e. in the tests of
 *    the modules ofstd, oficonv and oflog.
 *  - \c OFTEST_INCLUDE_IPC_OPTION adds the internal option "--ipc", which is
 *    needed for testing the class OFIPCMessageQueueServer. It is only evaluated
 *    if \c OFTEST_OFSTD_ONLY is also defined, and it is only used in ofstd.
 *
 *  @see @ref unit_tests for an introduction and examples
 */

/** A single test case which can be run */
class OFTestTest
{
public:
    /// This is the type used for test results.
    typedef OFList<OFString> TestResult;

    /** Special flags that a test can have. The flags for a test are the result
     *  of a bitwise or of these individual flags.
     */
    enum E_Flags {
        /// No special flags, this is the default used by OFTEST().
        EF_None = 0x0,
        /// Slow test which should only be run in exhaustive mode.
        EF_Slow = 0x1
    };

    /** Constructor
     *  @param testName the name of this test case
     *  @param flag flags of this test case (see E_Flags)
     */
    OFTestTest(const OFString& testName, int flag)
      : testName_(testName)
      , results_()
      , flags_(flag)
      , skipped_(OFFalse)
    {
    }

    /// Destructor
    virtual ~OFTestTest()
    {
    }

    /** Get the flags of this test case.
     *  @return the flags of this test case (see E_Flags)
     */
    int flags() const { return flags_; }

    /** Get the name of this test case.
     *  @return the name of this test case
     */
    const OFString& getTestName() const { return testName_; }

    /** Check whether this test case has been skipped when it was executed.
     *  @return OFTrue if this test case has been skipped, OFFalse otherwise
     */
    OFBool skipped() const { return skipped_; }

    /** Mark this test case as skipped, e.g.\ because DCMTK was compiled without
     *  support for a required feature. Usually, this method is called by the
     *  macro OFTEST_LOG_SKIPPED() or OFTEST_LOG_SKIPPED_BECAUSE().
     */
    void markSkipped() { skipped_ = OFTrue; }

    /** Execute this test case.
     *  @return Reference to list of errors.
     */
    const TestResult& runAndReturn()
    {
        results_.clear();
        skipped_ = OFFalse;
        run();
        return results_;
    }

    /** Execute this test case.
     *  @see #OFCHECK(condition)
     */
    virtual void run() = 0;

    /** Add a new failure to the result set.
     *  @param file filename for this failure
     *  @param line line number for this failure
     *  @param message error description.
     */
    void recordFailure(const OFString& file, unsigned long int line, const OFString& message)
    {
        OFOStringStream oss;
        oss << "FAILED test '" << testName_ << "' at " << file << ":" << line
            << ": " << message << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(oss, str)
        results_.push_back(str);
    }

    /** Add a new failure to the result set.
     *  @param file filename for this failure
     *  @param line line number for this failure
     *  @param message error description.
     *  @param errorDetails details of what went wrong
     */
    void recordFailure(const OFString& file, unsigned long int line, const OFString& message, const OFString& errorDetails)
    {
        OFOStringStream oss;
        oss << "FAILED test '" << testName_ << "' at " << file << ":" << line
            << ": " << message;
        if (!errorDetails.empty())
            oss << ", details: " << errorDetails;
        oss << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(oss, str)
            results_.push_back(str);
    }

private:
    /// The unique name of this test.
    OFString testName_;

    /// The test results, empty for success.
    TestResult results_;

    /// Flags that this test has.
    const int flags_;

    /// Has this test been skipped when it was executed?
    OFBool skipped_;
};

/** The test manager singleton manages the list of available test cases
 *  and executes them.
 */
class OFTestManager
{
public:
    /// @return the only instance of the test manager
    static OFTestManager& instance()
    {
        static OFTestManager manager;
        return manager;
    }

    /// @return the currently running test case
    OFTestTest& currentTest()
    {
        if (!curTest_)
            abort();
        return *curTest_;
    }

    /** Register a test with this test manager.
     *  @param test the test to register
     */
    void addTest(OFTestTest* test)
    {
        tests_.push_back(test);
    }

    /** Run a list of test cases. The results will be printed on the console.
     *  @param tests tests to execute
     *  @param module name of the module the tests belong to (used for the
     *    output, might be NULL)
     *  @return number of failed tests (limited to 254)
     */
    int runTests(const OFList<OFTestTest*>& tests, const char *module)
    {
        unsigned int numFailed = 0;
        unsigned int numSkipped = 0;
        OFListConstIterator(OFTestTest*) it;
        OFString mod_str = module ? " for module '" + OFString(module) + "'" : "";

        OFTEST_LOG_VERBOSE("Running " << tests.size() << " tests" << mod_str << ":");

        for (it = tests.begin(); it != tests.end(); ++it)
        {
            OFTEST_LOG_VERBOSE("  Running test '" << (*it)->getTestName() << "'...");

            curTest_ = *it;
            const OFTestTest::TestResult& result = (*it)->runAndReturn();
            curTest_ = NULL;

            if (!result.empty())
            {
                numFailed++;
                OFListConstIterator(OFString) rit;
                for (rit = result.begin(); rit != result.end(); ++rit)
                {
                    // recordFailure() already formatted the message
                    CERR << *rit << OFendl;
                }
            }
            else if ((*it)->skipped())
                numSkipped++;
        }

        // tests that have been skipped are neither counted as succeeded nor as failed
        COUT << "Test results" << mod_str << ": "
            << tests.size() - numFailed - numSkipped << " succeeded, "
            << numFailed << " failed";
        // also count the slow tests that have not been run (see run())
        numSkipped += numSlowTestsSkipped_;
        COUT << ", " << numSkipped << " skipped." << OFendl;

        /* Only the lowest 8 bit of the exit code can be used! */
        if (numFailed > 254)
        {
            CERR << "WARNING: More than 254 tests failed!" << OFendl;
            return 254;
        }

        return OFstatic_cast(int, numFailed);
    }

    /** Handle the given arguments and run the requested test case. This
     *  function should be used for implementing main().
     *  @param argc number of arguments
     *  @param argv list of arguments
     *  @param module name of the module that we are testing for
     *  @return 0 in case of success, else an error value.
     */
    int run(int argc, char* argv[], const char* module)
    {
        OFList<OFTestTest*> testsToRun;
        OFList<OFTestTest*> slowTests;
        OFBool listOnly = OFFalse;
        OFString rcsid;

#ifdef OFTEST_OFSTD_ONLY
#ifdef OFTEST_INCLUDE_IPC_OPTION
        appName = argv[0];
#endif
        // No proper rcsid because the necessary defines are in dcmdata
        if (module != NULL)
            rcsid = "$dcmtk: " + OFString(module) + " $";
#else
        rcsid = "$dcmtk: ";
        rcsid += OFSTRING_GUARD(module);
        rcsid += " v" OFFIS_DCMTK_VERSION " " OFFIS_DCMTK_RELEASEDATE " $";
#endif

        OFConsoleApplication app("tests", "Run the test suite", rcsid.c_str());
        OFCommandLine cmd;
        cmd.setParamColumn(13);

        cmd.addParam("tests-to-run", "names of tests to run (default: all)", OFCmdParam::PM_MultiOptional);

        cmd.addGroup("general options:");
          cmd.addOption("--help",       "-h", "print this help text and exit", OFCommandLine::AF_Exclusive);
          cmd.addOption("--list",       "-l", "list available tests and exit", OFCommandLine::AF_Exclusive);
          cmd.addOption("--exhaustive", "-x", "also run extensive and slow tests");
#ifdef OFTEST_OFSTD_ONLY
          cmd.addOption("--verbose",    "-v", "verbose mode, print processing details");
#ifdef OFTEST_INCLUDE_IPC_OPTION
          cmd.addOption("--ipc",           1, "run as IPC message queue client process",
                                              "[p]rocess ID: int",  OFCommandLine::AF_Internal);
#endif
#else
          OFLog::addOptions(cmd);
#endif

        /* evaluate command line */
        if (app.parseCommandLine(cmd, argc, argv))
        {
            /* check exclusive options first */
        }

#ifdef OFTEST_OFSTD_ONLY
        if (cmd.findOption("--verbose")) verbose_ = OFTrue;
#ifdef OFTEST_INCLUDE_IPC_OPTION
        if (cmd.findOption("--ipc"))
        {
            // act as the client process for the IPC test case
            OFCmdUnsignedInt ipc_port = 0;
            app.checkValue(cmd.getValueAndCheckMin(ipc_port, 65536));
            ipc_client(ipc_port);
            exit(0);
        }
#endif
#else
        /* We disable warnings and errors by default since some tests cause
         * such messages by testing corner cases. */
        OFLog::configureFromCommandLine(cmd, app, OFLogger::FATAL_LOG_LEVEL);
#endif
        if (cmd.findOption("--exhaustive")) exhaustive_ = OFTrue;
        if (cmd.findOption("--list")) listOnly = OFTrue;

        if (!buildTestsToRun(cmd, testsToRun, slowTests))
            return -1;

        // report the slow tests that are not run (in non-exhaustive mode)
        numSlowTestsSkipped_ = 0;
        if (!listOnly && !slowTests.empty())
        {
            numSlowTestsSkipped_ = OFstatic_cast(unsigned int, slowTests.size());
            if (cmd.getParamCount() > 0)
            {
                // tests have been selected explicitly, so report each of them
                OFListIterator(OFTestTest*) it;
                for (it = slowTests.begin(); it != slowTests.end(); ++it)
                    OFTEST_LOG_WARN("slow unit test " << (*it)->getTestName() << " skipped, use option --exhaustive to run it");
            }
            else if (numSlowTestsSkipped_ == 1)
                OFTEST_LOG_WARN("1 slow unit test skipped, use option --exhaustive to run it");
            else
                OFTEST_LOG_WARN(numSlowTestsSkipped_ << " slow unit tests skipped, use option --exhaustive to run them");
        }

        if (testsToRun.empty())
        {
            CERR << "No tests to run!" << OFendl;
            return 0;
        }

        if (listOnly)
        {
            OFListIterator(OFTestTest*) it;
            COUT << "There are " << testsToRun.size() << " tests";
            if (module)
                COUT << " for module '" << module << "'";
            COUT << ":" << OFendl;
            for (it = testsToRun.begin(); it != testsToRun.end(); ++it)
            {
                COUT << "  " << (*it)->getTestName() << "\n";
            }
            return 0;
        }

        return runTests(testsToRun, module);
    }

private:
    /// Private constructor, this is a singleton!
    OFTestManager()
      : tests_()
      , curTest_(NULL)
      , exhaustive_(OFFalse)
      , numSlowTestsSkipped_(0)
#ifdef OFTEST_OFSTD_ONLY
      , verbose_(OFFalse)
#endif
    {
    }

    /// Private undefined copy constructor
    OFTestManager(const OFTestManager& obj);

    /// Private undefined assignment operator
    OFTestManager& operator=(const OFTestManager& obj);

    /** Build a list of tests which should be executed from the command line.
     *  @param cmd command line arguments which should be parsed
     *  @param tests will be set to the list of tests to run
     *  @param slowTests will be set to the list of slow tests that are not run
     *    (in non-exhaustive mode)
     *  @return OFFalse if the command line could not be handled.
     */
    OFBool buildTestsToRun(OFCommandLine& cmd, OFList<OFTestTest*>& tests, OFList<OFTestTest*>& slowTests) const
    {
        const int paramCount = cmd.getParamCount();
        OFString paramString;
        OFBool result = OFTrue;

        if (paramCount == 0)
        {
            // If no arguments are given, run all possible tests
            tests = tests_;
        }
        else
        {
            for (int i = 1; i <= paramCount; i++)
            {
                cmd.getParam(i, paramString);

                // Find all tests matching this argument
                OFBool found = OFFalse;
                OFListConstIterator(OFTestTest*) it;
                for (it = tests_.begin(); it != tests_.end(); ++it)
                {
                    if (testMatches(*it, paramString))
                    {
                        tests.push_back(*it);
                        found = OFTrue;
                    }
                }

                if (!found)
                {
                    CERR << "Error: No test matches '" << paramString << "'" << OFendl;
                    result = OFFalse;
                }
            }
        }

        // If we are not in exhaustive mode, remove all slow tests
        if (!exhaustive_)
        {
            OFListIterator(OFTestTest*) it = tests.begin();
            while (it != tests.end())
            {
                if ((*it)->flags() & OFTestTest::EF_Slow)
                {
                    slowTests.push_back(*it);
                    it = tests.erase(it);
                }
                else
                    ++it;
            }
        }

        return result;
    }

    /** Test if the test name matches the given name. This function supports '?'
     *  and '*' for wildcards. However, '*' can only be used at the end of string.
     *  @param test test to check against
     *  @param str the string describing the tests
     *  @return OFTrue if we found a match, else OFFalse
     */
    OFBool testMatches(const OFTestTest* test, const OFString& str) const
    {
        const char* testName = test->getTestName().c_str();
        const char* string = str.c_str();

        for (; *testName != '\0' && *string != '\0'; testName++, string++)
        {
            // Does the string still match?
            if (string[0] != '?' && testName[0] != string[0])
                break;
        }

        // Is this a wildcard?
        // So far we only support '*' at the end of the string
        if (string[0] == '*' && string[1] == '\0')
            return OFTrue;

        // If both strings reached their end, we have a match
        if (testName[0] == '\0' && string[0] == '\0')
            return OFTrue;
        return OFFalse;
    }

    /// List of tests. Statically allocated, so don't have to be freed.
    OFList<OFTestTest*> tests_;

    /// Currently running test.
    OFTestTest* curTest_;

    /// Should slow tests be run, too?
    OFBool exhaustive_;

    /// Number of slow tests that have not been run (in non-exhaustive mode)
    unsigned int numSlowTestsSkipped_;

#ifdef OFTEST_OFSTD_ONLY
    /// Are we running in verbose mode? Only used if oflog is not available.
    OFBool verbose_;
#endif
};


/** Implement a main() function for running tests. The main function will return
 *  the number of failed tests or -1 if an invalid test name was given.
 *  @param module the name of the module which is under test.
 */
#define OFTEST_MAIN(module) \
int main(int argc, char* argv[]) \
{ \
    return OFTestManager::instance().run(argc, argv, module); \
}

/// Internal macro for generating a class definition, don't use yourself!
#define OFTEST_CLASS(testName) \
class OFTest ## testName : public OFTestTest \
{ \
public: \
    OFTest ## testName(); \
    void run(); \
}

/** Register a test to the test manager. Normally you should use
 *  OFTEST_REGISTER instead, but that macro doesn't work if OFTEST and
 *  OFTEST_REGISTER are called in the same source file.
 *  @param testName name of the test to register
 */
#define OFTEST_REGISTER_INT(testName) \
    OFTest ## testName OFTest ## testName ## instance

/** Register a test to the test manager.
 *  Please note that the CMake build system parses the file tests.cc in order to
 *  register all tests with CTest, ignoring any preprocessor conditions.
 *  Therefore, OFTEST_REGISTER() should not be used conditionally. For tests that
 *  can only be run on particular platforms, use OFTEST_REGISTER_IF() instead.
 *  @param testName name of the test to register
 */
#define OFTEST_REGISTER(testName) \
    OFTEST_CLASS(testName); \
    OFTEST_REGISTER_INT(testName)

/** Register a test to the test manager, but only on particular platforms.
 *  This macro should be used for tests that can never be run on other platforms,
 *  e.g. because they check functionality that is only available on Windows. On
 *  these other platforms, the test is not registered, i.e. it is neither listed
 *  nor reported as skipped. The test case itself still has to be compilable on
 *  all platforms, i.e. platform-specific code requires a preprocessor condition
 *  inside the test case.
 *  If a test only requires an optional feature that could be enabled on the
 *  current platform, use OFTEST_REGISTER() and OFTEST_LOG_SKIPPED() instead.
 *  Please note that the function DCMTK_ADD_TESTS() of the CMake build system
 *  also evaluates the condition, i.e. new conditions have to be added there, too.
 *  The condition WINDOWS is met if _WIN32 is defined, e.g. with Visual Studio or
 *  MinGW. Cygwin is treated like a Unix system, i.e. NOT_WINDOWS is met there.
 *  @param condition platforms on which the test is registered, either WINDOWS or
 *    NOT_WINDOWS (other values cause a compiler error)
 *  @param testName name of the test to register
 */
#define OFTEST_REGISTER_IF(condition, testName) \
    OFTEST_REGISTER_IF_ ## condition(testName)

// internal macros for OFTEST_REGISTER_IF(), don't use yourself! If the condition
// is not met, the class is only declared, i.e. the test is not registered
#ifdef _WIN32
#define OFTEST_REGISTER_IF_WINDOWS(testName) OFTEST_REGISTER(testName)
#define OFTEST_REGISTER_IF_NOT_WINDOWS(testName) OFTEST_CLASS(testName)
#else
#define OFTEST_REGISTER_IF_WINDOWS(testName) OFTEST_CLASS(testName)
#define OFTEST_REGISTER_IF_NOT_WINDOWS(testName) OFTEST_REGISTER(testName)
#endif

/** Macro to define a new test case. Internally this defines a new class
 *  inheriting from OFTestTest.
 *  This is equivalent to OFTEST_FLAGS(testName, EF_None).
 *  @param testName name describing the test
 *  @see OFTEST_FLAGS
 */
#define OFTEST(testName) OFTEST_FLAGS(testName, EF_None)

/** Macro to define a new test case. Internally this defines a new class
 *  inheriting from OFTestTest.
 *  @param testName name describing the test
 *  @param flags flags that should be set for this test (see OFTestTest::E_Flags)
 *  @see OFTEST
 */
#define OFTEST_FLAGS(testName, flags) \
    OFTEST_CLASS(testName); \
    OFTest ## testName::OFTest ## testName() \
    : OFTestTest(#testName, flags) \
    { \
        OFTestManager::instance().addTest(this); \
    } \
    void OFTest ## testName ::run()

/** helper class for OFCHECK_EQUAL_ONCE(), which prevents that the type of the
 *  second argument of OFTestCheckEqual() is used for deducing the template type
 */
template <typename T>
struct OFTestTypeIdentity
{
    /// the type itself
    typedef T type;
};

/** helper function for OFCHECK_EQUAL_ONCE(), should not be used directly.
 *  The type is only deduced from the first argument, i.e. the second argument
 *  is converted to this type by the caller (e.g. an integer literal compared
 *  with a value of type size_t does not cause a warning on signed/unsigned).
 *  @param val1 first value to compare
 *  @param val2 second value to compare
 *  @param file name of the source file where the check is located
 *  @param line line number where the check is located
 */
template <typename T>
void OFTestCheckEqual(const T& val1,
                      const typename OFTestTypeIdentity<T>::type& val2,
                      const char *file,
                      unsigned long int line)
{
    if (val1 != val2)
    {
        OFOStringStream oss;
        oss << "(" << val1 << ") should equal (" << val2 << ")" << OFStringStream_ends;
        OFSTRINGSTREAM_GETOFSTRING(oss, str)
        OFTestManager::instance().currentTest().recordFailure(file, line, str);
    }
}

/** @name macros for checking conditions in tests
 *  These macros can be used for doing various checks in test cases. In case
 *  their check fails, they emit a descriptive message explaining the problem.
 */
///@{

/** Check if a condition is true. Can only be used inside OFTEST().
 *  @param condition condition to check
 */
#define OFCHECK(condition) \
    do { \
        if (!(condition)) \
            OFTestManager::instance().currentTest().recordFailure(__FILE__, __LINE__, #condition); \
    } while (0)

 /** Check if a condition is true. Can only be used inside OFTEST().
  *  @param condition condition to check
  *  @param errorDetails additional error details (string) provided by caller
  */
#define OFCHECK_MSG(condition, errorDetails) \
    do { \
        if (!(condition)) \
            OFTestManager::instance().currentTest().recordFailure(__FILE__, __LINE__, #condition, errorDetails); \
    } while (0)

/** Check if two values are equal. Can only be used inside OFTEST(). Both
 *  arguments must be compatible with OFOStringStream's operator<<.
 *  @warning Both arguments are evaluated a second time if the check fails (in
 *    order to output their values), i.e. they should not have any side effects.
 *    Otherwise, use OFCHECK_EQUAL_ONCE() instead.
 *  @param val1 first value to compare
 *  @param val2 second value to compare
 */
#define OFCHECK_EQUAL(val1, val2) \
    do { \
        if ((val1) != (val2)) { \
            OFOStringStream oss___; \
            oss___ << "(" << (val1) << ") should equal (" << (val2) << ")" << OFStringStream_ends; \
            OFSTRINGSTREAM_GETOFSTRING(oss___, str___) \
            OFTestManager::instance().currentTest().recordFailure(__FILE__, __LINE__, str___); \
        } \
    } while (0)

/** Check if two values are equal, evaluating each argument only once (e.g. for
 *  function calls with side effects). Can only be used inside OFTEST(). Both
 *  arguments must be compatible with OFOStringStream's operator<<, and the
 *  second argument has to be convertible to the type of the first one.
 *  @param val1 first value to compare (usually the value to be checked)
 *  @param val2 second value to compare (usually the expected value)
 */
#define OFCHECK_EQUAL_ONCE(val1, val2) \
    OFTestCheckEqual((val1), (val2), __FILE__, __LINE__)

/** Unconditionally add a failure
 *  @param message string describing the failure
 */
#define OFCHECK_FAIL(message) \
    do { \
        OFOStringStream oss___; \
        oss___ << message << OFStringStream_ends; \
        OFSTRINGSTREAM_GETOFSTRING(oss___, str___) \
        OFTestManager::instance().currentTest().recordFailure(__FILE__, __LINE__, str___); \
    } while (0)

///@}

/** Report that the current test case is skipped because DCMTK was compiled
 *  without support for a particular feature. The message is output as a
 *  warning in the form "DCMTK compiled without FEATURE support, unit test NAME
 *  skipped". Can only be used inside OFTEST(). The test case is counted as
 *  skipped (instead of succeeded), unless a check has failed.
 *  A test case that requires an optional feature should always be compiled and
 *  registered, i.e. the preprocessor condition (e.g. "#ifdef WITH_ZLIB") should
 *  be placed inside the test case, with this macro in the "#else" branch (or the
 *  test case should be defined a second time there, calling only this macro).
 *  Otherwise, the test case would silently disappear from the list of tests.
 *  Please note that CTest reports a test case that outputs this message as
 *  "skipped", even if it failed. Therefore, this macro should only be used if
 *  the test case does not perform any checks at all. Otherwise, use the macro
 *  OFTEST_LOG_PARTIALLY_SKIPPED().
 *  @param feature name of the feature that is not supported, e.g. "thread"
 */
#define OFTEST_LOG_SKIPPED(feature) \
    OFTEST_LOG_SKIPPED_BECAUSE("DCMTK compiled without " << feature << " support")

/** Report that the current test case is skipped for the given reason,
 *  e.g.\ because of a known problem on a particular platform. The message is
 *  output as a warning in the form "REASON, unit test NAME skipped". Can only be
 *  used inside OFTEST(). The test case is counted as skipped (instead of
 *  succeeded), unless a check has failed.
 *  Please note that CTest reports a test case that outputs this message as
 *  "skipped", even if it failed. Therefore, this macro should only be used if
 *  the test case does not perform any checks at all. Otherwise, use the macro
 *  OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE().
 *  @param reason string describing why the test case is skipped, e.g.
 *    "strftime() might crash on this platform"
 */
#define OFTEST_LOG_SKIPPED_BECAUSE(reason) do { \
    OFTEST_LOG_WARN(reason << ", unit test " << getTestName() << " skipped"); \
    markSkipped(); \
} while (0)

/** Report that parts of the current test case are skipped because DCMTK was
 *  compiled without support for a particular feature. The message is output
 *  as a warning in the form "DCMTK compiled without FEATURE support, unit test
 *  NAME partially skipped". Can only be used inside OFTEST().
 *  This macro should only be used if the feature could be enabled on the current
 *  platform. Otherwise, the warning could never be avoided.
 *  @param feature name of the feature that is not supported, e.g. "zlib"
 */
#define OFTEST_LOG_PARTIALLY_SKIPPED(feature) \
    OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE("DCMTK compiled without " << feature << " support")

/** Report that parts of the current test case are skipped for the given
 *  reason, e.g.\ because a required resource is not available at run time.
 *  The message is output as a warning in the form "REASON, unit test NAME
 *  partially skipped". Can only be used inside OFTEST().
 *  @param reason string describing why parts of the test case are skipped,
 *    e.g. "time zone database not available"
 */
#define OFTEST_LOG_PARTIALLY_SKIPPED_BECAUSE(reason) \
    OFTEST_LOG_WARN(reason << ", unit test " << getTestName() << " partially skipped")

#endif
