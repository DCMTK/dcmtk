/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID7010_KeyObjectSelectionDocumentTitle
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-14 23:02:29 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid7010.h"


// general information on CID 7010 (Key Object Selection Document Title)
#define CONTEXT_GROUP_NUMBER  "7010"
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
    {CID7010_KeyObjectSelectionDocumentTitle::OfInterest,                        "113000", "DCM", "Of Interest"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectedForQualityReasons,         "113001", "DCM", "Rejected for Quality Reasons"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForReferringProvider,              "113002", "DCM", "For Referring Provider"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForSurgery,                        "113003", "DCM", "For Surgery"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTeaching,                       "113004", "DCM", "For Teaching"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForConference,                     "113005", "DCM", "For Conference"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTherapy,                        "113006", "DCM", "For Therapy"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPatient,                        "113007", "DCM", "For Patient"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPeerReview,                     "113008", "DCM", "For Peer Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForResearch,                       "113009", "DCM", "For Research"},
    {CID7010_KeyObjectSelectionDocumentTitle::QualityIssue,                      "113010", "DCM", "Quality Issue"},
    {CID7010_KeyObjectSelectionDocumentTitle::BestInSet,                         "113013", "DCM", "Best In Set"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPrinting,                       "113018", "DCM", "For Printing"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForReportAttachment,               "113020", "DCM", "For Report Attachment"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForLitigation,                     "113021", "DCM", "For Litigation"},
    {CID7010_KeyObjectSelectionDocumentTitle::Manifest,                          "113030", "DCM", "Manifest"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedManifest,                    "113031", "DCM", "Signed Manifest"},
    {CID7010_KeyObjectSelectionDocumentTitle::ManifestWithDescription,           "131560", "DCM", "Manifest with Description"},
    {CID7010_KeyObjectSelectionDocumentTitle::CompleteStudyContent,              "113032", "DCM", "Complete Study Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedCompleteStudyContent,        "113033", "DCM", "Signed Complete Study Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::CompleteAcquisitionContent,        "113034", "DCM", "Complete Acquisition Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::SignedCompleteAcquisitionContent,  "113035", "DCM", "Signed Complete Acquisition Content"},
    {CID7010_KeyObjectSelectionDocumentTitle::GroupOfFramesForDisplay,           "113036", "DCM", "Group of Frames for Display"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectedForPatientSafetyReasons,   "113037", "DCM", "Rejected for Patient Safety Reasons"},
    {CID7010_KeyObjectSelectionDocumentTitle::RejectionWithdrawn,                "131360", "DCM", "Rejection Withdrawn"},
    {CID7010_KeyObjectSelectionDocumentTitle::IncorrectModalityWorklistEntry,    "113038", "DCM", "Incorrect Modality Worklist Entry"},
    {CID7010_KeyObjectSelectionDocumentTitle::DataRetentionPolicyExpired,        "113039", "DCM", "Data Retention Policy Expired"},
    {CID7010_KeyObjectSelectionDocumentTitle::CollectionOfPresentationStates,    "113022", "DCM", "Collection of Presentation States"},
    {CID7010_KeyObjectSelectionDocumentTitle::DiagnosticSourceImages,            "128181", "DCM", "Diagnostic Source Images"},
    {CID7010_KeyObjectSelectionDocumentTitle::SegmentationResult,                "128182", "DCM", "Segmentation Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RegistrationResult,                "128183", "DCM", "Registration Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForDiagnosis,                      "128195", "DCM", "For Diagnosis"},
    {CID7010_KeyObjectSelectionDocumentTitle::DiagnosisInputUsed,                "128218", "DCM", "Diagnosis Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForSegmentation,                   "128196", "DCM", "For Segmentation"},
    {CID7010_KeyObjectSelectionDocumentTitle::ContouringInputUsed,               "128219", "DCM", "Contouring Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPlanComparison,                 "128199", "DCM", "For Plan Comparison"},
    {CID7010_KeyObjectSelectionDocumentTitle::PlanComparisonInputUsed,           "128220", "DCM", "Plan Comparison Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTumorBoard,                     "128203", "DCM", "For Tumor Board"},
    {CID7010_KeyObjectSelectionDocumentTitle::TumorBoardInputUsed,               "128221", "DCM", "Tumor Board Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTumorRegistry,                  "128208", "DCM", "For Tumor Registry"},
    {CID7010_KeyObjectSelectionDocumentTitle::TumorRegistryInputUsed,            "128222", "DCM", "Tumor Registry Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForClinicalTrialSubmission,        "128207", "DCM", "For Clinical Trial Submission"},
    {CID7010_KeyObjectSelectionDocumentTitle::ClinicalTrialSubmissionInputUsed,  "128223", "DCM", "Clinical Trial Submission Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PrePlanningResult,                 "128184", "DCM", "Pre-Planning Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPrescriptionResult,              "128185", "DCM", "RT Prescription Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::DoseCalculationImageSeries,        "128186", "DCM", "Dose Calculation Image Series"},
    {CID7010_KeyObjectSelectionDocumentTitle::CoordinateAlignmentImageSeries,    "128187", "DCM", "Coordinate Alignment Image Series"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentSimulationResult,       "128188", "DCM", "RT Treatment Simulation Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPlanningResult,                  "128189", "DCM", "RT Planning Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::DosimetricResult,                  "128190", "DCM", "Dosimetric Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::PatientSetupVerificationResult,    "128191", "DCM", "Patient Setup Verification Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentSessionResult,          "128192", "DCM", "RT Treatment Session Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentCourseSummary,          "128193", "DCM", "RT Treatment Course Summary"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentQAResult,               "128194", "DCM", "RT Treatment QA Result"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTWorkflow,                     "128180", "DCM", "For RT Workflow"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTPrescription,                 "128197", "DCM", "For RT Prescription"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTTreatmentPlanning,            "128198", "DCM", "For RT Treatment Planning"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForRTPlanSummation,                "128200", "DCM", "For RT Plan Summation"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPhysicianReview,                "128201", "DCM", "For Physician Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPhysicistReview,                "128202", "DCM", "For Physicist Review"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPlanQualityAssurance,           "128204", "DCM", "For Plan Quality Assurance"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForMachineQualityAssurance,        "128205", "DCM", "For Machine Quality Assurance"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPatientSetupVerification,       "128206", "DCM", "For Patient Setup Verification"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTWorkflowInputUsed,               "128209", "DCM", "RT Workflow Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPrescriptionInputUsed,           "128210", "DCM", "RT Prescription Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTTreatmentPlanningInputUsed,      "128211", "DCM", "RT Treatment Planning Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTPlanSummationInputUsed,          "128212", "DCM", "RT Plan Summation Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PhysicianReviewInputUsed,          "128213", "DCM", "Physician Review Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PhysicistReviewInputUsed,          "128214", "DCM", "Physicist Review Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PlanQualityAssuranceInputUsed,     "128215", "DCM", "Plan Quality Assurance Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::MachineQualityAssuranceInputUsed,  "128216", "DCM", "Machine Quality Assurance Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::PatientSetupVerificationInputUsed, "128217", "DCM", "Patient Setup Verification Input Used"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForTeachingFileExport,             "128710", "DCM", "For Teaching File Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForClinicalTrialExport,            "128711", "DCM", "For Clinical Trial Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForResearchCollectionExport,       "128713", "DCM", "For Research Collection Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::ForPublicationExport,              "128714", "DCM", "For Publication Export"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVRendition,                      "130370", "DCM", "RTV Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVAudioAndVideoRendition,         "130371", "DCM", "RTV Audio and Video Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVStereoVideoRendition,           "130372", "DCM", "RTV Stereo Video Rendition"},
    {CID7010_KeyObjectSelectionDocumentTitle::RTVAudioAndStereoVideoRendition,   "130373", "DCM", "RTV Audio and Stereo Video Rendition"}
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


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM", 0, 80}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID7010_KeyObjectSelectionDocumentTitle::CID7010_KeyObjectSelectionDocumentTitle(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID7010_KeyObjectSelectionDocumentTitle::CID7010_KeyObjectSelectionDocumentTitle(const EnumType selectedValue,
                                                                                 const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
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
        if (codedEntry.setCode(StandardCodes[i].CodeValue, StandardCodes[i].CodingSchemeDesignator, StandardCodes[i].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good())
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
        if (codedEntry.setCode(StandardCodes[index].CodeValue, StandardCodes[index].CodingSchemeDesignator, StandardCodes[index].CodeMeaning, DSRTypes::CVT_Short, OFFalse /*check*/).good() && enhancedEncodingMode)
            setEnhancedEncodingMode(codedEntry);
    }
    return codedEntry;
}


OFCondition CID7010_KeyObjectSelectionDocumentTitle::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
