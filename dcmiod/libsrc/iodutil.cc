/*
 *
 *  Copyright (C) 2015-2026, Open Connections GmbH
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation are maintained by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  dcmiod
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Static helper functionality for dcmiod module
 *
 */

#include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */
#include "dcmtk/dcmiod/iodutil.h"
#include "dcmtk/dcmdata/dctypes.h" // logger
#include "dcmtk/dcmiod/iodreadcheckguard.h"
#include "dcmtk/dcmiod/iodrules.h"
#include "dcmtk/dcmiod/iodtypes.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdicent.h"
#include "dcmtk/dcmdata/dcdict.h"
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcsequen.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcvrda.h"
#include "dcmtk/dcmdata/dcvrds.h"
#include "dcmtk/dcmdata/dcvrtm.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstring.h"

// --- setting for value checks while reading ---

// Not a member of DcmIODReadCheckGuard since thread-local variables cannot be
// exported from a Windows DLL
static thread_local OFBool checkValuesOnRead = OFTrue;

DcmIODReadCheckGuard::DcmIODReadCheckGuard(const OFBool checkValues)
    : m_previous(checkValuesOnRead)
{
    checkValuesOnRead = m_previous && checkValues;
}

DcmIODReadCheckGuard::~DcmIODReadCheckGuard()
{
    checkValuesOnRead = m_previous;
}

OFBool DcmIODReadCheckGuard::checkValues()
{
    return checkValuesOnRead;
}

// --- static helpers ---

OFCondition DcmIODUtil::getAndCheckElementFromDataset(
    DcmItem& dataset, DcmElement& delem, const OFString& vm, const OFString& type, const char* moduleName)
{
    DcmStack stack;
    const DcmTagKey tagKey = delem.getTag();
    OFCondition result     = dataset.search(tagKey, stack, ESM_fromHere, OFFalse /*searchIntoSub*/);
    if (result.good() && stack.top()->isElement())
    {
        /* copy object from search stack */
        result = delem.copyFrom(*stack.top());
        /* we need a reference to the original element in order to determine the SpecificCharacterSet */
        checkElementValue(OFstatic_cast(DcmElement*, stack.top()),
                          tagKey,
                          vm,
                          type,
                          result,
                          moduleName,
                          dcmtk::log4cplus::WARN_LOG_LEVEL,
                          DcmIODReadCheckGuard::checkValues());
    }
    /* the element could not be found in the dataset */
    else
    {
        checkElementValue(delem, vm, type, result, moduleName, dcmtk::log4cplus::WARN_LOG_LEVEL);
    }
    return result;
}

OFCondition DcmIODUtil::getAndCheckElementFromDataset(DcmItem& dataset,
                                                      const DcmTagKey& tagKey,
                                                      DcmElement*& delem,
                                                      const OFString& vm,
                                                      const OFString& type,
                                                      const char* moduleName)
{
    if (delem)
        return EC_IllegalParameter;

    DcmStack stack;
    OFCondition result = dataset.search(tagKey, stack, ESM_fromHere, OFFalse /*searchIntoSub*/);
    if (result.good() && stack.top()->isElement())
    {
        /* copy object from search stack */
        delem = OFstatic_cast(DcmElement*, stack.top()->clone());
        /* we need a reference to the original element in order to determine the SpecificCharacterSet */
        checkElementValue(OFstatic_cast(DcmElement*, stack.top()),
                          tagKey,
                          vm,
                          type,
                          result,
                          moduleName,
                          dcmtk::log4cplus::WARN_LOG_LEVEL,
                          DcmIODReadCheckGuard::checkValues());
    }
    /* the element could not be found in the dataset */
    else
        checkElementValue(delem, tagKey, vm, type, result, moduleName, dcmtk::log4cplus::WARN_LOG_LEVEL);

    return result;
}

OFCondition DcmIODUtil::getAndCheckElementFromDataset(DcmItem& dataset, DcmElement& delem, const IODRule* rule)
{
    if (rule == NULL)
        return EC_CannotCheck;

    return getAndCheckElementFromDataset(dataset, delem, rule->getVM(), rule->getType(), rule->getModule().c_str());
}

OFCondition DcmIODUtil::getAndCheckElementFromDataset(DcmItem& dataset, DcmElement*& delem, const IODRule* rule)
{
    if (rule == NULL)
        return EC_CannotCheck;

    return getAndCheckElementFromDataset(
        dataset, rule->getTagKey(), delem, rule->getVM(), rule->getType(), rule->getModule().c_str());
}

OFCondition
DcmIODUtil::copyElementToDataset(OFCondition& result, DcmItem& dataset, const DcmElement& delem, const IODRule* rule)
{
    if (rule == NULL)
        return EC_CannotCheck;

    if (result.bad())
        return result;

    // addElementToDataset() consumes element, so create a copy
    DcmElement* copy = OFstatic_cast(DcmElement*, delem.clone());
    if (!copy)
        return EC_MemoryExhausted;

    return addElementToDataset(result, dataset, copy, rule);
}

OFCondition DcmIODUtil::copyElementToDataset(OFCondition& result,
                                             DcmItem& dataset,
                                             const DcmElement& delem,
                                             const OFString& vm,
                                             const OFString& type,
                                             const char* moduleName)
{
    if (result.bad())
        return result;

    // addElementToDataset() consumes element, so create a copy
    DcmElement* copy = OFstatic_cast(DcmElement*, delem.clone());
    if (!copy)
        return EC_MemoryExhausted;

    return addElementToDataset(result, dataset, copy, delem.getTag(), vm, type, moduleName, OFTrue /*checkValue*/);
}

OFCondition
DcmIODUtil::addElementToDataset(OFCondition& result, DcmItem& dataset, DcmElement* delem, const IODRule* rule, const OFBool checkValue)
{
    if (result.good())
    {
        if (rule == NULL)
        {
            // No rule, no checks
            result = EC_CannotCheck;
        }
        else if (rule->isActiveOnWrite())
        {
            return addElementToDataset(result,
                                       dataset,
                                       delem,
                                       rule->getTagKey(),
                                       rule->getVM(),
                                       rule->getType(),
                                       rule->getModule().c_str(),
                                       checkValue);
        }
        else
        {
            // A rule that is not active on writing is skipped: the related
            // attribute is not written (and, for type 1/2, its absence is not
            // treated as an error).
            DCMIOD_DEBUG(DcmTag(rule->getTagKey()).getTagName()
                         << " " << rule->getTagKey() << " not written to " << rule->getModule()
                         << " (rule inactive on write)");
        }
    }
    // Delete element since dataset did not take over ownership
    delete delem;
    return result;
}

OFCondition DcmIODUtil::addElementToDataset(OFCondition& result,
                                            DcmItem& dataset,
                                            DcmElement* delem,
                                            const DcmTagKey& tagKey,
                                            const OFString& vm,
                                            const OFString& type,
                                            const char* moduleName,
                                            const OFBool checkValue)
{
    OFBool insertionOK = OFFalse;
    if (result.good())
    {
        // Create empty type 2 element if required
        if (delem == NULL)
        {
            if (type == "2")
            {
                delem = DcmItem::newDicomElement(tagKey);
                if (delem == NULL)
                {
                    result = EC_MemoryExhausted;
                    return result;
                };
            }
            else if (type != "1")
            {
                // Not type 1 or type 2 means the is type 1C, 2C or 3. For those it is
                // fine to not insert anything
                return EC_Normal;
            }
            else
            {
                // type 1 is missing
                DCMIOD_ERROR(DcmTag(tagKey).getTagName() << " " << tagKey << " absent in "
                                                         << ((moduleName == NULL) ? "IOD" : moduleName) << " (type "
                                                         << type << ")");
                result = IOD_EC_MissingAttribute;
                return result;
            }
        }
        // At this point, we certainly have an element. Check its value (empty ok for type 2).
        dcmtk::log4cplus::LogLevel logLevel;
        if (checkValue) logLevel = dcmtk::log4cplus::ERROR_LOG_LEVEL; else logLevel = dcmtk::log4cplus::WARN_LOG_LEVEL;
        if ((type == "2") || !delem->isEmpty())
        {
            // Insert non-empty element or empty "type 2" element. First, perform the insertion, and then
            // check the value. This is (at least) required for checking the character set of string values which
            // relies on the element context, i.e. the surrounding item or dataset.
            result = dataset.insert(delem, OFTrue /*replaceOld*/);
            if (result.good())
            {
                result = checkElementValue(*delem, vm, type, result, moduleName, logLevel);
                resetValueCheckResult(result, checkValue, *delem);
            }
            if (result.good())
            {
                insertionOK = OFTrue;
            }
            // remove element if value is invalid
            else
            {
                dataset.remove(delem);
            }
        }
        else if (type == "1")
        {
            // Empty element value not allowed for "type 1"
            result = EC_InvalidValue;
            checkElementValue(*delem, vm, type, result, moduleName, logLevel);
        }
    }
    if (!insertionOK)
    {
        // Delete element since dataset did not take over ownership
        delete delem;
    }

    return result;
}

const OFString& DcmIODUtil::currentDate(OFString& dateString)
{
    if (DcmDate::getCurrentDate(dateString).bad())
    {
        dateString = "";
    }
    return dateString;
}

const OFString& DcmIODUtil::currentTime(OFString& timeString)
{
    if (DcmTime::getCurrentTime(timeString, IFF_showSeconds).bad())
    {
        timeString = "";
    }
    return timeString;
}

OFCondition DcmIODUtil::checkElementValue(const DcmElement* delem,
                                          const DcmTagKey& tagKey,
                                          const OFString& vm,
                                          const OFString& type,
                                          const OFCondition& searchCond,
                                          const char* moduleName,
                                          const dcmtk::log4cplus::LogLevel logLevel,
                                          const OFBool checkValue)
{
    OFCondition result = EC_Normal;
    /* NB: type 1C and 2C cannot be checked, assuming to be optional */
    if (((type == "1") || (type == "2")) && searchCond.bad())
    {
        result = IOD_EC_MissingAttribute;
    }
    else if ((delem == NULL)
             || OFconst_cast(DcmElement*, delem)
                    ->isEmpty(OFTrue /*normalize*/)) // cast away constness of delem; value modification can happen (eg.
                                                     // to remove padding)
    {
        /* however, type 1C should never be present with empty value */
        if (((type == "1") || (type == "1C")) && searchCond.good())
        {
            result = EC_MissingValue;
        }
    }
    /* the number of items in a sequence is always checked */
    else if (checkValue || (delem->ident() == EVR_SQ))
    {
        result = OFconst_cast(DcmElement*, delem)
                     ->checkValue(vm, OFTrue /*oldFormat*/); // cast away constness of delem; value modification can
                                                             // happen (eg. to remove padding)
        /* For unknown errors, reset to normal - only specific errors are reported */
        if (result.bad() && result != EC_InvalidCharacter && result != EC_ValueRepresentationViolated
            && result != EC_ValueMultiplicityViolated && result != EC_MaximumLengthViolated)
        {
            result = EC_Normal;
        }
    }

    /* Only compute tag name and build error message if there was an error */
    if (result.bad())
    {
        const OFString tagName = DcmTag(tagKey).getTagName();
        const OFString module  = (moduleName == NULL) ? "IOD" : moduleName;
        OFOStringStream error;

        if (result == IOD_EC_MissingAttribute)
        {
            error << tagName << " " << tagKey << " absent in " << module << " (type " << type << ")";
        }
        else if (result == EC_MissingValue)
        {
            error << tagName << " " << tagKey << " empty in " << module << " (type " << type << ")";
        }
        else if (result == EC_InvalidCharacter)
        {
            error << tagName << " " << tagKey << " contains invalid character(s) in " << module;
        }
        else if (result == EC_ValueRepresentationViolated)
        {
            error << tagName << " " << tagKey << " violates VR definition in " << module;
        }
        else if (result == EC_ValueMultiplicityViolated)
        {
            const OFString vmText = (delem->getVR() == EVR_SQ) ? " #items" : " VM";
            error << tagName << " " << tagKey << vmText << " != " << vm << " in " << module;
        }
        else if (result == EC_MaximumLengthViolated)
        {
            error << tagName << " " << tagKey << " violates maximum VR length in " << module;
        }

        OFSTRINGSTREAM_GETSTR(error, tmpString)
        if (strlen(tmpString) > 0)
        {
            switch (logLevel)
            {
                case dcmtk::log4cplus::TRACE_LOG_LEVEL:
                    DCMIOD_TRACE(tmpString);
                    break;
                case dcmtk::log4cplus::DEBUG_LOG_LEVEL:
                    DCMIOD_DEBUG(tmpString);
                    break;
                case dcmtk::log4cplus::WARN_LOG_LEVEL:
                    DCMIOD_WARN(tmpString);
                    break;
                case dcmtk::log4cplus::INFO_LOG_LEVEL:
                    DCMIOD_INFO(tmpString);
                    break;
                case dcmtk::log4cplus::ERROR_LOG_LEVEL:
                    DCMIOD_ERROR(tmpString);
                    break;
                case dcmtk::log4cplus::FATAL_LOG_LEVEL:
                    DCMIOD_FATAL(tmpString);
                    break;
                default:
                    DCMIOD_WARN(tmpString);
                    ;
            }
        }
        OFSTRINGSTREAM_FREESTR(tmpString)
    }
    return result;
}

OFCondition DcmIODUtil::checkElementValue(const DcmElement& delem,
                                          const OFString& vm,
                                          const OFString& type,
                                          const OFCondition& searchCond,
                                          const char* moduleName,
                                          const dcmtk::log4cplus::LogLevel logLevel)
{
    /* call the real function */
    return checkElementValue(&delem, delem.getTag(), vm, type, searchCond, moduleName, logLevel);
}

OFCondition DcmIODUtil::getStringValueFromElement(const DcmElement& delem, OFString& stringValue, const signed long pos)
{
    OFCondition result = EC_Normal;
    // cast away constness of delem; value modification can happen (eg. to remove padding)
    if (pos < 0)
        result = OFconst_cast(DcmElement&, delem).getOFStringArray(stringValue);
    else
        result = OFconst_cast(DcmElement&, delem).getOFString(stringValue, OFstatic_cast(unsigned long, pos));
    if (result.bad())
        stringValue.clear();
    return result;
}

OFCondition DcmIODUtil::getFloat64ValueFromElement(const DcmElement& delem, Float64& result, const unsigned long pos)
{
    return OFconst_cast(DcmElement&, delem).getFloat64(result, OFstatic_cast(unsigned long, pos));
}

OFCondition DcmIODUtil::getFloat64ValuesFromElement(const DcmElement& delem, OFVector<Float64>& result)
{
    // cast away constness of delem; value modification can happen (eg. to remove padding)
    DcmElement& elem = OFconst_cast(DcmElement&, delem);
    OFCondition cond;
    // getFloat64Array() is only available for elements that store Float64 values,
    // so DS and FL need their own access method
    if (elem.ident() == EVR_DS)
    {
        OFVector<Float64> values;
        cond = OFstatic_cast(DcmDecimalString&, elem).getFloat64Vector(values);
        if (cond.good())
        {
            result.insert(result.end(), values.begin(), values.end());
        }
    }
    else if (elem.ident() == EVR_FL)
    {
        Float32* floats = NULL;
        cond            = elem.getFloat32Array(floats);
        if (cond.good())
        {
            result.insert(result.end(), floats, floats + elem.getNumberOfValues());
        }
    }
    else
    {
        Float64* floats = NULL;
        cond            = elem.getFloat64Array(floats);
        if (cond.good())
        {
            result.insert(result.end(), floats, floats + elem.getNumberOfValues());
        }
    }
    return cond;
}

OFCondition
DcmIODUtil::getStringValueFromItem(const DcmTagKey& key, DcmItem& item, OFString& result, const signed long& pos)
{
    DcmElement* elem = NULL;
    item.findAndGetElement(key, elem);
    if (elem != NULL)
        return DcmIODUtil::getStringValueFromElement(*elem, result, pos);
    else
        return EC_TagNotFound;
}

OFCondition
DcmIODUtil::getFloat64ValueFromItem(const DcmTagKey& key, DcmItem& item, Float64& result, const unsigned long& pos)
{
    DcmElement* elem = NULL;
    OFCondition cond = item.findAndGetElement(key, elem);
    if (elem != NULL)
    {
        cond = DcmIODUtil::getFloat64ValueFromElement(*elem, result, pos);
    }
    return cond;
}

OFCondition DcmIODUtil::getFloat64ValuesFromItem(const DcmTagKey& key, DcmItem& item, OFVector<Float64>& result)
{
    DcmElement* elem = NULL;
    OFCondition cond = item.findAndGetElement(key, elem);
    if (elem != NULL)
    {
        cond = DcmIODUtil::getFloat64ValuesFromElement(*elem, result);
    }
    return cond;
}

OFCondition DcmIODUtil::setFloat64ValuesOnElement(DcmElement& delem,
                                                  const OFVector<Float64>& values,
                                                  const OFString& vm,
                                                  const OFBool check)
{
    OFCondition result;
    if (values.size() > OFnumeric_limits<unsigned long>::max())
    {
        DCMIOD_ERROR("Too many values provided (" << values.size() << " for element: " << delem.getTag());
        return IOD_EC_InvalidElementValue;
    }
    const unsigned long vmCount          = OFstatic_cast(unsigned long, values.size());
    OFVector<Float64>::const_iterator it = values.begin();
    if (check && (vmCount > 0))
        result = DcmElement::checkVM(vmCount, vm);
    // Remove old values first, since there might be more of them than new ones
    if (result.good())
        result = delem.clear();
    for (unsigned long count = 0; result.good() && (count < vmCount); count++)
    {
        result = delem.putFloat64((*it), count);
        if (result.bad())
        {
            DCMIOD_WARN(delem.getTag() << ": Setting value "
                                       << " #" << count << " to \" " << *it << "\" not possible");
        }
        it++;
    }
    return result;
}

OFCondition DcmIODUtil::getFloat32ValueFromElement(const DcmElement& delem, Float32& result, const unsigned long pos)
{
    return OFconst_cast(DcmElement&, delem).getFloat32(result, OFstatic_cast(unsigned long, pos));
}

OFCondition DcmIODUtil::setFloat32ValuesOnElement(DcmElement& delem,
                                                  const OFVector<Float32>& values,
                                                  const OFString& vm,
                                                  const OFBool check)
{
    OFCondition result;
    if (values.size() > OFnumeric_limits<unsigned long>::max())
    {
        DCMIOD_ERROR("Too many values provided (" << values.size() << " for element: " << delem.getTag());
        return IOD_EC_InvalidElementValue;
    }
    const unsigned long vmCount          = OFstatic_cast(unsigned long, values.size());
    OFVector<Float32>::const_iterator it = values.begin();
    if (check && (vmCount > 0))
        result = DcmElement::checkVM(vmCount, vm);
    // Remove old values first, since there might be more of them than new ones
    if (result.good())
        result = delem.clear();
    for (unsigned long count = 0; result.good() && (count < vmCount); count++)
    {
        result = delem.putFloat32((*it), count);
        if (result.bad())
        {
            DCMIOD_WARN(delem.getTag() << ": Setting value "
                                       << " #" << count << " to \" " << *it << "\" not possible");
        }
        it++;
    }
    return result;
}

OFCondition DcmIODUtil::setUint16ValuesOnElement(DcmElement& delem,
                                                 const OFVector<Uint16>& values,
                                                 const OFString& vm,
                                                 const OFBool check)
{
    OFCondition result;
    if (values.size() > OFnumeric_limits<unsigned long>::max())
    {
        DCMIOD_ERROR("Too many values provided (" << values.size() << " for element: " << delem.getTag());
        return IOD_EC_InvalidElementValue;
    }
    const unsigned long vmCount         = OFstatic_cast(unsigned long, values.size());
    OFVector<Uint16>::const_iterator it = values.begin();
    if (check && (vmCount > 0))
        result = DcmElement::checkVM(vmCount, vm);
    // Remove old values first, since there might be more of them than new ones
    if (result.good())
        result = delem.clear();
    for (unsigned long count = 0; result.good() && (count < vmCount); count++)
    {
        result = delem.putUint16((*it), count);
        if (result.bad())
        {
            DCMIOD_WARN(delem.getTag() << ": Setting value "
                                       << " #" << count << " to \" " << *it << "\" not possible");
        }
        it++;
    }
    return result;
}

OFCondition DcmIODUtil::getUint16ValuesFromElement(DcmElement& delem, OFVector<Uint16>& values)
{
    OFCondition result;
    const size_t count = delem.getNumberOfValues();
    values.reserve(count);
    for (size_t i = 0; i < count; i++)
    {
        Uint16 val;
        result = delem.getUint16(val, OFstatic_cast(unsigned long, i));
        if (result.bad())
        {
            DCMIOD_WARN(delem.getTag() << ": Getting value "
                                       << " #" << i << " not possible");
            break;
        }
        values.push_back(val);
    }
    return result;
}

void DcmIODUtil::checkSubSequence(OFCondition& result,
                                  DcmItem& surroundingItem,
                                  const DcmTagKey& seqKey,
                                  const OFString& cardinality,
                                  const OFString& type,
                                  const OFString& module,
                                  const dcmtk::log4cplus::LogLevel logLevel)
{
    OFCondition exists = EC_Normal;
    /* check result */
    if (result.good())
    {
        DcmSequenceOfItems* seq = NULL;
        exists                  = surroundingItem.findAndGetSequence(seqKey, seq);
        result = DcmIODUtil::checkElementValue(seq, seqKey, cardinality, type, exists, module.c_str(), logLevel);
    }
}

OFCondition DcmIODUtil::getAndCheckSingleItem(DcmSequenceOfItems& seq, DcmItem*& item, const DcmTagKey& checkKey)
{
    item                   = NULL;
    const OFString tagName = OFconst_cast(DcmTag*, &seq.getTag())->getTagName(); // getTagName is not const...
    if (checkKey != DCM_UndefinedTagKey)
    {
        if (seq.getTag() != checkKey)
        {
            DCMIOD_ERROR("Expected sequence " << checkKey << " but got " << &seq.getTag() << "(" << tagName << ")");
            return EC_ItemNotFound;
        }
    }

    // get actual tag name and cardinality
    const unsigned long card = seq.card();
    if (card != 1)
    {
        if (card > 1)
        {
            DCMIOD_WARN("Only single item allowed in " << tagName << ", ignoring " << card - 1 << " other items");
        }
        else // card = 0
        {
            DCMIOD_WARN("Cannot read from sequence " << tagName << ": No item found");
            return EC_ItemNotFound;
        }
    }
    // get item and return it
    item = seq.getItem(0);
    if (item == NULL)
    {
        DCMIOD_ERROR("Cannot read item from " << tagName << ": No item found (internal error)");
        return EC_CorruptedData;
    }
    return EC_Normal;
}

OFCondition DcmIODUtil::checkSOPClass(DcmItem* item, const OFString& desiredSOPClass, OFString& valueFound)
{
    valueFound.clear();
    if ((item == NULL) || (item->card() == 0))
    {
        DCMIOD_TRACE("Cannot check SOP Class UID: Dataset not present or empty");
        return EC_IllegalParameter;
    }
    OFCondition result = item->findAndGetOFString(DCM_SOPClassUID, valueFound);
    if (result.bad())
    {
        DCMIOD_TRACE("No SOP Class UID in file, giving up");
        return EC_TagNotFound;
    }
    if (valueFound != desiredSOPClass)
    {
        DCMIOD_TRACE("File is not of SOP Class " << desiredSOPClass << ", but instead SOP Class is "
                                                 << dcmFindNameOfUID(valueFound.c_str(), valueFound.c_str()));
        return EC_InvalidValue;
    }
    return EC_Normal;
}

OFBool DcmIODUtil::isSequenceTag(const DcmTagKey& key, const OFString& privateCreator)
{
    const DcmDataDictionary& globalDataDict = dcmDataDict.rdlock();
    const DcmDictEntry* dictRef             = NULL;
    if (privateCreator.empty())
        dictRef = globalDataDict.findEntry(key, NULL);
    else
        dictRef = globalDataDict.findEntry(key, privateCreator.c_str());
    DcmVR vr;
    if (dictRef)
    {
        vr = dictRef->getVR();
    }
    dcmDataDict.rdunlock();
    if (vr.getEVR() == EVR_SQ)
        return OFTrue;
    return OFFalse;
}

const DcmTagKey DcmIODUtil::parseTagKey(const OFString& keyString)
{
    DcmTagKey resultKey = DCM_UndefinedTagKey;
    const char *str = keyString.c_str();
    /* the tag key remains unchanged if the string cannot be parsed */
    if (*str == '(')
        resultKey.fromString(str);
    return resultKey;
}

OFCondition DcmIODUtil::decompress(DcmDataset& dset)
{
    DcmXfer xfer = dset.getOriginalXfer();
    if (xfer.isPixelDataCompressed())
    {
        if (EC_Normal != dset.chooseRepresentation(EXS_LittleEndianExplicit, NULL))
        {

            DCMIOD_ERROR("No conversion from " << xfer.getXferName() << " to uncompressed transfer syntax possible!");
            return IOD_EC_CannotDecompress;
        }
    }

    return EC_Normal;
}

OFString DcmIODUtil::createUID(const Uint8 level)
{
    char uid[100];
    switch (level)
    {
        case 0:
            dcmGenerateUniqueIdentifier(uid, SITE_INSTANCE_UID_ROOT);
            break;
        case 1:
            dcmGenerateUniqueIdentifier(uid, SITE_SERIES_UID_ROOT);
            break;
        case 2:
            dcmGenerateUniqueIdentifier(uid, SITE_STUDY_UID_ROOT);
            break;
        default:
            dcmGenerateUniqueIdentifier(uid, SITE_STUDY_UID_ROOT);
    }
    return uid;
}

Uint32 DcmIODUtil::limitMaxFrames(const size_t numFramesPresent, const OFString& warning)
{
    // limit to 2^31-1 since this is the Number of Frames attribute's VR IS' maximum value
    if (numFramesPresent > 2147483647)
    {
        DCMIOD_WARN(warning);
        return 2147483647;
    }
    return OFstatic_cast(Uint32, numFramesPresent);
}

OFCondition DcmIODUtil::extractBinaryFrames(Uint8* pixData,
                                            const size_t pixDataLen,
                                            const size_t numFrames,
                                            const size_t bitsPerFrame,
                                            OFVector<DcmIODTypes::FrameBase*>& results)
{
    if (pixData == NULL)
    {
        DCMIOD_ERROR("Cannot extract frames from NULL pixel data");
        return EC_IllegalParameter;
    }
    if (numFrames == 0)
    {
        DCMIOD_ERROR("Cannot extract frames from 0 frames");
        return EC_IllegalParameter;
    }
    if (bitsPerFrame == 0)
    {
        DCMIOD_ERROR("Cannot extract frames with 0 bits per frame");
        return EC_IllegalParameter;
    }
    // Make sure the buffer is large enough for all requested frames before
    // copying anything, otherwise the extraction below would read past its end.
    // Frames are packed as a continuous bit stream, so the buffer must hold at
    // least ceil(numFrames * bitsPerFrame / 8) bytes.
    size_t bitsRequired = 0;
    if (!OFStandard::safeMult(numFrames, bitsPerFrame, bitsRequired))
    {
        DCMIOD_ERROR("Cannot extract frames: number of frames times bits per frame exceeds the addressable range");
        return IOD_EC_InvalidPixelData;
    }
    const size_t bytesRequired = bitsRequired / 8 + ((bitsRequired % 8 != 0) ? 1 : 0);
    if (bytesRequired > pixDataLen)
    {
        DCMIOD_ERROR("Cannot extract " << numFrames << " frames of " << bitsPerFrame << " bits: Pixel Data holds "
                                       << pixDataLen << " bytes but " << bytesRequired << " bytes are required");
        return IOD_EC_InvalidPixelData;
    }
    // pixData contains all frames in a single buffer. Each frame is bitsPerFrame bits long.
    // We need to extract each frame into a separate buffer (results vector). Every frame
    // in the input takes bitsPerFrame bits, and pixData's bytes are filled from left to right,
    // with bits filled from right to left (!). This means that the first frame's first bit
    // is the bit on the right of the first byte in pixData, and the last frame's last bit is
    // the bit on the left of the last byte in pixData. However, the last frame's last bit
    // can be in the middle of a byte. The resulting frame contains an exact copy of each
    // frame, however, the last byte of each frame is padded with 0s to make it a full byte.
    // E.g. if the last frame occupies only 3 bits of the last required byte, the last byte
    // of the frame will be padded with 5 0s on the left side of the that byte (since as said, bits
    // are filled from right to left).
    // Calculate number of bytes per frame
    size_t bytesPerFrame = bitsPerFrame / 8;
    if (bitsPerFrame % 8 != 0)
    {
        bytesPerFrame++; // If bitsPerFrame is not a multiple of 8, we need one more byte
    }
    // Reserve memory for results
    results.reserve(numFrames);
    for (size_t i = 0; i < numFrames; i++)
    {
        Uint8* frameData = new Uint8[bytesPerFrame];
        if (frameData == NULL)
        {
            DCMIOD_ERROR("Memory exhausted while extracting frames");
            return EC_MemoryExhausted;
        }
        memset(frameData, 0, bytesPerFrame); // Initialize to 0
        DcmIODTypes::Frame<Uint8>* frame = new DcmIODTypes::Frame<Uint8>();
        if (frame == NULL)
        {
            DCMIOD_ERROR("Memory exhausted while extracting frames");
            delete[] frameData;
            return EC_MemoryExhausted;
        }
        frame->m_pixData = frameData;
        frame->m_numPixels = bytesPerFrame;
        results.push_back(frame);
    }

    // Extract frames.
    // Fast path: when bitsPerFrame is a multiple of 8, every frame starts on
    // a byte boundary in the input, so we can memcpy each frame directly.
    if (bitsPerFrame % 8 == 0)
    {
        for (size_t f = 0; f < numFrames; f++)
        {
            memcpy(results[f]->getPixelData(), pixData + f * bytesPerFrame, bytesPerFrame);
        }
    }
    else
    {
        // Slow path: frames are not byte-aligned, i.e. each byte of a frame is usually
        // spread over two bytes of the input. All accessed bytes exist since there is
        // at least 1 remaining bit after the full bytes.
        const size_t fullBytes       = bitsPerFrame / 8;
        const unsigned int remaining = OFstatic_cast(unsigned int, bitsPerFrame % 8);
        for (size_t f = 0; f < numFrames; f++)
        {
            const size_t firstBit    = f * bitsPerFrame;
            const unsigned int shift = OFstatic_cast(unsigned int, firstBit % 8);
            const Uint8* source      = pixData + firstBit / 8;
            Uint8* target            = OFstatic_cast(Uint8*, results[f]->getPixelData());
            for (size_t n = 0; n < fullBytes; n++)
            {
                target[n] = OFstatic_cast(Uint8, (source[n] >> shift) | (source[n + 1] << (8 - shift)));
            }
            // Copy the remaining 1-7 bits, and leave the unused bits of the last byte 0
            unsigned int lastByte = source[fullBytes] >> shift;
            if (shift + remaining > 8)
            {
                lastByte |= OFstatic_cast(unsigned int, source[fullBytes + 1]) << (8 - shift);
            }
            target[fullBytes] = OFstatic_cast(Uint8, lastByte & ((1u << remaining) - 1));
        }
    }
    return EC_Normal;
}


void DcmIODUtil::resetConditionIfCheckDisabled(OFCondition& result, const OFBool checkValue, DcmElement& elem)
{
    if (!checkValue)
    {
        if ( (result == EC_ValueRepresentationViolated) ||
             (result == EC_MaximumLengthViolated) ||
             (result == EC_InvalidCharacter) ||
             (result == EC_ValueMultiplicityViolated) )
        {
            // print element to string
            OFOStringStream oss;
            oss << elem.getTag() << " " << DcmVR(elem.getVR()).getVRName() << " ";
            oss << DcmTag(elem.getTag()).getTagName() << " ";
            if (elem.getLength() > 1024)
            {
                oss << "(value too long for printing)";
            }
            {
                OFString val;
                elem.getOFString(val, 0, OFTrue);
                oss << "[" << val << "]";
            }

            DCMIOD_DEBUG("Ignoring error (" << result.text() <<") when checking element: " << oss.str().c_str());
            result = EC_Normal;
        }
    }
}


void DcmIODUtil::resetValueCheckResult(OFCondition& result, const OFBool checkValue, DcmElement& elem)
{
    if (!checkValue)
    {
        if ( (result == EC_ValueRepresentationViolated) ||
             (result == EC_MaximumLengthViolated) ||
             (result == EC_InvalidCharacter) ||
             (result == EC_ValueMultiplicityViolated) )
        {
            // print element to string
            OFOStringStream oss;
            oss << elem.getTag() << " " << DcmVR(elem.getVR()).getVRName() << " ";
            oss << DcmTag(elem.getTag()).getTagName() << " ";
            if (elem.getLength() > 1024)
            {
                oss << "(value too long for printing)";
            }
            {
                OFString val;
                elem.getOFString(val, 0, OFTrue);
                oss << "[" << val << "]";
            }

            DCMIOD_DEBUG("Ignoring error (" << result.text() <<") when checking element: " << oss.str().c_str());
            result = EC_Normal;
        }
    }
}
