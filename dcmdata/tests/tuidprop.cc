/*
 *
 *  Copyright (C) 2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  dcmdata
 *
 *  Author:  Joerg Riesmeier
 *
 *  Purpose: test program for the properties of UIDs
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofmap.h"
#include "dcmtk/dcmdata/dcuid.h"


OFTEST(dcmdata_checkImageStorageSOPClasses)
{
  DcmUIDProperties properties;
  /* each storage SOP Class with IOD type "image" should be listed as an image SOP Class, and vice versa */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
    if (dcmGetPropertiesOfUID(sopClassUID, properties))
    {
      OFCHECK_MSG(properties.subType == EUST_Storage, OFString("SOP Class listed although not a storage SOP Class: ") + sopClassUID);
      if (properties.iodType == EUIT_Image)
        OFCHECK_MSG(dcmIsImageStorageSOPClassUID(sopClassUID), OFString("image storage SOP Class not listed as an image: ") + sopClassUID);
      else
        OFCHECK_MSG(!dcmIsImageStorageSOPClassUID(sopClassUID), OFString("SOP Class listed as an image although not an image: ") + sopClassUID);
    } else
      OFCHECK_FAIL(OFString("no properties for storage SOP Class: ") + sopClassUID);
  }
  /* each image SOP Class should also be listed as a storage SOP Class */
  for (int i = 0; i < numberOfDcmImageSOPClassUIDs; ++i)
    OFCHECK_MSG(dcmIsaStorageSOPClassUID(dcmImageSOPClassUIDs[i], ESSC_Patient), OFString("image SOP Class not listed as a storage SOP Class: ") + dcmImageSOPClassUIDs[i]);
}



OFTEST(dcmdata_lookupUIDs)
{
  /* check the lookup of name and keyword for all storage SOP Classes (and back) */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const char *uid = dcmAllStorageSOPClassUIDs[i];
    const char *name = dcmFindNameOfUID(uid);
    const char *keyword = dcmFindKeywordOfUID(uid);
    OFCHECK_MSG(name != NULL, OFString("no name for UID: ") + uid);
    OFCHECK_MSG(keyword != NULL, OFString("no keyword for UID: ") + uid);
    if (name != NULL)
      OFCHECK_EQUAL(OFString(dcmFindUIDFromName(name)), uid);
    if (keyword != NULL)
      OFCHECK_EQUAL(OFString(dcmFindUIDFromKeyword(keyword)), uid);
  }
  /* check UIDs with more than one entry in the table */
  OFCHECK_EQUAL(OFString(dcmFindNameOfUID(UID_ImplantationPlanSRStorage, "")), "ImplantationPlanSRStorage");
  OFCHECK_EQUAL(OFString(dcmFindUIDFromName("ImplantationPlanSRDocumentStorage")), UID_ImplantationPlanSRStorage);
  OFCHECK_EQUAL(OFString(dcmFindKeywordOfUID(UID_RETIRED_PrintQueueSOPInstance, "")), "PrintQueueInstance");
  OFCHECK_EQUAL(OFString(dcmFindUIDFromKeyword("PrintQueue")), UID_RETIRED_PrintQueueSOPInstance);
  /* check some other UIDs */
  OFCHECK_EQUAL(OFString(dcmFindNameOfUID(UID_LittleEndianExplicitTransferSyntax, "")), "LittleEndianExplicit");
  OFCHECK_EQUAL(OFString(dcmFindKeywordOfUID(UID_LittleEndianExplicitTransferSyntax, "")), "ExplicitVRLittleEndian");
  OFCHECK(dcmFindNameOfUID("1.2.840.10008.5.1.4.1.1") == NULL);
  OFCHECK(dcmFindNameOfUID("1.2.840.10008.5.1.4.1.1.2.") == NULL);
  OFCHECK_EQUAL(OFString(dcmFindNameOfUID("1.2.3.4", "unknown")), "unknown");
  OFCHECK_EQUAL(OFString(dcmFindKeywordOfUID(NULL, "unknown")), "unknown");
  OFCHECK(dcmFindNameOfUID(NULL) == NULL);
}

OFTEST(dcmdata_lookupModalityOfSOPClassUID)
{
  /* check that there is a modality identifier for all storage SOP Classes */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
    OFCHECK_MSG(dcmSOPClassUIDToModality(dcmAllStorageSOPClassUIDs[i]) != NULL, OFString("no modality identifier for storage SOP Class: ") + dcmAllStorageSOPClassUIDs[i]);
  /* check some selected UIDs */
  OFCHECK_EQUAL(OFString(dcmSOPClassUIDToModality(UID_CTImageStorage, "")), "CT");
  OFCHECK_EQUAL(OFString(dcmSOPClassUIDToModality(UID_HangingProtocolStorage, "")), "HP");
  /* check the default value for unknown and missing UIDs */
  OFCHECK_EQUAL(OFString(dcmSOPClassUIDToModality("1.2.3.4", "UNKNOWN")), "UNKNOWN");
  OFCHECK_EQUAL(OFString(dcmSOPClassUIDToModality(UID_VerificationSOPClass, "UNKNOWN")), "UNKNOWN");
  OFCHECK(dcmSOPClassUIDToModality("1.2.3.4") == NULL);
  const char *modality = dcmSOPClassUIDToModality(NULL, "UNKNOWN");
  OFCHECK(modality != NULL);
  if (modality != NULL)
    OFCHECK_EQUAL(OFString(modality), "UNKNOWN");
  OFCHECK(dcmSOPClassUIDToModality(NULL) == NULL);
}

OFTEST(dcmdata_checkUniqueModalityIdentifiers)
{
  OFMap<OFString, OFString> identifiers;
  /* check that no modality identifier is used for more than one storage SOP Class */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const OFString name = dcmFindNameOfUID(dcmAllStorageSOPClassUIDs[i], "");
    const OFString identifier = dcmSOPClassUIDToModality(dcmAllStorageSOPClassUIDs[i], "");
    const OFMap<OFString, OFString>::const_iterator other = identifiers.find(identifier);
    if (other == identifiers.end())
      identifiers[identifier] = name;
    /* some CT images "for processing" intentionally use the same identifier as "for presentation" */
    else if ((name != other->second + "ForProcessing") && (other->second != name + "ForProcessing"))
      OFCHECK_FAIL(OFString("modality identifier \"") + identifier + "\" used for both " + other->second + " and " + name);
  }
}

OFTEST(dcmdata_checkUIDCategories)
{
  DcmUIDProperties properties;
  /* check the consistency of the categories of all storage SOP Classes */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
    if (dcmGetPropertiesOfUID(sopClassUID, properties))
    {
      const size_t categories = properties.categories;
      const OFBool isImage = (properties.iodType == EUIT_Image);
      const OFString details = OFString(dcmFindNameOfUID(sopClassUID, "unknown")) + " (" + sopClassUID + ")";
      /* check for subsets and mutually exclusive categories */
      if (categories & UID_CAT_ENHANCED_IMAGE)
        OFCHECK_MSG(categories & UID_CAT_MULTI_FRAME, OFString("enhanced but not multi-frame: ") + details);
      if (categories & UID_CAT_LEGACY_CONVERTED)
        OFCHECK_MSG(categories & UID_CAT_ENHANCED_IMAGE, OFString("legacy converted but not enhanced: ") + details);
      OFCHECK_MSG(!((categories & UID_CAT_CLASSIC_IMAGE) && (categories & UID_CAT_MULTI_FRAME)), OFString("classic and multi-frame: ") + details);
      OFCHECK_MSG(!((categories & UID_CAT_FOR_PRESENTATION) && (categories & UID_CAT_FOR_PROCESSING)), OFString("for presentation and for processing: ") + details);
      /* this list only contains patient objects */
      OFCHECK_MSG(!(categories & UID_CAT_NON_PATIENT), OFString("non-patient object in list of all storage SOP Classes: ") + details);
      /* some categories are only used for images */
      if (!isImage)
        OFCHECK_MSG(!(categories & (UID_CAT_CLASSIC_IMAGE | UID_CAT_MULTI_FRAME | UID_CAT_ENHANCED_IMAGE | UID_CAT_FOR_PRESENTATION | UID_CAT_FOR_PROCESSING)), OFString("image category for non-image: ") + details);
      /* each image of the DICOM standard should be either a classic or a multi-frame image */
      else if (properties.standard == EUS_DICOM)
        OFCHECK_MSG(((categories & UID_CAT_CLASSIC_IMAGE) != 0) != ((categories & UID_CAT_MULTI_FRAME) != 0), OFString("neither classic nor multi-frame: ") + details);
    } else
      OFCHECK_FAIL(OFString("no properties for storage SOP Class: ") + sopClassUID);
  }
  /* check some selected SOP Classes */
  OFCHECK(dcmGetPropertiesOfUID(UID_CTImageStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_CLASSIC_IMAGE | UID_CAT_FOR_PRESENTATION);
  OFCHECK(dcmGetPropertiesOfUID(UID_CTImageStorageForProcessing, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_CLASSIC_IMAGE | UID_CAT_FOR_PROCESSING);
  OFCHECK(dcmGetPropertiesOfUID(UID_EnhancedCTImageStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_MULTI_FRAME | UID_CAT_ENHANCED_IMAGE | UID_CAT_FOR_PRESENTATION);
  OFCHECK(dcmGetPropertiesOfUID(UID_LegacyConvertedEnhancedCTImageStorageForProcessing, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_MULTI_FRAME | UID_CAT_ENHANCED_IMAGE | UID_CAT_LEGACY_CONVERTED | UID_CAT_FOR_PROCESSING);
  OFCHECK(dcmGetPropertiesOfUID(UID_DigitalXRayImageStorageForPresentation, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_CLASSIC_IMAGE | UID_CAT_FOR_PRESENTATION);
  OFCHECK(dcmGetPropertiesOfUID(UID_UltrasoundMultiframeImageStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_MULTI_FRAME);
  OFCHECK(dcmGetPropertiesOfUID(UID_SegmentationStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_MULTI_FRAME | UID_CAT_ENHANCED_IMAGE | UID_CAT_SEGMENTATION);
  OFCHECK(dcmGetPropertiesOfUID(UID_SurfaceSegmentationStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_SEGMENTATION);
  OFCHECK(dcmGetPropertiesOfUID(UID_MRSpectroscopyStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_MULTI_FRAME | UID_CAT_ENHANCED_IMAGE);
  OFCHECK(dcmGetPropertiesOfUID(UID_HangingProtocolStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_NON_PATIENT);
  OFCHECK(dcmGetPropertiesOfUID(UID_CTDefinedProcedureProtocolStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_NON_PATIENT);
  OFCHECK_EQUAL(properties.otherFlags, UID_PROP_NO_DIR_RECORD);
  OFCHECK(dcmGetPropertiesOfUID(UID_ComprehensiveSRStorage, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_NONE);
  OFCHECK(dcmGetPropertiesOfUID(UID_LittleEndianExplicitTransferSyntax, properties));
  OFCHECK_EQUAL(properties.categories, UID_CAT_NONE);
}




OFTEST(dcmdata_isaStorageSOPClassUID)
{
  /* check all patient and all image storage SOP Classes */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    OFCHECK_MSG(dcmIsaStorageSOPClassUID(dcmAllStorageSOPClassUIDs[i]), OFString("storage SOP Class not recognized: ") + dcmAllStorageSOPClassUIDs[i]);
    OFCHECK_MSG(!dcmIsaStorageSOPClassUID(dcmAllStorageSOPClassUIDs[i], ESSC_NonPatient), OFString("storage SOP Class regarded as non-patient object: ") + dcmAllStorageSOPClassUIDs[i]);
  }
  for (int i = 0; i < numberOfDcmImageSOPClassUIDs; ++i)
    OFCHECK_MSG(dcmIsaStorageSOPClassUID(dcmImageSOPClassUIDs[i], ESSC_Image), OFString("image storage SOP Class not recognized: ") + dcmImageSOPClassUIDs[i]);
  /* check some selected UIDs */
  OFCHECK(!dcmIsaStorageSOPClassUID(UID_HangingProtocolStorage));
  OFCHECK(dcmIsaStorageSOPClassUID(UID_HangingProtocolStorage, ESSC_NonPatient));
  OFCHECK(dcmIsaStorageSOPClassUID(UID_HangingProtocolStorage, ESSC_All));
  OFCHECK(!dcmIsaStorageSOPClassUID(UID_HangingProtocolStorage, ESSC_Image));
  OFCHECK(dcmIsaStorageSOPClassUID(UID_DRAFT_WaveformStorage));
  OFCHECK(!dcmIsaStorageSOPClassUID(UID_ComprehensiveSRStorage, ESSC_Image));
  OFCHECK(!dcmIsaStorageSOPClassUID(UID_MediaStorageDirectoryStorage, ESSC_All));
  OFCHECK(!dcmIsaStorageSOPClassUID(UID_VerificationSOPClass, ESSC_All));
  OFCHECK(!dcmIsaStorageSOPClassUID("1.2.3.4", ESSC_All));
  OFCHECK(!dcmIsaStorageSOPClassUID(NULL, ESSC_All));
}

OFTEST(dcmdata_checkUIDSubTypes)
{
  DcmUIDProperties properties;
  /* check some selected UIDs */
  OFCHECK(dcmGetPropertiesOfUID(UID_CTImageStorage, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Storage);
  OFCHECK(dcmGetPropertiesOfUID(UID_MediaStorageDirectoryStorage, properties));
  OFCHECK_EQUAL(properties.subType, EUST_MediaStorage);
  OFCHECK(dcmGetPropertiesOfUID(UID_FINDStudyRootQueryRetrieveInformationModel, properties));
  OFCHECK_EQUAL(properties.subType, EUST_QueryRetrieve);
  OFCHECK(dcmGetPropertiesOfUID(UID_RepositoryQuery, properties));
  OFCHECK_EQUAL(properties.subType, EUST_QueryRetrieve);
  OFCHECK(dcmGetPropertiesOfUID(UID_GeneralRelevantPatientInformationQuery, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Query);
  OFCHECK(dcmGetPropertiesOfUID(UID_ProductCharacteristicsQuerySOPClass, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Query);
  OFCHECK(dcmGetPropertiesOfUID(UID_FINDModalityWorklistInformationModel, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Worklist);
  OFCHECK(dcmGetPropertiesOfUID(UID_ModalityPerformedProcedureStepSOPClass, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Worklist);
  OFCHECK(dcmGetPropertiesOfUID(UID_UnifiedProcedureStepPullSOPClass, properties));
  OFCHECK_EQUAL(properties.subType, EUST_Worklist);
  OFCHECK(dcmGetPropertiesOfUID(UID_StorageCommitmentPushModelSOPClass, properties));
  OFCHECK_EQUAL(properties.subType, EUST_StorageCommitment);
  OFCHECK(dcmGetPropertiesOfUID(UID_StorageCommitmentPushModelSOPInstance, properties));
  OFCHECK_EQUAL(properties.subType, EUST_StorageCommitment);
  OFCHECK(dcmGetPropertiesOfUID(UID_HotIronColorPaletteSOPInstance, properties));
  OFCHECK_EQUAL(properties.subType, EUST_ColorPalette);
  OFCHECK(dcmGetPropertiesOfUID(UID_VerificationSOPClass, properties));
  OFCHECK_EQUAL(properties.subType, EUST_other);
}

OFTEST(dcmdata_checkStorageSOPClassUIDWithProperties)
{
  DcmUIDProperties properties;
  /* check the helper functions for all storage SOP Classes */
  for (int i = 0; i < numberOfDcmAllStorageSOPClassUIDs; ++i)
  {
    const char *sopClassUID = dcmAllStorageSOPClassUIDs[i];
    if (dcmGetPropertiesOfUID(sopClassUID, properties))
    {
      const OFBool isDraft = (properties.validity == EUV_Draft);
      const OFString details = OFString(dcmFindNameOfUID(sopClassUID, "unknown")) + " (" + sopClassUID + ")";
      OFCHECK_MSG(dcmIsStorageSOPClassUIDWithIODType(sopClassUID, properties.iodType, OFTrue /*includeDraft*/), OFString("IOD type not recognized: ") + details);
      OFCHECK_MSG(dcmIsStorageSOPClassUIDWithIODType(sopClassUID, properties.iodType) != isDraft, OFString("draft status not considered for IOD type: ") + details);
      OFCHECK_MSG(!dcmIsStorageSOPClassUIDWithIODType(sopClassUID, (properties.iodType == EUIT_Image) ? EUIT_Waveform : EUIT_Image, OFTrue /*includeDraft*/), OFString("wrong IOD type recognized: ") + details);
      if (properties.categories != UID_CAT_NONE)
      {
        OFCHECK_MSG(dcmIsStorageSOPClassUIDWithCategory(sopClassUID, properties.categories, OFTrue /*includeDraft*/), OFString("categories not recognized: ") + details);
        OFCHECK_MSG(dcmIsStorageSOPClassUIDWithCategory(sopClassUID, properties.categories) != isDraft, OFString("draft status not considered for categories: ") + details);
      }
    } else
      OFCHECK_FAIL(OFString("no properties for storage SOP Class: ") + sopClassUID);
  }
  /* check some selected UIDs */
  OFCHECK(dcmIsStorageSOPClassUIDWithIODType(UID_TwelveLeadECGWaveformStorage, EUIT_Waveform));
  OFCHECK(dcmIsStorageSOPClassUIDWithIODType(UID_DICONDE_UltrasoundWaveformStorage, EUIT_Waveform));
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType(UID_DRAFT_WaveformStorage, EUIT_Waveform));
  OFCHECK(dcmIsStorageSOPClassUIDWithIODType(UID_DRAFT_WaveformStorage, EUIT_Waveform, OFTrue /*includeDraft*/));
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType(UID_CTImageStorage, EUIT_Waveform));
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType(UID_VerificationSOPClass, EUIT_other));
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType(UID_MediaStorageDirectoryStorage, EUIT_other, OFTrue /*includeDraft*/));
  OFCHECK(dcmGetPropertiesOfUID(UID_MediaStorageDirectoryStorage, properties));
  OFCHECK_EQUAL(properties.subType, EUST_MediaStorage);
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType("1.2.3.4", EUIT_Image));
  OFCHECK(!dcmIsStorageSOPClassUIDWithIODType(NULL, EUIT_Image));
  OFCHECK(dcmIsStorageSOPClassUIDWithCategory(UID_SegmentationStorage, UID_CAT_SEGMENTATION));
  OFCHECK(dcmIsStorageSOPClassUIDWithCategory(UID_SegmentationStorage, UID_CAT_SEGMENTATION | UID_CAT_ENHANCED_IMAGE));
  OFCHECK(!dcmIsStorageSOPClassUIDWithCategory(UID_SegmentationStorage, UID_CAT_SEGMENTATION | UID_CAT_LEGACY_CONVERTED));
  OFCHECK(dcmIsStorageSOPClassUIDWithCategory(UID_HangingProtocolStorage, UID_CAT_NON_PATIENT));
  OFCHECK(!dcmIsStorageSOPClassUIDWithCategory(UID_CTImageStorage, UID_CAT_NONE));
  OFCHECK(!dcmIsStorageSOPClassUIDWithCategory(NULL, UID_CAT_CLASSIC_IMAGE));
}
