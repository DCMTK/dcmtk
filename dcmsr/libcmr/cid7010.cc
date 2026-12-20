/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7010_KeyObjectSelectionDocumentTitle
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7010.h"


// general information on CID 7010 (Key Object Selection Document Title)
#define CONTEXT_GROUP_NUMBER  "7010"
#define CONTEXT_GROUP_NAME    "Key Object Selection Document Title"
#define CONTEXT_GROUP_KEYWORD "KeyObjectSelectionDocumentTitle"
#define CONTEXT_GROUP_VERSION "20260603"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.490"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID7010_CodedEntryStruct
{
    CID7010_KeyObjectSelectionDocumentTitle::EnumType Type;
    const char *Keyword;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID7010_CodedEntryStruct StandardCodes[] =
{
    {CID7010_KeyObjectSelectionDocumentTitle::OfInterest,                        "OfInterest",                        "113000", "DCM", "Of Interest"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectedForQualityReasons,         "RejectedForQualityReasons",         "113001", "DCM", "Rejected for Quality Reasons"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForReferringProvider,              "ForReferringProvider",              "113002", "DCM", "For Referring Provider"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForSurgery,                        "ForSurgery",                        "113003", "DCM", "For Surgery"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTeaching,                       "ForTeaching",                       "113004", "DCM", "For Teaching"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForConference,                     "ForConference",                     "113005", "DCM", "For Conference"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTherapy,                        "ForTherapy",                        "113006", "DCM", "For Therapy"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPatient,                        "ForPatient",                        "113007", "DCM", "For Patient"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPeerReview,                     "ForPeerReview",                     "113008", "DCM", "For Peer Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForResearch,                       "ForResearch",                       "113009", "DCM", "For Research"},
    {CID7010_KeyObjectSelectionDocumentTitle::QualityIssue,                      "QualityIssue",                      "113010", "DCM", "Quality Issue"},
    {CID7010_KeyObjectSelectionDocumentTitle::BestInSet,                         "BestInSet",                         "113013", "DCM", "Best In Set"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPrinting,                       "ForPrinting",                       "113018", "DCM", "For Printing"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForReportAttachment,               "ForReportAttachment",               "113020", "DCM", "For Report Attachment"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForLitigation,                     "ForLitigation",                     "113021", "DCM", "For Litigation"},
    {CID7010_KeyObjectSelectionDocumentTitle::Manifest,                          "Manifest",                          "113030", "DCM", "Manifest"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedManifest,                    "SignedManifest",                    "113031", "DCM", "Signed Manifest"},
    {CID7010_KeyObjectSelectionDocumentTitle::ManifestWithDescription,           "ManifestWithDescription",           "131560", "DCM", "Manifest with Description"},
    {CID7010_KeyObjectSelectionDocumentTitle::CompleteStudyContent,              "CompleteStudyContent",              "113032", "DCM", "Complete Study Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedCompleteStudyContent,        "SignedCompleteStudyContent",        "113033", "DCM", "Signed Complete Study Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::CompleteAcquisitionContent,        "CompleteAcquisitionContent",        "113034", "DCM", "Complete Acquisition Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedCompleteAcquisitionContent,  "SignedCompleteAcquisitionContent",  "113035", "DCM", "Signed Complete Acquisition Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::GroupOfFramesForDisplay,           "GroupOfFramesForDisplay",           "113036", "DCM", "Group of Frames for Display"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectedForPatientSafetyReasons,   "RejectedForPatientSafetyReasons",   "113037", "DCM", "Rejected for Patient Safety Reasons"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectionWithdrawn,                "RejectionWithdrawn",                "131360", "DCM", "Rejection Withdrawn"},
    {CID7010_KeyObjectSelectionDocumentTitle::IncorrectModalityWorklistEntry,    "IncorrectModalityWorklistEntry",    "113038", "DCM", "Incorrect Modality Worklist Entry"},
    {CID7010_KeyObjectSelectionDocumentTitle::DataRetentionPolicyExpired,        "DataRetentionPolicyExpired",        "113039", "DCM", "Data Retention Policy Expired"},
    {CID7010_KeyObjectSelectionDocumentTitle::CollectionOfPresentationStates,    "CollectionOfPresentationStates",    "113022", "DCM", "Collection of Presentation States"},
    {CID7010_KeyObjectSelectionDocumentTitle::DiagnosticSourceImages,            "DiagnosticSourceImages",            "128181", "DCM", "Diagnostic Source Images"},
    {CID7010_KeyObjectSelectionDocumentTitle::SegmentationResult,                "SegmentationResult",                "128182", "DCM", "Segmentation Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RegistrationResult,                "RegistrationResult",                "128183", "DCM", "Registration Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForDiagnosis,                      "ForDiagnosis",                      "128195", "DCM", "For Diagnosis"},
    {CID7010_KeyObjectSelectionDocumentTitle::DiagnosisInputUsed,                "DiagnosisInputUsed",                "128218", "DCM", "Diagnosis Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForSegmentation,                   "ForSegmentation",                   "128196", "DCM", "For Segmentation"},
    {CID7010_KeyObjectSelectionDocumentTitle::ContouringInputUsed,               "ContouringInputUsed",               "128219", "DCM", "Contouring Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPlanComparison,                 "ForPlanComparison",                 "128199", "DCM", "For Plan Comparison"},
    {CID7010_KeyObjectSelectionDocumentTitle::PlanComparisonInputUsed,           "PlanComparisonInputUsed",           "128220", "DCM", "Plan Comparison Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTumorBoard,                     "ForTumorBoard",                     "128203", "DCM", "For Tumor Board"},
    {CID7010_KeyObjectSelectionDocumentTitle::TumorBoardInputUsed,               "TumorBoardInputUsed",               "128221", "DCM", "Tumor Board Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTumorRegistry,                  "ForTumorRegistry",                  "128208", "DCM", "For Tumor Registry"},
    {CID7010_KeyObjectSelectionDocumentTitle::TumorRegistryInputUsed,            "TumorRegistryInputUsed",            "128222", "DCM", "Tumor Registry Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForClinicalTrialSubmission,        "ForClinicalTrialSubmission",        "128207", "DCM", "For Clinical Trial Submission"},
    {CID7010_KeyObjectSelectionDocumentTitle::ClinicalTrialSubmissionInputUsed,  "ClinicalTrialSubmissionInputUsed",  "128223", "DCM", "Clinical Trial Submission Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PrePlanningResult,                 "PrePlanningResult",                 "128184", "DCM", "Pre-Planning Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPrescriptionResult,              "RTPrescriptionResult",              "128185", "DCM", "RT Prescription Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::DoseCalculationImageSeries,        "DoseCalculationImageSeries",        "128186", "DCM", "Dose Calculation Image Series"},
    {CID7010_KeyObjectSelectionDocumentTitle::CoordinateAlignmentImageSeries,    "CoordinateAlignmentImageSeries",    "128187", "DCM", "Coordinate Alignment Image Series"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentSimulationResult,       "RTTreatmentSimulationResult",       "128188", "DCM", "RT Treatment Simulation Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPlanningResult,                  "RTPlanningResult",                  "128189", "DCM", "RT Planning Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::DosimetricResult,                  "DosimetricResult",                  "128190", "DCM", "Dosimetric Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::PatientSetupVerificationResult,    "PatientSetupVerificationResult",    "128191", "DCM", "Patient Setup Verification Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentSessionResult,          "RTTreatmentSessionResult",          "128192", "DCM", "RT Treatment Session Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentCourseSummary,          "RTTreatmentCourseSummary",          "128193", "DCM", "RT Treatment Course Summary"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentQAResult,               "RTTreatmentQAResult",               "128194", "DCM", "RT Treatment QA Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTWorkflow,                     "ForRTWorkflow",                     "128180", "DCM", "For RT Workflow"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTPrescription,                 "ForRTPrescription",                 "128197", "DCM", "For RT Prescription"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTTreatmentPlanning,            "ForRTTreatmentPlanning",            "128198", "DCM", "For RT Treatment Planning"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTPlanSummation,                "ForRTPlanSummation",                "128200", "DCM", "For RT Plan Summation"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPhysicianReview,                "ForPhysicianReview",                "128201", "DCM", "For Physician Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPhysicistReview,                "ForPhysicistReview",                "128202", "DCM", "For Physicist Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPlanQualityAssurance,           "ForPlanQualityAssurance",           "128204", "DCM", "For Plan Quality Assurance"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForMachineQualityAssurance,        "ForMachineQualityAssurance",        "128205", "DCM", "For Machine Quality Assurance"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPatientSetupVerification,       "ForPatientSetupVerification",       "128206", "DCM", "For Patient Setup Verification"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTWorkflowInputUsed,               "RTWorkflowInputUsed",               "128209", "DCM", "RT Workflow Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPrescriptionInputUsed,           "RTPrescriptionInputUsed",           "128210", "DCM", "RT Prescription Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentPlanningInputUsed,      "RTTreatmentPlanningInputUsed",      "128211", "DCM", "RT Treatment Planning Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPlanSummationInputUsed,          "RTPlanSummationInputUsed",          "128212", "DCM", "RT Plan Summation Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PhysicianReviewInputUsed,          "PhysicianReviewInputUsed",          "128213", "DCM", "Physician Review Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PhysicistReviewInputUsed,          "PhysicistReviewInputUsed",          "128214", "DCM", "Physicist Review Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PlanQualityAssuranceInputUsed,     "PlanQualityAssuranceInputUsed",     "128215", "DCM", "Plan Quality Assurance Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::MachineQualityAssuranceInputUsed,  "MachineQualityAssuranceInputUsed",  "128216", "DCM", "Machine Quality Assurance Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PatientSetupVerificationInputUsed, "PatientSetupVerificationInputUsed", "128217", "DCM", "Patient Setup Verification Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTeachingFileExport,             "ForTeachingFileExport",             "128710", "DCM", "For Teaching File Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForClinicalTrialExport,            "ForClinicalTrialExport",            "128711", "DCM", "For Clinical Trial Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForResearchCollectionExport,       "ForResearchCollectionExport",       "128713", "DCM", "For Research Collection Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPublicationExport,              "ForPublicationExport",              "128714", "DCM", "For Publication Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVRendition,                      "RTVRendition",                      "130370", "DCM", "RTV Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVAudioAndVideoRendition,         "RTVAudioAndVideoRendition",         "130371", "DCM", "RTV Audio and Video Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVStereoVideoRendition,           "RTVStereoVideoRendition",           "130372", "DCM", "RTV Stereo Video Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVAudioAndStereoVideoRendition,   "RTVAudioAndStereoVideoRendition",   "130373", "DCM", "RTV Audio and Stereo Video Rendition"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID7010_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 27, 15, 16, 18,
    19, 20, 21, 22, 23, 25, 26, 54, 28, 29, 30, 43, 44, 45, 46, 47, 48, 49, 50,
    51, 52, 53, 31, 33, 55, 56, 35, 57, 58, 59, 37, 60, 61, 62, 41, 39, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 32, 34, 36, 38, 40, 42, 72, 73, 74, 75, 76, 77,
    78, 79, 24, 17
};


// indices of the standard coded entries (sorted by keyword)

static const Uint16 SortedKeywordIndices[] =
{
    11, 42, 27, 20, 18, 34, 46, 26, 32, 28, 45, 49, 73, 41,  5, 31, 14, 61,  7,
    62,  8, 58, 59, 35, 60, 12, 75, 57, 55, 56, 54,  2, 13,  9, 74, 33,  3,  4,
    72,  6, 37, 39, 22, 25, 70, 15, 17,  0, 71, 50, 67, 68, 36, 69, 43, 10, 66,
    48, 64, 44, 52, 65, 53, 51, 47, 79, 77, 76, 78, 63, 30, 23,  1, 24, 29, 21,
    19, 16, 38, 40
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 80}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7010_KeyObjectSelectionDocumentTitle::CID7010_KeyObjectSelectionDocumentTitle(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7010_KeyObjectSelectionDocumentTitle::CID7010_KeyObjectSelectionDocumentTitle(const EnumType selectedValue,
                                                                                 const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID7010_KeyObjectSelectionDocumentTitle::selectValue(const EnumType selectedValue,
                                                                 const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID7010_KeyObjectSelectionDocumentTitle::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                                    DSRCodedEntryValue *foundCodedEntry,
                                                                    const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID7010_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID7010_KeyObjectSelectionDocumentTitle::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID7010_KeyObjectSelectionDocumentTitle::getCodedEntry(const EnumType value,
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


const char *CID7010_KeyObjectSelectionDocumentTitle::getKeyword(const EnumType value)
{
    const char *keyword = "";
    /* the enumerated value is used as an index to the list (check for a valid value) */
    const size_t index = OFstatic_cast(size_t, value);
    if ((index < NumberOfStandardCodes) && (StandardCodes[index].Type == value))
        keyword = StandardCodes[index].Keyword;
    return keyword;
}


OFCondition CID7010_KeyObjectSelectionDocumentTitle::findKeyword(const OFString &keyword,
                                                                 EnumType &value)
{
    OFCondition result = SR_EC_KeywordNotInContextGroup;
    /* search for the keyword in the list of standard coded entries */
    const CID7010_CodedEntryStruct *code = findStandardKeyword(keyword, StandardCodes, NumberOfStandardCodes, SortedKeywordIndices);
    if (code != NULL)
    {
        value = code->Type;
        result = EC_Normal;
    }
    return result;
}


OFCondition CID7010_KeyObjectSelectionDocumentTitle::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
