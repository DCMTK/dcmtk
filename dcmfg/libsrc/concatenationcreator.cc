/*
 *
 *  Copyright (C) 2019-2026, Open Connections GmbH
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
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Class for creating Concatenations
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcpixel.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcvris.h"
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmfg/concatenationcreator.h"
#include "dcmtk/dcmfg/fgtypes.h"
#include "dcmtk/ofstd/ofstd.h"

// Maximum number of instances that make up a Concatenation
const Uint16 ConcatenationCreator::m_MAX_INSTANCES_PER_CONCATENATION = 65535;

/// Maximum number of bytes for uncompressed pixel data (=2^32-2), derived from
/// 32 bit length field of Pixel Data attribute with even length being required.
Uint32 const ConcatenationCreator::m_MAX_PIXEL_DATA_LENGTH = 4294967294UL;


//  --------------------------------- Public API ------------------------------

// Constructor
ConcatenationCreator::ConcatenationCreator()
    : m_configured(OFFalse)
    , m_cfgTransferOwnership(OFFalse)
    , m_cfgNumFramesPerInstance(25)
    , m_numBitsFrame(0)
    , m_srcDataset(OFnullptr)
    , m_srcSOPInstanceUID()
    , m_srcPixelData(OFnullptr)
    , m_VRPixelData(EVR_UN)
    , m_srcPerFrameFG(OFnullptr)
    , m_srcNumFrames(0)
    , m_dstNumInstances(0)
    , m_dstNumFramesPerInstance(0)
    , m_dstNumFramesLastInstance(0)
    , m_dstConcatenationUID()
    , m_dstInstanceNumber("1")
    , m_currentSrcFrame(0)
    , m_currentPerFrameItem(OFnullptr)
    , m_currentInstanceNum(0)
{
}

ConcatenationCreator::~ConcatenationCreator()
{
    clearInput();
}

OFCondition ConcatenationCreator::setCfgInput(DcmItem* srcDataset, OFBool transferOwnership)
{
    // Discard former input (if any)
    clearInput(srcDataset, OFnullptr);

    // Check input parameters
    if (!srcDataset)
        return EC_IllegalParameter;

    // Check pixel data exists and is in native format (i.e. uncompressed)
    OFCondition result = initSrcPixelData(srcDataset, transferOwnership);
    if (result.good())
    {
        m_srcDataset = srcDataset;
        m_cfgTransferOwnership = transferOwnership;
    }

    return result;
}

OFCondition ConcatenationCreator::setCfgInput(DcmItem* srcDataset,
                                              Uint8* pixelData,
                                              size_t pixelDataLength,
                                              OFBool transferOwnership)
{
    // Discard former input (if any)
    clearInput(srcDataset, pixelData);

    // Check input parameters
    if (!pixelData)
        return FG_EC_PixelDataMissing;

    m_srcDataset           = srcDataset;
    m_srcPixelData         = new DcmIODTypes::Frame<Uint8>(pixelData, pixelDataLength);
    m_srcPixelData->setReleaseMemory(transferOwnership);
    m_cfgTransferOwnership = transferOwnership;

    // All fine
    return EC_Normal;
}


OFCondition ConcatenationCreator::setCfgInput(DcmItem* srcDataset,
                                              Uint16* pixelData,
                                              size_t pixelDataLength,
                                              OFBool transferOwnership)
{
    // Discard former input (if any)
    clearInput(srcDataset, pixelData);

    // Check input parameters
    if (!pixelData)
        return FG_EC_PixelDataMissing;

    m_srcDataset           = srcDataset;
    m_srcPixelData         = new DcmIODTypes::Frame<Uint16>(pixelData, pixelDataLength);
    m_srcPixelData->setReleaseMemory(transferOwnership);
    m_cfgTransferOwnership = transferOwnership;

    // All fine
    return EC_Normal;
}


OFCondition ConcatenationCreator::setCfgFramesPerInstance(Uint32 numFramesPerInstance)
{
    // An instance without frames makes no sense (and would lead to a division by zero later)
    if (numFramesPerInstance == 0)
        return EC_IllegalParameter;

    m_cfgNumFramesPerInstance = numFramesPerInstance;
    return EC_Normal;
}

OFBool ConcatenationCreator::setCfgInstanceNumber(const OFString& instanceNumber)
{
    if (DcmIntegerString::checkStringValue(instanceNumber, "1").bad())
        return OFFalse;

    m_dstInstanceNumber = instanceNumber;
    return OFTrue;
}

OFCondition ConcatenationCreator::writeNextInstance(DcmItem& dstDataset)
{
    OFCondition result;
    if (!m_configured)
    {
        result = configureCommon();
        if (result.bad())
        {
            return result;
        }
    }

    // Store number of frames for this instance for later use
    Uint32 numFramesThisInstance = numFramesCurrentDstInstance();
    if (numFramesThisInstance == 0)
    {
        return FG_EC_ConcatenationComplete;
    }

    // Compute position and number of bytes to be copied from source pixel data.
    // The products cannot overflow since configureCommon() made sure that the
    // number of bits of all source frames fits into 64 bits. An instance always
    // starts on a byte boundary of the source pixel data (see configureCommon())
    // but for Bits Allocated = 1 the last byte of the last instance may be only
    // partly occupied, so round up in order not to lose the remaining bits.
    const Uint64 srcPos64                = (m_numBitsFrame * m_currentSrcFrame) / 8;
    const Uint64 numTotalBitsInstance    = m_numBitsFrame * numFramesThisInstance;
    const Uint64 numTotalBytesInstance64 = numTotalBitsInstance / 8 + ((numTotalBitsInstance % 8 != 0) ? 1 : 0);
    // Never read beyond the end of the source pixel data. This is already
    // checked in configureCommon() but the source pixel data could have been
    // replaced since then.
    const size_t srcLength = m_srcPixelData->getLengthInBytes();
    if ((srcPos64 > srcLength) || (numTotalBytesInstance64 > srcLength - srcPos64))
    {
        DCMFG_ERROR("Pixel Data too short: " << srcLength << " bytes present but " << numTotalBytesInstance64
                                             << " bytes required at position " << srcPos64);
        return FG_EC_PixelDataDimensionsInvalid;
    }
    // Casts are safe since both values are not larger than the source buffer
    const size_t srcPos                = OFstatic_cast(size_t, srcPos64);
    const size_t numTotalBytesInstance = OFstatic_cast(size_t, numTotalBytesInstance64);

    // Clone destination dataset from source dataset,
    // Remove pixel data and per-frame functional groups before cloning, and re-insert
    // it again in order to leave the original dataset in unmodified state
    DcmElement* backup1 = m_srcDataset->remove(DCM_PerFrameFunctionalGroupsSequence);
    DcmElement* backup2 = m_srcDataset->remove(DCM_PixelData);
    dstDataset          = *m_srcDataset;
    m_srcDataset->insert(backup1);
    m_srcDataset->insert(backup2);

    // Allocate element/buffer for destination pixel data and other heap memory
    OFunique_ptr<DcmPixelData> dstPixelData(new DcmPixelData(DCM_PixelData));
    OFunique_ptr<DcmSequenceOfItems> dstPerFrameSeq(new DcmSequenceOfItems(DCM_PerFrameFunctionalGroupsSequence));
    if (!dstPixelData || !dstPerFrameSeq)
    {
        return EC_MemoryExhausted;
    }

    void* dstData = NULL;
    // Cast is safe, checked in configureCommon()
    if (m_VRPixelData == EVR_OW)
    {
        // For 16 bit pixel data, use createUint16Array to ensure that the
        // internal current VR is set to OW. Using createUint8Array would set
        // it to OB, which causes byte order issues on big endian platforms.
        Uint16* dstData16 = NULL;
        dstPixelData->createUint16Array(OFstatic_cast(Uint32, numTotalBytesInstance / 2), dstData16);
        dstData = dstData16;
    }
    else
    {
        Uint8* dstData8 = NULL;
        dstPixelData->createUint8Array(OFstatic_cast(Uint32, numTotalBytesInstance), dstData8);
        dstData = dstData8;
    }
    if (!dstData)
    {
        return EC_MemoryExhausted;
    }
    memcpy(dstData, &(OFstatic_cast(Uint8*, m_srcPixelData->getPixelData())[srcPos]), numTotalBytesInstance);
    result = dstDataset.insert(dstPixelData.release());
    if (result.good())
    {
        // Copy per-frame functional groups for the related frames
        for (size_t frameCount = 0; frameCount < numFramesThisInstance; frameCount++)
        {
            // Should never happen since configureCommon() made sure that
            // there is one item for each source frame
            if (m_currentPerFrameItem == NULL)
            {
                DCMFG_ERROR("Not enough items in Per-Frame Functional Groups Sequence while copying frame #"
                            << m_currentSrcFrame + 1 << "/" << m_srcNumFrames);
                result = FG_EC_NotEnoughFrames;
                break;
            }
            DcmItem* newPerFrameItem = OFstatic_cast(DcmItem*, m_currentPerFrameItem->clone());
            if (newPerFrameItem)
            {
                dstPerFrameSeq->insert(newPerFrameItem);
            }
            else
            {
                result = EC_MemoryExhausted;
                break;
            }
            goToNextFrame();
        }
        if (result.good())
        {
            result = dstDataset.insert(dstPerFrameSeq.release());
        }
        if (result.good())
        {
            result = setConcatenationAttributes(dstDataset, numFramesThisInstance);
        }
    }
    if (result.good())
    {
        m_currentInstanceNum++;
    }
    return result;
}

OFCondition ConcatenationCreator::writeNextInstance(const OFFilename& fn)
{
    OFCondition result;
    if (!m_configured)
    {
        result = configureCommon();
        if (result.bad())
        {
            return result;
        }
    }
    DcmFileFormat dcmff;
    result = writeNextInstance(*(dcmff.getDataset()));
    if (result.good())
    {
        result = dcmff.saveFile(fn, EXS_LittleEndianExplicit);
    }
    return result;
}

size_t ConcatenationCreator::getNumInstances()
{
    if (!m_configured)
    {
        OFCondition result = configureCommon();
        if (result.bad())
        {
            DCMFG_ERROR("Unable to compute number of instances for Concatenation, maybe input not initialized?)");
            return 0;
        }
    }
    return m_dstNumInstances;
}

//  --------------------------------- Helpers ------------------------------

void ConcatenationCreator::clearInput(const DcmItem* newDataset, const void* newPixelData)
{
    // Free former input if owned by this class, unless it is about to be set again
    if (m_cfgTransferOwnership && (m_srcDataset != newDataset))
    {
        delete m_srcDataset;
    }
    m_srcDataset = OFnullptr;
    if (m_srcPixelData)
    {
        if (newPixelData && (m_srcPixelData->getPixelData() == newPixelData))
        {
            m_srcPixelData->setReleaseMemory(OFFalse);
        }
        // knows whether to free pixel data or not
        delete m_srcPixelData;
        m_srcPixelData = OFnullptr;
    }
    m_cfgTransferOwnership = OFFalse;

    // Everything derived from the former input in configureCommon() is void
    m_configured               = OFFalse;
    m_numBitsFrame             = 0;
    m_srcSOPInstanceUID.clear();
    m_VRPixelData              = EVR_UN;
    m_srcPerFrameFG            = OFnullptr;
    m_srcNumFrames             = 0;
    m_dstNumInstances          = 0;
    m_dstNumFramesPerInstance  = 0;
    m_dstNumFramesLastInstance = 0;
    m_dstConcatenationUID.clear();
    m_currentSrcFrame          = 0;
    m_currentPerFrameItem      = OFnullptr;
    m_currentInstanceNum       = 0;
}

OFBool ConcatenationCreator::checkSOPClass(DcmItem& srcDataset)
{
    // Check whether the SOP Class is not one of the following:
    // - Ophthalmic Tomography Image Storage
    // - Ophthalmic Optical Coherence Tomography B-Scan Volume Analysis
    // since the standard forbids to make Concatenations of these.
    OFString sopClass;
    srcDataset.findAndGetOFStringArray(DCM_SOPClassUID, sopClass);
    if (sopClass.empty())
        return OFFalse;

    if ((sopClass == UID_OphthalmicTomographyImageStorage)
        || (sopClass == UID_OphthalmicOpticalCoherenceTomographyBscanVolumeAnalysisStorage))
        return OFFalse;

    return OFTrue;
}

OFBool ConcatenationCreator::checkColorModel(DcmItem& srcDataset)
{
    OFString str;
    srcDataset.findAndGetOFStringArray(DCM_PhotometricInterpretation, str);
    if (str.empty())
    {
        DCMFG_ERROR("Photometric Interpretation is missing");
        return OFFalse;
    }
    // Color images are not supported since the frame size computation does
    // not take more than one sample per pixel into account
    if ((str != "MONOCHROME1") && (str != "MONOCHROME2"))
    {
        DCMFG_ERROR("Photometric Interpretation '" << str << "' not supported");
        return OFFalse;
    }

    Uint16 samplesPerPixel = 0;
    if (srcDataset.findAndGetUint16(DCM_SamplesPerPixel, samplesPerPixel).good())
    {
        if (samplesPerPixel != 1)
        {
            DCMFG_ERROR("Samples per Pixel '" << samplesPerPixel << "' not supported (must be 1 if present)");
            return OFFalse;
        }
    }

    Uint16 p;
    if (srcDataset.findAndGetUint16(DCM_PlanarConfiguration, p).good())
    {
        if (p != 0)
        {
            DCMFG_ERROR("Planar Configuration '" << p << "' not supported (must be 0 if present)");
            return OFFalse;
        }
    }

    return OFTrue;
}

OFCondition ConcatenationCreator::setConcatenationAttributes(DcmItem& dstDataset, Uint32 numFramesCurrentInstance)
{
    OFCondition result = dstDataset.putAndInsertOFStringArray(DCM_ConcatenationUID, m_dstConcatenationUID);
    if (result.good())
        result = dstDataset.putAndInsertOFStringArray(DCM_InstanceNumber, m_dstInstanceNumber);
    if (result.good())
        result = dstDataset.putAndInsertUint32(DCM_ConcatenationFrameOffsetNumber,
                                               m_currentInstanceNum * m_dstNumFramesPerInstance);
    if (result.good())
        result = dstDataset.putAndInsertOFStringArray(DCM_SOPInstanceUIDOfConcatenationSource, m_srcSOPInstanceUID);
    if (result.good())
        result = dstDataset.putAndInsertUint16(DCM_InConcatenationNumber, m_currentInstanceNum + 1 /* first is #1 */);
    if (result.good())
    {
        // safe cast since configureCommon() already checks whether m_dstNumInstances is in Uint16 range
        result = dstDataset.putAndInsertUint16(DCM_InConcatenationTotalNumber, OFstatic_cast(Uint16, m_dstNumInstances));
    }
    if (result.good())
    {

        OFStringStream ss;
        ss << numFramesCurrentInstance;
        result = dstDataset.putAndInsertOFStringArray(DCM_NumberOfFrames, ss.str().c_str());
    }
    if (result.good())
    {
        char buf[100];
        dcmGenerateUniqueIdentifier(buf, SITE_INSTANCE_UID_ROOT);
        result = dstDataset.putAndInsertOFStringArray(DCM_SOPInstanceUID, buf);
    }
    return result;
}

OFCondition ConcatenationCreator::goToNextFrame()
{
    // Check whether converter is initialized, and whether frames are left
    if ((m_currentPerFrameItem == NULL) || (m_currentSrcFrame == m_srcNumFrames))
    {
        return FG_EC_NotEnoughFrames;
    }
    else
    {
        m_currentPerFrameItem = OFstatic_cast(DcmItem*, m_srcPerFrameFG->nextInContainer(m_currentPerFrameItem));
        m_currentSrcFrame++;
    }
    return EC_Normal;
}

Uint32 ConcatenationCreator::numFramesCurrentDstInstance()
{
    Uint32 numFrames = 0;
    // Calculate last frame number that will be part of "regular" bucket size
    Uint32 lastRegular = (m_srcNumFrames / m_dstNumFramesPerInstance) * m_dstNumFramesPerInstance - 1;
    if (m_currentSrcFrame == lastRegular + 1)
    {
        numFrames = m_dstNumFramesLastInstance;
    }
    else if (m_currentSrcFrame > lastRegular + 1)
    {
        return 0;
    }
    else
    {
        numFrames = m_dstNumFramesPerInstance;
    }
    return numFrames;
}

OFCondition ConcatenationCreator::configureCommon()
{
    if (!m_srcDataset || !m_srcPixelData)
        return EC_IllegalCall;

    // Check for Shared/Per-Frame Functional Group Sequence
    OFCondition result = m_srcDataset->findAndGetSequence(DCM_PerFrameFunctionalGroupsSequence, m_srcPerFrameFG);
    if (result.bad())
        return FG_EC_NoPerFrameFG;
    if (!m_srcDataset->tagExists(DCM_SharedFunctionalGroupsSequence))
        return FG_EC_NoSharedFG;

    // Check SOP Class allows Concatenations
    if (!checkSOPClass(*m_srcDataset))
        return FG_EC_SOPClassForbidsConcatenations;

    // Check Photometric Interpretation and Planar Configuration
    if (!checkColorModel(*m_srcDataset))
        return FG_EC_UnsupportedPixelDataLayout;

    // Check whether number of frames valid in conversion context
    m_dstNumFramesPerInstance = m_cfgNumFramesPerInstance;
    Sint32 srcNumFrames       = 0;
    result                    = m_srcDataset->findAndGetSint32(DCM_NumberOfFrames, srcNumFrames);
    if (result.bad() || (srcNumFrames <= 1))
        return FG_EC_NotEnoughFrames;
    m_srcNumFrames = OFstatic_cast(Uint32, srcNumFrames); // safe since we checked value before
    if (m_srcNumFrames < m_dstNumFramesPerInstance)
        return FG_EC_NotEnoughFrames;

    // Check pixel data dimensions
    Uint16 bitsAlloc, rows, cols;
    bitsAlloc = rows = cols = 0;
    m_srcDataset->findAndGetUint16(DCM_BitsAllocated, bitsAlloc);
    m_srcDataset->findAndGetUint16(DCM_Rows, rows);
    m_srcDataset->findAndGetUint16(DCM_Columns, cols);
    if ((rows == 0) || (cols == 0))
        return FG_EC_PixelDataDimensionsInvalid;
    // 8, 16 bit and 1 bit (relevant for Segmentation objects) are supported
    if ((bitsAlloc != 16) && (bitsAlloc != 8) && (bitsAlloc != 1))
        return FG_EC_PixelDataDimensionsInvalid;

    // Compute number of bits per frame. Use 64 bit arithmetic since the product
    // can exceed the range of int (and of a 32 bit size_t).
    m_numBitsFrame = OFstatic_cast(Uint64, rows) * cols * bitsAlloc;

    // Check whether the source pixel data is large enough for the number of
    // frames announced, otherwise writeNextInstance() would read beyond the
    // end of the buffer. Frames are stored without padding between them, i.e.
    // for Bits Allocated = 1 only the very last byte may be partly occupied.
    Uint64 numBitsTotal = 0;
    if (!OFStandard::safeMult(m_numBitsFrame, OFstatic_cast(Uint64, m_srcNumFrames), numBitsTotal))
    {
        DCMFG_ERROR("Pixel Data dimensions too large: " << m_srcNumFrames << " frames of " << m_numBitsFrame
                                                        << " bits");
        return FG_EC_PixelDataDimensionsInvalid;
    }
    const Uint64 numBytesTotal = numBitsTotal / 8 + ((numBitsTotal % 8 != 0) ? 1 : 0);
    if (numBytesTotal > m_srcPixelData->getLengthInBytes())
    {
        DCMFG_ERROR("Pixel Data too short: " << m_srcPixelData->getLengthInBytes() << " bytes present but "
                                             << m_srcNumFrames << " frames with a total of " << numBytesTotal
                                             << " bytes announced");
        return FG_EC_PixelDataDimensionsInvalid;
    }

    // If Bits Allocated is 1 (i.e. not 8 or 16), the last byte of the frame can only be
    // partly occupied with bits. Since we work with bytewise memcpy later, make sure that
    // number of bytes per instance (number of frames per instance multiplied by the number
    // of bytes per frame) is dividable by 8. If not, increase number of frames per instance
    // so that number of bytes per instance is dividable by 8.
    if ((m_numBitsFrame * m_dstNumFramesPerInstance ) % 8 != 0)
    {
        size_t newDstNumFramesPerInstance = ((m_dstNumFramesPerInstance / 8) + 1) * 8;
        // if we finally have more destination frames per instance than we have in the source image,
        // just write a single concatenation instance containing all frames from source image
        if (newDstNumFramesPerInstance > m_srcNumFrames)
        {
            newDstNumFramesPerInstance = m_srcNumFrames;
        }
        DCMFG_INFO("Adapting Number of Frames per Instance from " << m_dstNumFramesPerInstance << " to " << newDstNumFramesPerInstance);
        m_dstNumFramesPerInstance = OFstatic_cast(Uint32, newDstNumFramesPerInstance);
    }

    // Remember number of instances to be produced
    Uint32 u32 = m_srcNumFrames / m_dstNumFramesPerInstance;
    m_dstNumFramesLastInstance = m_srcNumFrames % m_dstNumFramesPerInstance;
    if (m_dstNumFramesLastInstance > 0)
    {
        u32++;
    }
    if (u32 > m_MAX_INSTANCES_PER_CONCATENATION)
    {
        DCMFG_ERROR("Too many concatenation instances (" << u32 << "), maximum is " << m_MAX_INSTANCES_PER_CONCATENATION);
        return FG_EC_InvalidData;
    }
    m_dstNumInstances = OFstatic_cast(Uint16, u32); // safe now

    // Check whether number of items in per-frame functional groups is identical to Number of Frames attribute
    if (m_srcNumFrames != m_srcPerFrameFG->card())
    {
        DCMFG_ERROR("Number of Frames attribute does not equal number of items in Per-frame Functional Group Sequence");
        return FG_EC_NotEnoughFrames;
    }


    // Check whether pixel data for one instance stays below 4 GB
    const Uint64 numTotalBitsInstance  = m_numBitsFrame * m_dstNumFramesPerInstance;
    const Uint64 numTotalBytesInstance = numTotalBitsInstance / 8 + ((numTotalBitsInstance % 8 != 0) ? 1 : 0);
    if (numTotalBytesInstance > m_MAX_PIXEL_DATA_LENGTH)
    {
        DCMFG_ERROR("Uncompressed pixel data must not exceed " << m_MAX_PIXEL_DATA_LENGTH << "bytes per concatenation instance");
        return FG_EC_PixelDataDimensionsInvalid;
    }

    if (bitsAlloc <= 8) // 1 or 8 bit
    {
        m_VRPixelData = EVR_OB;
    }
    else
    {
        m_VRPixelData = EVR_OW;
    }
    // Store source SOP Instance UID
    m_srcDataset->findAndGetOFStringArray(DCM_SOPInstanceUID, m_srcSOPInstanceUID);
    if (m_srcSOPInstanceUID.empty())
        return EC_InvalidValue; // better code

    //  Create Concatenation UID
    char buf[65];
    m_dstConcatenationUID = dcmGenerateUniqueIdentifier(buf, SITE_INSTANCE_UID_ROOT);

    // Set initial context, i.e. initialize for first frame
    m_currentPerFrameItem = OFstatic_cast(DcmItem*, m_srcPerFrameFG->nextInContainer(NULL));
    m_currentSrcFrame     = 0;

    m_configured = OFTrue;
    return result;
}


OFCondition ConcatenationCreator::initSrcPixelData(DcmItem* srcDataset, OFBool /* transferOwnership */)
{
    // Check pixel data exists and is in native format (i.e. uncompressed)
    DcmElement* elem = NULL;
    srcDataset->findAndGetElement(DCM_PixelData, elem);
    if (!elem)
        return FG_EC_PixelDataMissing;
    // Only use the generic element interface in the following since the element
    // is not necessarily of type DcmPixelData (e.g. if it has been read with VR "UN")
    if (!elem->canWriteXfer(EXS_LittleEndianExplicit, EXS_LittleEndianExplicit /* ignored */))
        return EC_UnsupportedEncoding;
    size_t pixDataLength = elem->getLength();
    Uint16 bitsAllocated = 0;
    srcDataset->findAndGetUint16(DCM_BitsAllocated, bitsAllocated);
       if ((bitsAllocated != 8) && (bitsAllocated != 16) && (bitsAllocated != 1))
        return FG_EC_UnsupportedPixelDataLayout;

    OFCondition result;
    if (bitsAllocated <= 8)
    {
        Uint8 *pixelData = NULL;
        result = elem->getUint8Array(pixelData);
        if (!pixelData || result.bad())
            return FG_EC_PixelDataMissing;
        m_srcPixelData = new DcmIODTypes::Frame<Uint8>(pixelData, pixDataLength);
    }
    else // bits allocated = 16
    {
        Uint16 *pixelData = NULL;
        result = elem->getUint16Array(pixelData);
        if (!pixelData || result.bad())
            return FG_EC_PixelDataMissing;
        m_srcPixelData = new DcmIODTypes::Frame<Uint16>(pixelData, pixDataLength);
    }
    // The pixel data is part of the source dataset and is freed together with
    // it, i.e. it must never be freed separately
    m_srcPixelData->setReleaseMemory(OFFalse);
    return EC_Normal;
}
