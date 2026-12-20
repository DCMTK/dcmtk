/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7469_GenericIntensityAndSizeMeasurement
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:41 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7469.h"


// general information on CID 7469 (Generic Intensity and Size Measurement)
#define CONTEXT_GROUP_NUMBER  "7469"
#define CONTEXT_GROUP_NAME    "Generic Intensity and Size Measurement"
#define CONTEXT_GROUP_KEYWORD "GenericIntensityAndSizeMeasurement"
#define CONTEXT_GROUP_VERSION "20240913"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.1003"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7469_CodedEntryStruct
{
    CID7469_GenericIntensityAndSizeMeasurement::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7469_CodedEntryStruct StandardCodes[] =
{
    {CID7469_GenericIntensityAndSizeMeasurement::NAcetylaspartate,                                       "115391007", "SCT",  "N-acetylaspartate"},
    {CID7469_GenericIntensityAndSizeMeasurement::Citrate,                                                "59351004",  "SCT",  "Citrate"},
    {CID7469_GenericIntensityAndSizeMeasurement::Choline,                                                "65123005",  "SCT",  "Choline"},
    {CID7469_GenericIntensityAndSizeMeasurement::Creatine,                                               "14804005",  "SCT",  "Creatine"},
    {CID7469_GenericIntensityAndSizeMeasurement::CreatineAndCholine,                                     "113094",    "DCM",  "Creatine and Choline"},
    {CID7469_GenericIntensityAndSizeMeasurement::Lactate,                                                "83036002",  "SCT",  "Lactate"},
    {CID7469_GenericIntensityAndSizeMeasurement::Lipid,                                                  "70106000",  "SCT",  "Lipid"},
    {CID7469_GenericIntensityAndSizeMeasurement::LipidAndLactate,                                        "113095",    "DCM",  "Lipid and Lactate"},
    {CID7469_GenericIntensityAndSizeMeasurement::GlutamateAndGlutamine,                                  "113080",    "DCM",  "Glutamate and glutamine"},
    {CID7469_GenericIntensityAndSizeMeasurement::Glutamine,                                              "25761002",  "SCT",  "Glutamine"},
    {CID7469_GenericIntensityAndSizeMeasurement::Tuarine,                                                "10944007",  "SCT",  "Tuarine"},
    {CID7469_GenericIntensityAndSizeMeasurement::Inositol,                                               "72164009",  "SCT",  "Inositol"},
    {CID7469_GenericIntensityAndSizeMeasurement::CholinePerCreatineRatio,                                "113081",    "DCM",  "Choline/Creatine Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::NAcetylaspartatePerCreatineRatio,                       "113082",    "DCM",  "N-acetylaspartate/Creatine Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::NAcetylaspartatePerCholineRatio,                        "113083",    "DCM",  "N-acetylaspartate/Choline Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::CreatinePlusCholinePerCitrateRatio,                     "113096",    "DCM",  "Creatine+Choline/Citrate Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::T1,                                                     "113063",    "DCM",  "T1"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2,                                                     "113065",    "DCM",  "T2"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2Star,                                                 "113064",    "DCM",  "T2*"},
    {CID7469_GenericIntensityAndSizeMeasurement::ProtonDensity,                                          "113058",    "DCM",  "Proton Density"},
    {CID7469_GenericIntensityAndSizeMeasurement::SpinTaggingPerfusionMRSignalIntensity,                  "110800",    "DCM",  "Spin Tagging Perfusion MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::VelocityEncoded,                                        "113070",    "DCM",  "Velocity encoded"},
    {CID7469_GenericIntensityAndSizeMeasurement::TemperatureEncoded,                                     "113067",    "DCM",  "Temperature encoded"},
    {CID7469_GenericIntensityAndSizeMeasurement::ContrastAgentAngioMRSignalIntensity,                    "110801",    "DCM",  "Contrast Agent Angio MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::TimeOfFlightAngioMRSignalIntensity,                     "110802",    "DCM",  "Time Of Flight Angio MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::ProtonDensityWeightedMRSignalIntensity,                 "110803",    "DCM",  "Proton Density Weighted MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T1WeightedMRSignalIntensity,                            "110804",    "DCM",  "T1 Weighted MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2WeightedMRSignalIntensity,                            "110805",    "DCM",  "T2 Weighted MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2StarWeightedMRSignalIntensity,                        "110806",    "DCM",  "T2* Weighted MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::DiffusionWeighted,                                      "113043",    "DCM",  "Diffusion weighted"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDxxComponent,                        "110810",    "DCM",  "Volumetric Diffusion Dxx Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDxyComponent,                        "110811",    "DCM",  "Volumetric Diffusion Dxy Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDxzComponent,                        "110812",    "DCM",  "Volumetric Diffusion Dxz Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDyyComponent,                        "110813",    "DCM",  "Volumetric Diffusion Dyy Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDyzComponent,                        "110814",    "DCM",  "Volumetric Diffusion Dyz Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumetricDiffusionDzzComponent,                        "110815",    "DCM",  "Volumetric Diffusion Dzz Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::FractionalAnisotropy,                                   "110808",    "DCM",  "Fractional Anisotropy"},
    {CID7469_GenericIntensityAndSizeMeasurement::RelativeAnisotropy,                                     "110809",    "DCM",  "Relative Anisotropy"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeRatio,                                            "113288",    "DCM",  "Volume Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::ApparentDiffusionCoefficient,                           "113041",    "DCM",  "Apparent Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::DiffusionCoefficient,                                   "113289",    "DCM",  "Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::MonoExponentialApparentDiffusionCoefficient,            "113290",    "DCM",  "Mono-exponential Apparent Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::SlowDiffusionCoefficient,                               "113291",    "DCM",  "Slow Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::FastDiffusionCoefficient,                               "113292",    "DCM",  "Fast Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::FastDiffusionCoefficientFraction,                       "113293",    "DCM",  "Fast Diffusion Coefficient Fraction"},
    {CID7469_GenericIntensityAndSizeMeasurement::KurtosisDiffusionCoefficient,                           "113294",    "DCM",  "Kurtosis Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::GammaDistributionScaleParameter,                        "113295",    "DCM",  "Gamma Distribution Scale Parameter"},
    {CID7469_GenericIntensityAndSizeMeasurement::GammaDistributionShapeParameter,                        "113296",    "DCM",  "Gamma Distribution Shape Parameter"},
    {CID7469_GenericIntensityAndSizeMeasurement::GammaDistributionMode,                                  "113297",    "DCM",  "Gamma Distribution Mode"},
    {CID7469_GenericIntensityAndSizeMeasurement::DistributedDiffusionCoefficient,                        "113298",    "DCM",  "Distributed Diffusion Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::AnomalousExponentParameter,                             "113299",    "DCM",  "Anomalous Exponent Parameter"},
    {CID7469_GenericIntensityAndSizeMeasurement::FieldMapMRSignalIntensity,                              "110807",    "DCM",  "Field Map MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T1WeightedDynamicContrastEnhancedMRSignalIntensity,     "110816",    "DCM",  "T1 Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2WeightedDynamicContrastEnhancedMRSignalIntensity,     "110817",    "DCM",  "T2 Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::T2StarWeightedDynamicContrastEnhancedMRSignalIntensity, "110818",    "DCM",  "T2* Weighted Dynamic Contrast Enhanced MR Signal Intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::BloodOxygenationLevel,                                  "110819",    "DCM",  "Blood Oxygenation Level"},
    {CID7469_GenericIntensityAndSizeMeasurement::NuclearMedicineProjectionActivity,                      "110820",    "DCM",  "Nuclear Medicine Projection Activity"},
    {CID7469_GenericIntensityAndSizeMeasurement::NuclearMedicineTomographicActivity,                     "110821",    "DCM",  "Nuclear Medicine Tomographic Activity"},
    {CID7469_GenericIntensityAndSizeMeasurement::SpatialDisplacementXComponent,                          "110822",    "DCM",  "Spatial Displacement X Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::SpatialDisplacementYComponent,                          "110823",    "DCM",  "Spatial Displacement Y Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::SpatialDisplacementZComponent,                          "110824",    "DCM",  "Spatial Displacement Z Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::HemodynamicResistance,                                  "110825",    "DCM",  "Hemodynamic Resistance"},
    {CID7469_GenericIntensityAndSizeMeasurement::IndexedHemodynamicResistance,                           "110826",    "DCM",  "Indexed Hemodynamic Resistance"},
    {CID7469_GenericIntensityAndSizeMeasurement::AttenuationCoefficient,                                 "112031",    "DCM",  "Attenuation Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::TissueVelocity,                                         "110827",    "DCM",  "Tissue Velocity"},
    {CID7469_GenericIntensityAndSizeMeasurement::FlowVelocity,                                           "110828",    "DCM",  "Flow Velocity"},
    {CID7469_GenericIntensityAndSizeMeasurement::PowerDoppler,                                           "425704008", "SCT",  "Power Doppler"},
    {CID7469_GenericIntensityAndSizeMeasurement::FlowVariance,                                           "110829",    "DCM",  "Flow Variance"},
    {CID7469_GenericIntensityAndSizeMeasurement::Elasticity,                                             "110830",    "DCM",  "Elasticity"},
    {CID7469_GenericIntensityAndSizeMeasurement::Perfusion,                                              "110831",    "DCM",  "Perfusion"},
    {CID7469_GenericIntensityAndSizeMeasurement::SpeedOfSound,                                           "110832",    "DCM",  "Speed of sound"},
    {CID7469_GenericIntensityAndSizeMeasurement::UltrasoundAttenuation,                                  "110833",    "DCM",  "Ultrasound Attenuation"},
    {CID7469_GenericIntensityAndSizeMeasurement::StudentsTTest,                                          "113068",    "DCM",  "Student's T-test"},
    {CID7469_GenericIntensityAndSizeMeasurement::ZScore,                                                 "113071",    "DCM",  "Z-score"},
    {CID7469_GenericIntensityAndSizeMeasurement::RCoefficient,                                           "113057",    "DCM",  "R-Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::R2Coefficient,                                          "126220",    "DCM",  "R2-Coefficient"},
    {CID7469_GenericIntensityAndSizeMeasurement::ChiSquare,                                              "126221",    "DCM",  "Chi-square"},
    {CID7469_GenericIntensityAndSizeMeasurement::DW,                                                     "126222",    "DCM",  "D-W"},
    {CID7469_GenericIntensityAndSizeMeasurement::AIC,                                                    "126223",    "DCM",  "AIC"},
    {CID7469_GenericIntensityAndSizeMeasurement::BIC,                                                    "126224",    "DCM",  "BIC"},
    {CID7469_GenericIntensityAndSizeMeasurement::RGBRComponent,                                          "110834",    "DCM",  "RGB R Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::RGBGComponent,                                          "110835",    "DCM",  "RGB G Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::RGBBComponent,                                          "110836",    "DCM",  "RGB B Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_FULLYComponent,                                     "110837",    "DCM",  "YBR FULL Y Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_FULL_CBComponent,                                   "110838",    "DCM",  "YBR FULL CB Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_FULL_CRComponent,                                   "110839",    "DCM",  "YBR FULL CR Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_PARTIALYComponent,                                  "110840",    "DCM",  "YBR PARTIAL Y Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_PARTIAL_CBComponent,                                "110841",    "DCM",  "YBR PARTIAL CB Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_PARTIAL_CRComponent,                                "110842",    "DCM",  "YBR PARTIAL CR Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_ICTYComponent,                                      "110843",    "DCM",  "YBR ICT Y Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_ICT_CBComponent,                                    "110844",    "DCM",  "YBR ICT CB Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_ICT_CRComponent,                                    "110845",    "DCM",  "YBR ICT CR Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_RCTYComponent,                                      "110846",    "DCM",  "YBR RCT Y Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_RCT_CBComponent,                                    "110847",    "DCM",  "YBR RCT CB Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::YBR_RCT_CRComponent,                                    "110848",    "DCM",  "YBR RCT CR Component"},
    {CID7469_GenericIntensityAndSizeMeasurement::Echogenicity,                                           "110849",    "DCM",  "Echogenicity"},
    {CID7469_GenericIntensityAndSizeMeasurement::XRayAttenuation,                                        "110850",    "DCM",  "X-Ray Attenuation"},
    {CID7469_GenericIntensityAndSizeMeasurement::MRSignalIntensity,                                      "110852",    "DCM",  "MR signal intensity"},
    {CID7469_GenericIntensityAndSizeMeasurement::BinarySegmentation,                                     "110853",    "DCM",  "Binary Segmentation"},
    {CID7469_GenericIntensityAndSizeMeasurement::FractionalProbabilisticSegmentation,                    "110854",    "DCM",  "Fractional Probabilistic Segmentation"},
    {CID7469_GenericIntensityAndSizeMeasurement::FractionalOccupancySegmentation,                        "110855",    "DCM",  "Fractional Occupancy Segmentation"},
    {CID7469_GenericIntensityAndSizeMeasurement::R1,                                                     "126393",    "DCM",  "R1"},
    {CID7469_GenericIntensityAndSizeMeasurement::R2,                                                     "126394",    "DCM",  "R2"},
    {CID7469_GenericIntensityAndSizeMeasurement::R2Star,                                                 "126395",    "DCM",  "R2*"},
    {CID7469_GenericIntensityAndSizeMeasurement::MagnetizationTransferRatio,                             "113098",    "DCM",  "Magnetization Transfer Ratio"},
    {CID7469_GenericIntensityAndSizeMeasurement::MagneticSusceptibility,                                 "126396",    "DCM",  "Magnetic Susceptibility"},
    {CID7469_GenericIntensityAndSizeMeasurement::Ktrans,                                                 "126312",    "DCM",  "Ktrans"},
    {CID7469_GenericIntensityAndSizeMeasurement::kep,                                                    "126313",    "DCM",  "kep"},
    {CID7469_GenericIntensityAndSizeMeasurement::ve,                                                     "126314",    "DCM",  "ve"},
    {CID7469_GenericIntensityAndSizeMeasurement::tau_m,                                                  "126330",    "DCM",  "tau_m"},
    {CID7469_GenericIntensityAndSizeMeasurement::vp,                                                     "126331",    "DCM",  "vp"},
    {CID7469_GenericIntensityAndSizeMeasurement::AbsoluteRegionalBloodFlow,                              "126390",    "DCM",  "Absolute Regional Blood Flow"},
    {CID7469_GenericIntensityAndSizeMeasurement::AbsoluteRegionalBloodVolume,                            "126391",    "DCM",  "Absolute Regional Blood Volume"},
    {CID7469_GenericIntensityAndSizeMeasurement::RelativeRegionalBloodFlow,                              "126397",    "DCM",  "Relative Regional Blood Flow"},
    {CID7469_GenericIntensityAndSizeMeasurement::RelativeRegionalBloodVolume,                            "126398",    "DCM",  "Relative Regional Blood Volume"},
    {CID7469_GenericIntensityAndSizeMeasurement::MeanTransitTime,                                        "113052",    "DCM",  "Mean Transit Time"},
    {CID7469_GenericIntensityAndSizeMeasurement::TimeToPeak,                                             "113069",    "DCM",  "Time To Peak"},
    {CID7469_GenericIntensityAndSizeMeasurement::OxygenExtractionFraction,                               "126392",    "DCM",  "Oxygen Extraction Fraction"},
    {CID7469_GenericIntensityAndSizeMeasurement::Tmax,                                                   "113084",    "DCM",  "Tmax"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC,                                                   "126320",    "DCM",  "IAUC"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC60,                                                 "126321",    "DCM",  "IAUC60"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC90,                                                 "126322",    "DCM",  "IAUC90"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC180,                                                "126323",    "DCM",  "IAUC180"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUCBN,                                                 "126324",    "DCM",  "IAUCBN"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC60BN,                                               "126325",    "DCM",  "IAUC60BN"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC90BN,                                               "126326",    "DCM",  "IAUC90BN"},
    {CID7469_GenericIntensityAndSizeMeasurement::IAUC180BN,                                              "126327",    "DCM",  "IAUC180BN"},
    {CID7469_GenericIntensityAndSizeMeasurement::TimeOfPeakConcentration,                                "126370",    "DCM",  "Time of Peak Concentration"},
    {CID7469_GenericIntensityAndSizeMeasurement::TimeOfLeadingHalfPeakConcentration,                     "126372",    "DCM",  "Time of Leading Half-Peak Concentration"},
    {CID7469_GenericIntensityAndSizeMeasurement::BolusArrivalTime,                                       "126371",    "DCM",  "Bolus Arrival Time"},
    {CID7469_GenericIntensityAndSizeMeasurement::TemporalDerivativeThreshold,                            "126374",    "DCM",  "Temporal Derivative Threshold"},
    {CID7469_GenericIntensityAndSizeMeasurement::MaximumSlope,                                           "126375",    "DCM",  "Maximum Slope"},
    {CID7469_GenericIntensityAndSizeMeasurement::MaximumDifference,                                      "126376",    "DCM",  "Maximum Difference"},
    {CID7469_GenericIntensityAndSizeMeasurement::TracerConcentration,                                    "126377",    "DCM",  "Tracer Concentration"},
    {CID7469_GenericIntensityAndSizeMeasurement::StandardizedUptakeValue,                                "126400",    "DCM",  "Standardized Uptake Value"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVbw,                                                  "126401",    "DCM",  "SUVbw"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVlbm,                                                 "126402",    "DCM",  "SUVlbm"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVlbmJames128,                                         "126406",    "DCM",  "SUVlbm(James128)"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVlbmJanma,                                            "126405",    "DCM",  "SUVlbm(Janma)"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVbsa,                                                 "126403",    "DCM",  "SUVbsa"},
    {CID7469_GenericIntensityAndSizeMeasurement::SUVibw,                                                 "126404",    "DCM",  "SUVibw"},
    {CID7469_GenericIntensityAndSizeMeasurement::AbsorbedDose,                                           "128513",    "DCM",  "Absorbed Dose"},
    {CID7469_GenericIntensityAndSizeMeasurement::EquivalentDose,                                         "128512",    "DCM",  "Equivalent Dose"},
    {CID7469_GenericIntensityAndSizeMeasurement::Fat,                                                    "256674009", "SCT",  "Fat"},
    {CID7469_GenericIntensityAndSizeMeasurement::FatFraction,                                            "129100",    "DCM",  "Fat fraction"},
    {CID7469_GenericIntensityAndSizeMeasurement::WaterPerFatInPhase,                                     "129101",    "DCM",  "Water/fat in phase"},
    {CID7469_GenericIntensityAndSizeMeasurement::WaterPerFatOutOfPhase,                                  "129102",    "DCM",  "Water/fat out of phase"},
    {CID7469_GenericIntensityAndSizeMeasurement::NegativeEnhancementIntegral,                            "113054",    "DCM",  "Negative enhancement integral"},
    {CID7469_GenericIntensityAndSizeMeasurement::SignalChange,                                           "113059",    "DCM",  "Signal change"},
    {CID7469_GenericIntensityAndSizeMeasurement::SignalToNoise,                                          "113060",    "DCM",  "Signal to noise"},
    {CID7469_GenericIntensityAndSizeMeasurement::TimeCourseOfSignal,                                     "113066",    "DCM",  "Time course of signal"},
    {CID7469_GenericIntensityAndSizeMeasurement::Water,                                                  "11713004",  "SCT",  "Water"},
    {CID7469_GenericIntensityAndSizeMeasurement::WaterFraction,                                          "129103",    "DCM",  "Water fraction"},
    {CID7469_GenericIntensityAndSizeMeasurement::RelativeLinearStoppingPower,                            "130086",    "DCM",  "Relative Linear Stopping Power"},
    {CID7469_GenericIntensityAndSizeMeasurement::ClassActivation,                                        "130402",    "DCM",  "Class activation"},
    {CID7469_GenericIntensityAndSizeMeasurement::GradientWeightedClassActivation,                        "130403",    "DCM",  "Gradient-weighted class activation"},
    {CID7469_GenericIntensityAndSizeMeasurement::Saliency,                                               "130404",    "DCM",  "Saliency"},
    {CID7469_GenericIntensityAndSizeMeasurement::Length,                                                 "410668003", "SCT",  "Length"},
    {CID7469_GenericIntensityAndSizeMeasurement::PathLength,                                             "121211",    "DCM",  "Path length"},
    {CID7469_GenericIntensityAndSizeMeasurement::Distance,                                               "121206",    "DCM",  "Distance"},
    {CID7469_GenericIntensityAndSizeMeasurement::Width,                                                  "103355008", "SCT",  "Width"},
    {CID7469_GenericIntensityAndSizeMeasurement::Depth,                                                  "131197000", "SCT",  "Depth"},
    {CID7469_GenericIntensityAndSizeMeasurement::Diameter,                                               "81827009",  "SCT",  "Diameter"},
    {CID7469_GenericIntensityAndSizeMeasurement::LongAxis,                                               "103339001", "SCT",  "Long Axis"},
    {CID7469_GenericIntensityAndSizeMeasurement::ShortAxis,                                              "103340004", "SCT",  "Short Axis"},
    {CID7469_GenericIntensityAndSizeMeasurement::MajorAxis,                                              "131187009", "SCT",  "Major Axis"},
    {CID7469_GenericIntensityAndSizeMeasurement::MinorAxis,                                              "131188004", "SCT",  "Minor Axis"},
    {CID7469_GenericIntensityAndSizeMeasurement::PerpendicularAxis,                                      "131189007", "SCT",  "Perpendicular Axis"},
    {CID7469_GenericIntensityAndSizeMeasurement::Radius,                                                 "131190003", "SCT",  "Radius"},
    {CID7469_GenericIntensityAndSizeMeasurement::Perimeter,                                              "131191004", "SCT",  "Perimeter"},
    {CID7469_GenericIntensityAndSizeMeasurement::Circumference,                                          "74551000",  "SCT",  "Circumference"},
    {CID7469_GenericIntensityAndSizeMeasurement::DiameterOfCircumscribedCircle,                          "131192006", "SCT",  "Diameter of circumscribed circle"},
    {CID7469_GenericIntensityAndSizeMeasurement::Height,                                                 "121207",    "DCM",  "Height"},
    {CID7469_GenericIntensityAndSizeMeasurement::LineSegmentLength,                                      "121227",    "DCM",  "Line segment length"},
    {CID7469_GenericIntensityAndSizeMeasurement::Maximum3DDiameterOfAMesh,                               "L0JK",      "IBSI", "Maximum 3D Diameter of a Mesh"},
    {CID7469_GenericIntensityAndSizeMeasurement::MajorAxisIn3DLength,                                    "TDIC",      "IBSI", "Major Axis in 3D Length"},
    {CID7469_GenericIntensityAndSizeMeasurement::MinorAxisIn3DLength,                                    "P9VJ",      "IBSI", "Minor Axis in 3D Length"},
    {CID7469_GenericIntensityAndSizeMeasurement::LeastAxisIn3DLength,                                    "7J51",      "IBSI", "Least Axis in 3D Length"},
    {CID7469_GenericIntensityAndSizeMeasurement::Area,                                                   "42798000",  "SCT",  "Area"},
    {CID7469_GenericIntensityAndSizeMeasurement::AreaOfDefinedRegion,                                    "131184002", "SCT",  "Area of defined region"},
    {CID7469_GenericIntensityAndSizeMeasurement::SurfaceAreaOfMesh,                                      "C0JK",      "IBSI", "Surface Area of Mesh"},
    {CID7469_GenericIntensityAndSizeMeasurement::Volume,                                                 "118565006", "SCT",  "Volume"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeEstimatedFromSingle2DRegion,                      "121216",    "DCM",  "Volume estimated from single 2D region"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeEstimatedFromTwoNonCoplanar2DRegions,             "121218",    "DCM",  "Volume estimated from two non-coplanar 2D regions"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeEstimatedFromThreeOrMoreNonCoplanar2DRegions,     "121217",    "DCM",  "Volume estimated from three or more non-coplanar 2D regions"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeOfSphere,                                         "121222",    "DCM",  "Volume of sphere"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeOfEllipsoid,                                      "121221",    "DCM",  "Volume of ellipsoid"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeOfCircumscribedSphere,                            "121220",    "DCM",  "Volume of circumscribed sphere"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeOfBoundingThreeDimensionalRegion,                 "121219",    "DCM",  "Volume of bounding three dimensional region"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeOfMesh,                                           "RNU0",      "IBSI", "Volume of Mesh"},
    {CID7469_GenericIntensityAndSizeMeasurement::VolumeFromVoxelSummation,                               "YEKZ",      "IBSI", "Volume from Voxel Summation"},
    {CID7469_GenericIntensityAndSizeMeasurement::NumberOfPixels,                                         "130922",    "DCM",  "Number of pixels"},
    {CID7469_GenericIntensityAndSizeMeasurement::NumberOfVoxels,                                         "130923",    "DCM",  "Number of voxels"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7469_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
     20,  23,  24,  25,  26,  27,  28,  51,  36,  37,  30,  31,  32,  33,  34,
     35,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  64,  65,  67,
     68,  69,  70,  71,  80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,
     91,  92,  93,  94,  95,  96,  97,  98,  99, 100,  63,  39,  29, 115, 147,
     74,  19, 148, 149,  16,  18,  17, 150,  22,  72, 116,  21,  73,   8,  12,
     13,  14, 118,   4,   7,  15, 104,  38,  40,  41,  42,  43,  44,  45,  46,
     47,  48,  49,  50, 159, 172, 158, 182, 184, 183, 188, 187, 186, 185, 173,
     75,  76,  77,  78,  79, 106, 107, 108, 119, 120, 121, 122, 123, 124, 125,
    126, 109, 110, 127, 129, 128, 130, 131, 132, 133, 111, 112, 117, 101, 102,
    103, 105, 113, 114, 134, 135, 136, 139, 140, 138, 137, 142, 141, 144, 145,
    146, 152, 153, 154, 155, 156, 191, 192, 177, 180, 174, 176, 189, 175, 190,
    163, 164, 160,  10,   0, 151, 181, 179, 165, 166, 167, 168, 169, 171, 161,
      3, 143,   9, 157,  66, 178,   1,   2,   6,  11, 170, 162,   5
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0,   158},
    {"IBSI", 158, 7},
    {"SCT",  165, 28}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7469_GenericIntensityAndSizeMeasurement::CID7469_GenericIntensityAndSizeMeasurement(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7469_GenericIntensityAndSizeMeasurement::CID7469_GenericIntensityAndSizeMeasurement(const EnumType selectedValue,
                                                                                       const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7469_GenericIntensityAndSizeMeasurement::selectValue(const EnumType selectedValue,
                                                                    const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7469_GenericIntensityAndSizeMeasurement::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                                       DSRCodedEntryValue *foundCodedEntry,
                                                                       const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7469_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID7469_GenericIntensityAndSizeMeasurement::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID7469_GenericIntensityAndSizeMeasurement::getCodedEntry(const EnumType value,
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


OFCondition CID7469_GenericIntensityAndSizeMeasurement::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
