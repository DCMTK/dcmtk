/*
 *
 *  Copyright (C) 2026, Open Connections GmbH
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
 *  Module:  dcmiod
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for disabling value checks while reading
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmiod/iodmacro.h"
#include "dcmtk/dcmiod/iodreadcheckguard.h"
#include "dcmtk/dcmiod/iodutil.h"
#include "dcmtk/dcmiod/modgeneralstudy.h"
#include "dcmtk/dcmiod/modpatient.h"
#include "dcmtk/oflog/appender.h"
#include "dcmtk/oflog/oflog.h"
#include "dcmtk/oflog/spi/logevent.h"
#include "dcmtk/ofstd/oftest.h"

// Appender that counts log messages instead of printing them
class CountingAppender : public dcmtk::log4cplus::Appender
{
public:
    // Destructor, must call destructorImpl()
    ~CountingAppender()
    {
        destructorImpl();
    }
    // Nothing to close
    void close()
    {
    }
    // Return number of messages containing the given text
    size_t count(const char* text) const
    {
        size_t result = 0;
        for (size_t i = 0; i < m_messages.size(); ++i)
        {
            if (m_messages[i].find(text) != OFString_npos)
                ++result;
        }
        return result;
    }

protected:
    // Called by the logger for each message, never by two threads at once
    void append(const dcmtk::log4cplus::spi::InternalLoggingEvent& event)
    {
        m_messages.push_back(event.getMessage().c_str());
    }

private:
    OFVector<OFString> m_messages;
};

// Redirects the warnings of dcmiod to a CountingAppender during its lifetime
class WarningCounter
{
public:
    WarningCounter()
        : m_appender(new CountingAppender())
        , m_pointer(m_appender)
        , m_oldLevel(DCM_dcmiodLogger.getLogLevel())
        , m_oldAdditivity(DCM_dcmiodLogger.getAdditivity())
    {
        DCM_dcmiodLogger.setLogLevel(OFLogger::WARN_LOG_LEVEL);
        DCM_dcmiodLogger.setAdditivity(false);
        DCM_dcmiodLogger.addAppender(m_pointer);
    }
    ~WarningCounter()
    {
        DCM_dcmiodLogger.removeAppender(m_pointer);
        DCM_dcmiodLogger.setAdditivity(m_oldAdditivity);
        DCM_dcmiodLogger.setLogLevel(m_oldLevel);
    }
    size_t count(const char* text) const
    {
        return m_appender->count(text);
    }

private:
    CountingAppender* m_appender;
    dcmtk::log4cplus::SharedAppenderPtr m_pointer;
    dcmtk::log4cplus::LogLevel m_oldLevel;
    bool m_oldAdditivity;
};

// Check that a guard disables the checks, that an inner guard cannot enable them
// again, and that the previous setting is restored when a guard is destroyed.
OFTEST(dcmiod_read_check_guard)
{
    OFCHECK(DcmIODReadCheckGuard::checkValues());
    {
        DcmIODReadCheckGuard enabled(OFTrue);
        OFCHECK(DcmIODReadCheckGuard::checkValues());
        DcmIODReadCheckGuard disabled(OFFalse);
        OFCHECK(!DcmIODReadCheckGuard::checkValues());
        {
            DcmIODReadCheckGuard inner(OFTrue);
            OFCHECK(!DcmIODReadCheckGuard::checkValues());
        }
        OFCHECK(!DcmIODReadCheckGuard::checkValues());
    }
    OFCHECK(DcmIODReadCheckGuard::checkValues());
}

// Read modules and a nested macro containing invalid values with and without
// guard. Invalid values must only be reported without guard, but the same values
// must be read. Missing mandatory attributes and a wrong number of items in a
// sequence must always be reported. Writing must reject the invalid value even
// if a guard exists.
OFTEST(dcmiod_read_check_modules)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    DcmDataset dataset;
    // Invalid date, Study Instance UID (type 1) is missing
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, "INVALID").good());
    // Two values in Code Value, but only one value and only one item permitted
    DcmItem* item = NULL;
    for (int i = 0; i < 2; ++i)
    {
        OFCHECK(dataset.findOrCreateSequenceItem(DCM_ConceptNameCodeSequence, item, -2 /* append */).good());
        if (!item)
            return;
        OFCHECK(item->putAndInsertString(DCM_CodeValue, "123\\456").good());
        OFCHECK(item->putAndInsertString(DCM_CodingSchemeDesignator, "99TEST").good());
        OFCHECK(item->putAndInsertString(DCM_CodeMeaning, "Meaning").good());
    }

    for (int i = 0; i < 2; ++i)
    {
        const OFBool check = (i == 0);
        WarningCounter warnings;
        DcmIODReadCheckGuard guard(check);

        IODPatientModule patient;
        OFCHECK(patient.read(dataset).good());
        IODGeneralStudyModule study;
        OFCHECK(study.read(dataset).good());
        CodeSequenceMacro code;
        OFCondition result;
        DcmIODUtil::readSingleItem(dataset, DCM_ConceptNameCodeSequence, code, "1", "TestModule");
        DcmIODUtil::checkSubSequence(
            result, dataset, DCM_ConceptNameCodeSequence, "1", "1", "TestModule", OFLogger::WARN_LOG_LEVEL);
        OFCHECK(result == EC_ValueMultiplicityViolated);

        OFString value;
        OFCHECK(patient.getPatientBirthDate(value).good());
        OFCHECK_EQUAL(value, "INVALID");
        OFCHECK(code.getCodeValue(value, -1).good());
        OFCHECK_EQUAL(value, "123\\456");

        OFCHECK_EQUAL(warnings.count("PatientBirthDate"), check ? 1u : 0u);
        OFCHECK_EQUAL(warnings.count("CodeValue"), check ? 1u : 0u);
        OFCHECK(warnings.count("StudyInstanceUID (0020,000d) absent") > 0);
        OFCHECK(warnings.count("#items != 1") > 0);

        patient.setValueCheckOnWrite(OFTrue);
        DcmDataset output;
        OFCHECK(patient.write(output).bad());
    }
}
