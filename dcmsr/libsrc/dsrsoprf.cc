/*
 *
 *  Copyright (C) 2002-2026, OFFIS e.V.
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRSOPInstanceReferenceList
 *             - InstanceStruct, SeriesStruct, StudyStruct
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrsoprf.h"
#include "dcmtk/dcmsr/dsrxmld.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dctagnam.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcvrae.h"
#include "dcmtk/dcmdata/dcvrcs.h"
#include "dcmtk/dcmdata/dcvrsh.h"
#include "dcmtk/dcmdata/dcvrui.h"
#include "dcmtk/dcmdata/dcvrur.h"

#include <set>   /* for std::set */


// --- helper function ---

// check whether reading a list of references has to be aborted because of the given status,
// i.e. whether this is a fatal error (other errors are only reported and the item is skipped)
static OFBool isFatalReadError(const OFCondition &status)
{
    return (status == EC_MemoryExhausted) ||
           (status == SR_EC_SOPInstanceInDifferentSeries) ||
           (status == SR_EC_SeriesInDifferentStudy);
}


// create log message on a SOP Instance that is already referenced in a different series
static OFString createDuplicateInstanceMessage(const OFString &sopClassUID,
                                               const OFString &instanceUID,
                                               const OFString &otherSOPClassUID,
                                               const OFString &otherSeriesUID)
{
    const OFBool differentSOPClass = (otherSOPClassUID != sopClassUID);
    OFString message = "SOP Instance \"" + instanceUID + "\"";
    if (differentSOPClass)
        message += " (SOP Class \"" + sopClassUID + "\")";
    message += " already exists in reference list in different series \"" + otherSeriesUID + "\"";
    if (differentSOPClass)
        message += " with different SOP Class \"" + otherSOPClassUID + "\"";
    return message;
}


// create log message on a series that is already referenced in a different study
static OFString createDuplicateSeriesMessage(const OFString &seriesUID,
                                             const OFString &otherStudyUID)
{
    return "Series \"" + seriesUID + "\" already exists in reference list in different study \"" + otherStudyUID + "\"";
}


// --- DSRSOPInstanceReferenceList::InstanceStruct ---

DSRSOPInstanceReferenceList::InstanceStruct::InstanceStruct(const OFString &sopClassUID,
                                                            const OFString &instanceUID)
  : SOPClassUID(sopClassUID),
    InstanceUID(instanceUID),
    PurposeOfReference()
{
}

void DSRSOPInstanceReferenceList::InstanceStruct::clear()
{
    PurposeOfReference.clear();
}


void DSRSOPInstanceReferenceList::InstanceStruct::setPurposeOfReferenceIfEmpty(const DSRCodedEntryValue &codeValue)
{
    if (!codeValue.isEmpty())
    {
        /* only set the value if the member variable is still empty */
        if (PurposeOfReference.isEmpty())
        {
            DCMSR_DEBUG("Using purpose of reference of further occurrence for SOP Instance \"" << InstanceUID << "\"");
            PurposeOfReference = codeValue;
        }
        else if (codeValue != PurposeOfReference)
        {
            DCMSR_WARN("Different purpose of reference " << codeValue << " for SOP Instance \"" << InstanceUID
                << "\" in reference list, ignoring");
        }
    }
}



// --- DSRSOPInstanceReferenceList::InstanceIndexStruct ---


DSRSOPInstanceReferenceList::InstanceIndexStruct::InstanceIndexStruct()
  : Entries(),
    NumberOfDuplicates(0)
{
}


void DSRSOPInstanceReferenceList::InstanceIndexStruct::clear()
{
    Entries.clear();
    NumberOfDuplicates = 0;
}


void DSRSOPInstanceReferenceList::InstanceIndexStruct::addEntry(const IndexEntryStruct &entry)
{
    /* the key is a pointer to the SOP Instance UID stored in the instance structure,
     * further occurrences of the same UID are inserted after the existing ones */
    const OFString *key = &((*entry.Instance)->InstanceUID);
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::iterator iter = Entries.insert(OFMake_pair(key, entry));
    /* count further occurrences, i.e. check whether the previous entry has the same key */
    if ((iter != Entries.begin()) && (*((--iter)->first) == *key))
        ++NumberOfDuplicates;
}


void DSRSOPInstanceReferenceList::InstanceIndexStruct::removeEntry(const OFString &instanceUID,
                                                                    const SeriesStruct *series)
{
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::iterator iter = Entries.lower_bound(&instanceUID);
    const std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::iterator last = Entries.upper_bound(&instanceUID);
    /* check whether there is more than one occurrence of the SOP Instance UID */
    OFBool multiple = OFFalse;
    if (iter != last)
    {
        std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::iterator next = iter;
        multiple = (++next != last);
    }
    /* search for the occurrence in the given series */
    while ((iter != last) && (iter->second.Series != series))
        ++iter;
    if (iter != last)
    {
        Entries.erase(iter);
        /* if there was more than one occurrence, there is one duplicate less */
        if (multiple)
            --NumberOfDuplicates;
    }
}


const DSRSOPInstanceReferenceList::IndexEntryStruct *DSRSOPInstanceReferenceList::InstanceIndexStruct::findEntry(const OFString &instanceUID) const
{
    const IndexEntryStruct *result = NULL;
    /* the first occurrence is the first entry with the given key (not necessarily the one found by find()) */
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator iter = Entries.lower_bound(&instanceUID);
    if ((iter != Entries.end()) && (*(iter->first) == instanceUID))
        result = &(iter->second);
    return result;
}


const DSRSOPInstanceReferenceList::IndexEntryStruct *DSRSOPInstanceReferenceList::InstanceIndexStruct::findEntry(const OFString &instanceUID,
                                                                                                                 const SeriesStruct *series) const
{
    const IndexEntryStruct *result = NULL;
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator iter = Entries.lower_bound(&instanceUID);
    const std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator last = Entries.upper_bound(&instanceUID);
    /* search for the occurrence in the given series */
    while ((iter != last) && (result == NULL))
    {
        if (iter->second.Series == series)
            result = &(iter->second);
        ++iter;
    }
    return result;
}


OFBool DSRSOPInstanceReferenceList::InstanceIndexStruct::hasEntry(const OFString &sopClassUID,
                                                                  const OFString &instanceUID) const
{
    OFBool result = OFFalse;
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator iter = Entries.lower_bound(&instanceUID);
    const std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator last = Entries.upper_bound(&instanceUID);
    /* check all occurrences of the SOP Instance UID */
    while ((iter != last) && !result)
    {
        result = ((*iter->second.Instance)->SOPClassUID == sopClassUID);
        ++iter;
    }
    return result;
}


OFBool DSRSOPInstanceReferenceList::InstanceIndexStruct::hasMultipleEntries(const OFString &instanceUID) const
{
    OFBool result = OFFalse;
    std::multimap<const OFString *, IndexEntryStruct, InstanceUIDCompareStruct>::const_iterator iter = Entries.lower_bound(&instanceUID);
    /* check whether the first entry and the next one have the given key */
    if ((iter != Entries.end()) && (*(iter->first) == instanceUID))
    {
        ++iter;
        result = (iter != Entries.end()) && (*(iter->first) == instanceUID);
    }
    return result;
}


// --- DSRSOPInstanceReferenceList::SeriesStruct ---


DSRSOPInstanceReferenceList::SeriesStruct::SeriesStruct(const OFString &seriesUID,
                                                        StudyStruct &study,
                                                        InstanceIndexStruct &index)
  : SeriesUID(seriesUID),
    RetrieveAETitle(),
    RetrieveLocationUID(),
    RetrieveURL(),
    StorageMediaFileSetID(),
    StorageMediaFileSetUID(),
    InstanceList(),
    Iterator(),
    Study(study),
    Index(index)
{
    /* initialize list cursor */
    Iterator = InstanceList.end();
}


DSRSOPInstanceReferenceList::SeriesStruct::~SeriesStruct()
{
    Iterator = InstanceList.begin();
    const OFListIterator(InstanceStruct *) last = InstanceList.end();
    /* delete all items and free memory */
    while (Iterator != last)
    {
        delete (*Iterator);
        Iterator = InstanceList.erase(Iterator);
    }
}


size_t DSRSOPInstanceReferenceList::SeriesStruct::getNumberOfInstances() const
{
    return InstanceList.size();
}


size_t DSRSOPInstanceReferenceList::SeriesStruct::collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const
{
    size_t result = 0;
    OFListConstIterator(InstanceStruct *) iter = InstanceList.begin();
    const OFListConstIterator(InstanceStruct *) last = InstanceList.end();
    /* for all instances in the list */
    while (iter != last)
    {
        /* add SOP Class and Instance UID to the given list (without checking them) */
        if (*iter != NULL)
        {
            instanceList.push_back(DSRCompositeReferenceValue((*iter)->SOPClassUID, (*iter)->InstanceUID, OFFalse /*check*/));
            ++result;
        }
        ++iter;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::read(DcmItem &dataset,
                                                            const size_t flags)
{
    /* first, read optional attributes on series level */
    readSeriesAttribute(dataset, DCM_RetrieveAETitle, RetrieveAETitle, "1-n");
    readSeriesAttribute(dataset, DCM_RetrieveLocationUID, RetrieveLocationUID, "1");
    readSeriesAttribute(dataset, DCM_RetrieveURL, RetrieveURL, "1");
    readSeriesAttribute(dataset, DCM_StorageMediaFileSetID, StorageMediaFileSetID, "1");
    readSeriesAttribute(dataset, DCM_StorageMediaFileSetUID, StorageMediaFileSetUID, "1");
    /* then, check whether sequence is present and non-empty */
    DcmSequenceOfItems *sequence = NULL;
    OFCondition result = dataset.findAndGetSequence(DCM_ReferencedSOPSequence, sequence);
    checkElementValue(sequence, DCM_ReferencedSOPSequence, "1-n", "1", result);
    if (result.good())
    {
        const DuplicateHandling handling = getDuplicateHandling(flags, RF_skipDuplicateReferences, RF_acceptDuplicateReferences);
        /* iterate over all sequence items */
        DcmObject *object = NULL;
        while ((object = sequence->nextInContainer(object)) != NULL)
        {
            DcmItem *item = OFstatic_cast(DcmItem *, object);
            /* get the SOP Class and SOP Instance UID */
            OFString sopClassUID, instanceUID;
            if (getAndCheckStringValueFromDataset(*item, DCM_ReferencedSOPClassUID, sopClassUID, "1", "1", "ReferencedSOPSequence").good() &&
                getAndCheckStringValueFromDataset(*item, DCM_ReferencedSOPInstanceUID, instanceUID, "1", "1", "ReferencedSOPSequence").good())
            {
                /* check whether instance item already exists */
                InstanceStruct *instance = gotoInstance(instanceUID);
                if (instance == NULL)
                {
                    /* before adding the first instance, check whether the series is already referenced
                       in a different study (an empty series is not regarded as a duplicate) */
                    if (InstanceList.empty())
                    {
                        result = Study.checkSeriesForReading(SeriesUID, handling);
                        if (result.bad())
                            break;
                    }
                    /* if not, check whether the instance is already referenced in a different series */
                    const OFCondition status = checkInstanceForReading(sopClassUID, instanceUID, handling);
                    if (status.good())
                    {
                        /* create new instance list item (and select it) */
                        instance = appendInstance(sopClassUID, instanceUID);
                        if (instance != NULL)
                        {
                            /* read additional information */
                            instance->PurposeOfReference.readSequence(*item, DCM_PurposeOfReferenceCodeSequence, "3", flags);
                        } else {
                            result = EC_MemoryExhausted;
                            break;
                        }
                    }
                    else if (handling == abortReading)
                    {
                        result = status;
                        break;
                    }
                } else {
                    /* report a warning message and ignore this entry */
                    if (instance->SOPClassUID != sopClassUID)
                    {
                        DCMSR_WARN("SOP Instance \"" << instanceUID << "\" (SOP Class \"" << sopClassUID << "\") already exists in reference list "
                            << "with different SOP Class \"" << instance->SOPClassUID << "\", ignoring");
                    } else {
                        DCMSR_WARN("SOP Instance \"" << instanceUID << "\" already exists in reference list, ignoring");
                        /* but use the purpose of reference of this entry (if needed) */
                        DSRCodedEntryValue purposeOfReference;
                        purposeOfReference.readSequence(*item, DCM_PurposeOfReferenceCodeSequence, "3", flags);
                        instance->setPurposeOfReferenceIfEmpty(purposeOfReference);
                    }
                }
            }
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::write(DcmItem &dataset) const
{
    OFCondition result = EC_Normal;
    /* store the series level attributes */
    dataset.putAndInsertOFStringArray(DCM_SeriesInstanceUID, SeriesUID);
    /* write optional attributes if non-empty */
    if (!RetrieveAETitle.empty())
        dataset.putAndInsertOFStringArray(DCM_RetrieveAETitle, RetrieveAETitle);
    if (!RetrieveLocationUID.empty())
        dataset.putAndInsertOFStringArray(DCM_RetrieveLocationUID, RetrieveLocationUID);
    if (!RetrieveURL.empty())
        dataset.putAndInsertOFStringArray(DCM_RetrieveURL, RetrieveURL);
    if (!StorageMediaFileSetID.empty())
        dataset.putAndInsertOFStringArray(DCM_StorageMediaFileSetID, StorageMediaFileSetID);
    if (!StorageMediaFileSetUID.empty())
        dataset.putAndInsertOFStringArray(DCM_StorageMediaFileSetUID, StorageMediaFileSetUID);
    /* iterate over all list items */
    OFListConstIterator(InstanceStruct *) iter = InstanceList.begin();
    const OFListConstIterator(InstanceStruct *) last = InstanceList.end();
    while ((iter != last) && result.good())
    {
        InstanceStruct *instance = *iter;
        /* check whether list item really exists */
        if (instance != NULL)
        {
            DcmItem *item = NULL;
            /* create a new item (and a sequence if required) */
            result = dataset.findOrCreateSequenceItem(DCM_ReferencedSOPSequence, item, -2 /*append new*/);
            if (result.good())
            {
                /* store the instance level attributes */
                item->putAndInsertOFStringArray(DCM_ReferencedSOPClassUID, instance->SOPClassUID);
                item->putAndInsertOFStringArray(DCM_ReferencedSOPInstanceUID, instance->InstanceUID);
                if (!instance->PurposeOfReference.isEmpty())    // optional
                    instance->PurposeOfReference.writeSequence(*item, DCM_PurposeOfReferenceCodeSequence);
            }
        }
        iter++;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::readXML(const DSRXMLDocument &doc,
                                                               DSRXMLCursor cursor,
                                                               const size_t flags)
{
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        /* first, read optional elements on series level */
        OFString value;
        const DSRXMLCursor retrieveCursor = doc.getNamedNode(cursor, "retrieve", OFFalse /*required*/);
        if (retrieveCursor.valid())
        {
            doc.getStringFromNodeContent(doc.getNamedChildNode(retrieveCursor, "aetitle", OFFalse /*required*/), value);
            setSeriesAttribute(RetrieveAETitle, DCM_RetrieveAETitle, value);
            doc.getStringFromAttribute(doc.getNamedChildNode(retrieveCursor, "location", OFFalse /*required*/), value,
                "uid", OFFalse /*encoding*/, OFFalse /*required*/);
            setSeriesAttribute(RetrieveLocationUID, DCM_RetrieveLocationUID, value);
            doc.getStringFromNodeContent(doc.getNamedChildNode(retrieveCursor, "url", OFFalse /*required*/), value);
            setSeriesAttribute(RetrieveURL, DCM_RetrieveURL, value);
        }
        const DSRXMLCursor filesetCursor = doc.getNamedNode(cursor, "fileset", OFFalse /*required*/);
        if (filesetCursor.valid())
        {
            doc.getStringFromAttribute(filesetCursor, value, "uid", OFFalse /*encoding*/, OFFalse /*required*/);
            setSeriesAttribute(StorageMediaFileSetUID, DCM_StorageMediaFileSetUID, value);
            doc.getStringFromNodeContent(filesetCursor, value);
            setSeriesAttribute(StorageMediaFileSetID, DCM_StorageMediaFileSetID, value);
        }
        /* then proceed with instance level elements */
        const DuplicateHandling handling = getDuplicateHandling(flags, XF_skipDuplicateReferences, XF_acceptDuplicateReferences);
        OFString sopClassUID, instanceUID;
        do {
            /* iterate over all "value" elements */
            cursor = doc.getNamedNode(cursor, "value");
            if (cursor.valid())
            {
                const DSRXMLCursor instanceCursor = cursor.getChild();
                if (!doc.getStringFromAttribute(doc.getNamedNode(instanceCursor, "sopclass"), sopClassUID, "uid").empty() &&
                    !doc.getStringFromAttribute(doc.getNamedNode(instanceCursor, "instance"), instanceUID, "uid").empty())
                {
                    /* check whether instance item already exists,
                       because the internal structure is organized in a strictly hierarchical manner */
                    InstanceStruct *instance = gotoInstance(instanceUID);
                    if (instance == NULL)
                    {
                        OFCondition status = EC_Normal;
                        /* before adding the first instance, check whether the series is already referenced
                           in a different study (an empty series is not regarded as a duplicate) */
                        if (InstanceList.empty())
                        {
                            status = Study.checkSeriesForReading(SeriesUID, handling);
                            if (status.bad())
                            {
                                result = status;
                                break;
                            }
                        }
                        /* if not, check whether the instance is already referenced in a different series */
                        status = checkInstanceForReading(sopClassUID, instanceUID, handling);
                        if (status.good())
                        {
                            /* create a new instance list item (and select it) */
                            instance = appendInstance(sopClassUID, instanceUID);
                            if (instance != NULL)
                            {
                                /* read additional information */
                                instance->PurposeOfReference.readXML(doc, doc.getNamedNode(instanceCursor, "purpose", OFFalse /*required*/), flags);
                                result = EC_Normal;
                            } else {
                                result = EC_MemoryExhausted;
                                break;
                            }
                        }
                        else if (handling == abortReading)
                        {
                            result = status;
                            break;
                        }
                    } else {
                        /* report a warning message and ignore this entry */
                        if (instance->SOPClassUID != sopClassUID)
                        {
                            DCMSR_WARN("SOP Instance \"" << instanceUID << "\" (SOP Class \"" << sopClassUID << "\") already exists in reference list "
                                << "with different SOP Class \"" << instance->SOPClassUID << "\", ignoring");
                        } else {
                            DCMSR_WARN("SOP Instance \"" << instanceUID << "\" already exists in reference list, ignoring");
                            /* but use the purpose of reference of this entry (if needed) */
                            DSRCodedEntryValue purposeOfReference;
                            purposeOfReference.readXML(doc, doc.getNamedNode(instanceCursor, "purpose", OFFalse /*required*/), flags);
                            instance->setPurposeOfReferenceIfEmpty(purposeOfReference);
                        }
                    }
                }
                /* proceed with next node */
                cursor.gotoNext();
            }
        } while (cursor.valid());
    }
    /* no new instance has been added, check whether the series is really empty */
    if (result == SR_EC_InvalidDocument)
    {
        /* if so, report a warning message (the series is removed later) */
        if (InstanceList.empty())
            DCMSR_WARN("Series \"" << SeriesUID << "\" empty in reference list, ignoring");
        else
            result = EC_Normal;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::writeXML(STD_NAMESPACE ostream &stream,
                                                                const size_t flags) const
{
    /* write the series level attributes */
    stream << "<series uid=\"" << SeriesUID << "\">" << OFendl;
    /* check whether "retrieve" information is available */
    if ((flags & XF_writeEmptyTags) || !RetrieveAETitle.empty() || !RetrieveLocationUID.empty() || !RetrieveURL.empty())
    {
        stream << "<retrieve>" << OFendl;
        writeStringValueToXML(stream, RetrieveAETitle, "aetitle", (flags & XF_writeEmptyTags) > 0);
        if ((flags & XF_writeEmptyTags) || !RetrieveLocationUID.empty())
        {
            stream << "<location";
            if (!RetrieveLocationUID.empty())
                stream << " uid=\"" << RetrieveLocationUID << "\"";
            stream << "/>" << OFendl;
        }
        writeStringValueToXML(stream, RetrieveURL, "url", (flags & XF_writeEmptyTags) > 0);
        stream << "</retrieve>" << OFendl;
    }
    if ((flags & XF_writeEmptyTags) || !StorageMediaFileSetUID.empty() || !StorageMediaFileSetID.empty())
    {
        stream << "<fileset";
        if (!StorageMediaFileSetUID.empty())
            stream << " uid=\"" << StorageMediaFileSetUID << "\"";
        stream << ">" << StorageMediaFileSetID << "</fileset>" << OFendl;
    }
    /* iterate over all list items */
    OFListConstIterator(InstanceStruct *) iter = InstanceList.begin();
    const OFListConstIterator(InstanceStruct *) last = InstanceList.end();
    while (iter != last)
    {
        InstanceStruct *instance = *iter;
        /* check whether list item really exists */
        if (instance != NULL)
        {
            /* write instance level */
            stream << "<value>" << OFendl;
            stream << "<sopclass uid=\"" << instance->SOPClassUID << "\">";
            /* retrieve name of SOP Class (if known) */
            stream << dcmFindNameOfUID(instance->SOPClassUID.c_str(), "" /* empty value as default */);
            stream << "</sopclass>" << OFendl;
            stream << "<instance uid=\"" << instance->InstanceUID << "\"/>" << OFendl;
            /* purpose of reference (optional) */
            if (instance->PurposeOfReference.isValid())
            {
                if (flags & DSRTypes::XF_codeComponentsAsAttribute)
                    stream << "<purpose";     // bracket ">" is closed in next writeXML() call
                else
                    stream << "<purpose>" << OFendl;
                instance->PurposeOfReference.writeXML(stream, flags);
                stream << "</purpose>" << OFendl;
            }
            stream << "</value>" << OFendl;
        }
        iter++;
    }
    stream << "</series>" << OFendl;
    return EC_Normal;
}


DSRSOPInstanceReferenceList::InstanceStruct *DSRSOPInstanceReferenceList::SeriesStruct::gotoInstance(const OFString &instanceUID)
{
    InstanceStruct *instance = NULL;
    /* first, check whether the current instance is the one we're searching for */
    if ((Iterator != InstanceList.end()) && (*Iterator != NULL) && ((*Iterator)->InstanceUID == instanceUID))
        instance = *Iterator;
    else
    {
        /* search for given SOP Instance UID in this series (using the index) */
        const IndexEntryStruct *entry = Index.findEntry(instanceUID, this);
        if (entry != NULL)
        {
            Iterator = entry->Instance;
            instance = *Iterator;
        } else
            Iterator = InstanceList.end();
    }
    return instance;
}


DSRSOPInstanceReferenceList::InstanceStruct *DSRSOPInstanceReferenceList::SeriesStruct::appendInstance(const OFString &sopClassUID,
                                                                                                       const OFString &instanceUID)
{
    InstanceStruct *instance = new InstanceStruct(sopClassUID, instanceUID);
    if (instance != NULL)
    {
        /* add it to the list of instances */
        InstanceList.push_back(instance);
        /* set cursor to new position */
        Iterator = --InstanceList.end();
        /* and add it to the index */
        IndexEntryStruct entry;
        entry.Study = &Study;
        entry.Series = this;
        entry.Instance = Iterator;
        Index.addEntry(entry);
    }
    return instance;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::checkInstanceForReading(const OFString &sopClassUID,
                                                                               const OFString &instanceUID,
                                                                               const DuplicateHandling handling) const
{
    OFCondition result = EC_Normal;
    /* search for the instance in all other series (using the index) */
    const IndexEntryStruct *otherEntry = Index.findEntry(instanceUID);
    if (otherEntry != NULL)
    {
        reportDuplicateForReading(createDuplicateInstanceMessage(sopClassUID, instanceUID, (*otherEntry->Instance)->SOPClassUID, otherEntry->Series->SeriesUID), handling);
        if (handling != acceptReference)
            result = SR_EC_SOPInstanceInDifferentSeries;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::gotoFirstItem()
{
    OFCondition result = EC_IllegalCall;
    /* check for empty instance list */
    if (!InstanceList.empty())
    {
        /* set cursor to first list item */
        Iterator = InstanceList.begin();
        /* check whether list item is valid */
        if (*Iterator != NULL)
            result = EC_Normal;
        else
            result = EC_CorruptedData;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::gotoNextItem()
{
    OFCondition result = EC_IllegalCall;
    /* goto next list item */
    if (++Iterator != InstanceList.end())
    {
        /* check whether list item is valid */
        if (*Iterator != NULL)
            result = EC_Normal;
        else
            result = EC_CorruptedData;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::addItem(const OFString &sopClassUID,
                                                               const OFString &instanceUID)
{
    OFCondition result = EC_Normal;
    /* check whether series already exists */
    InstanceStruct *instance = gotoInstance(instanceUID);
    if (instance == NULL)
    {
        /* if not, create new instance item and add it to the list (and select it) */
        if (appendInstance(sopClassUID, instanceUID) == NULL)
            result = EC_MemoryExhausted;
    } else {
        /* check whether given SOP Class is the same as stored */
        if (instance->SOPClassUID != sopClassUID)
            result = SR_EC_DifferentSOPClassesForAnInstance;
        else {
            /* report that nothing has been added (the caller decides what to do) */
            DCMSR_DEBUG("SOP Instance \"" << instanceUID << "\" already exists in reference list, ignoring");
            result = SR_EC_SOPInstanceAlreadyReferenced;
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::SeriesStruct::removeItem()
{
    OFCondition result = EC_IllegalCall;
    /* check whether list is empty or iterator is invalid */
    if (!InstanceList.empty() && (Iterator != InstanceList.end()))
    {
        /* remove item from the index */
        if (*Iterator != NULL)
            Index.removeEntry((*Iterator)->InstanceUID, this);
        /* free memory */
        delete (*Iterator);
        /* remove item from list */
        Iterator = InstanceList.erase(Iterator);
        result = EC_Normal;
    }
    return result;
}


void DSRSOPInstanceReferenceList::SeriesStruct::setSeriesAttribute(OFString &member,
                                                                   const DcmTagKey &tagKey,
                                                                   const OFString &value)
{
    /* only set the value if the member variable is still empty */
    if (member.empty())
        member = value;
    else if (!value.empty() && (value != member))
    {
        /* e.g. the same series appears in more than one item */
        DCMSR_WARN("Different value \"" << value << "\" of " << DcmTagWithName(tagKey) << " for series \""
            << SeriesUID << "\" in reference list, ignoring");
    }
}


void DSRSOPInstanceReferenceList::SeriesStruct::readSeriesAttribute(DcmItem &dataset,
                                                                    const DcmTagKey &tagKey,
                                                                    OFString &member,
                                                                    const OFString &vm)
{
    OFString value;
    /* the status is not checked on purpose: an absent attribute results in an empty value
     * (which is ignored if the member is already set), an invalid value is kept as is */
    getAndCheckStringValueFromDataset(dataset, tagKey, value, vm, "3", "ReferencedSeriesSequence");
    setSeriesAttribute(member, tagKey, value);
}


// --- DSRSOPInstanceReferenceList::StudyStruct ---


DSRSOPInstanceReferenceList::StudyStruct::StudyStruct(const OFString &studyUID,
                                                      const DSRSOPInstanceReferenceList &list,
                                                      InstanceIndexStruct &index)
  : StudyUID(studyUID),
    SeriesList(),
    Iterator(),
    List(list),
    Index(index)
{
    /* initialize list cursor */
    Iterator = SeriesList.end();
}


DSRSOPInstanceReferenceList::StudyStruct::~StudyStruct()
{
    Iterator = SeriesList.begin();
    const OFListIterator(SeriesStruct *) last = SeriesList.end();
    /* delete all items and free memory */
    while (Iterator != last)
    {
        delete (*Iterator);
        Iterator = SeriesList.erase(Iterator);
    }
}


size_t DSRSOPInstanceReferenceList::StudyStruct::getNumberOfInstances() const
{
    size_t result = 0;
    OFListConstIterator(SeriesStruct *) iter = SeriesList.begin();
    const OFListConstIterator(SeriesStruct *) last = SeriesList.end();
    /* for all series in the list */
    while (iter != last)
    {
        /* sum up the number of instances */
        if (*iter != NULL)
            result += (*iter)->getNumberOfInstances();
        ++iter;
    }
    return result;
}


size_t DSRSOPInstanceReferenceList::StudyStruct::collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const
{
    size_t result = 0;
    OFListConstIterator(SeriesStruct *) iter = SeriesList.begin();
    const OFListConstIterator(SeriesStruct *) last = SeriesList.end();
    /* for all series in the list */
    while (iter != last)
    {
        /* collect the instances on series level */
        if (*iter != NULL)
            result += (*iter)->collectInstances(instanceList);
        ++iter;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::read(DcmItem &dataset,
                                                           const size_t flags)
{
    /* first, check whether sequence is present and non-empty */
    DcmSequenceOfItems *sequence = NULL;
    OFCondition result = dataset.findAndGetSequence(DCM_ReferencedSeriesSequence, sequence);
    checkElementValue(sequence, DCM_ReferencedSeriesSequence, "1-n", "1", result);
    if (result.good())
    {
        const DuplicateHandling handling = getDuplicateHandling(flags, RF_skipDuplicateReferences, RF_acceptDuplicateReferences);
        /* iterate over all sequence items */
        DcmObject *object = NULL;
        while ((object = sequence->nextInContainer(object)) != NULL)
        {
            DcmItem *item = OFstatic_cast(DcmItem *, object);
            /* get the Series Instance UID */
            OFString seriesUID;
            if (getAndCheckStringValueFromDataset(*item, DCM_SeriesInstanceUID, seriesUID, "1", "1", "ReferencedSeriesSequence").good())
            {
                /* check whether series item already exists,
                    because the internal structure is organized in a strictly hierarchical manner  */
                SeriesStruct *series = gotoSeries(seriesUID);
                if (series == NULL)
                {
                    /* if not, create a new series list item (and select it) */
                    series = appendSeries(seriesUID);
                }
                /* read further attributes on series level and the instance level */
                OFCondition status = (series != NULL) ? series->read(*item, flags) : EC_MemoryExhausted;
                /* skip a series that is already referenced in a different study (has already been reported) */
                if ((status == SR_EC_SeriesInDifferentStudy) && (handling == skipReference))
                    status = EC_Normal;
                /* abort in case of a fatal error (an incomplete item is only reported and skipped) */
                if (isFatalReadError(status))
                {
                    result = status;
                    break;
                }
            }
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::write(DcmItem &dataset) const
{
    OFCondition result = EC_Normal;
    /* store the study level attributes */
    dataset.putAndInsertOFStringArray(DCM_StudyInstanceUID, StudyUID);
    /* iterate over all list items */
    OFListConstIterator(SeriesStruct *) iter = SeriesList.begin();
    const OFListConstIterator(SeriesStruct *) last = SeriesList.end();
    while ((iter != last) && result.good())
    {
        SeriesStruct *series = *iter;
        /* check whether list item really exists */
        if (series != NULL)
        {
            DcmItem *item = NULL;
            /* create a new item (and a sequence if required) */
            result = dataset.findOrCreateSequenceItem(DCM_ReferencedSeriesSequence, item, -2 /*append new*/);
            /* write series and instance level */
            if (result.good())
                result = series->write(*item);
        }
        iter++;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::readXML(const DSRXMLDocument &doc,
                                                              DSRXMLCursor cursor,
                                                              const size_t flags)
{
    /* the study is empty unless a non-empty series is found */
    OFCondition result = SR_EC_InvalidDocument;
    if (cursor.valid())
    {
        const DuplicateHandling handling = getDuplicateHandling(flags, XF_skipDuplicateReferences, XF_acceptDuplicateReferences);
        OFString seriesUID;
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.checkNode(cursor, "series").good())
            {
                if (!doc.getStringFromAttribute(cursor, seriesUID, "uid").empty())
                {
                    /* check whether series item already exists,
                       because the internal structure is organized in a strictly hierarchical manner  */
                    SeriesStruct *series = gotoSeries(seriesUID);
                    if (series == NULL)
                    {
                        /* if not, create a new series list item (and select it) */
                        series = appendSeries(seriesUID);
                    }
                    /* read further attributes on series level and the instance level */
                    OFCondition status = (series != NULL) ? series->readXML(doc, cursor.getChild(), flags) : EC_MemoryExhausted;
                    /* skip a series that is already referenced in a different study (has already been reported) */
                    if ((status == SR_EC_SeriesInDifferentStudy) && (handling == skipReference))
                        status = SR_EC_InvalidDocument;
                    /* abort in case of a fatal error (an incomplete item is only reported and skipped) */
                    if (isFatalReadError(status))
                    {
                        result = status;
                        break;
                    }
                    /* at least one series is not empty */
                    if (status.good())
                        result = EC_Normal;
                }
            }
            /* proceed with next node */
            cursor.gotoNext();
        }
    }
    /* no non-empty series has been found, check whether the study is really empty */
    if (result == SR_EC_InvalidDocument)
    {
        /* if so, report a warning message (the study is removed later) */
        if (getNumberOfInstances() == 0)
            DCMSR_WARN("Study \"" << StudyUID << "\" empty in reference list, ignoring");
        else
            result = EC_Normal;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::writeXML(STD_NAMESPACE ostream &stream,
                                                               const size_t flags) const
{
    OFCondition result = EC_Normal;
    /* write the study level attributes */
    stream << "<study uid=\"" << StudyUID << "\">" << OFendl;
    /* iterate over all list items */
    OFListConstIterator(SeriesStruct *) iter = SeriesList.begin();
    const OFListConstIterator(SeriesStruct *) last = SeriesList.end();
    while ((iter != last) && result.good())
    {
        SeriesStruct *series = *iter;
        /* check whether list item really exists */
        if (series != NULL)
        {
            /* write series and instance level */
            result = series->writeXML(stream, flags);
        }
        iter++;
    }
    stream << "</study>" << OFendl;
    return result;
}


DSRSOPInstanceReferenceList::SeriesStruct *DSRSOPInstanceReferenceList::StudyStruct::gotoSeries(const OFString &seriesUID)
{
    SeriesStruct *series = NULL;
    /* first, check whether the current series is the one we're searching for */
    if ((Iterator != SeriesList.end()) && (*Iterator != NULL) && ((*Iterator)->SeriesUID == seriesUID))
        series = *Iterator;
    else
    {
        /* start with the first list item */
        Iterator = SeriesList.begin();
        const OFListIterator(SeriesStruct *) last = SeriesList.end();
        /* search for given series UID */
        while ((Iterator != last) && ((*Iterator == NULL) || ((*Iterator)->SeriesUID != seriesUID)))
            Iterator++;
        /* item found */
        if (Iterator != last)
            series = *Iterator;
    }
    return series;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::gotoFirstItem()
{
    OFCondition result = EC_IllegalCall;
    /* check for empty series list */
    if (!SeriesList.empty())
    {
        /* set cursor to first list item */
        Iterator = SeriesList.begin();
        /* check whether list item is valid */
        if (*Iterator != NULL)
        {
            /* do the same for instance level */
            result = (*Iterator)->gotoFirstItem();
        } else
            result = EC_CorruptedData;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::gotoNextItem()
{
    OFCondition result = EC_IllegalCall;
    /* goto next list item */
    if (Iterator != SeriesList.end())
    {
        /* check whether current list item is valid */
        if (*Iterator != NULL)
        {
            /* try to go to the next instance item */
            result = (*Iterator)->gotoNextItem();
            /* if this fails ... */
            if (result.bad())
            {
                /* goto to the first instance of the next series item */
                if (++Iterator != SeriesList.end())
                {
                    if (*Iterator != NULL)
                        result = (*Iterator)->gotoFirstItem();
                }
            }
        } else
            result = EC_CorruptedData;
    }
    return result;
}


DSRSOPInstanceReferenceList::SeriesStruct *DSRSOPInstanceReferenceList::StudyStruct::appendSeries(const OFString &seriesUID)
{
    SeriesStruct *series = new SeriesStruct(seriesUID, *this, Index);
    if (series != NULL)
    {
        /* add it to the list of series */
        SeriesList.push_back(series);
        /* set cursor to new position */
        Iterator = --SeriesList.end();
    }
    return series;
}


OFBool DSRSOPInstanceReferenceList::StudyStruct::hasSeries(const OFString &seriesUID) const
{
    OFBool result = OFFalse;
    OFListConstIterator(SeriesStruct *) iter = SeriesList.begin();
    const OFListConstIterator(SeriesStruct *) last = SeriesList.end();
    /* search for given series UID */
    while ((iter != last) && !result)
    {
        result = (*iter != NULL) && ((*iter)->SeriesUID == seriesUID) && !(*iter)->InstanceList.empty();
        ++iter;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::checkSeriesForReading(const OFString &seriesUID,
                                                                            const DuplicateHandling handling) const
{
    OFCondition result = EC_Normal;
    /* search for the series in all other studies */
    const StudyStruct *otherStudy = List.findDifferentStudy(this, seriesUID);
    if (otherStudy != NULL)
    {
        reportDuplicateForReading(createDuplicateSeriesMessage(seriesUID, otherStudy->StudyUID), handling);
        if (handling != acceptReference)
            result = SR_EC_SeriesInDifferentStudy;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::StudyStruct::removeItem()
{
    OFCondition result = EC_IllegalCall;
    /* check whether list is empty or iterator is invalid */
    if (!SeriesList.empty() && (Iterator != SeriesList.end()))
    {
        SeriesStruct *series = *Iterator;
        if (series != NULL)
        {
            result = series->removeItem();
            /* check whether lower level list has become empty */
            if (result.good() && series->InstanceList.empty())
            {
                /* free memory */
                delete series;
                /* if so, remove series from list and set iterator to the next item */
                Iterator = SeriesList.erase(Iterator);
            }
        }
    }
    return result;
}


void DSRSOPInstanceReferenceList::StudyStruct::removeIncompleteItems()
{
    Iterator = SeriesList.begin();
    const OFListIterator(SeriesStruct *) last = SeriesList.end();
    /* for all series in the list */
    while (Iterator != last)
    {
        SeriesStruct *series = *Iterator;
        if (series != NULL)
        {
            /* check whether list of series is empty */
            if (series->InstanceList.empty())
            {
                /* free memory */
                delete series;
                /* if so, remove series from list and set iterator to the next item */
                Iterator = SeriesList.erase(Iterator);
            } else
                ++Iterator;
        } else
          ++Iterator;
    }
}


// --- DSRSOPInstanceReferenceList ---

/* addItem() flags */
const size_t DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries = 1 << 0;
const size_t DSRSOPInstanceReferenceList::AF_acceptSeriesInDifferentStudy    = 1 << 1;
/* shortcuts */
const size_t DSRSOPInstanceReferenceList::AF_acceptDuplicates                = DSRSOPInstanceReferenceList::AF_acceptInstanceInDifferentSeries |
                                                                               DSRSOPInstanceReferenceList::AF_acceptSeriesInDifferentStudy;


DSRSOPInstanceReferenceList::DSRSOPInstanceReferenceList(const DcmTagKey &sequence)
  : SequenceTag(sequence),
    StudyList(),
    Iterator(),
    Index(),
    SpecificCharacterSet()
{
    /* initialize list cursor */
    Iterator = StudyList.end();
}


DSRSOPInstanceReferenceList::~DSRSOPInstanceReferenceList()
{
    /* clear reference list and delete allocated memory */
    clear();
}


void DSRSOPInstanceReferenceList::clear()
{
    Iterator = StudyList.begin();
    const OFListIterator(StudyStruct *) last = StudyList.end();
    /* delete all items and free memory */
    while (Iterator != last)
    {
        delete (*Iterator);
        Iterator = StudyList.erase(Iterator);
    }
    /* make sure that the list is empty */
    StudyList.clear();
    Iterator = StudyList.end();
    /* and the index as well */
    Index.clear();
    /* also clear other members */
    SpecificCharacterSet.clear();
}


OFBool DSRSOPInstanceReferenceList::isEmpty() const
{
    return StudyList.empty();
}


size_t DSRSOPInstanceReferenceList::getNumberOfStudies() const
{
    size_t result = 0;
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    /* for all studies in the list */
    while (iter != last)
    {
        /* count only studies with at least one instance */
        if ((*iter != NULL) && ((*iter)->getNumberOfInstances() > 0))
            ++result;
        ++iter;
    }
    return result;
}


size_t DSRSOPInstanceReferenceList::getNumberOfInstances() const
{
    size_t result = 0;
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    /* for all studies in the list */
    while (iter != last)
    {
        /* sum up the number of instances */
        if (*iter != NULL)
            result += (*iter)->getNumberOfInstances();
        ++iter;
    }
    return result;
}


size_t DSRSOPInstanceReferenceList::collectInstances(OFList<DSRCompositeReferenceValue> &instanceList) const
{
    size_t result = 0;
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    /* for all studies in the list */
    while (iter != last)
    {
        /* collect the instances on series level */
        if (*iter != NULL)
            result += (*iter)->collectInstances(instanceList);
        ++iter;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::read(DcmItem &dataset,
                                              const OFString &type,
                                              const size_t flags)
{
    /* first, check whether sequence is present and non-empty */
    DcmSequenceOfItems *sequence = NULL;
    OFCondition result = dataset.findAndGetSequence(SequenceTag, sequence);
    checkElementValue(sequence, SequenceTag, "1-n", type, result);
    if (result.good())
    {
        OFString sequenceName = DcmTag(SequenceTag).getTagName();
        /* iterate over all sequence items */
        DcmObject *object = NULL;
        while ((object = sequence->nextInContainer(object)) != NULL)
        {
            DcmItem *item = OFstatic_cast(DcmItem *, object);
            /* get the Study Instance UID */
            OFString studyUID;
            if (getAndCheckStringValueFromDataset(*item, DCM_StudyInstanceUID, studyUID, "1", "1", sequenceName.c_str()).good())
            {
                /* check whether study item already exists,
                    because the internal structure is organized in a strictly hierarchical manner  */
                StudyStruct *study = gotoStudy(studyUID);
                if (study == NULL)
                {
                    /* if not, create a new study list item */
                    study = new StudyStruct(studyUID, *this, Index);
                    if (study != NULL)
                    {
                        /* and add it to the list of studies */
                        StudyList.push_back(study);
                        /* set cursor to new position */
                        Iterator = --StudyList.end();
                    } else {
                        result = EC_MemoryExhausted;
                        break;
                    }
                }
                if (study != NULL)
                {
                    /* read attributes on series and instance level */
                    const OFCondition status = study->read(*item, flags);
                    /* abort in case of a fatal error (an incomplete item is only reported and skipped) */
                    if (isFatalReadError(status))
                    {
                        result = status;
                        break;
                    }
                }
            }
        }
        /* remove empty/incomplete items from the list structure */
        removeIncompleteItems();
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::write(DcmItem &dataset) const
{
    OFCondition result = EC_Normal;
    /* iterate over all list items */
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    while ((iter != last) && result.good())
    {
        StudyStruct *study = *iter;
        /* check whether list item really exists */
        if (study != NULL)
        {
            DcmItem *item = NULL;
            /* create a new item (and a sequence if required) */
            result = dataset.findOrCreateSequenceItem(SequenceTag, item, -2 /*append new*/);
            /* write study, series and instance level */
            if (result.good())
                result = study->write(*item);
        }
        iter++;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::readXML(const DSRXMLDocument &doc,
                                                 DSRXMLCursor cursor,
                                                 const size_t flags)
{
    /* default: no error, e.g. for empty list of references */
    OFCondition result = EC_Normal;
    if (cursor.valid())
    {
        OFString studyUID;
        while (cursor.valid())
        {
            /* check for known element tags */
            if (doc.checkNode(cursor, "study").good())
            {
                if (!doc.getStringFromAttribute(cursor, studyUID, "uid").empty())
                {
                    /* check whether study item already exists,
                       because the internal structure is organized in a strictly hierarchical manner  */
                    StudyStruct *study = gotoStudy(studyUID);
                    if (study == NULL)
                    {
                        /* if not, create a new study list item */
                        study = new StudyStruct(studyUID, *this, Index);
                        if (study != NULL)
                        {
                            /* and add it to the list of studies */
                            StudyList.push_back(study);
                            /* set cursor to new position */
                            Iterator = --StudyList.end();
                        } else {
                            result = EC_MemoryExhausted;
                            break;
                        }
                    }
                    if (study != NULL)
                    {
                        /* read attributes on series and instance level */
                        const OFCondition status = study->readXML(doc, cursor.getChild(), flags);
                        /* abort in case of a fatal error (an incomplete item is only reported and skipped) */
                        if (isFatalReadError(status))
                        {
                            result = status;
                            break;
                        }
                    }
                }
            }
            /* proceed with next node */
            cursor.gotoNext();
        }
        /* remove empty/incomplete items from the list structure */
        removeIncompleteItems();
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::writeXML(STD_NAMESPACE ostream &stream,
                                                  const size_t flags) const
{
    OFCondition result = EC_Normal;
    /* iterate over all list items */
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    while ((iter != last) && result.good())
    {
        StudyStruct *study = *iter;
        /* check whether list item really exists */
        if (study != NULL)
        {
            /* write study, series and instance level */
            result = study->writeXML(stream, flags);
        }
        iter++;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setSpecificCharacterSet(const OFString &value,
                                                                 const OFBool check)
{
    OFCondition result = (check) ? DcmCodeString::checkStringValue(value, "1-n") : EC_Normal;
    if (result.good())
        SpecificCharacterSet = value;
    return result;
}


DSRSOPInstanceReferenceList::StudyStruct *DSRSOPInstanceReferenceList::gotoStudy(const OFString &studyUID)
{
    StudyStruct *study = NULL;
    /* first, check whether the current study is the one we're searching for */
    if ((Iterator != StudyList.end()) && (*Iterator != NULL) && ((*Iterator)->StudyUID == studyUID))
        study = *Iterator;
    else
    {
        /* start with the first list item */
        Iterator = StudyList.begin();
        const OFListIterator(StudyStruct *) last = StudyList.end();
        /* search for given study UID */
        while ((Iterator != last) && ((*Iterator == NULL) || ((*Iterator)->StudyUID != studyUID)))
            Iterator++;
        /* item found */
        if (Iterator != last)
            study = *Iterator;
    }
    return study;
}


OFCondition DSRSOPInstanceReferenceList::addItem(const OFString &studyUID,
                                                 const OFString &seriesUID,
                                                 const OFString &sopClassUID,
                                                 const OFString &instanceUID,
                                                 const OFBool check,
                                                 const size_t flags)
{
    OFCondition result = EC_Normal;
    /* check parameters first */
    if (check)
    {
        /* check whether the passed values are valid */
        result = checkSOPInstance(studyUID, seriesUID, sopClassUID, instanceUID);
    } else {
        /* make sure that the mandatory values are non-empty */
        if (studyUID.empty() || seriesUID.empty() || sopClassUID.empty() || instanceUID.empty())
            result = EC_IllegalParameter;
    }
    if (result.good())
    {
        /* search for the study and series (only once, the cursor is set if found) */
        StudyStruct *study = gotoStudy(studyUID);
        SeriesStruct *series = (study != NULL) ? study->gotoSeries(seriesUID) : NULL;
        /* then, check for duplicate references (before anything is added) */
        result = checkDuplicateReference(study, series, seriesUID, sopClassUID, instanceUID, flags);
        /* finally, insert the item into the list */
        if (result.good())
            result = insertItem(study, series, studyUID, seriesUID, sopClassUID, instanceUID);
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::insertItem(StudyStruct *study,
                                                    SeriesStruct *series,
                                                    const OFString &studyUID,
                                                    const OFString &seriesUID,
                                                    const OFString &sopClassUID,
                                                    const OFString &instanceUID)
{
    OFCondition result = EC_Normal;
    /* a series without a study is not allowed */
    if ((study == NULL) && (series != NULL))
        result = EC_IllegalParameter;
    /* create new study item (if needed) and add it to the list */
    if (result.good() && (study == NULL))
    {
        study = new StudyStruct(studyUID, *this, Index);
        if (study != NULL)
        {
            StudyList.push_back(study);
            /* set cursor to new position */
            Iterator = --StudyList.end();
        } else
            result = EC_MemoryExhausted;
    }
    /* do the same for the series level */
    if (result.good() && (series == NULL))
    {
        series = study->appendSeries(seriesUID);
        if (series == NULL)
            result = EC_MemoryExhausted;
    }
    /* and finally for the instance level */
    if (result.good())
        result = series->addItem(sopClassUID, instanceUID);
    return result;
}


const DSRSOPInstanceReferenceList::StudyStruct *DSRSOPInstanceReferenceList::findDifferentStudy(const StudyStruct *study,
                                                                                               const OFString &seriesUID) const
{
    const StudyStruct *result = NULL;
    OFListConstIterator(StudyStruct *) iter = StudyList.begin();
    const OFListConstIterator(StudyStruct *) last = StudyList.end();
    /* search for the series in all other studies */
    while ((iter != last) && (result == NULL))
    {
        if ((*iter != NULL) && (*iter != study) && (*iter)->hasSeries(seriesUID))
            result = *iter;
        ++iter;
    }
    return result;
}


DSRSOPInstanceReferenceList::DuplicateHandling DSRSOPInstanceReferenceList::getDuplicateHandling(const size_t flags,
                                                                                                 const size_t skipFlag,
                                                                                                 const size_t acceptFlag)
{
    DuplicateHandling result = abortReading;
    /* the "accept" flag takes precedence */
    if (flags & acceptFlag)
        result = acceptReference;
    else if (flags & skipFlag)
        result = skipReference;
    return result;
}


void DSRSOPInstanceReferenceList::reportDuplicateForReading(const OFString &message,
                                                            const DuplicateHandling handling)
{
    if (handling == acceptReference)
        DCMSR_WARN(message << ", adding it anyway");
    else if (handling == skipReference)
        DCMSR_WARN(message << ", ignoring");
    else
        DCMSR_ERROR(message);
}


OFCondition DSRSOPInstanceReferenceList::checkDuplicateReference(const StudyStruct *study,
                                                                 const SeriesStruct *series,
                                                                 const OFString &seriesUID,
                                                                 const OFString &sopClassUID,
                                                                 const OFString &instanceUID,
                                                                 const size_t flags) const
{
    OFCondition result = EC_Normal;
    const StudyStruct *otherStudy = NULL;
    const IndexEntryStruct *otherEntry = NULL;
    /* check whether a new series would be added */
    if (series == NULL)
    {
        /* search for the series in all other studies */
        otherStudy = findDifferentStudy(study, seriesUID);
    }
    /* check whether a new instance would be added (i.e. it is not yet contained in the series) */
    if (Index.findEntry(instanceUID, series) == NULL)
    {
        /* search for the instance in all other series */
        otherEntry = Index.findEntry(instanceUID);
    }
    /* determine whether the duplicate references (if any) are accepted */
    const OFBool seriesAccepted = (otherStudy == NULL) || (flags & AF_acceptSeriesInDifferentStudy);
    const OFBool instanceAccepted = (otherEntry == NULL) || (flags & AF_acceptInstanceInDifferentSeries);
    const OFBool accepted = seriesAccepted && instanceAccepted;
    /* report a series that is already referenced in a different study */
    if (otherStudy != NULL)
    {
        const OFString message = createDuplicateSeriesMessage(seriesUID, otherStudy->StudyUID);
        if (accepted)
        {
            DCMSR_WARN(message << ", adding it anyway");
        } else {
            DCMSR_DEBUG(message);
        }
        if (!seriesAccepted)
            result = SR_EC_SeriesInDifferentStudy;
    }
    /* report a SOP Instance that is already referenced in a different series */
    if (result.good() && (otherEntry != NULL))
    {
        const OFString message = createDuplicateInstanceMessage(sopClassUID, instanceUID, (*otherEntry->Instance)->SOPClassUID, otherEntry->Series->SeriesUID);
        if (accepted)
        {
            DCMSR_WARN(message << ", adding it anyway");
        } else {
            DCMSR_DEBUG(message);
        }
        if (!instanceAccepted)
            result = SR_EC_SOPInstanceInDifferentSeries;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::addItem(DcmItem &dataset,
                                                 const OFBool check,
                                                 const size_t flags)
{
    OFString studyUID, seriesUID, sopClassUID, instanceUID;
    /* retrieve element values from dataset */
    getStringValueFromDataset(dataset, DCM_StudyInstanceUID, studyUID);
    getStringValueFromDataset(dataset, DCM_SeriesInstanceUID, seriesUID);
    getStringValueFromDataset(dataset, DCM_SOPClassUID, sopClassUID);
    getStringValueFromDataset(dataset, DCM_SOPInstanceUID, instanceUID);
    /* add new item to the list of references (if valid) */
    return addItem(studyUID, seriesUID, sopClassUID, instanceUID, check, flags);
}


OFCondition DSRSOPInstanceReferenceList::removeItem()
{
    OFCondition result = EC_IllegalCall;
    /* check whether list is empty or iterator is invalid */
    if (!StudyList.empty() && (Iterator != StudyList.end()))
    {
        StudyStruct *study = *Iterator;
        if (study != NULL)
        {
            result = study->removeItem();
            /* check whether lower level list has become empty */
            if (result.good() && study->SeriesList.empty())
            {
                /* free memory */
                delete study;
                /* if so, remove study from list and set iterator to the next item */
                Iterator = StudyList.erase(Iterator);
            }
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::removeItem(const OFString &sopClassUID,
                                                    const OFString &instanceUID)
{
    /* goto specified item ... */
    OFCondition result = gotoItem(sopClassUID, instanceUID);
    /* ... and remove it */
    if (result.good())
        result = removeItem();
    return result;
}


OFCondition DSRSOPInstanceReferenceList::removeItem(const OFString &studyUID,
                                                    const OFString &seriesUID,
                                                    const OFString &instanceUID)
{
    /* goto specified item ... */
    OFCondition result = gotoItem(studyUID, seriesUID, instanceUID);
    /* ... and remove it */
    if (result.good())
        result = removeItem();
    return result;
}


void DSRSOPInstanceReferenceList::removeIncompleteItems()
{
    Iterator = StudyList.begin();
    const OFListIterator(StudyStruct *) last = StudyList.end();
    /* for all studies in the list */
    while (Iterator != last)
    {
        StudyStruct *study = *Iterator;
        if (study != NULL)
        {
            /* remove empty/incomplete items on series/instance level */
            study->removeIncompleteItems();
            /* check whether list of series is empty */
            if (study->SeriesList.empty())
            {
                /* free memory */
                delete study;
                /* if so, remove study from list and set iterator to the next item */
                Iterator = StudyList.erase(Iterator);
            } else
                ++Iterator;
        } else
          ++Iterator;
    }
}


OFBool DSRSOPInstanceReferenceList::hasItem(const OFString &sopClassUID,
                                            const OFString &instanceUID) const
{
    OFBool result = OFFalse;
    /* check parameters first */
    if (!sopClassUID.empty() && !instanceUID.empty())
    {
        /* search for the SOP Class and Instance UID (using the index) */
        result = Index.hasEntry(sopClassUID, instanceUID);
    }
    return result;
}


OFBool DSRSOPInstanceReferenceList::hasDuplicates() const
{
    /* first, check for SOP Instances that are referenced in more than one series */
    OFBool result = (Index.NumberOfDuplicates > 0);
    if (!result)
    {
        /* then, check for series that are referenced in more than one study */
        std::set<OFString> seriesUIDs;
        OFListConstIterator(StudyStruct *) studyIter = StudyList.begin();
        const OFListConstIterator(StudyStruct *) studyLast = StudyList.end();
        while ((studyIter != studyLast) && !result)
        {
            if (*studyIter != NULL)
            {
                OFListConstIterator(SeriesStruct *) seriesIter = (*studyIter)->SeriesList.begin();
                const OFListConstIterator(SeriesStruct *) seriesLast = (*studyIter)->SeriesList.end();
                while ((seriesIter != seriesLast) && !result)
                {
                    /* the series UID has already been inserted if it is not unique */
                    if (*seriesIter != NULL)
                        result = !seriesUIDs.insert((*seriesIter)->SeriesUID).second;
                    ++seriesIter;
                }
            }
            ++studyIter;
        }
    }
    return result;
}


size_t DSRSOPInstanceReferenceList::getNumberOfDuplicates() const
{
    return Index.NumberOfDuplicates;
}


size_t DSRSOPInstanceReferenceList::getDuplicates(DSRSOPInstanceReferenceList &duplicates) const
{
    size_t result = 0;
    /* the given list must not be this list */
    if (&duplicates != this)
    {
        /* start with an empty list */
        duplicates.clear();
        /* series and SOP Instance UIDs that occurred before (in the order of the list) */
        std::set<OFString> seriesUIDs;
        std::set<const OFString *, InstanceUIDCompareStruct> instanceUIDs;
        OFListConstIterator(StudyStruct *) studyIter = StudyList.begin();
        const OFListConstIterator(StudyStruct *) studyLast = StudyList.end();
        /* iterate over all studies */
        while (studyIter != studyLast)
        {
            const StudyStruct *study = *studyIter;
            if (study != NULL)
            {
                OFListConstIterator(SeriesStruct *) seriesIter = study->SeriesList.begin();
                const OFListConstIterator(SeriesStruct *) seriesLast = study->SeriesList.end();
                /* iterate over all series of the study */
                while (seriesIter != seriesLast)
                {
                    const SeriesStruct *series = *seriesIter;
                    if (series != NULL)
                    {
                        /* check whether this is a further occurrence of the series */
                        const OFBool seriesDuplicate = !seriesUIDs.insert(series->SeriesUID).second;
                        OFListConstIterator(InstanceStruct *) instanceIter = series->InstanceList.begin();
                        const OFListConstIterator(InstanceStruct *) instanceLast = series->InstanceList.end();
                        /* iterate over all instances of the series */
                        while (instanceIter != instanceLast)
                        {
                            const InstanceStruct *instance = *instanceIter;
                            if (instance != NULL)
                            {
                                OFBool duplicate = seriesDuplicate;
                                /* check whether this is a further occurrence of the instance */
                                if (Index.hasMultipleEntries(instance->InstanceUID) && !instanceUIDs.insert(&instance->InstanceUID).second)
                                    duplicate = OFTrue;
                                if (duplicate)
                                {
                                    /* search for the study and series in the given list (only once) */
                                    StudyStruct *newStudy = duplicates.gotoStudy(study->StudyUID);
                                    SeriesStruct *newSeries = (newStudy != NULL) ? newStudy->gotoSeries(series->SeriesUID) : NULL;
                                    /* add the duplicate reference (without any further checks) */
                                    if (duplicates.insertItem(newStudy, newSeries, study->StudyUID, series->SeriesUID, instance->SOPClassUID, instance->InstanceUID).good())
                                    {
                                        /* also copy the attributes on series and instance level */
                                        newSeries = duplicates.getCurrentSeries();
                                        InstanceStruct *newInstance = duplicates.getCurrentInstance();
                                        if (newSeries != NULL)
                                        {
                                            newSeries->RetrieveAETitle = series->RetrieveAETitle;
                                            newSeries->RetrieveLocationUID = series->RetrieveLocationUID;
                                            newSeries->RetrieveURL = series->RetrieveURL;
                                            newSeries->StorageMediaFileSetID = series->StorageMediaFileSetID;
                                            newSeries->StorageMediaFileSetUID = series->StorageMediaFileSetUID;
                                        }
                                        if (newInstance != NULL)
                                            newInstance->PurposeOfReference = instance->PurposeOfReference;
                                    }
                                }
                            }
                            ++instanceIter;
                        }
                    }
                    ++seriesIter;
                }
            }
            ++studyIter;
        }
        result = duplicates.getNumberOfInstances();
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::gotoItem(const OFString &sopClassUID,
                                                  const OFString &instanceUID)
{
    OFCondition result = EC_IllegalParameter;
    /* check parameters first */
    if (!sopClassUID.empty() && !instanceUID.empty())
    {
        result = SR_EC_SOPInstanceNotFound;
        /* search for the SOP Instance UID (using the index) */
        const IndexEntryStruct *entry = Index.findEntry(instanceUID);
        /* if it appears in more than one series, select the first occurrence in the list */
        if ((entry != NULL) && Index.hasMultipleEntries(instanceUID))
        {
            const IndexEntryStruct *first = NULL;
            OFListConstIterator(StudyStruct *) studyIter = StudyList.begin();
            const OFListConstIterator(StudyStruct *) studyLast = StudyList.end();
            while ((studyIter != studyLast) && (first == NULL))
            {
                if (*studyIter != NULL)
                {
                    OFListConstIterator(SeriesStruct *) seriesIter = (*studyIter)->SeriesList.begin();
                    const OFListConstIterator(SeriesStruct *) seriesLast = (*studyIter)->SeriesList.end();
                    while ((seriesIter != seriesLast) && (first == NULL))
                    {
                        first = Index.findEntry(instanceUID, *seriesIter);
                        ++seriesIter;
                    }
                }
                ++studyIter;
            }
            if (first != NULL)
                entry = first;
        }
        if (entry != NULL)
        {
            /* set cursor on study level */
            Iterator = StudyList.begin();
            const OFListIterator(StudyStruct *) last = StudyList.end();
            while ((Iterator != last) && (*Iterator != entry->Study))
                ++Iterator;
            if (Iterator != last)
            {
                /* set cursor on series level */
                StudyStruct *study = entry->Study;
                study->Iterator = study->SeriesList.begin();
                const OFListIterator(SeriesStruct *) lastSeries = study->SeriesList.end();
                while ((study->Iterator != lastSeries) && (*study->Iterator != entry->Series))
                    ++study->Iterator;
                if (study->Iterator != lastSeries)
                {
                    /* set cursor on instance level */
                    entry->Series->Iterator = entry->Instance;
                    /* finally, check whether SOP Class matches */
                    if ((*entry->Instance)->SOPClassUID == sopClassUID)
                        result = EC_Normal;
                    else
                        result = SR_EC_DifferentSOPClassesForAnInstance;
                } else
                    result = EC_CorruptedData;
            } else
                result = EC_CorruptedData;
        } else {
            /* if not found, no item is selected */
            Iterator = StudyList.end();
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::gotoItem(const OFString &studyUID,
                                                  const OFString &seriesUID,
                                                  const OFString &instanceUID)
{
    OFCondition result = EC_IllegalParameter;
    /* check parameters first */
    if (!studyUID.empty() && !seriesUID.empty() && !instanceUID.empty())
    {
        result = SR_EC_SOPInstanceNotFound;
        /* search for given study */
        StudyStruct *study = gotoStudy(studyUID);
        if (study != NULL)
        {
            /* do the same for the series ... */
            SeriesStruct *series = study->gotoSeries(seriesUID);
            if (series != NULL)
            {
                /* ... and instance level */
                if (series->gotoInstance(instanceUID) != NULL)
                    result = EC_Normal;
            }
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::gotoFirstItem()
{
    OFCondition result = EC_IllegalCall;
    /* check for empty study list */
    if (!StudyList.empty())
    {
        /* set cursor to first list item */
        Iterator = StudyList.begin();
        if (*Iterator != NULL)
        {
            /* do the same for series and instance level */
            result = (*Iterator)->gotoFirstItem();
        }
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::gotoNextItem()
{
    OFCondition result = EC_IllegalCall;
    /* goto next list item */
    if (Iterator != StudyList.end())
    {
        /* check whether current list item is valid */
        if (*Iterator != NULL)
        {
            /* try to go to the next instance item */
            result = (*Iterator)->gotoNextItem();
            /* if this fails ... */
            if (result.bad())
            {
                /* goto to the first series/instance of the next stidy item */
                if (++Iterator != StudyList.end())
                {
                    if (*Iterator != NULL)
                        result = (*Iterator)->gotoFirstItem();
                }
            }
        } else
            result = EC_CorruptedData;
    }
    return result;
}


DSRSOPInstanceReferenceList::StudyStruct *DSRSOPInstanceReferenceList::getCurrentStudy() const
{
    StudyStruct *study = NULL;
    /* check whether current study is valid */
    OFListConstIterator(StudyStruct *) it = Iterator;
    if (it != StudyList.end())
        study = *Iterator;
    return study;
}


DSRSOPInstanceReferenceList::SeriesStruct *DSRSOPInstanceReferenceList::getCurrentSeries() const
{
    SeriesStruct *series = NULL;
    StudyStruct *study = getCurrentStudy();
    /* check whether current series is valid */
    if ((study != NULL) && (study->Iterator != study->SeriesList.end()))
        series = *(study->Iterator);
    return series;
}


DSRSOPInstanceReferenceList::InstanceStruct *DSRSOPInstanceReferenceList::getCurrentInstance() const
{
    InstanceStruct *instance = NULL;
    SeriesStruct *series = getCurrentSeries();
    /* check whether current instance is valid */
    if ((series != NULL) && (series->Iterator != series->InstanceList.end()))
        instance = *(series->Iterator);
    return instance;
}


const OFString &DSRSOPInstanceReferenceList::getStudyInstanceUID(OFString &stringValue) const
{
    /* check whether current study is valid */
    StudyStruct *study = getCurrentStudy();
    /* get Study Instance UID or clear string if invalid */
    if (study != NULL)
        stringValue = study->StudyUID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getSeriesInstanceUID(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get Series Instance UID or clear string if invalid */
    if (series != NULL)
        stringValue = series->SeriesUID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getSOPInstanceUID(OFString &stringValue) const
{
    /* check whether current instance is valid */
    InstanceStruct *instance = getCurrentInstance();
    /* get SOP Instance UID or clear string if invalid */
    if (instance != NULL)
        stringValue = instance->InstanceUID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getSOPClassUID(OFString &stringValue) const
{
    /* check whether current instance is valid */
    InstanceStruct *instance = getCurrentInstance();
    /* get SOP Class UID or clear string if invalid */
    if (instance != NULL)
        stringValue = instance->SOPClassUID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getSOPClassName(OFString &stringValue,
                                                             const OFString &defaultName) const
{
    OFString sopClassUID;
    /* retrieve SOP Class UID of current entry */
    if (!getSOPClassUID(sopClassUID).empty())
    {
        /* lookup name associated with the SOP Class UID */
        stringValue = dcmFindNameOfUID(sopClassUID.c_str(), defaultName.c_str());
    } else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getRetrieveAETitle(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get retrieve application entity title or clear string if invalid */
    if (series != NULL)
        stringValue = series->RetrieveAETitle;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getRetrieveLocationUID(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get retrieve location UID or clear string if invalid */
    if (series != NULL)
        stringValue = series->RetrieveLocationUID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getRetrieveURL(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get retrieve URL or clear string if invalid */
    if (series != NULL)
        stringValue = series->RetrieveURL;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getStorageMediaFileSetID(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get storage media file set ID or clear string if invalid */
    if (series != NULL)
        stringValue = series->StorageMediaFileSetID;
    else
        stringValue.clear();
    return stringValue;
}


const OFString &DSRSOPInstanceReferenceList::getStorageMediaFileSetUID(OFString &stringValue) const
{
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    /* get storage media file set UID or clear string if invalid */
    if (series != NULL)
        stringValue = series->StorageMediaFileSetUID;
    else
        stringValue.clear();
    return stringValue;
}


OFCondition DSRSOPInstanceReferenceList::getPurposeOfReference(DSRCodedEntryValue &codeValue) const
{
    OFCondition result = EC_IllegalCall;
    /* check whether current instance is valid */
    InstanceStruct *instance = getCurrentInstance();
    if (instance != NULL)
    {
        codeValue = instance->PurposeOfReference;
        result = EC_Normal;
    } else
        codeValue.clear();
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setRetrieveAETitle(const OFString &value,
                                                            const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    if (series != NULL)
    {
        /* set the value (if valid) */
        result = (check) ? DcmApplicationEntity::checkStringValue(value, "1-n") : EC_Normal;
        if (result.good())
            series->RetrieveAETitle = value;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setRetrieveLocationUID(const OFString &value,
                                                                const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    if (series != NULL)
    {
        /* set the value (if valid) */
        result = (check) ? DcmUniqueIdentifier::checkStringValue(value, "1") : EC_Normal;
        if (result.good())
            series->RetrieveLocationUID = value;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setRetrieveURL(const OFString &value,
                                                        const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    if (series != NULL)
    {
        /* set the value (if valid) */
        result = (check) ? DcmUniversalResourceIdentifierOrLocator::checkStringValue(value) : EC_Normal;
        if (result.good())
            series->RetrieveURL = value;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setStorageMediaFileSetID(const OFString &value,
                                                                  const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    if (series != NULL)
    {
        /* set the value (if valid) */
        result = (check) ? DcmShortString::checkStringValue(value, "1", SpecificCharacterSet) : EC_Normal;
        if (result.good())
            series->StorageMediaFileSetID = value;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setStorageMediaFileSetUID(const OFString &value,
                                                                   const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current series is valid */
    SeriesStruct *series = getCurrentSeries();
    if (series != NULL)
    {
        /* set the value (if valid) */
        result = (check) ? DcmUniqueIdentifier::checkStringValue(value, "1") : EC_Normal;
        if (result.good())
            series->StorageMediaFileSetUID = value;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::setPurposeOfReference(const DSRCodedEntryValue &codeValue,
                                                               const OFBool check)
{
    OFCondition result = EC_IllegalCall;
    /* check whether current instance is valid */
    InstanceStruct *instance = getCurrentInstance();
    if (instance != NULL)
    {
        if (check)
        {
            /* check whether the passed value is valid */
            result = checkPurposeOfReference(codeValue);
        } else {
            /* make sure that the mandatory values are non-empty */
            result = codeValue.isEmpty() ? SR_EC_InvalidValue : EC_Normal;
        }
        if (result.good())
            instance->PurposeOfReference = codeValue;
    }
    return result;
}


OFCondition DSRSOPInstanceReferenceList::checkSOPInstance(const OFString &studyUID,
                                                          const OFString &seriesUID,
                                                          const OFString &sopClassUID,
                                                          const OFString &instanceUID) const
{
    OFCondition result = EC_Normal;
    /* the four UID values should never be empty */
    if (studyUID.empty() || seriesUID.empty() || sopClassUID.empty() || instanceUID.empty())
        result = SR_EC_InvalidValue;
    /* check for conformance with VR and VM */
    if (result.good())
        result = DcmUniqueIdentifier::checkStringValue(studyUID, "1");
    if (result.good())
        result = DcmUniqueIdentifier::checkStringValue(seriesUID, "1");
    if (result.good())
        result = DcmUniqueIdentifier::checkStringValue(sopClassUID, "1");
    if (result.good())
        result = DcmUniqueIdentifier::checkStringValue(instanceUID, "1");
    return result;
}


OFCondition DSRSOPInstanceReferenceList::checkPurposeOfReference(const DSRCodedEntryValue &purposeOfReference) const
{
    /* purpose of reference can be empty */
    return purposeOfReference.isEmpty() ? EC_Normal
                                        : purposeOfReference.checkCurrentValue();
}
