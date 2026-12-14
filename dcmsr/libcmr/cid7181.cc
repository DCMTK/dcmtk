/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7181_AbstractMultiDimensionalImageModelComponentUnit
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 23:02:29 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7181.h"


// general information on CID 7181 (Abstract Multi-dimensional Image Model Component Unit)
#define CONTEXT_GROUP_NUMBER  "7181"
#define CONTEXT_GROUP_KEYWORD "AbstractMultiDimensionalImageModelComponentUnit"
#define CONTEXT_GROUP_VERSION "20261115"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.918"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7181_CodedEntryStruct
{
    CID7181_AbstractMultiDimensionalImageModelComponentUnit::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7181_CodedEntryStruct StandardCodes[] =
{
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mmHg,                                                  "mm[Hg]",                     "UCUM", "mmHg"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::kPa,                                                   "kPa",                        "UCUM", "kPa"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::PRU,                                                   "[PRU]",                      "UCUM", "P.R.U."},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::WoodU,                                                 "[wood'U]",                   "UCUM", "Wood U"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::dynscm5,                                               "dyn.s.cm-5",                 "UCUM", "dyn.s.cm-5"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::PRUPerM2,                                              "[PRU]/m2",                   "UCUM", "P.R.U./m2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::WoodUPerM2,                                            "[wood'U]/m2",                "UCUM", "Wood U/m2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::dynscm5PerM2,                                          "dyn.s.cm-5/m2",              "UCUM", "dyn.s.cm-5/m2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::cm,                                                    "cm",                         "UCUM", "cm"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mm,                                                    "mm",                         "UCUM", "mm"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::um,                                                    "um",                         "UCUM", "um"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::cm2,                                                   "cm2",                        "UCUM", "cm2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mm2,                                                   "mm2",                        "UCUM", "mm2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::um2,                                                   "um2",                        "UCUM", "um2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::dm3,                                                   "dm3",                        "UCUM", "dm3"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::cm3,                                                   "cm3",                        "UCUM", "cm3"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mm3,                                                   "mm3",                        "UCUM", "mm3"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::um3,                                                   "um3",                        "UCUM", "um3"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueBodyWeight,                     "g/ml{SUVbw}",                "UCUM", "Standardized Uptake Value body weight"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueLeanBodyMassJames,              "g/ml{SUVlbm}",               "UCUM", "Standardized Uptake Value lean body mass (James)"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueLeanBodyMassJames128Multiplier, "g/ml{SUVlbm(James128)}",     "UCUM", "Standardized Uptake Value lean body mass (James 128 multiplier)"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueLeanBodyMassJanma,              "g/ml{SUVlbm(Janma)}",        "UCUM", "Standardized Uptake Value lean body mass (Janma)"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueBodySurfaceArea,                "cm2/ml{SUVbsa}",             "UCUM", "Standardized Uptake Value body surface area"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::StandardizedUptakeValueIdealBodyWeight,                "g/ml{SUVibw}",               "UCUM", "Standardized Uptake Value ideal body weight"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::counts,                                                "{counts}",                   "UCUM", "counts"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::countsPerS,                                            "{counts}/s",                 "UCUM", "counts/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ProportionalToCounts,                                  "{propcounts}",               "UCUM", "Proportional to counts"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ProportionalToCountsPerSecond,                         "{propcounts}/s",             "UCUM", "Proportional to counts per second"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::cm2PerMl,                                              "cm2/ml",                     "UCUM", "cm2/ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Percent,                                               "%",                          "UCUM", "%"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::BqPerMl,                                               "Bq/ml",                      "UCUM", "Bq/ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mgPerMinPerMl,                                         "mg/min/ml",                  "UCUM", "mg/min/ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::umolPerMinPerMl,                                       "umol/min/ml",                "UCUM", "umol/min/ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPerMinPerG,                                          "ml/min/g",                   "UCUM", "ml/min/g"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPerG,                                                "ml/g",                       "UCUM", "ml/g"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::PerCm,                                                 "/cm",                        "UCUM", "/cm"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::umolPerMl,                                             "umol/ml",                    "UCUM", "umol/ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mm2PerS,                                               "mm2/s",                      "UCUM", "mm2/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::um2PerMs,                                              "um2/ms",                     "UCUM", "um2/ms"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::um2PerS,                                               "um2/s",                      "UCUM", "um2/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::_106mm2PerS,                                           "10-6.mm2/s",                 "UCUM", "10-6.mm2/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Gy,                                                    "Gy",                         "UCUM", "Gy"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Sv,                                                    "Sv",                         "UCUM", "Sv"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::noUnits,                                               "1",                          "UCUM", "no units"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ratio,                                                 "{ratio}",                    "UCUM", "ratio"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::HounsfieldUnit,                                        "[hnsf'U]",                   "UCUM", "Hounsfield unit"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Counts,                                                "{counts}",                   "UCUM", "Counts"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::arbitraryUnit,                                         "[arb'U]",                    "UCUM", "arbitrary unit"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ppm,                                                   "[ppm]",                      "UCUM", "ppm"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::cmPerS,                                                "cm/s",                       "UCUM", "cm/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mmPerS,                                                "mm/s",                       "UCUM", "mm/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::dB,                                                    "dB",                         "UCUM", "dB"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Cel,                                                   "Cel",                        "UCUM", "Cel"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPerMin,                                              "ml/min",                     "UCUM", "ml/min"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPerS,                                                "ml/s",                       "UCUM", "ml/s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ms,                                                    "ms",                         "UCUM", "ms"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::s,                                                     "s",                          "UCUM", "s"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::Hz,                                                    "Hz",                         "UCUM", "Hz"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mT,                                                    "mT",                         "UCUM", "mT"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::ParticlesPer100gTissue,                                "{Particles}/(100)g{Tissue}", "UCUM", "Particles/100g tissue"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::sPerMm2,                                               "s/mm2",                      "UCUM", "s/mm2"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPer100gPerMin,                                       "ml/(100)g/min",              "UCUM", "ml/(100)g/min"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mlPer100ml,                                            "ml/(100)ml",                 "UCUM", "ml/(100)ml"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::mmolPerKgWetWeight,                                    "mmol/kg{WetWeight}",         "UCUM", "mmol/kg wet weight"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::PerMin,                                                "/min",                       "UCUM", "/min"},
    {CID7181_AbstractMultiDimensionalImageModelComponentUnit::PerS,                                                  "/s",                         "UCUM", "/s"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7181_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    29, 35, 64, 65, 43, 40, 30, 52, 41, 57, 42,  2,  5, 47, 45, 48,  3,  6,  8,
    49, 11, 28, 22, 15, 51, 14,  4,  7, 18, 23, 20, 21, 19,  1, 58, 31, 61, 62,
    34, 53, 33, 54,  9, 50, 12, 37, 16,  0, 63, 55, 56, 60, 10, 13, 38, 39, 17,
    32, 36, 59, 24, 46, 25, 26, 27, 44
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"UCUM", 0, 66}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7181_AbstractMultiDimensionalImageModelComponentUnit::CID7181_AbstractMultiDimensionalImageModelComponentUnit(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7181_AbstractMultiDimensionalImageModelComponentUnit::CID7181_AbstractMultiDimensionalImageModelComponentUnit(const EnumType selectedValue,
                                                                                                                 const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7181_AbstractMultiDimensionalImageModelComponentUnit::selectValue(const EnumType selectedValue,
                                                                                 const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7181_AbstractMultiDimensionalImageModelComponentUnit::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                                                    DSRCodedEntryValue *foundCodedEntry,
                                                                                    const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7181_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
    if (code != NULL)
    {
        /* return coded entry (if requested), also set enhanced encoding mode (if enabled) */
        if (foundCodedEntry != NULL)
        {
            if (foundCodedEntry->setCode(code->CodeValue, code->CodingSchemeDesignator, code->CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good() && enhancedEncodingMode)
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


void CID7181_AbstractMultiDimensionalImageModelComponentUnit::printCodes(STD_NAMESPACE ostream &stream) const
{
    /* print standard codes */
    stream << "Standard codes:" << OFendl;
    DSRCodedEntryValue codedEntry;
    /* iterate over coded entry list */
    for (size_t i = 0; i < NumberOfStandardCodes; ++i)
    {
        stream << "  ";
        /* print coded entry (if valid) */
        if (codedEntry.setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good())
            codedEntry.print(stream);
        stream << OFendl;
    }
    /* print extended codes */
    DSRContextGroup::printCodes(stream);
}


// static functions

DSRCodedEntryValue CID7181_AbstractMultiDimensionalImageModelComponentUnit::getCodedEntry(const EnumType value,
                                                                                          const OFBool enhancedEncodingMode)
{
    DSRCodedEntryValue codedEntry;
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
    {
        /* set the coded entry, also set enhanced encoding mode (if enabled) */
        if (codedEntry.setCode(StandardCodes[index].CodeValue, StandardCodes[index].CodingSchemeDesignator, StandardCodes[index].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good() && enhancedEncodingMode)
            setEnhancedEncodingMode(codedEntry);
    }
    return codedEntry;
}


OFCondition CID7181_AbstractMultiDimensionalImageModelComponentUnit::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
