/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID218_QuantitativeImageFeature
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid218.h"


// general information on CID 218 (Quantitative Image Feature)
#define CONTEXT_GROUP_NUMBER  "218"
#define CONTEXT_GROUP_NAME    "Quantitative Image Feature"
#define CONTEXT_GROUP_KEYWORD "QuantitativeImageFeature"
#define CONTEXT_GROUP_VERSION "20200920"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.1269"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID218_CodedEntryStruct
{
    CID218_QuantitativeImageFeature::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID218_CodedEntryStruct StandardCodes[] =
{
    {CID218_QuantitativeImageFeature::IntensityHistogramMean,                                 "X6K6",      "IBSI", "Intensity Histogram Mean"},
    {CID218_QuantitativeImageFeature::IntensityHistogramVariance,                             "CH89",      "IBSI", "Intensity Histogram Variance"},
    {CID218_QuantitativeImageFeature::IntensityHistogramSkewness,                             "88K1",      "IBSI", "Intensity Histogram Skewness"},
    {CID218_QuantitativeImageFeature::IntensityHistogramKurtosis,                             "C3I7",      "IBSI", "Intensity Histogram Kurtosis"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMedian,                               "WIFQ",      "IBSI", "Intensity Histogram Median"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMinimumGrayLevel,                     "1PR8",      "IBSI", "Intensity Histogram Minimum Gray Level"},
    {CID218_QuantitativeImageFeature::IntensityHistogram10thPercentile,                       "GPMT",      "IBSI", "Intensity Histogram 10th Percentile"},
    {CID218_QuantitativeImageFeature::IntensityHistogram90thPercentile,                       "OZ0C",      "IBSI", "Intensity Histogram 90th Percentile"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMaximumGrayLevel,                     "3NCY",      "IBSI", "Intensity Histogram Maximum Gray Level"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMode,                                 "AMMC",      "IBSI", "Intensity Histogram Mode"},
    {CID218_QuantitativeImageFeature::IntensityHistogramInterquartileRange,                   "WR0O",      "IBSI", "Intensity Histogram Interquartile Range"},
    {CID218_QuantitativeImageFeature::IntensityHistogramRange,                                "5Z3W",      "IBSI", "Intensity Histogram Range"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMeanAbsoluteDeviation,                "D2ZX",      "IBSI", "Intensity Histogram Mean Absolute Deviation"},
    {CID218_QuantitativeImageFeature::IntensityHistogramRobustMeanAbsoluteDeviation,          "WRZB",      "IBSI", "Intensity Histogram Robust Mean Absolute Deviation"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMedianAbsoluteDeviation,              "4RNL",      "IBSI", "Intensity Histogram Median Absolute Deviation"},
    {CID218_QuantitativeImageFeature::IntensityHistogramCoefficientOfVariation,               "CWYJ",      "IBSI", "Intensity Histogram Coefficient of Variation"},
    {CID218_QuantitativeImageFeature::IntensityHistogramQuartileCoefficientOfDispersion,      "SLWD",      "IBSI", "Intensity Histogram Quartile Coefficient of Dispersion"},
    {CID218_QuantitativeImageFeature::IntensityHistogramEntropy,                              "TLU2",      "IBSI", "Intensity Histogram Entropy"},
    {CID218_QuantitativeImageFeature::IntensityHistogramUniformity,                           "BJ5W",      "IBSI", "Intensity Histogram Uniformity"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMaximumGradient,                      "12CE",      "IBSI", "Intensity Histogram Maximum Gradient"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMaximumGradientGrayLevel,             "8E6O",      "IBSI", "Intensity Histogram Maximum Gradient Gray Level"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMinimumGradient,                      "VQB3",      "IBSI", "Intensity Histogram Minimum Gradient"},
    {CID218_QuantitativeImageFeature::IntensityHistogramMinimumGradientGrayLevel,             "RHQZ",      "IBSI", "Intensity Histogram Minimum Gradient Gray Level"},
    {CID218_QuantitativeImageFeature::JointEntropyOfGLCM,                                     "TU9B",      "IBSI", "Joint Entropy of GLCM"},
    {CID218_QuantitativeImageFeature::RootAngularSecondMomentOfGLCM,                          "126061",    "DCM",  "Root Angular Second Moment of GLCM"},
    {CID218_QuantitativeImageFeature::InverseDifferenceMomentOfGLCM,                          "WF0Z",      "IBSI", "Inverse Difference Moment of GLCM"},
    {CID218_QuantitativeImageFeature::ContrastOfGLCM,                                         "ACUI",      "IBSI", "Contrast of GLCM"},
    {CID218_QuantitativeImageFeature::DissimilarityOfGLCM,                                    "8S9J",      "IBSI", "Dissimilarity of GLCM"},
    {CID218_QuantitativeImageFeature::AngularSecondMomentOfGLCM,                              "8ZQL",      "IBSI", "Angular Second Moment of GLCM"},
    {CID218_QuantitativeImageFeature::CorrelationOfGLCM,                                      "NI2N",      "IBSI", "Correlation of GLCM"},
    {CID218_QuantitativeImageFeature::JointMaximumOfGLCM,                                     "GYBY",      "IBSI", "Joint Maximum of GLCM"},
    {CID218_QuantitativeImageFeature::JointAverageOfGLCM,                                     "60VM",      "IBSI", "Joint Average of GLCM"},
    {CID218_QuantitativeImageFeature::JointVarianceOfGLCM,                                    "UR99",      "IBSI", "Joint Variance of GLCM"},
    {CID218_QuantitativeImageFeature::DifferenceAverageOfGLCM,                                "TF7R",      "IBSI", "Difference Average of GLCM"},
    {CID218_QuantitativeImageFeature::DifferenceVarianceOfGLCM,                               "D3YU",      "IBSI", "Difference Variance of GLCM"},
    {CID218_QuantitativeImageFeature::DifferenceEntropyOfGLCM,                                "NTRS",      "IBSI", "Difference Entropy of GLCM"},
    {CID218_QuantitativeImageFeature::SumAverageOfGLCM,                                       "ZGXS",      "IBSI", "Sum Average of GLCM"},
    {CID218_QuantitativeImageFeature::SumVarianceOfGLCM,                                      "OEEB",      "IBSI", "Sum Variance of GLCM"},
    {CID218_QuantitativeImageFeature::SumEntropyOfGLCM,                                       "P6QZ",      "IBSI", "Sum Entropy of GLCM"},
    {CID218_QuantitativeImageFeature::InverseDifferenceOfGLCM,                                "IB1Z",      "IBSI", "Inverse Difference of GLCM"},
    {CID218_QuantitativeImageFeature::NormalizedInverseDifferenceOfGLCM,                      "NDRX",      "IBSI", "Normalized Inverse Difference of GLCM"},
    {CID218_QuantitativeImageFeature::NormalizedInverseDifferenceMomentOfGLCM,                "1QCO",      "IBSI", "Normalized Inverse Difference Moment of GLCM"},
    {CID218_QuantitativeImageFeature::InverseVarianceOfGLCM,                                  "E8JP",      "IBSI", "Inverse Variance of GLCM"},
    {CID218_QuantitativeImageFeature::AutocorrelationOfGLCM,                                  "QWB0",      "IBSI", "Autocorrelation of GLCM"},
    {CID218_QuantitativeImageFeature::ClusterTendencyOfGLCM,                                  "DG8W",      "IBSI", "Cluster Tendency of GLCM"},
    {CID218_QuantitativeImageFeature::ClusterShadeOfGLCM,                                     "7NFM",      "IBSI", "Cluster Shade of GLCM"},
    {CID218_QuantitativeImageFeature::ClusterProminenceOfGLCM,                                "AE86",      "IBSI", "Cluster Prominence of GLCM"},
    {CID218_QuantitativeImageFeature::FirstMeasureOfInformationCorrelationOfGLCM,             "R8DG",      "IBSI", "First Measure of Information Correlation of GLCM"},
    {CID218_QuantitativeImageFeature::SecondMeasureOfInformationCorrelationOfGLCM,            "JN9H",      "IBSI", "Second Measure of Information Correlation of GLCM"},
    {CID218_QuantitativeImageFeature::ShortRunsEmphasis,                                      "22OV",      "IBSI", "Short Runs Emphasis"},
    {CID218_QuantitativeImageFeature::LongRunsEmphasis,                                       "W4KF",      "IBSI", "Long Runs Emphasis"},
    {CID218_QuantitativeImageFeature::LowGrayLevelRunEmphasis,                                "V3SW",      "IBSI", "Low Gray Level Run Emphasis"},
    {CID218_QuantitativeImageFeature::HighGrayLevelRunEmphasis,                               "G3QZ",      "IBSI", "High Gray Level Run Emphasis"},
    {CID218_QuantitativeImageFeature::ShortRunLowGrayLevelEmphasis,                           "HTZT",      "IBSI", "Short Run Low Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::ShortRunHighGrayLevelEmphasis,                          "GD3A",      "IBSI", "Short Run High Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::LongRunLowGrayLevelEmphasis,                            "IVPO",      "IBSI", "Long Run Low Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::LongRunHighGrayLevelEmphasis,                           "3KUM",      "IBSI", "Long Run High Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::GrayLevelNonuniformityInRuns,                           "R5YN",      "IBSI", "Gray Level Nonuniformity in Runs"},
    {CID218_QuantitativeImageFeature::NormalizedGrayLevelNonuniformityInRuns,                 "OVBL",      "IBSI", "Normalized Gray Level Nonuniformity in Runs"},
    {CID218_QuantitativeImageFeature::RunLengthNonuniformity,                                 "W92Y",      "IBSI", "Run Length Nonuniformity"},
    {CID218_QuantitativeImageFeature::NormalizedRunLengthNonuniformity,                       "IC23",      "IBSI", "Normalized Run Length Nonuniformity"},
    {CID218_QuantitativeImageFeature::RunPercentage,                                          "9ZK5",      "IBSI", "Run Percentage"},
    {CID218_QuantitativeImageFeature::GrayLevelVarianceInRuns,                                "8CE5",      "IBSI", "Gray Level Variance in Runs"},
    {CID218_QuantitativeImageFeature::RunLengthVariance,                                      "SXLW",      "IBSI", "Run Length Variance"},
    {CID218_QuantitativeImageFeature::RunEntropy,                                             "HJ9O",      "IBSI", "Run Entropy"},
    {CID218_QuantitativeImageFeature::SmallZoneEmphasis,                                      "5QRC",      "IBSI", "Small Zone Emphasis"},
    {CID218_QuantitativeImageFeature::LargeZoneEmphasis,                                      "48P8",      "IBSI", "Large Zone Emphasis"},
    {CID218_QuantitativeImageFeature::LowGrayLevelZoneEmphasis,                               "XMSY",      "IBSI", "Low Gray Level Zone Emphasis"},
    {CID218_QuantitativeImageFeature::HighGrayLevelZoneEmphasis,                              "5GN9",      "IBSI", "High Gray Level Zone Emphasis"},
    {CID218_QuantitativeImageFeature::SmallZoneLowGrayLevelEmphasis,                          "5RAI",      "IBSI", "Small Zone Low Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::SmallZoneHighGrayLevelEmphasis,                         "HW1V",      "IBSI", "Small Zone High Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::LargeZoneLowGrayLevelEmphasis,                          "YH51",      "IBSI", "Large Zone Low Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::LargeZoneHighGrayLevelEmphasis,                         "J17V",      "IBSI", "Large Zone High Gray Level Emphasis"},
    {CID218_QuantitativeImageFeature::GrayLevelNonuniformityOfSizeZoneCounts,                 "JNSA",      "IBSI", "Gray Level Nonuniformity of Size Zone Counts"},
    {CID218_QuantitativeImageFeature::NormalizedGrayLevelNonuniformityOfSizeZoneCounts,       "Y1RO",      "IBSI", "Normalized Gray Level Nonuniformity of Size Zone Counts"},
    {CID218_QuantitativeImageFeature::ZoneSizeNonuniformity,                                  "4JP3",      "IBSI", "Zone Size Nonuniformity"},
    {CID218_QuantitativeImageFeature::NormalizedZoneSizeNonuniformity,                        "VB3A",      "IBSI", "Normalized Zone Size Nonuniformity"},
    {CID218_QuantitativeImageFeature::SizeZonePercentage,                                     "P30P",      "IBSI", "Size Zone Percentage"},
    {CID218_QuantitativeImageFeature::GrayLevelVarianceInSizeZones,                           "BYLV",      "IBSI", "Gray Level Variance in Size Zones"},
    {CID218_QuantitativeImageFeature::ZoneSizeVariance,                                       "3NSA",      "IBSI", "Zone Size Variance"},
    {CID218_QuantitativeImageFeature::ZoneSizeEntropy,                                        "GU8N",      "IBSI", "Zone Size Entropy"},
    {CID218_QuantitativeImageFeature::SmallDistanceEmphasis,                                  "0GBI",      "IBSI", "Small Distance Emphasis"},
    {CID218_QuantitativeImageFeature::LargeDistanceEmphasis,                                  "MB4I",      "IBSI", "Large Distance Emphasis"},
    {CID218_QuantitativeImageFeature::LowGreyLevelZoneEmphasis,                               "S1RA",      "IBSI", "Low Grey Level Zone Emphasis"},
    {CID218_QuantitativeImageFeature::HighGreyLevelZoneEmphasis,                              "K26C",      "IBSI", "High Grey Level Zone Emphasis"},
    {CID218_QuantitativeImageFeature::SmallDistanceLowGreyLevelEmphasis,                      "RUVG",      "IBSI", "Small Distance Low Grey Level Emphasis"},
    {CID218_QuantitativeImageFeature::SmallDistanceHighGreyLevelEmphasis,                     "DKNJ",      "IBSI", "Small Distance High Grey Level Emphasis"},
    {CID218_QuantitativeImageFeature::LargeDistanceLowGreyLevelEmphasis,                      "A7WM",      "IBSI", "Large Distance Low Grey Level Emphasis"},
    {CID218_QuantitativeImageFeature::LargeDistanceHighGreyLevelEmphasis,                     "KLTH",      "IBSI", "Large Distance High Grey Level Emphasis"},
    {CID218_QuantitativeImageFeature::GreyLevelNonUniformityOfDistanceZoneCounts,             "VFT7",      "IBSI", "Grey Level Non-uniformity of Distance Zone Counts"},
    {CID218_QuantitativeImageFeature::NormalizedGreyLevelNonUniformityOfDistanceZoneCounts,   "7HP3",      "IBSI", "Normalized Grey Level Non-uniformity of Distance Zone Counts"},
    {CID218_QuantitativeImageFeature::ZoneDistanceNonUniformity,                              "V294",      "IBSI", "Zone Distance Non-uniformity"},
    {CID218_QuantitativeImageFeature::NormalizedZoneDistanceNonUniformity,                    "IATH",      "IBSI", "Normalized Zone Distance Non-uniformity"},
    {CID218_QuantitativeImageFeature::DistanceZonePercentage,                                 "VIWW",      "IBSI", "Distance Zone Percentage"},
    {CID218_QuantitativeImageFeature::GreyLevelVarianceInDistanceZones,                       "QK93",      "IBSI", "Grey Level Variance in Distance Zones"},
    {CID218_QuantitativeImageFeature::ZoneDistanceVariance,                                   "7WT1",      "IBSI", "Zone Distance Variance"},
    {CID218_QuantitativeImageFeature::ZoneDistanceEntropy,                                    "GBDU",      "IBSI", "Zone Distance Entropy"},
    {CID218_QuantitativeImageFeature::CoarsenessOfNGTDM,                                      "QCDE",      "IBSI", "Coarseness of NGTDM"},
    {CID218_QuantitativeImageFeature::ContrastOfNGTDM,                                        "65HE",      "IBSI", "Contrast of NGTDM"},
    {CID218_QuantitativeImageFeature::BusynessOfNGTDM,                                        "NQ30",      "IBSI", "Busyness of NGTDM"},
    {CID218_QuantitativeImageFeature::ComplexityOfNGTDM,                                      "HDEZ",      "IBSI", "Complexity of NGTDM"},
    {CID218_QuantitativeImageFeature::StrengthOfNGTDM,                                        "1X9X",      "IBSI", "Strength of NGTDM"},
    {CID218_QuantitativeImageFeature::LowDependenceEmphasis,                                  "SODN",      "IBSI", "Low dependence emphasis"},
    {CID218_QuantitativeImageFeature::HighDependenceEmphasis,                                 "IMOQ",      "IBSI", "High dependence emphasis"},
    {CID218_QuantitativeImageFeature::LowGreyLevelCountEmphasis,                              "TL9H",      "IBSI", "Low grey level count emphasis"},
    {CID218_QuantitativeImageFeature::HighGreyLevelCountEmphasis,                             "OAE7",      "IBSI", "High grey level count emphasis"},
    {CID218_QuantitativeImageFeature::LowDependenceLowGreyLevelEmphasis,                      "EQ3F",      "IBSI", "Low dependence low grey level emphasis"},
    {CID218_QuantitativeImageFeature::LowDependenceHighGreyLevelEmphasis,                     "JA6D",      "IBSI", "Low dependence high grey level emphasis"},
    {CID218_QuantitativeImageFeature::HighDependenceLowGreyLevelEmphasis,                     "NBZI",      "IBSI", "High dependence low grey level emphasis"},
    {CID218_QuantitativeImageFeature::HighDependenceHighGreyLevelEmphasis,                    "9QMG",      "IBSI", "High dependence high grey level emphasis"},
    {CID218_QuantitativeImageFeature::GreyLevelNonUniformityOfNGLDM,                          "FP8K",      "IBSI", "Grey level non-uniformity of NGLDM"},
    {CID218_QuantitativeImageFeature::NormalizedGreyLevelNonUniformityOfNGLDM,                "5SPA",      "IBSI", "Normalized grey level non-uniformity of NGLDM"},
    {CID218_QuantitativeImageFeature::DependenceCountNonUniformity,                           "Z87G",      "IBSI", "Dependence count non-uniformity"},
    {CID218_QuantitativeImageFeature::DependenceCountNonUniformityNormalized,                 "OKJI",      "IBSI", "Dependence count non-uniformity normalized"},
    {CID218_QuantitativeImageFeature::DependenceCountPercentage,                              "6XV8",      "IBSI", "Dependence count percentage"},
    {CID218_QuantitativeImageFeature::GreyLevelVarianceOfNGLDM,                               "1PFV",      "IBSI", "Grey level variance of NGLDM"},
    {CID218_QuantitativeImageFeature::DependenceCountVariance,                                "DNX2",      "IBSI", "Dependence count variance"},
    {CID218_QuantitativeImageFeature::DependenceCountEntropy,                                 "FCBV",      "IBSI", "Dependence count entropy"},
    {CID218_QuantitativeImageFeature::DependenceCountEnergy,                                  "CAS9",      "IBSI", "Dependence count energy"},
    {CID218_QuantitativeImageFeature::FractalDimension,                                       "126050",    "DCM",  "Fractal Dimension"},
    {CID218_QuantitativeImageFeature::NAcetylaspartate,                                       "115391007", "SCT",  "N-acetylaspartate"},
    {CID218_QuantitativeImageFeature::Citrate,                                                "59351004",  "SCT",  "Citrate"},
    {CID218_QuantitativeImageFeature::Choline,                                                "65123005",  "SCT",  "Choline"},
    {CID218_QuantitativeImageFeature::Creatine,                                               "14804005",  "SCT",  "Creatine"},
    {CID218_QuantitativeImageFeature::CreatineAndCholine,                                     "113094",    "DCM",  "Creatine and Choline"},
    {CID218_QuantitativeImageFeature::Lactate,                                                "83036002",  "SCT",  "Lactate"},
    {CID218_QuantitativeImageFeature::Lipid,                                                  "70106000",  "SCT",  "Lipid"},
    {CID218_QuantitativeImageFeature::LipidAndLactate,                                        "113095",    "DCM",  "Lipid and Lactate"},
    {CID218_QuantitativeImageFeature::GlutamateAndGlutamine,                                  "113080",    "DCM",  "Glutamate and glutamine"},
    {CID218_QuantitativeImageFeature::Glutamine,                                              "25761002",  "SCT",  "Glutamine"},
    {CID218_QuantitativeImageFeature::Tuarine,                                                "10944007",  "SCT",  "Tuarine"},
    {CID218_QuantitativeImageFeature::Inositol,                                               "72164009",  "SCT",  "Inositol"},
    {CID218_QuantitativeImageFeature::CholinePerCreatineRatio,                                "113081",    "DCM",  "Choline/Creatine Ratio"},
    {CID218_QuantitativeImageFeature::NAcetylaspartatePerCreatineRatio,                       "113082",    "DCM",  "N-acetylaspartate/Creatine Ratio"},
    {CID218_QuantitativeImageFeature::NAcetylaspartatePerCholineRatio,                        "113083",    "DCM",  "N-acetylaspartate/Choline Ratio"},
    {CID218_QuantitativeImageFeature::CreatinePlusCholinePerCitrateRatio,                     "113096",    "DCM",  "Creatine+Choline/Citrate Ratio"},
    {CID218_QuantitativeImageFeature::T1,                                                     "113063",    "DCM",  "T1"},
    {CID218_QuantitativeImageFeature::T2,                                                     "113065",    "DCM",  "T2"},
    {CID218_QuantitativeImageFeature::T2Star,                                                 "113064",    "DCM",  "T2*"},
    {CID218_QuantitativeImageFeature::ProtonDensity,                                          "113058",    "DCM",  "Proton Density"},
    {CID218_QuantitativeImageFeature::SpinTaggingPerfusionMRSignalIntensity,                  "110800",    "DCM",  "Spin Tagging Perfusion MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::VelocityEncoded,                                        "113070",    "DCM",  "Velocity encoded"},
    {CID218_QuantitativeImageFeature::TemperatureEncoded,                                     "113067",    "DCM",  "Temperature encoded"},
    {CID218_QuantitativeImageFeature::ContrastAgentAngioMRSignalIntensity,                    "110801",    "DCM",  "Contrast Agent Angio MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::TimeOfFlightAngioMRSignalIntensity,                     "110802",    "DCM",  "Time Of Flight Angio MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::ProtonDensityWeightedMRSignalIntensity,                 "110803",    "DCM",  "Proton Density Weighted MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T1WeightedMRSignalIntensity,                            "110804",    "DCM",  "T1 Weighted MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T2WeightedMRSignalIntensity,                            "110805",    "DCM",  "T2 Weighted MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T2StarWeightedMRSignalIntensity,                        "110806",    "DCM",  "T2* Weighted MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::DiffusionWeighted,                                      "113043",    "DCM",  "Diffusion weighted"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDxxComponent,                        "110810",    "DCM",  "Volumetric Diffusion Dxx Component"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDxyComponent,                        "110811",    "DCM",  "Volumetric Diffusion Dxy Component"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDxzComponent,                        "110812",    "DCM",  "Volumetric Diffusion Dxz Component"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDyyComponent,                        "110813",    "DCM",  "Volumetric Diffusion Dyy Component"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDyzComponent,                        "110814",    "DCM",  "Volumetric Diffusion Dyz Component"},
    {CID218_QuantitativeImageFeature::VolumetricDiffusionDzzComponent,                        "110815",    "DCM",  "Volumetric Diffusion Dzz Component"},
    {CID218_QuantitativeImageFeature::FractionalAnisotropy,                                   "110808",    "DCM",  "Fractional Anisotropy"},
    {CID218_QuantitativeImageFeature::RelativeAnisotropy,                                     "110809",    "DCM",  "Relative Anisotropy"},
    {CID218_QuantitativeImageFeature::VolumeRatio,                                            "113288",    "DCM",  "Volume Ratio"},
    {CID218_QuantitativeImageFeature::ApparentDiffusionCoefficient,                           "113041",    "DCM",  "Apparent Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::DiffusionCoefficient,                                   "113289",    "DCM",  "Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::MonoExponentialApparentDiffusionCoefficient,            "113290",    "DCM",  "Mono-exponential Apparent Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::SlowDiffusionCoefficient,                               "113291",    "DCM",  "Slow Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::FastDiffusionCoefficient,                               "113292",    "DCM",  "Fast Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::FastDiffusionCoefficientFraction,                       "113293",    "DCM",  "Fast Diffusion Coefficient Fraction"},
    {CID218_QuantitativeImageFeature::KurtosisDiffusionCoefficient,                           "113294",    "DCM",  "Kurtosis Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::GammaDistributionScaleParameter,                        "113295",    "DCM",  "Gamma Distribution Scale Parameter"},
    {CID218_QuantitativeImageFeature::GammaDistributionShapeParameter,                        "113296",    "DCM",  "Gamma Distribution Shape Parameter"},
    {CID218_QuantitativeImageFeature::GammaDistributionMode,                                  "113297",    "DCM",  "Gamma Distribution Mode"},
    {CID218_QuantitativeImageFeature::DistributedDiffusionCoefficient,                        "113298",    "DCM",  "Distributed Diffusion Coefficient"},
    {CID218_QuantitativeImageFeature::AnomalousExponentParameter,                             "113299",    "DCM",  "Anomalous Exponent Parameter"},
    {CID218_QuantitativeImageFeature::FieldMapMRSignalIntensity,                              "110807",    "DCM",  "Field Map MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T1WeightedDynamicContrastEnhancedMRSignalIntensity,     "110816",    "DCM",  "T1 Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T2WeightedDynamicContrastEnhancedMRSignalIntensity,     "110817",    "DCM",  "T2 Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::T2StarWeightedDynamicContrastEnhancedMRSignalIntensity, "110818",    "DCM",  "T2* Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID218_QuantitativeImageFeature::BloodOxygenationLevel,                                  "110819",    "DCM",  "Blood Oxygenation Level"},
    {CID218_QuantitativeImageFeature::NuclearMedicineProjectionActivity,                      "110820",    "DCM",  "Nuclear Medicine Projection Activity"},
    {CID218_QuantitativeImageFeature::NuclearMedicineTomographicActivity,                     "110821",    "DCM",  "Nuclear Medicine Tomographic Activity"},
    {CID218_QuantitativeImageFeature::SpatialDisplacementXComponent,                          "110822",    "DCM",  "Spatial Displacement X Component"},
    {CID218_QuantitativeImageFeature::SpatialDisplacementYComponent,                          "110823",    "DCM",  "Spatial Displacement Y Component"},
    {CID218_QuantitativeImageFeature::SpatialDisplacementZComponent,                          "110824",    "DCM",  "Spatial Displacement Z Component"},
    {CID218_QuantitativeImageFeature::HemodynamicResistance,                                  "110825",    "DCM",  "Hemodynamic Resistance"},
    {CID218_QuantitativeImageFeature::IndexedHemodynamicResistance,                           "110826",    "DCM",  "Indexed Hemodynamic Resistance"},
    {CID218_QuantitativeImageFeature::AttenuationCoefficient,                                 "112031",    "DCM",  "Attenuation Coefficient"},
    {CID218_QuantitativeImageFeature::TissueVelocity,                                         "110827",    "DCM",  "Tissue Velocity"},
    {CID218_QuantitativeImageFeature::FlowVelocity,                                           "110828",    "DCM",  "Flow Velocity"},
    {CID218_QuantitativeImageFeature::PowerDoppler,                                           "425704008", "SCT",  "Power Doppler"},
    {CID218_QuantitativeImageFeature::FlowVariance,                                           "110829",    "DCM",  "Flow Variance"},
    {CID218_QuantitativeImageFeature::Elasticity,                                             "110830",    "DCM",  "Elasticity"},
    {CID218_QuantitativeImageFeature::Perfusion,                                              "110831",    "DCM",  "Perfusion"},
    {CID218_QuantitativeImageFeature::SpeedOfSound,                                           "110832",    "DCM",  "Speed of sound"},
    {CID218_QuantitativeImageFeature::UltrasoundAttenuation,                                  "110833",    "DCM",  "Ultrasound Attenuation"},
    {CID218_QuantitativeImageFeature::StudentsTTest,                                          "113068",    "DCM",  "Student's T-test"},
    {CID218_QuantitativeImageFeature::ZScore,                                                 "113071",    "DCM",  "Z-score"},
    {CID218_QuantitativeImageFeature::RCoefficient,                                           "113057",    "DCM",  "R-Coefficient"},
    {CID218_QuantitativeImageFeature::R2Coefficient,                                          "126220",    "DCM",  "R2-Coefficient"},
    {CID218_QuantitativeImageFeature::ChiSquare,                                              "126221",    "DCM",  "Chi-square"},
    {CID218_QuantitativeImageFeature::DW,                                                     "126222",    "DCM",  "D-W"},
    {CID218_QuantitativeImageFeature::AIC,                                                    "126223",    "DCM",  "AIC"},
    {CID218_QuantitativeImageFeature::BIC,                                                    "126224",    "DCM",  "BIC"},
    {CID218_QuantitativeImageFeature::RGBRComponent,                                          "110834",    "DCM",  "RGB R Component"},
    {CID218_QuantitativeImageFeature::RGBGComponent,                                          "110835",    "DCM",  "RGB G Component"},
    {CID218_QuantitativeImageFeature::RGBBComponent,                                          "110836",    "DCM",  "RGB B Component"},
    {CID218_QuantitativeImageFeature::YBR_FULLYComponent,                                     "110837",    "DCM",  "YBR FULL Y Component"},
    {CID218_QuantitativeImageFeature::YBR_FULL_CBComponent,                                   "110838",    "DCM",  "YBR FULL CB Component"},
    {CID218_QuantitativeImageFeature::YBR_FULL_CRComponent,                                   "110839",    "DCM",  "YBR FULL CR Component"},
    {CID218_QuantitativeImageFeature::YBR_PARTIALYComponent,                                  "110840",    "DCM",  "YBR PARTIAL Y Component"},
    {CID218_QuantitativeImageFeature::YBR_PARTIAL_CBComponent,                                "110841",    "DCM",  "YBR PARTIAL CB Component"},
    {CID218_QuantitativeImageFeature::YBR_PARTIAL_CRComponent,                                "110842",    "DCM",  "YBR PARTIAL CR Component"},
    {CID218_QuantitativeImageFeature::YBR_ICTYComponent,                                      "110843",    "DCM",  "YBR ICT Y Component"},
    {CID218_QuantitativeImageFeature::YBR_ICT_CBComponent,                                    "110844",    "DCM",  "YBR ICT CB Component"},
    {CID218_QuantitativeImageFeature::YBR_ICT_CRComponent,                                    "110845",    "DCM",  "YBR ICT CR Component"},
    {CID218_QuantitativeImageFeature::YBR_RCTYComponent,                                      "110846",    "DCM",  "YBR RCT Y Component"},
    {CID218_QuantitativeImageFeature::YBR_RCT_CBComponent,                                    "110847",    "DCM",  "YBR RCT CB Component"},
    {CID218_QuantitativeImageFeature::YBR_RCT_CRComponent,                                    "110848",    "DCM",  "YBR RCT CR Component"},
    {CID218_QuantitativeImageFeature::Echogenicity,                                           "110849",    "DCM",  "Echogenicity"},
    {CID218_QuantitativeImageFeature::XRayAttenuation,                                        "110850",    "DCM",  "X-Ray Attenuation"},
    {CID218_QuantitativeImageFeature::MRSignalIntensity,                                      "110852",    "DCM",  "MR signal intensity"},
    {CID218_QuantitativeImageFeature::BinarySegmentation,                                     "110853",    "DCM",  "Binary Segmentation"},
    {CID218_QuantitativeImageFeature::FractionalProbabilisticSegmentation,                    "110854",    "DCM",  "Fractional Probabilistic Segmentation"},
    {CID218_QuantitativeImageFeature::FractionalOccupancySegmentation,                        "110855",    "DCM",  "Fractional Occupancy Segmentation"},
    {CID218_QuantitativeImageFeature::R1,                                                     "126393",    "DCM",  "R1"},
    {CID218_QuantitativeImageFeature::R2,                                                     "126394",    "DCM",  "R2"},
    {CID218_QuantitativeImageFeature::R2Star,                                                 "126395",    "DCM",  "R2*"},
    {CID218_QuantitativeImageFeature::MagnetizationTransferRatio,                             "113098",    "DCM",  "Magnetization Transfer Ratio"},
    {CID218_QuantitativeImageFeature::MagneticSusceptibility,                                 "126396",    "DCM",  "Magnetic Susceptibility"},
    {CID218_QuantitativeImageFeature::Ktrans,                                                 "126312",    "DCM",  "Ktrans"},
    {CID218_QuantitativeImageFeature::kep,                                                    "126313",    "DCM",  "kep"},
    {CID218_QuantitativeImageFeature::ve,                                                     "126314",    "DCM",  "ve"},
    {CID218_QuantitativeImageFeature::tau_m,                                                  "126330",    "DCM",  "tau_m"},
    {CID218_QuantitativeImageFeature::vp,                                                     "126331",    "DCM",  "vp"},
    {CID218_QuantitativeImageFeature::AbsoluteRegionalBloodFlow,                              "126390",    "DCM",  "Absolute Regional Blood Flow"},
    {CID218_QuantitativeImageFeature::AbsoluteRegionalBloodVolume,                            "126391",    "DCM",  "Absolute Regional Blood Volume"},
    {CID218_QuantitativeImageFeature::RelativeRegionalBloodFlow,                              "126397",    "DCM",  "Relative Regional Blood Flow"},
    {CID218_QuantitativeImageFeature::RelativeRegionalBloodVolume,                            "126398",    "DCM",  "Relative Regional Blood Volume"},
    {CID218_QuantitativeImageFeature::MeanTransitTime,                                        "113052",    "DCM",  "Mean Transit Time"},
    {CID218_QuantitativeImageFeature::TimeToPeak,                                             "113069",    "DCM",  "Time To Peak"},
    {CID218_QuantitativeImageFeature::OxygenExtractionFraction,                               "126392",    "DCM",  "Oxygen Extraction Fraction"},
    {CID218_QuantitativeImageFeature::Tmax,                                                   "113084",    "DCM",  "Tmax"},
    {CID218_QuantitativeImageFeature::IAUC,                                                   "126320",    "DCM",  "IAUC"},
    {CID218_QuantitativeImageFeature::IAUC60,                                                 "126321",    "DCM",  "IAUC60"},
    {CID218_QuantitativeImageFeature::IAUC90,                                                 "126322",    "DCM",  "IAUC90"},
    {CID218_QuantitativeImageFeature::IAUC180,                                                "126323",    "DCM",  "IAUC180"},
    {CID218_QuantitativeImageFeature::IAUCBN,                                                 "126324",    "DCM",  "IAUCBN"},
    {CID218_QuantitativeImageFeature::IAUC60BN,                                               "126325",    "DCM",  "IAUC60BN"},
    {CID218_QuantitativeImageFeature::IAUC90BN,                                               "126326",    "DCM",  "IAUC90BN"},
    {CID218_QuantitativeImageFeature::IAUC180BN,                                              "126327",    "DCM",  "IAUC180BN"},
    {CID218_QuantitativeImageFeature::TimeOfPeakConcentration,                                "126370",    "DCM",  "Time of Peak Concentration"},
    {CID218_QuantitativeImageFeature::TimeOfLeadingHalfPeakConcentration,                     "126372",    "DCM",  "Time of Leading Half-Peak Concentration"},
    {CID218_QuantitativeImageFeature::BolusArrivalTime,                                       "126371",    "DCM",  "Bolus Arrival Time"},
    {CID218_QuantitativeImageFeature::TemporalDerivativeThreshold,                            "126374",    "DCM",  "Temporal Derivative Threshold"},
    {CID218_QuantitativeImageFeature::MaximumSlope,                                           "126375",    "DCM",  "Maximum Slope"},
    {CID218_QuantitativeImageFeature::MaximumDifference,                                      "126376",    "DCM",  "Maximum Difference"},
    {CID218_QuantitativeImageFeature::TracerConcentration,                                    "126377",    "DCM",  "Tracer Concentration"},
    {CID218_QuantitativeImageFeature::StandardizedUptakeValue,                                "126400",    "DCM",  "Standardized Uptake Value"},
    {CID218_QuantitativeImageFeature::SUVbw,                                                  "126401",    "DCM",  "SUVbw"},
    {CID218_QuantitativeImageFeature::SUVlbm,                                                 "126402",    "DCM",  "SUVlbm"},
    {CID218_QuantitativeImageFeature::SUVlbmJames128,                                         "126406",    "DCM",  "SUVlbm(James128)"},
    {CID218_QuantitativeImageFeature::SUVlbmJanma,                                            "126405",    "DCM",  "SUVlbm(Janma)"},
    {CID218_QuantitativeImageFeature::SUVbsa,                                                 "126403",    "DCM",  "SUVbsa"},
    {CID218_QuantitativeImageFeature::SUVibw,                                                 "126404",    "DCM",  "SUVibw"},
    {CID218_QuantitativeImageFeature::AbsorbedDose,                                           "128513",    "DCM",  "Absorbed Dose"},
    {CID218_QuantitativeImageFeature::EquivalentDose,                                         "128512",    "DCM",  "Equivalent Dose"},
    {CID218_QuantitativeImageFeature::Fat,                                                    "256674009", "SCT",  "Fat"},
    {CID218_QuantitativeImageFeature::FatFraction,                                            "129100",    "DCM",  "Fat fraction"},
    {CID218_QuantitativeImageFeature::WaterPerFatInPhase,                                     "129101",    "DCM",  "Water/fat in phase"},
    {CID218_QuantitativeImageFeature::WaterPerFatOutOfPhase,                                  "129102",    "DCM",  "Water/fat out of phase"},
    {CID218_QuantitativeImageFeature::NegativeEnhancementIntegral,                            "113054",    "DCM",  "Negative enhancement integral"},
    {CID218_QuantitativeImageFeature::SignalChange,                                           "113059",    "DCM",  "Signal change"},
    {CID218_QuantitativeImageFeature::SignalToNoise,                                          "113060",    "DCM",  "Signal to noise"},
    {CID218_QuantitativeImageFeature::TimeCourseOfSignal,                                     "113066",    "DCM",  "Time course of signal"},
    {CID218_QuantitativeImageFeature::Water,                                                  "11713004",  "SCT",  "Water"},
    {CID218_QuantitativeImageFeature::WaterFraction,                                          "129103",    "DCM",  "Water fraction"},
    {CID218_QuantitativeImageFeature::RelativeLinearStoppingPower,                            "130086",    "DCM",  "Relative Linear Stopping Power"},
    {CID218_QuantitativeImageFeature::ClassActivation,                                        "130402",    "DCM",  "Class activation"},
    {CID218_QuantitativeImageFeature::GradientWeightedClassActivation,                        "130403",    "DCM",  "Gradient-weighted class activation"},
    {CID218_QuantitativeImageFeature::Saliency,                                               "130404",    "DCM",  "Saliency"},
    {CID218_QuantitativeImageFeature::Length,                                                 "410668003", "SCT",  "Length"},
    {CID218_QuantitativeImageFeature::PathLength,                                             "121211",    "DCM",  "Path length"},
    {CID218_QuantitativeImageFeature::Distance,                                               "121206",    "DCM",  "Distance"},
    {CID218_QuantitativeImageFeature::Width,                                                  "103355008", "SCT",  "Width"},
    {CID218_QuantitativeImageFeature::Depth,                                                  "131197000", "SCT",  "Depth"},
    {CID218_QuantitativeImageFeature::Diameter,                                               "81827009",  "SCT",  "Diameter"},
    {CID218_QuantitativeImageFeature::LongAxis,                                               "103339001", "SCT",  "Long Axis"},
    {CID218_QuantitativeImageFeature::ShortAxis,                                              "103340004", "SCT",  "Short Axis"},
    {CID218_QuantitativeImageFeature::MajorAxis,                                              "131187009", "SCT",  "Major Axis"},
    {CID218_QuantitativeImageFeature::MinorAxis,                                              "131188004", "SCT",  "Minor Axis"},
    {CID218_QuantitativeImageFeature::PerpendicularAxis,                                      "131189007", "SCT",  "Perpendicular Axis"},
    {CID218_QuantitativeImageFeature::Radius,                                                 "131190003", "SCT",  "Radius"},
    {CID218_QuantitativeImageFeature::Perimeter,                                              "131191004", "SCT",  "Perimeter"},
    {CID218_QuantitativeImageFeature::Circumference,                                          "74551000",  "SCT",  "Circumference"},
    {CID218_QuantitativeImageFeature::DiameterOfCircumscribedCircle,                          "131192006", "SCT",  "Diameter of circumscribed circle"},
    {CID218_QuantitativeImageFeature::Height,                                                 "121207",    "DCM",  "Height"},
    {CID218_QuantitativeImageFeature::LineSegmentLength,                                      "121227",    "DCM",  "Line segment length"},
    {CID218_QuantitativeImageFeature::Maximum3DDiameterOfAMesh,                               "L0JK",      "IBSI", "Maximum 3D Diameter of a Mesh"},
    {CID218_QuantitativeImageFeature::MajorAxisIn3DLength,                                    "TDIC",      "IBSI", "Major Axis in 3D Length"},
    {CID218_QuantitativeImageFeature::MinorAxisIn3DLength,                                    "P9VJ",      "IBSI", "Minor Axis in 3D Length"},
    {CID218_QuantitativeImageFeature::LeastAxisIn3DLength,                                    "7J51",      "IBSI", "Least Axis in 3D Length"},
    {CID218_QuantitativeImageFeature::Area,                                                   "42798000",  "SCT",  "Area"},
    {CID218_QuantitativeImageFeature::AreaOfDefinedRegion,                                    "131184002", "SCT",  "Area of defined region"},
    {CID218_QuantitativeImageFeature::SurfaceAreaOfMesh,                                      "C0JK",      "IBSI", "Surface Area of Mesh"},
    {CID218_QuantitativeImageFeature::Volume,                                                 "118565006", "SCT",  "Volume"},
    {CID218_QuantitativeImageFeature::VolumeEstimatedFromSingle2DRegion,                      "121216",    "DCM",  "Volume estimated from single 2D region"},
    {CID218_QuantitativeImageFeature::VolumeEstimatedFromTwoNonCoplanar2DRegions,             "121218",    "DCM",  "Volume estimated from two non-coplanar 2D regions"},
    {CID218_QuantitativeImageFeature::VolumeEstimatedFromThreeOrMoreNonCoplanar2DRegions,     "121217",    "DCM",  "Volume estimated from three or more non-coplanar 2D regions"},
    {CID218_QuantitativeImageFeature::VolumeOfSphere,                                         "121222",    "DCM",  "Volume of sphere"},
    {CID218_QuantitativeImageFeature::VolumeOfEllipsoid,                                      "121221",    "DCM",  "Volume of ellipsoid"},
    {CID218_QuantitativeImageFeature::VolumeOfCircumscribedSphere,                            "121220",    "DCM",  "Volume of circumscribed sphere"},
    {CID218_QuantitativeImageFeature::VolumeOfBoundingThreeDimensionalRegion,                 "121219",    "DCM",  "Volume of bounding three dimensional region"},
    {CID218_QuantitativeImageFeature::VolumeOfMesh,                                           "RNU0",      "IBSI", "Volume of Mesh"},
    {CID218_QuantitativeImageFeature::VolumeFromVoxelSummation,                               "YEKZ",      "IBSI", "Volume from Voxel Summation"},
    {CID218_QuantitativeImageFeature::NumberOfPixels,                                         "130922",    "DCM",  "Number of pixels"},
    {CID218_QuantitativeImageFeature::NumberOfVoxels,                                         "130923",    "DCM",  "Number of voxels"},
    {CID218_QuantitativeImageFeature::SurfaceToVolumeRatio,                                   "2PR5",      "IBSI", "Surface to Volume Ratio"},
    {CID218_QuantitativeImageFeature::Compactness1,                                           "SKGS",      "IBSI", "Compactness 1"},
    {CID218_QuantitativeImageFeature::Compactness2,                                           "BQWJ",      "IBSI", "Compactness 2"},
    {CID218_QuantitativeImageFeature::SphericalDisproportion,                                 "KRCK",      "IBSI", "Spherical Disproportion"},
    {CID218_QuantitativeImageFeature::Sphericity,                                             "QCFX",      "IBSI", "Sphericity"},
    {CID218_QuantitativeImageFeature::Asphericity,                                            "25C7",      "IBSI", "Asphericity"},
    {CID218_QuantitativeImageFeature::CentreOfMassShift,                                      "KLMA",      "IBSI", "Centre of Mass Shift"},
    {CID218_QuantitativeImageFeature::Elongation,                                             "Q3CK",      "IBSI", "Elongation"},
    {CID218_QuantitativeImageFeature::Flatness,                                               "N17B",      "IBSI", "Flatness"},
    {CID218_QuantitativeImageFeature::VolumeDensityInFrameOfReferenceAxisAlignedBoundingBox,  "PBX1",      "IBSI", "Volume Density in Frame of Reference Axis Aligned Bounding Box"},
    {CID218_QuantitativeImageFeature::AreaDensityInFrameOfReferenceAxisAlignedBoundingBox,    "R59B",      "IBSI", "Area Density in Frame of Reference Axis Aligned Bounding Box"},
    {CID218_QuantitativeImageFeature::VolumeDensityInOrientedMinimumBoundingBox,              "ZH1A",      "IBSI", "Volume Density in Oriented Minimum Bounding Box"},
    {CID218_QuantitativeImageFeature::AreaDensityInOrientedMinimumBoundingBox,                "IQYR",      "IBSI", "Area Density in Oriented Minimum Bounding Box"},
    {CID218_QuantitativeImageFeature::VolumeDensityInApproximateEnclosingEllipsoid,           "6BDE",      "IBSI", "Volume Density in Approximate Enclosing Ellipsoid"},
    {CID218_QuantitativeImageFeature::AreaDensityInApproximateEnclosingEllipsoid,             "RDD2",      "IBSI", "Area Density in Approximate Enclosing Ellipsoid"},
    {CID218_QuantitativeImageFeature::VolumeDensityInMinimumVolumeEnclosingEllipsoid,         "SWZ1",      "IBSI", "Volume Density in Minimum Volume Enclosing Ellipsoid"},
    {CID218_QuantitativeImageFeature::AreaDensityInMinimumVolumeEnclosingEllipsoid,           "BRI8",      "IBSI", "Area Density in Minimum Volume Enclosing Ellipsoid"},
    {CID218_QuantitativeImageFeature::VolumeDensityInConvexHull,                              "R3ER",      "IBSI", "Volume Density in Convex Hull"},
    {CID218_QuantitativeImageFeature::AreaDensityInConvexHull,                                "7T7F",      "IBSI", "Area Density in Convex Hull"},
    {CID218_QuantitativeImageFeature::IntegratedIntensity,                                    "99N0",      "IBSI", "Integrated Intensity"},
    {CID218_QuantitativeImageFeature::MoransIIndex,                                           "N365",      "IBSI", "Moran's I Index"},
    {CID218_QuantitativeImageFeature::GearysCMeasure,                                         "NPT7",      "IBSI", "Geary's C Measure"},
    {CID218_QuantitativeImageFeature::CobbAngle,                                              "285285000", "SCT",  "Cobb angle"},
    {CID218_QuantitativeImageFeature::AcetabularAngle,                                        "121224",    "DCM",  "Acetabular angle"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID218_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    140, 143, 144, 145, 146, 147, 148, 171, 156, 157, 150, 151, 152, 153, 154,
    155, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 184, 185, 187,
    188, 189, 190, 191, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210,
    211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 183, 159, 149, 235, 267,
    194, 139, 268, 269, 136, 138, 137, 270, 142, 192, 236, 141, 193, 128, 132,
    133, 134, 238, 124, 127, 135, 224, 158, 160, 161, 162, 163, 164, 165, 166,
    167, 168, 169, 170, 279, 292, 278, 302, 304, 303, 308, 307, 306, 305, 336,
    293, 119,  24, 195, 196, 197, 198, 199, 226, 227, 228, 239, 240, 241, 242,
    243, 244, 245, 246, 229, 230, 247, 249, 248, 250, 251, 252, 253, 231, 232,
    237, 221, 222, 223, 225, 233, 234, 254, 255, 256, 259, 260, 258, 257, 262,
    261, 264, 265, 266, 272, 273, 274, 275, 276, 311, 312,  81,  19, 115,   5,
     41, 101,  49, 318, 313,  56,   8,  79,  66,  75,  14,  68,  65,  69, 111,
     11,  31,  98, 326, 114,  90, 297,  45, 331,  95,   2,  62,  20,  27,  28,
    332, 109,  61,  87,  26,  46,   9,  18, 315, 329,  78, 300,   3, 118,   1,
     15,  12,  34,  44,  86, 116,  42, 106, 117, 110,  52,  96,  54,   6,  80,
     30, 100,  64,  53,  70,  92,  39,  60, 103, 325,  55,  72, 107,  48,  73,
     84, 319,  88, 316, 294,  82, 321, 333, 108,  40,  29, 334,  99,  35, 105,
     37, 113,  58,   7,  77,  38, 296, 322, 320,  97, 317,  94,  43, 330, 323,
     57,  47, 327,  22, 309,  85,  83, 314,  16, 102, 328,  63, 295,  33, 104,
     17,  23,  32,  91,  51,  76,  89,  93,  21,  50,  59,  25,   4,  10,  13,
      0,  67,  74, 310,  71, 112,  36, 324, 283, 284, 280, 130, 120, 271, 301,
    299, 285, 286, 287, 288, 289, 291, 281, 123, 263, 129, 335, 277, 186, 298,
    121, 122, 126, 131, 290, 282, 125
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0,   161},
    {"IBSI", 161, 147},
    {"SCT",  308, 29}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID218_QuantitativeImageFeature::CID218_QuantitativeImageFeature(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID218_QuantitativeImageFeature::CID218_QuantitativeImageFeature(const EnumType selectedValue,
                                                                 const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID218_QuantitativeImageFeature::selectValue(const EnumType selectedValue,
                                                         const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID218_QuantitativeImageFeature::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                            DSRCodedEntryValue *foundCodedEntry,
                                                            const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID218_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID218_QuantitativeImageFeature::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID218_QuantitativeImageFeature::getCodedEntry(const EnumType value,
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


OFCondition CID218_QuantitativeImageFeature::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
