/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for class CID4021_PETRadiopharmaceutical
 *
 *  Generated automatically from DICOM PS 3.16-2026e
 *  File created on 2026-12-20 02:24:40 by J. Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/cid4021.h"


// general information on CID 4021 (PET Radiopharmaceutical)
#define CONTEXT_GROUP_NUMBER  "4021"
#define CONTEXT_GROUP_NAME    "PET Radiopharmaceutical"
#define CONTEXT_GROUP_KEYWORD "PETRadiopharmaceutical"
#define CONTEXT_GROUP_VERSION "20251111"
#define CONTEXT_GROUP_UID     "1.2.840.10008.6.1.305"
#define CONTEXT_GROUP_TYPE    OFTrue  /* extensible */


/*---------------------*
 *  type declarations  *
 *---------------------*/

struct CID4021_CodedEntryStruct
{
    CID4021_PETRadiopharmaceutical::EnumType Type;
    const char *CodeValue;
    const char *CodingSchemeDesignator;
    const char *CodeMeaning;
};


/*------------------------*
 *  constant definitions  *
 *------------------------*/

// list of standard coded entries (in the same order as the enumerated values)

static const CID4021_CodedEntryStruct StandardCodes[] =
{
    {CID4021_PETRadiopharmaceutical::_28H1_89Zr,                           "126752",        "DCM",  "28H1 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::_2FA_F18,                             "126713",        "DCM",  "2FA F^18^"},
    {CID4021_PETRadiopharmaceutical::_2Thymidine_C11,                      "C90936",        "NCIt", "2-Thymidine C^11^"},
    {CID4021_PETRadiopharmaceutical::_3NMethylspiperone_C11,               "771875003",     "SCT",  "3-N-Methylspiperone C^11^"},
    {CID4021_PETRadiopharmaceutical::_7D12_89Zr,                           "126751",        "DCM",  "7D12 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::_7E11_89Zr,                           "126750",        "DCM",  "7E11 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Acetate_C11,                          "129513004",     "SCT",  "Acetate C^11^"},
    {CID4021_PETRadiopharmaceutical::AGN150998_89Zr,                       "126729",        "DCM",  "AGN-150998 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Ammonia_N13,                          "129508003",     "SCT",  "Ammonia N^13^"},
    {CID4021_PETRadiopharmaceutical::AntiB220_89Zr,                        "126754",        "DCM",  "Anti-B220 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::ATSM_Cu60,                            "126700",        "DCM",  "ATSM Cu^60^"},
    {CID4021_PETRadiopharmaceutical::ATSM_Cu61,                            "126701",        "DCM",  "ATSM Cu^61^"},
    {CID4021_PETRadiopharmaceutical::ATSM_Cu62,                            "126702",        "DCM",  "ATSM Cu^62^"},
    {CID4021_PETRadiopharmaceutical::ATSM_Cu64,                            "422855001",     "SCT",  "ATSM Cu^64^"},
    {CID4021_PETRadiopharmaceutical::Benralizumab_89Zr,                    "126722",        "DCM",  "Benralizumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Bevacizumab_89Zr,                     "126516",        "DCM",  "Bevacizumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Blinatumomab_89Zr,                    "126727",        "DCM",  "Blinatumomab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Brentuximab_89Zr,                     "126735",        "DCM",  "Brentuximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Butanol_O15,                          "422540000",     "SCT",  "Butanol O^15^"},
    {CID4021_PETRadiopharmaceutical::CarbonDioxide_O15,                    "129507008",     "SCT",  "Carbon dioxide O^15^"},
    {CID4021_PETRadiopharmaceutical::CarbonMonoxide_C11,                   "129515006",     "SCT",  "Carbon monoxide C^11^"},
    {CID4021_PETRadiopharmaceutical::CarbonMonoxide_O15,                   "129506004",     "SCT",  "Carbon monoxide O^15^"},
    {CID4021_PETRadiopharmaceutical::Carfentanil_C11,                      "129511002",     "SCT",  "Carfentanil C^11^"},
    {CID4021_PETRadiopharmaceutical::Cetuximab_89Zr,                       "126513",        "DCM",  "Cetuximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::cG250Fab2_89Zr,                       "126517",        "DCM",  "cG250-F(ab')(2) ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Choline_C11,                          "126703",        "DCM",  "Choline C^11^"},
    {CID4021_PETRadiopharmaceutical::CLR1404_I124,                         "126715",        "DCM",  "CLR1404 I^124^"},
    {CID4021_PETRadiopharmaceutical::CLR1404_I131,                         "126716",        "DCM",  "CLR1404 I^131^"},
    {CID4021_PETRadiopharmaceutical::cMAbU36_89Zr,                         "126746",        "DCM",  "cMAb U36 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::cU36_89Zr,                            "126515",        "DCM",  "cU36 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DASB_C11,                             "C412822",       "MSH",  "DASB C^11^"},
    {CID4021_PETRadiopharmaceutical::DCFBC_F18,                            "C96234",        "NCIt", "DCFBC F^18^"},
    {CID4021_PETRadiopharmaceutical::DfFK2_89Zr,                           "126762",        "DCM",  "Df-[FK](2) ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DfFK23PEG4_89Zr,                      "126763",        "DCM",  "Df-[FK](2)-3PEG(4) ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DfCD45_89Zr,                          "126520",        "DCM",  "Df-CD45 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DfFK_89Zr,                            "126760",        "DCM",  "Df-FK ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DfFKPEG3_89Zr,                        "126761",        "DCM",  "Df-FK-PEG(3) ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::DN30_89Zr,                            "126747",        "DCM",  "DN30 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Dotatate_Ga68,                        "724025002",     "SCT",  "Dotatate Ga^68^"},
    {CID4021_PETRadiopharmaceutical::DPA713_11C,                           "126765",        "DCM",  "DPA-713 ^11^C"},
    {CID4021_PETRadiopharmaceutical::DPA714_18F,                           "126766",        "DCM",  "DPA-714 ^18^F"},
    {CID4021_PETRadiopharmaceutical::E4G10_89Zr,                           "126519",        "DCM",  "E4G10 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Ecromeximab_89Zr,                     "126732",        "DCM",  "Ecromeximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Edotreotide_Ga68,                     "C2713594",      "UMLS", "Edotreotide Ga^68^"},
    {CID4021_PETRadiopharmaceutical::EDTA_Ga68,                            "423498000",     "SCT",  "EDTA Ga^68^"},
    {CID4021_PETRadiopharmaceutical::Fallypride_C11,                       "126704",        "DCM",  "Fallypride C^11^"},
    {CID4021_PETRadiopharmaceutical::Fallypride_F18,                       "126705",        "DCM",  "Fallypride F^18^"},
    {CID4021_PETRadiopharmaceutical::FLB457_C11,                           "126706",        "DCM",  "FLB 457 C^11^"},
    {CID4021_PETRadiopharmaceutical::Florbetaben_F18,                      "712736002",     "SCT",  "Florbetaben F^18^"},
    {CID4021_PETRadiopharmaceutical::Florbetapir_F18,                      "456995000",     "SCT",  "Florbetapir F^18^"},
    {CID4021_PETRadiopharmaceutical::Flortaucipir_F18,                     "879808000",     "SCT",  "Flortaucipir F^18^"},
    {CID4021_PETRadiopharmaceutical::Flubatine_F18,                        "126503",        "DCM",  "Flubatine F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluciclatide_F18,                     "456999006",     "SCT",  "Fluciclatide F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluciclovine_F18,                     "457000009",     "SCT",  "Fluciclovine F^18^"},
    {CID4021_PETRadiopharmaceutical::Flumazenil_C11,                       "423543007",     "SCT",  "Flumazenil C^11^"},
    {CID4021_PETRadiopharmaceutical::Flumazenil_F18,                       "422975006",     "SCT",  "Flumazenil F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorethyltyrosin_F18,                "424708001",     "SCT",  "Fluorethyltyrosin F^18^"},
    {CID4021_PETRadiopharmaceutical::FluoroazomycinArabinoside_F18,        "C62520",        "NCIt", "Fluoroazomycin arabinoside F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorobenzothiazole_F18,              "423546004",     "SCT",  "Fluorobenzothiazole F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorocholine_F18,                    "456992002",     "SCT",  "Fluorocholine F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorodeoxyglucose_F18,               "35321007",      "SCT",  "Fluorodeoxyglucose F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluoroestradiol_F18,                  "926372005",     "SCT",  "Fluoroestradiol F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluoroetanidazole_F18,                "C1541539",      "UMLS", "Fluoroetanidazole F^18^"},
    {CID4021_PETRadiopharmaceutical::FluoroLDopa_F18,                      "5811000122108", "SCT",  "Fluoro-L-dopa F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluoromethane_F18,                    "422763008",     "SCT",  "Fluoromethane F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluoromisonidazole_F18,               "422598008",     "SCT",  "Fluoromisonidazole F^18^"},
    {CID4021_PETRadiopharmaceutical::FluoropropylDihydrotetrabenazine_F18, "C2934038",      "UMLS", "Fluoropropyl-dihydrotetrabenazine F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorothymidine_F18,                  "764937002",     "SCT",  "Fluorothymidine F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorotriopride_F18,                  "126707",        "DCM",  "Fluorotriopride F^18^"},
    {CID4021_PETRadiopharmaceutical::Fluorouracil_F18,                     "425236000",     "SCT",  "Fluorouracil F^18^"},
    {CID4021_PETRadiopharmaceutical::Flurpiridaz_F18,                      "126718",        "DCM",  "Flurpiridaz F^18^"},
    {CID4021_PETRadiopharmaceutical::Flutemetamol_F18,                     "456997008",     "SCT",  "Flutemetamol F^18^"},
    {CID4021_PETRadiopharmaceutical::Fresolimumab_89Zr,                    "126748",        "DCM",  "Fresolimumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::GA201_89Zr,                           "126731",        "DCM",  "GA201 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Germanium_Ge68,                       "53315004",      "SCT",  "Germanium Ge^68^"},
    {CID4021_PETRadiopharmaceutical::GlembatumumabVedotin_89Zr,            "126724",        "DCM",  "Glembatumumab vedotin ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Glucose_C11,                          "126521",        "DCM",  "Glucose C^11^"},
    {CID4021_PETRadiopharmaceutical::Glutamate_N13,                        "129509006",     "SCT",  "Glutamate N^13^"},
    {CID4021_PETRadiopharmaceutical::Glutamine_C11,                        "126709",        "DCM",  "Glutamine C^11^"},
    {CID4021_PETRadiopharmaceutical::Glutamine_C14,                        "126710",        "DCM",  "Glutamine C^14^"},
    {CID4021_PETRadiopharmaceutical::Glutamine_F18,                        "126711",        "DCM",  "Glutamine F^18^"},
    {CID4021_PETRadiopharmaceutical::ISO1_F18,                             "C2981788",      "UMLS", "ISO-1 F^18^"},
    {CID4021_PETRadiopharmaceutical::J591_89Zr,                            "126514",        "DCM",  "J591 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Margetuximab_89Zr,                    "126740",        "DCM",  "Margetuximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::MEDI551_89Zr,                         "126730",        "DCM",  "MEDI-551 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Mespiperone_C11,                      "424789007",     "SCT",  "Mespiperone C^11^"},
    {CID4021_PETRadiopharmaceutical::Methionine_C11,                       "129510001",     "SCT",  "Methionine C^11^"},
    {CID4021_PETRadiopharmaceutical::MK6240_F18,                           "C4506764",      "UMLS", "MK-6240 F^18^"},
    {CID4021_PETRadiopharmaceutical::Mogamulizumab_89Zr,                   "126738",        "DCM",  "Mogamulizumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::MonoclonalAntibody_64Cu,              "126510",        "DCM",  "Monoclonal Antibody ^64^Cu"},
    {CID4021_PETRadiopharmaceutical::MonoclonalAntibody_89Zr,              "126511",        "DCM",  "Monoclonal Antibody ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::MonoclonalAntibody_I124,              "423249007",     "SCT",  "Monoclonal antibody I^124^"},
    {CID4021_PETRadiopharmaceutical::NanocolloidalAlbumin_89Zr,            "126753",        "DCM",  "Nanocolloidal albumin ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Nifene_F18,                           "126714",        "DCM",  "Nifene F^18^"},
    {CID4021_PETRadiopharmaceutical::Obinituzimab_89Zr,                    "126721",        "DCM",  "Obinituzimab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Ocaratuzumab_89Zr,                    "126723",        "DCM",  "Ocaratuzumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Oxygen_O15,                           "129504001",     "SCT",  "Oxygen O^15^"},
    {CID4021_PETRadiopharmaceutical::OxygenWater_O15,                      "129505000",     "SCT",  "Oxygen-water O^15^"},
    {CID4021_PETRadiopharmaceutical::Palmitate_C11,                        "129514005",     "SCT",  "Palmitate C^11^"},
    {CID4021_PETRadiopharmaceutical::Panitumumab_89Zr,                     "126736",        "DCM",  "Panitumumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Pegdinetanib_89Zr,                    "126728",        "DCM",  "Pegdinetanib ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Pembrolizumab_89Zr,                   "C148167",       "NCIt", "Pembrolizumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::PI2620_F18,                           "C5433257",      "UMLS", "PI-2620 F^18^"},
    {CID4021_PETRadiopharmaceutical::Piflufolastat_F18,                    "C116352",       "NCIt", "Piflufolastat F^18^"},
    {CID4021_PETRadiopharmaceutical::PinatuzumabVedotin_89Zr,              "126725",        "DCM",  "Pinatuzumab vedotin ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::PittsburghCompoundB_C11,              "126500",        "DCM",  "Pittsburgh compound B C^11^"},
    {CID4021_PETRadiopharmaceutical::PK11195_11C,                          "C1609883",      "UMLS", "PK11195 ^11^C"},
    {CID4021_PETRadiopharmaceutical::PolatuzumabVedotin_89Zr,              "126726",        "DCM",  "Polatuzumab vedotin ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::PSMA1007_F18,                         "126758",        "DCM",  "PSMA-1007 F^18^"},
    {CID4021_PETRadiopharmaceutical::PSMA11_Ga68,                          "C118961",       "NCIt", "PSMA-11 Ga^68^"},
    {CID4021_PETRadiopharmaceutical::PSMA617_Ga68,                         "126759",        "DCM",  "PSMA-617 Ga^68^"},
    {CID4021_PETRadiopharmaceutical::PTSM_Cu62,                            "422789008",     "SCT",  "PTSM Cu^62^"},
    {CID4021_PETRadiopharmaceutical::R1507_89Zr,                           "126518",        "DCM",  "R1507 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Raclopride_C11,                       "129512009",     "SCT",  "Raclopride C^11^"},
    {CID4021_PETRadiopharmaceutical::Ranibizumab_89Zr,                     "126742",        "DCM",  "Ranibizumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Rituximab_89Zr,                       "126737",        "DCM",  "Rituximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::RO5323441_89Zr,                       "126755",        "DCM",  "RO5323441 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::RO542908_89Zr,                        "126756",        "DCM",  "RO542908 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::RO6924963_11C,                        "126719",        "DCM",  "RO6924963 ^11^C"},
    {CID4021_PETRadiopharmaceutical::RO6931643_11C,                        "126720",        "DCM",  "RO6931643 ^11^C"},
    {CID4021_PETRadiopharmaceutical::RO6958948_18F,                        "126757",        "DCM",  "RO6958948 ^18^F"},
    {CID4021_PETRadiopharmaceutical::Roledumab_89Zr,                       "126733",        "DCM",  "Roledumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::RubidiumChloride_Rb82,                "129503007",     "SCT",  "Rubidium chloride Rb^82^"},
    {CID4021_PETRadiopharmaceutical::SAR3419_89Zr,                         "126741",        "DCM",  "SAR3419 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Sarcosine_C11,                        "C122684",       "NCIt", "Sarcosine C^11^"},
    {CID4021_PETRadiopharmaceutical::SodiumFluoride_F18,                   "129501009",     "SCT",  "Sodium fluoride F^18^"},
    {CID4021_PETRadiopharmaceutical::SodiumIodide_I124,                    "422980002",     "SCT",  "Sodium iodide I^124^"},
    {CID4021_PETRadiopharmaceutical::Sodium_Na22,                          "71633006",      "SCT",  "Sodium Na^22^"},
    {CID4021_PETRadiopharmaceutical::Spiperone_F18,                        "129499001",     "SCT",  "Spiperone F^18^"},
    {CID4021_PETRadiopharmaceutical::T807_F18,                             "126502",        "DCM",  "T807 F^18^"},
    {CID4021_PETRadiopharmaceutical::THK5317_F18,                          "C4550127",      "UMLS", "THK5317 F^18^"},
    {CID4021_PETRadiopharmaceutical::THK5351_F18,                          "C4279748",      "UMLS", "THK5351 F^18^"},
    {CID4021_PETRadiopharmaceutical::Trastuzumab_89Zr,                     "126512",        "DCM",  "Trastuzumab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::TRC105_89Zr,                          "126749",        "DCM",  "TRC105 ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::Ublituximab_89Zr,                     "126739",        "DCM",  "Ublituximab ^89^Zr"},
    {CID4021_PETRadiopharmaceutical::UCBJ_C11,                             "C4506788",      "UMLS", "UCB-J C^11^"},
    {CID4021_PETRadiopharmaceutical::XmAb5574_89Zr,                        "126734",        "DCM",  "XmAb5574 ^89^Zr"}
};

static const size_t NumberOfStandardCodes = sizeof(StandardCodes) / sizeof(CID4021_CodedEntryStruct);


// indices of the standard coded entries (sorted by coding scheme designator and code value)

static const Uint16 SortedStandardCodeIndices[] =
{
    105, 129,  51,  89,  90, 132,  23,  82,  29,  15,  24, 112,  41,  34,  76,
     10,  11,  12,  25,  45,  46,  47,  68,  78,  79,  80,   1,  93,  26,  27,
     70, 118, 119,  94,  14,  95,  75, 104, 107,  16, 100,   7,  84,  73,  42,
    121, 136,  17,  99, 115,  88, 134,  83, 123, 114,  28,  37,  72, 133,   5,
      4,   0,  92,   9, 116, 117, 120, 108, 110,  35,  36,  32,  33,  39,  40,
     30, 103, 109, 124, 101,  57,   2,  31, 128, 125, 122,  96,  97,  21,  19,
      8,  77,  86,  22, 113,   6,  98,  20,  60,  18,  65,  64, 111,  13,  55,
    126,  91,  44,  54,  58,  56,  85,  69,  59,  49,  71,  52,  53,  74,  63,
     48, 127,  38,  67,   3,  50,  61,  62, 106,  43,  66,  81, 131,  87, 135,
    130, 102
};


// ranges of standard coded entries in SortedStandardCodeIndices (one per coding scheme)

static const DSRContextGroup::CodingSchemeRangeStruct CodingSchemeRanges[] =
{
    {"DCM",  0,   75},
    {"MSH",  75,  1},
    {"NCIt", 76,  7},
    {"SCT",  83,  44},
    {"UMLS", 127, 10}
};

static const size_t NumberOfCodingSchemeRanges = sizeof(CodingSchemeRanges) / sizeof(DSRContextGroup::CodingSchemeRangeStruct);


CID4021_PETRadiopharmaceutical::CID4021_PETRadiopharmaceutical(const DSRCodedEntryValue &selectedValue)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, selectedValue)
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


CID4021_PETRadiopharmaceutical::CID4021_PETRadiopharmaceutical(const EnumType selectedValue,
                                                               const OFBool enhancedEncodingMode)
  : DSRContextGroup(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_NAME, CONTEXT_GROUP_KEYWORD, CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID, getCodedEntry(selectedValue, enhancedEncodingMode))
{
    setExtensible(CONTEXT_GROUP_TYPE);
}


OFCondition CID4021_PETRadiopharmaceutical::selectValue(const EnumType selectedValue,
                                                        const OFBool enhancedEncodingMode)
{
    /* never check the coded entry */
    return DSRContextGroup::selectValue(getCodedEntry(selectedValue, enhancedEncodingMode), OFFalse /*check*/, OFFalse /*definedContextGroup*/);
}


OFCondition CID4021_PETRadiopharmaceutical::findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                           DSRCodedEntryValue *foundCodedEntry,
                                                           const OFBool enhancedEncodingMode) const
{
    OFCondition result = SR_EC_CodedEntryNotInContextGroup;
    /* first, search for standard codes */
    const CID4021_CodedEntryStruct *code = findStandardCodedEntry(searchForCodedEntry, StandardCodes, NumberOfStandardCodes, SortedStandardCodeIndices, CodingSchemeRanges, NumberOfCodingSchemeRanges);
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


void CID4021_PETRadiopharmaceutical::printCodes(STD_NAMESPACE ostream &stream) const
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

DSRCodedEntryValue CID4021_PETRadiopharmaceutical::getCodedEntry(const EnumType value,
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


OFCondition CID4021_PETRadiopharmaceutical::setEnhancedEncodingMode(DSRCodedEntryValue &codedEntryValue)
{
    return codedEntryValue.setEnhancedEncodingMode(CONTEXT_GROUP_NUMBER, "DCMR", CONTEXT_GROUP_VERSION, CONTEXT_GROUP_UID);
}
