/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID4031_CommonAnatomicRegion
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid4031.h"


// general information on CID 4031 (Common Anatomic Region)
#define CONTEXT_GROUP_NUMBER  "4031"
#define CONTEXT_GROUP_NAME    "Common Anatomic Region"
#define CONTEXT_GROUP_KEYWORD "CommonAnatomicRegion"
#define CONTEXT_GROUP_VERSION "20250709"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.308"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID4031_CodedEntryStruct
{
    CID4031_CommonAnatomicRegion::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID4031_CodedEntryStruct StandardCodes[] =
{
    {CID4031_CommonAnatomicRegion::Abdomen,                          "818981001",  "SCT", "Abdomen"},
    {CID4031_CommonAnatomicRegion::AbdomenAndPelvis,                 "818982008",  "SCT", "Abdomen and Pelvis"},
    {CID4031_CommonAnatomicRegion::AcromioclavicularJoint,           "85856004",   "SCT", "Acromioclavicular joint"},
    {CID4031_CommonAnatomicRegion::AnkleJoint,                       "70258002",   "SCT", "Ankle joint"},
    {CID4031_CommonAnatomicRegion::Anus,                             "53505006",   "SCT", "Anus"},
    {CID4031_CommonAnatomicRegion::ApexOfLung,                       "86598002",   "SCT", "Apex of Lung"},
    {CID4031_CommonAnatomicRegion::BileDuct,                         "28273000",   "SCT", "Bile duct"},
    {CID4031_CommonAnatomicRegion::BiliaryTract,                     "34707002",   "SCT", "Biliary tract"},
    {CID4031_CommonAnatomicRegion::Bladder,                          "89837001",   "SCT", "Bladder"},
    {CID4031_CommonAnatomicRegion::BoneOfLowerLimb,                  "72001000",   "SCT", "Bone of lower limb"},
    {CID4031_CommonAnatomicRegion::BoneOfUpperLimb,                  "371195002",  "SCT", "Bone of upper limb"},
    {CID4031_CommonAnatomicRegion::Breast,                           "76752008",   "SCT", "Breast"},
    {CID4031_CommonAnatomicRegion::Bronchus,                         "955009",     "SCT", "Bronchus"},
    {CID4031_CommonAnatomicRegion::Calcaneus,                        "80144004",   "SCT", "Calcaneus"},
    {CID4031_CommonAnatomicRegion::CardiovascularSystem,             "113257007",  "SCT", "Cardiovascular system"},
    {CID4031_CommonAnatomicRegion::CervicalSpine,                    "122494005",  "SCT", "Cervical spine"},
    {CID4031_CommonAnatomicRegion::CervicoThoracicSpine,             "1217257000", "SCT", "Cervico-thoracic spine"},
    {CID4031_CommonAnatomicRegion::Chest,                            "816094009",  "SCT", "Chest"},
    {CID4031_CommonAnatomicRegion::ChestAbdomenAndPelvis,            "416775004",  "SCT", "Chest, Abdomen and Pelvis"},
    {CID4031_CommonAnatomicRegion::ChestAndAbdomen,                  "416550000",  "SCT", "Chest and Abdomen"},
    {CID4031_CommonAnatomicRegion::Clavicle,                         "51299004",   "SCT", "Clavicle"},
    {CID4031_CommonAnatomicRegion::Coccyx,                           "64688005",   "SCT", "Coccyx"},
    {CID4031_CommonAnatomicRegion::Colon,                            "71854001",   "SCT", "Colon"},
    {CID4031_CommonAnatomicRegion::CommonBileDuct,                   "79741001",   "SCT", "Common bile duct"},
    {CID4031_CommonAnatomicRegion::Duodenum,                         "38848004",   "SCT", "Duodenum"},
    {CID4031_CommonAnatomicRegion::ElbowJoint,                       "16953009",   "SCT", "Elbow joint"},
    {CID4031_CommonAnatomicRegion::EntireBody,                       "38266002",   "SCT", "Entire body"},
    {CID4031_CommonAnatomicRegion::Esophagus,                        "32849002",   "SCT", "Esophagus"},
    {CID4031_CommonAnatomicRegion::EsophagusStomachAndDuodenum,      "110861005",  "SCT", "Esophagus, stomach and duodenum"},
    {CID4031_CommonAnatomicRegion::Extremity,                        "66019005",   "SCT", "Extremity"},
    {CID4031_CommonAnatomicRegion::Eye,                              "81745001",   "SCT", "Eye"},
    {CID4031_CommonAnatomicRegion::EyeRegion,                        "371398005",  "SCT", "Eye region"},
    {CID4031_CommonAnatomicRegion::FacialBones,                      "91397008",   "SCT", "Facial bones"},
    {CID4031_CommonAnatomicRegion::Femur,                            "71341001",   "SCT", "Femur"},
    {CID4031_CommonAnatomicRegion::Fibula,                           "87342007",   "SCT", "Fibula"},
    {CID4031_CommonAnatomicRegion::Finger,                           "7569003",    "SCT", "Finger"},
    {CID4031_CommonAnatomicRegion::Foot,                             "56459004",   "SCT", "Foot"},
    {CID4031_CommonAnatomicRegion::Forearm,                          "14975008",   "SCT", "Forearm"},
    {CID4031_CommonAnatomicRegion::Gallbladder,                      "28231008",   "SCT", "Gallbladder"},
    {CID4031_CommonAnatomicRegion::Hand,                             "85562004",   "SCT", "Hand"},
    {CID4031_CommonAnatomicRegion::Head,                             "69536005",   "SCT", "Head"},
    {CID4031_CommonAnatomicRegion::HeadAndNeck,                      "774007",     "SCT", "Head and Neck"},
    {CID4031_CommonAnatomicRegion::Heart,                            "80891009",   "SCT", "Heart"},
    {CID4031_CommonAnatomicRegion::Hip,                              "29836001",   "SCT", "Hip"},
    {CID4031_CommonAnatomicRegion::HipJoint,                         "24136001",   "SCT", "Hip Joint"},
    {CID4031_CommonAnatomicRegion::Humerus,                          "85050009",   "SCT", "Humerus"},
    {CID4031_CommonAnatomicRegion::Ileum,                            "34516001",   "SCT", "Ileum"},
    {CID4031_CommonAnatomicRegion::Ilium,                            "22356005",   "SCT", "Ilium"},
    {CID4031_CommonAnatomicRegion::InternalAuditoryCanal,            "361078006",  "SCT", "Internal Auditory Canal"},
    {CID4031_CommonAnatomicRegion::JawRegion,                        "661005",     "SCT", "Jaw region"},
    {CID4031_CommonAnatomicRegion::Jejunum,                          "21306003",   "SCT", "Jejunum"},
    {CID4031_CommonAnatomicRegion::Knee,                             "72696002",   "SCT", "Knee"},
    {CID4031_CommonAnatomicRegion::LargeIntestine,                   "14742008",   "SCT", "Large intestine"},
    {CID4031_CommonAnatomicRegion::Larynx,                           "4596009",    "SCT", "Larynx"},
    {CID4031_CommonAnatomicRegion::LiverAndBiliaryStructure,         "303270005",  "SCT", "Liver and biliary structure"},
    {CID4031_CommonAnatomicRegion::LowerLeg,                         "30021000",   "SCT", "Lower leg"},
    {CID4031_CommonAnatomicRegion::LowerLimb,                        "61685007",   "SCT", "Lower limb"},
    {CID4031_CommonAnatomicRegion::LowerTrunk,                       "63337009",   "SCT", "Lower trunk"},
    {CID4031_CommonAnatomicRegion::LumbarSpine,                      "122496007",  "SCT", "Lumbar spine"},
    {CID4031_CommonAnatomicRegion::LumboSacralSpine,                 "1217253001", "SCT", "Lumbo-sacral spine"},
    {CID4031_CommonAnatomicRegion::Mandible,                         "91609006",   "SCT", "Mandible"},
    {CID4031_CommonAnatomicRegion::MastoidBone,                      "59066005",   "SCT", "Mastoid bone"},
    {CID4031_CommonAnatomicRegion::Maxilla,                          "70925003",   "SCT", "Maxilla"},
    {CID4031_CommonAnatomicRegion::Mediastinum,                      "72410000",   "SCT", "Mediastinum"},
    {CID4031_CommonAnatomicRegion::MuscleOfLowerLimb,                "102292000",  "SCT", "Muscle of lower limb"},
    {CID4031_CommonAnatomicRegion::MuscleOfUpperLimb,                "30608006",   "SCT", "Muscle of upper limb"},
    {CID4031_CommonAnatomicRegion::NasalBone,                        "74386004",   "SCT", "Nasal bone"},
    {CID4031_CommonAnatomicRegion::Neck,                             "45048000",   "SCT", "Neck"},
    {CID4031_CommonAnatomicRegion::NeckChestAbdomenAndPelvis,        "416319003",  "SCT", "Neck, Chest, Abdomen and Pelvis"},
    {CID4031_CommonAnatomicRegion::NeckChestAndAbdomen,              "416152001",  "SCT", "Neck, Chest and Abdomen"},
    {CID4031_CommonAnatomicRegion::NeckAndChest,                     "417437006",  "SCT", "Neck and Chest"},
    {CID4031_CommonAnatomicRegion::OpticCanal,                       "55024004",   "SCT", "Optic canal"},
    {CID4031_CommonAnatomicRegion::OrbitalStructure,                 "363654007",  "SCT", "Orbital structure"},
    {CID4031_CommonAnatomicRegion::Pancreas,                         "15776009",   "SCT", "Pancreas"},
    {CID4031_CommonAnatomicRegion::PancreaticDuct,                   "69930009",   "SCT", "Pancreatic duct"},
    {CID4031_CommonAnatomicRegion::PancreaticDuctAndBileDuctSystems, "110621006",  "SCT", "Pancreatic duct and bile duct systems"},
    {CID4031_CommonAnatomicRegion::ParanasalSinus,                   "2095001",    "SCT", "Paranasal sinus"},
    {CID4031_CommonAnatomicRegion::ParotidGland,                     "45289007",   "SCT", "Parotid gland"},
    {CID4031_CommonAnatomicRegion::Patella,                          "64234005",   "SCT", "Patella"},
    {CID4031_CommonAnatomicRegion::Pelvis,                           "816092008",  "SCT", "Pelvis"},
    {CID4031_CommonAnatomicRegion::PelvisAndLowerExtremities,        "1231522001", "SCT", "Pelvis and lower extremities"},
    {CID4031_CommonAnatomicRegion::Phantom,                          "706342009",  "SCT", "Phantom"},
    {CID4031_CommonAnatomicRegion::Prostate,                         "41216001",   "SCT", "Prostate"},
    {CID4031_CommonAnatomicRegion::Rectum,                           "34402009",   "SCT", "Rectum"},
    {CID4031_CommonAnatomicRegion::Rib,                              "113197003",  "SCT", "Rib"},
    {CID4031_CommonAnatomicRegion::SacroCoccygealSpine,              "1217254007", "SCT", "Sacro-coccygeal Spine"},
    {CID4031_CommonAnatomicRegion::SacroiliacJoint,                  "39723000",   "SCT", "Sacroiliac joint"},
    {CID4031_CommonAnatomicRegion::Sacrum,                           "54735007",   "SCT", "Sacrum"},
    {CID4031_CommonAnatomicRegion::Scapula,                          "79601000",   "SCT", "Scapula"},
    {CID4031_CommonAnatomicRegion::SellaTurcica,                     "42575006",   "SCT", "Sella turcica"},
    {CID4031_CommonAnatomicRegion::SesamoidBonesOfFoot,              "58742003",   "SCT", "Sesamoid bones of foot"},
    {CID4031_CommonAnatomicRegion::Shoulder,                         "16982005",   "SCT", "Shoulder"},
    {CID4031_CommonAnatomicRegion::Skull,                            "89546000",   "SCT", "Skull"},
    {CID4031_CommonAnatomicRegion::SmallIntestine,                   "30315005",   "SCT", "Small intestine"},
    {CID4031_CommonAnatomicRegion::Spine,                            "421060004",  "SCT", "Spine"},
    {CID4031_CommonAnatomicRegion::SpineAndPerOrCord,                "737561001",  "SCT", "Spine and/or cord"},
    {CID4031_CommonAnatomicRegion::SternoclavicularJoint,            "7844006",    "SCT", "Sternoclavicular joint"},
    {CID4031_CommonAnatomicRegion::Sternum,                          "56873002",   "SCT", "Sternum"},
    {CID4031_CommonAnatomicRegion::Stomach,                          "69695003",   "SCT", "Stomach"},
    {CID4031_CommonAnatomicRegion::SubmandibularGland,               "54019009",   "SCT", "Submandibular gland"},
    {CID4031_CommonAnatomicRegion::TarsalJoint,                      "27949001",   "SCT", "Tarsal joint"},
    {CID4031_CommonAnatomicRegion::TemporomandibularJoint,           "53620006",   "SCT", "Temporomandibular joint"},
    {CID4031_CommonAnatomicRegion::Thigh,                            "68367000",   "SCT", "Thigh"},
    {CID4031_CommonAnatomicRegion::ThoracicSpine,                    "122495006",  "SCT", "Thoracic spine"},
    {CID4031_CommonAnatomicRegion::ThoracoLumbarSpine,               "1217256009", "SCT", "Thoraco-lumbar spine"},
    {CID4031_CommonAnatomicRegion::Thumb,                            "76505004",   "SCT", "Thumb"},
    {CID4031_CommonAnatomicRegion::Toe,                              "29707007",   "SCT", "Toe"},
    {CID4031_CommonAnatomicRegion::Trachea,                          "44567001",   "SCT", "Trachea"},
    {CID4031_CommonAnatomicRegion::Trunk,                            "22943007",   "SCT", "Trunk"},
    {CID4031_CommonAnatomicRegion::UpperArm,                         "40983000",   "SCT", "Upper arm"},
    {CID4031_CommonAnatomicRegion::UpperLimb,                        "53120007",   "SCT", "Upper limb"},
    {CID4031_CommonAnatomicRegion::UpperTrunk,                       "67734004",   "SCT", "Upper trunk"},
    {CID4031_CommonAnatomicRegion::UpperUrinaryTract,                "431491007",  "SCT", "Upper urinary tract"},
    {CID4031_CommonAnatomicRegion::Ureter,                           "87953007",   "SCT", "Ureter"},
    {CID4031_CommonAnatomicRegion::Urethra,                          "13648007",   "SCT", "Urethra"},
    {CID4031_CommonAnatomicRegion::UterusAndFallopianTubes,          "110639002",  "SCT", "Uterus and fallopian tubes"},
    {CID4031_CommonAnatomicRegion::VertebralColumnAndCranium,        "110517009",  "SCT", "Vertebral column and cranium"},
    {CID4031_CommonAnatomicRegion::WristJoint,                       "74670003",   "SCT", "Wrist joint"},
    {CID4031_CommonAnatomicRegion::Zygoma,                           "13881006",   "SCT", "Zygoma"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID4031_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
     64, 116,  75, 115,  28,  84,  14,  59,  85, 104,  16,  15, 103,  58,  80,
    114, 118,  52,  37,  73,  25,  91,  76,  50,  47, 108,  44, 100,  38,   6,
    106,  43,  55,  93,  54,  65,  27,  83,  46,   7,  48,  72,  10,  31,  26,
     24,  86, 109,  82,  69,  68,  19,  18,  70,  94,  89, 112, 107,  67,  77,
     53,  20, 110,   4, 101,  99,  87,  71,  36,  97,  90,  61,  56,  57,  78,
     21,  29,  49, 111, 102,  40,  98,  74,   3,  81,  62,  33,  22,   9,  63,
     51,  95,  66, 117,  35, 105,  11,  41,  96,  88,  23,  13,  42,  79,  17,
     30,   0,   1,  45,  39,   2,   5,  34, 113,  92,   8,  32,  60,  12
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"SCT", 0, 119}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID4031_CommonAnatomicRegion::CID4031_CommonAnatomicRegion(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID4031_CommonAnatomicRegion::CID4031_CommonAnatomicRegion(const EnumType selectedValue,
                                                           const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID4031_CommonAnatomicRegion::selectValue(const EnumType selectedValue,
                                                      const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID4031_CommonAnatomicRegion::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                         DSRCodedEntryValue *foundCodedEntry,
                                                         const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID4031_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID4031_CommonAnatomicRegion::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID4031_CommonAnatomicRegion::getCodedEntry(const EnumType value,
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


OFCondition CID4031_CommonAnatomicRegion::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
