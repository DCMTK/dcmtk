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
 *  Module:  dcmseg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Tests for loading segmentations without checking values
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */

#include "dcmtk/dcmdata/dctest.h" /* for DCMDATA_REQUIRE_DICTIONARY() */
#include "dcmtk/dcmfg/fgfracon.h"
#include "dcmtk/dcmfg/fgpixmsr.h"
#include "dcmtk/dcmfg/fgplanor.h"
#include "dcmtk/dcmfg/fgplanpo.h"
#include "dcmtk/dcmiod/iodreadcheckguard.h"
#include "dcmtk/dcmseg/segdoc.h"
#include "dcmtk/dcmseg/segment.h"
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

// Number of frames, sufficient for reading with multiple threads
static const Uint32 NUM_FRAMES = 60;

// Create dataset of a segmentation with invalid values on main level, in the
// segment (nested code sequence) and in the per-frame functional groups
static void createInvalidDataset(DcmDataset& dataset)
{
    IODGeneralEquipmentModule::EquipmentInfo eq("OC", "OC_PRODUCT", "OC_DEVICE", "0.1");
    ContentIdentificationMacro ci("1", "LABEL", "DESCRIPTION", "Doe^John");
    DcmSegmentation* seg = NULL;
    OFCHECK(DcmSegmentation::createBinarySegmentation(seg, 2, 4, eq, ci).good());
    OFunique_ptr<DcmSegmentation> segPtr(seg);
    if (!seg)
        return;
    CodeSequenceMacro category("85756007", "SCT", "Tissue");
    CodeSequenceMacro propType("51114001", "SCT", "Artery");
    DcmSegment* segment = NULL;
    Uint16 segNum       = 0;
    OFCHECK(DcmSegment::create(segment, "LABEL", category, propType, DcmSegTypes::SAT_AUTOMATIC, "ALGO").good());
    OFCHECK(seg->addSegment(segment, segNum).good());
    FGPixelMeasures measures;
    OFCHECK(measures.setPixelSpacing("1.0\\1.0").good());
    OFCHECK(measures.setSliceThickness("1.0").good());
    OFCHECK(seg->addForAllFrames(measures).good());
    FGPlaneOrientationPatient planor;
    OFCHECK(planor.setImageOrientationPatient("1.0", "0.0", "0.0", "0.0", "1.0", "0.0").good());
    OFCHECK(seg->addForAllFrames(planor).good());
    Uint8 pixels[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
    for (Uint32 f = 0; f < NUM_FRAMES; ++f)
    {
        FGPlanePosPatient planpo;
        OFCHECK(planpo.setImagePositionPatient("0.0", "0.0", "0.0").good());
        FGFrameContent content;
        OFCHECK(content.setFrameLabel("LABEL").good());
        OFCHECK(content.setDimensionIndexValues(f + 1, 0).good());
        OFVector<FGBase*> groups;
        groups.push_back(&planpo);
        groups.push_back(&content);
        OFCHECK(seg->addFrame(pixels, segNum, groups).good());
    }
    OFCHECK(seg->getSeries().setSeriesNumber("1").good());
    OFCHECK(seg->getFrameOfReference().setFrameOfReferenceUID("1.2.276.0.7230010.3.1.4.0.1").good());
    IODMultiframeDimensionModule& dims = seg->getDimensions();
    OFCHECK(dims.addDimensionIndex(DCM_ImagePositionPatient, "1.2.276.0.7230010.3.1.4.0.2", DCM_PlanePositionSequence).good());
    OFCHECK(seg->writeDataset(dataset).good());

    // Replace some of the values by invalid ones
    OFCHECK(dataset.putAndInsertString(DCM_PatientBirthDate, "INVALID").good());
    DcmItem* item = NULL;
    OFCHECK(dataset.findAndGetSequenceItem(DCM_SegmentSequence, item, 0).good());
    if (item && item->findAndGetSequenceItem(DCM_SegmentedPropertyTypeCodeSequence, item, 0).good())
        OFCHECK(item->putAndInsertString(DCM_CodeValue, "123\\456").good());
    for (Uint32 f = 0; f < NUM_FRAMES; ++f)
    {
        OFCHECK(dataset.findAndGetSequenceItem(DCM_PerFrameFunctionalGroupsSequence, item, OFstatic_cast(long, f)).good());
        if (item && item->findAndGetSequenceItem(DCM_FrameContentSequence, item, 0).good())
            OFCHECK(item->putAndInsertString(DCM_FrameLabel, "LABEL\\WITH\\VM").good());
    }
}

// Check that Frame Label has been read for all frames
static void checkFrameLabels(FGInterface& fg)
{
    OFCHECK_EQUAL(fg.getNumberOfFrames(), NUM_FRAMES);
    for (Uint32 f = 0; f < NUM_FRAMES; ++f)
    {
        FGFrameContent* content = OFstatic_cast(FGFrameContent*, fg.get(f, DcmFGTypes::EFG_FRAMECONTENT));
        OFCHECK(content != NULL);
        OFString label;
        if (content)
        {
            OFCHECK(content->getFrameLabel(label, -1).good());
            OFCHECK_EQUAL(label, "LABEL\\WITH\\VM");
        }
    }
}

// Load a segmentation containing invalid values with one and with multiple
// threads. Invalid values must only be reported if checks are enabled, but the
// same values must be read. Afterwards, checks must always be enabled again, also
// if loading fails.
OFTEST(dcmseg_load_without_value_checks)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    DcmDataset dataset;
    createInvalidDataset(dataset);

    for (int i = 0; i < 4; ++i)
    {
        DcmSegmentation::LoadingFlags flags;
        OFCHECK(flags.m_checkValuesOnRead);
        flags.m_checkValuesOnRead = (i % 2 == 0);
        flags.m_numThreads        = (i < 2) ? 1 : 4;
        WarningCounter warnings;
        DcmSegmentation* seg = NULL;
        OFCHECK(DcmSegmentation::loadDataset(dataset, seg, flags).good());
        OFCHECK(DcmIODReadCheckGuard::checkValues());
        OFunique_ptr<DcmSegmentation> segPtr(seg);
        if (!seg)
            return;

        OFCHECK_EQUAL(warnings.count("PatientBirthDate"), flags.m_checkValuesOnRead ? 1u : 0u);
        OFCHECK_EQUAL(warnings.count("CodeValue"), flags.m_checkValuesOnRead ? 1u : 0u);
        OFCHECK_EQUAL(warnings.count("FrameLabel"), flags.m_checkValuesOnRead ? NUM_FRAMES : 0);

        OFString value;
        OFCHECK(seg->getPatient().getPatientBirthDate(value).good());
        OFCHECK_EQUAL(value, "INVALID");
        DcmSegment* segment = seg->getSegment(1);
        OFCHECK(segment != NULL);
        if (segment)
        {
            OFCHECK(segment->getSegmentedPropertyTypeCode().getCodeValue(value, -1).good());
            OFCHECK_EQUAL(value, "123\\456");
        }
        checkFrameLabels(seg->getFunctionalGroups());
    }

    // Not a segmentation
    DcmDataset empty;
    DcmSegmentation* seg = NULL;
    DcmSegmentation::LoadingFlags flags;
    flags.m_checkValuesOnRead = OFFalse;
    OFCHECK(DcmSegmentation::loadDataset(empty, seg, flags).bad());
    OFCHECK(seg == NULL);
    OFCHECK(DcmIODReadCheckGuard::checkValues());
    flags.clear();
    OFCHECK(flags.m_checkValuesOnRead);
}

// Same for reading functional groups only, using the setting of FGInterface. If
// the caller has already disabled the checks, FGInterface must not enable them.
OFTEST(dcmseg_read_fg_without_value_checks)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    DcmDataset dataset;
    createInvalidDataset(dataset);

    for (int i = 0; i < 6; ++i)
    {
        const OFBool checkFG    = (i % 3 != 1);
        const OFBool checkGuard = (i % 3 != 2);
        FGInterface fg;
        OFCHECK(fg.getValueCheckOnRead());
        fg.setValueCheckOnRead(checkFG);
        OFCHECK_EQUAL(fg.getValueCheckOnRead(), checkFG);
        fg.setUseThreads((i < 3) ? 1 : 4);

        WarningCounter warnings;
        DcmIODReadCheckGuard guard(checkGuard);
        OFCHECK(fg.read(dataset).good());
        OFCHECK_EQUAL(DcmIODReadCheckGuard::checkValues(), checkGuard);
        OFCHECK_EQUAL(warnings.count("FrameLabel"), (checkFG && checkGuard) ? NUM_FRAMES : 0);
        checkFrameLabels(fg);
    }
}
