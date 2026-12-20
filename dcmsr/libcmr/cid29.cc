/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID29_AcquisitionModality
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:39 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid29.h"


// general information on CID 29 (Acquisition Modality)
#define CONTEXT_GROUP_NUMBER  "29"
#define CONTEXT_GROUP_NAME    "Acquisition Modality"
#define CONTEXT_GROUP_KEYWORD "AcquisitionModality"
#define CONTEXT_GROUP_VERSION "20231115"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.19"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID29_CodedEntryStruct
{
    CID29_AcquisitionModality::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID29_CodedEntryStruct StandardCodes[] =
{
    {CID29_AcquisitionModality::Autorefraction,                          "AR",      "DCM", "Autorefraction"},
    {CID29_AcquisitionModality::BiomagneticImaging,                      "BI",      "DCM", "Biomagnetic Imaging"},
    {CID29_AcquisitionModality::BoneMineralDensitometry,                 "BMD",     "DCM", "Bone Mineral Densitometry"},
    {CID29_AcquisitionModality::ComputedRadiography,                     "CR",      "DCM", "Computed Radiography"},
    {CID29_AcquisitionModality::ComputedTomography,                      "CT",      "DCM", "Computed Tomography"},
    {CID29_AcquisitionModality::ConfocalMicroscopy,                      "CFM",     "DCM", "Confocal Microscopy"},
    {CID29_AcquisitionModality::Dermoscopy,                              "DMS",     "DCM", "Dermoscopy"},
    {CID29_AcquisitionModality::Diaphanography,                          "DG",      "DCM", "Diaphanography"},
    {CID29_AcquisitionModality::DigitalRadiography,                      "DX",      "DCM", "Digital Radiography"},
    {CID29_AcquisitionModality::Endoscopy,                               "ES",      "DCM", "Endoscopy"},
    {CID29_AcquisitionModality::ExternalCameraPhotography,               "XC",      "DCM", "External-camera Photography"},
    {CID29_AcquisitionModality::GeneralMicroscopy,                       "GM",      "DCM", "General Microscopy"},
    {CID29_AcquisitionModality::IntraOralRadiography,                    "IO",      "DCM", "Intra-oral Radiography"},
    {CID29_AcquisitionModality::IntravascularOpticalCoherenceTomography, "IVOCT",   "DCM", "Intravascular Optical Coherence Tomography"},
    {CID29_AcquisitionModality::IntravascularUltrasound,                 "IVUS",    "DCM", "Intravascular Ultrasound"},
    {CID29_AcquisitionModality::Keratometry,                             "KER",     "DCM", "Keratometry"},
    {CID29_AcquisitionModality::LaserSurfaceScan,                        "LS",      "DCM", "Laser surface scan"},
    {CID29_AcquisitionModality::Lensometry,                              "LEN",     "DCM", "Lensometry"},
    {CID29_AcquisitionModality::MagneticResonance,                       "MR",      "DCM", "Magnetic Resonance"},
    {CID29_AcquisitionModality::Mammography,                             "MG",      "DCM", "Mammography"},
    {CID29_AcquisitionModality::NuclearMedicine,                         "NM",      "DCM", "Nuclear Medicine"},
    {CID29_AcquisitionModality::OphthalmicAxialMeasurements,             "OAM",     "DCM", "Ophthalmic Axial Measurements"},
    {CID29_AcquisitionModality::OphthalmicMapping,                       "OPM",     "DCM", "Ophthalmic Mapping"},
    {CID29_AcquisitionModality::OphthalmicPhotography,                   "OP",      "DCM", "Ophthalmic Photography"},
    {CID29_AcquisitionModality::OphthalmicTomography,                    "OPT",     "DCM", "Ophthalmic Tomography"},
    {CID29_AcquisitionModality::OphthalmicTomographyBScanVolumeAnalysis, "OPTBSV",  "DCM", "Ophthalmic Tomography B-scan Volume Analysis"},
    {CID29_AcquisitionModality::OphthalmicTomographyEnFace,              "OPTENF",  "DCM", "Ophthalmic Tomography En Face"},
    {CID29_AcquisitionModality::OphthalmicVisualField,                   "OPV",     "DCM", "Ophthalmic Visual Field"},
    {CID29_AcquisitionModality::OpticalCoherenceTomography,              "OCT",     "DCM", "Optical Coherence Tomography"},
    {CID29_AcquisitionModality::OpticalSurfaceScanner,                   "OSS",     "DCM", "Optical Surface Scanner"},
    {CID29_AcquisitionModality::PanoramicXRay,                           "PX",      "DCM", "Panoramic X-Ray"},
    {CID29_AcquisitionModality::Photoacoustic,                           "PA",      "DCM", "Photoacoustic"},
    {CID29_AcquisitionModality::PositronEmissionTomography,              "PT",      "DCM", "Positron emission tomography"},
    {CID29_AcquisitionModality::Radiofluoroscopy,                        "RF",      "DCM", "Radiofluoroscopy"},
    {CID29_AcquisitionModality::RadiographicImaging,                     "RG",      "DCM", "Radiographic imaging"},
    {CID29_AcquisitionModality::RTImage,                                 "RTIMAGE", "DCM", "RT Image"},
    {CID29_AcquisitionModality::SlideMicroscopy,                         "SM",      "DCM", "Slide Microscopy"},
    {CID29_AcquisitionModality::SubjectiveRefraction,                    "SRF",     "DCM", "Subjective Refraction"},
    {CID29_AcquisitionModality::Thermography,                            "TG",      "DCM", "Thermography"},
    {CID29_AcquisitionModality::Ultrasound,                              "US",      "DCM", "Ultrasound"},
    {CID29_AcquisitionModality::UltrasoundBoneDensitometry,              "BDUS",    "DCM", "Ultrasound Bone Densitometry"},
    {CID29_AcquisitionModality::VisualAcuity,                            "VA",      "DCM", "Visual Acuity"},
    {CID29_AcquisitionModality::XRayAngiography,                         "XA",      "DCM", "X-Ray Angiography"},
    {CID29_AcquisitionModality::CardiacElectrophysiology,                "EPS",     "DCM", "Cardiac Electrophysiology"},
    {CID29_AcquisitionModality::Electrocardiography,                     "ECG",     "DCM", "Electrocardiography"},
    {CID29_AcquisitionModality::Electroencephalography,                  "EEG",     "DCM", "Electroencephalography"},
    {CID29_AcquisitionModality::Electromyography,                        "EMG",     "DCM", "Electromyography"},
    {CID29_AcquisitionModality::Electrooculography,                      "EOG",     "DCM", "Electrooculography"},
    {CID29_AcquisitionModality::Hemodynamic,                             "HD",      "DCM", "Hemodynamic"},
    {CID29_AcquisitionModality::PositionSensor,                          "POS",     "DCM", "Position Sensor"},
    {CID29_AcquisitionModality::Respiratory,                             "RESP",    "DCM", "Respiratory"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID29_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
     0, 40,  1,  2,  5,  3,  4,  7,  6,  8, 44, 45, 46, 47, 43,  9, 11, 48, 12,
    13, 14, 15, 17, 16, 19, 18, 20, 21, 28, 23, 22, 24, 25, 26, 27, 29, 31, 49,
    32, 30, 50, 33, 34, 35, 36, 37, 38, 39, 41, 42, 10
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 51}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID29_AcquisitionModality::CID29_AcquisitionModality(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID29_AcquisitionModality::CID29_AcquisitionModality(const EnumType selectedValue,
                                                     const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID29_AcquisitionModality::selectValue(const EnumType selectedValue,
                                                   const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID29_AcquisitionModality::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                      DSRCodedEntryValue *foundCodedEntry,
                                                      const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID29_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
    if (code != NULL)
    {
        /* return coded entry (if requested), also set enhanced encoding mode (if enabled) */
        if (foundCodedEntry != NULL)
        {
            if (foundCodedEntry->setCode(code->CodeValue, code->CodingSchemeDesignator, code->CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good() && enhancedEncodingMode)
                setEnhancedEncodingMode(*foundCodedEntry);
        }
        result = SR_EC_CodedEntryInStandardContextGroup;
    }
    /* if not, continue with extended codes */
    if (result.bad())
    {
        result = DSRContextGroup::findCodedEntry(searchForCodedEntry, foundCodedEntry);
        /* tbd: set "enhanced encoding mode" to mark a local/extended version? */
    }
    return result;
}


void CID29_AcquisitionModality::printCodes(STD_NAMESPACE ostream &stream) const
{
    /* print standard codes */
    stream << "Standard codes:" << OFendl;
    DSRCodedEntryValue codedEntry;
    /* iterate over coded entry list */
    for (size_t i = 0; i < NumberOfStandardCodes; ++i)
    {
        stream << "  ";
        /* print coded entry (if valid) */
        if (codedEntry.setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good())
            codedEntry.print(stream);
        stream << OFendl;
    }
    /* print extended codes */
    DSRContextGroup::printCodes(stream);
}


// static functions

DSRCodedEntryValue CID29_AcquisitionModality::getCodedEntry(const EnumType value,
                                                            const OFBool enhancedEncodingMode)
{
    DSRCodedEntryValue codedEntry;
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
    {
        /* set the coded entry, also set enhanced encoding mode (if enabled) */
        if (codedEntry.setCode(StandardCodes[index].CodeValue, StandardCodes[index].CodingSchemeDesignator, StandardCodes[index].CodeMeaning, DSRTypes::CVT_auto, OFFalse /*check*/).good() && enhancedEncodingMode)
            setEnhancedEncodingMode(codedEntry);
    }
    return codedEntry;
}


OFCondition CID29_AcquisitionModality::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
