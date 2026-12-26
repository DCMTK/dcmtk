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
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: Class for managing Real World Value Mapping Functional Group
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/dcmfg/fgrealworldvaluemapping.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcvrss.h"
#include "dcmtk/dcmdata/dcvrus.h"
#include "dcmtk/dcmdata/dcvrsh.h"
#include "dcmtk/ofstd/ofmem.h"
#include "dcmtk/dcmiod/iodutil.h"

// Per-class default IODRules shared across instances (copy-on-write; see
// IODComponent). Must live at namespace scope, not inside a function: in
// C++98 the initialization of function-local statics is not thread-safe,
// and that applies to the OFMutex itself -- a mutex cannot guard its own
// construction. Namespace-scope statics are initialized before main() on
// the single startup thread, so both objects are guaranteed ready when
// user threads first try to lock.
namespace
{
    OFshared_ptr<IODRules> s_rwvmItemRules;
    OFMutex                s_rwvmItemMutex;

    // If the VR of the given element is unknown (US or SS, dataset was read from
    // Implicit VR), determine it from Pixel Representation in the main dataset
    // that the source belongs to, and replace the element accordingly
    void resolveUSorSS(DcmItem& item, const DcmTagKey& key, DcmItem& source)
    {
        DcmElement* elem = NULL;
        Uint16 value     = 0;
        if (item.findAndGetElement(key, elem).good() && (elem->getVR() == EVR_xs) && elem->getUint16(value).good())
        {
            Uint16 pixrep     = 0;
            DcmItem* rootItem = source.getRootItem();
            if (!rootItem || rootItem->findAndGetUint16(DCM_PixelRepresentation, pixrep).bad())
            {
                DCMFG_WARN("Pixel Representation is missing, assuming that " << DcmTag(key).getTagName()
                                                                             << " is unsigned");
            }
            else if (pixrep == 0)
            {
                item.putAndInsertUint16(DcmTag(key, EVR_US), value);
            }
            else
            {
                item.putAndInsertSint16(DcmTag(key, EVR_SS), OFstatic_cast(Sint16, value));
            }
        }
    }
}

const OFString FGRealWorldValueMapping::RWVMItem::m_ModuleName = "RealWorldValueMappingItemMacro";

FGRealWorldValueMapping::FGRealWorldValueMapping()
    : FGBase(DcmFGTypes::EFG_REALWORLDVALUEMAPPING)
    , m_Items()
{
}

FGRealWorldValueMapping::~FGRealWorldValueMapping()
{
    clearData();
}

FGBase* FGRealWorldValueMapping::clone() const
{
    OFunique_ptr<FGRealWorldValueMapping> copy(new FGRealWorldValueMapping());
    if (copy)
    {
        for (OFVector<FGRealWorldValueMapping::RWVMItem*>::const_iterator it = m_Items.begin(); it != m_Items.end();
             it++)
        {
            FGRealWorldValueMapping::RWVMItem* item = (*it == NULL) ? NULL : (*it)->clone();
            if (item == NULL)
                return NULL;
            copy->m_Items.push_back(item);
        }
    }
    return copy.release();
}

void FGRealWorldValueMapping::clearData()
{
    DcmIODUtil::freeContainer(m_Items);
}

OFCondition FGRealWorldValueMapping::check() const
{
    // More checks checks for 1C conditions could be added
    return EC_Normal;
}

int FGRealWorldValueMapping::compare(const FGBase& rhs) const
{
    int result = FGBase::compare(rhs);
    if (result != 0)
        return result;

    const FGRealWorldValueMapping* myRhs = OFstatic_cast(const FGRealWorldValueMapping*, &rhs);
    if (!myRhs)
        return -1;

    return DcmIODUtil::compareContainer(m_Items, myRhs->m_Items);
}

/// Read from Frame Content Sequence
OFCondition FGRealWorldValueMapping::read(DcmItem& item)
{
    clearData();

    DcmIODUtil::readSubSequence(
        item, DCM_RealWorldValueMappingSequence, m_Items, "1-n", "1", "RealWorldValueMappingMacro");

    return EC_Normal;
}

OFCondition FGRealWorldValueMapping::write(DcmItem& item)
{
    // OFCondition result = createNewFGSequence(item, DCM_RealWorldValueMappingSequence, 0, seqItem);
    OFCondition result;
    DcmIODUtil::writeSubSequence(
        result, DCM_RealWorldValueMappingSequence, m_Items, item, "1-n", "1", "RealWorldValueMappingMacro");
    return result;
}

OFVector<FGRealWorldValueMapping::RWVMItem*>& FGRealWorldValueMapping::getRealWorldValueMapping()
{
    return m_Items;
}

// -----------------------------------------------------------

FGRealWorldValueMapping::RWVMItem::RWVMItem(IODComponent* parent)
    : IODComponent(parent)
    , m_MeasurementUnitsCode()
    , m_QuantityDefinitionSequence()
{
    resetRules();
}

FGRealWorldValueMapping::RWVMItem::RWVMItem(OFshared_ptr<DcmItem> item,
                                            OFshared_ptr<IODRules> rules,
                                            IODComponent* parent)
    : IODComponent(item, rules, parent)
    , m_MeasurementUnitsCode()
    , m_QuantityDefinitionSequence()
{
    resetRules();
}

FGRealWorldValueMapping::RWVMItem::RWVMItem(const FGRealWorldValueMapping::RWVMItem& rhs)
    : IODComponent(rhs)
    , m_MeasurementUnitsCode(rhs.m_MeasurementUnitsCode)
    , m_QuantityDefinitionSequence()
{
    OFVector<ContentItemMacro*>::const_iterator it = rhs.m_QuantityDefinitionSequence.begin();
    while (it != rhs.m_QuantityDefinitionSequence.end())
    {
        ContentItemMacro* macro = new ContentItemMacro(**it);
        if (macro == NULL)
        {
            DCMFG_ERROR("Out of memory in copy constructor of FGRealWorldValueMapping::RWVMItem::RWVMItem");
            return;
        }
        m_QuantityDefinitionSequence.push_back(macro);
        it++;
    }
}

FGRealWorldValueMapping::RWVMItem* FGRealWorldValueMapping::RWVMItem::clone()
{
    return new FGRealWorldValueMapping::RWVMItem(*this);
}

FGRealWorldValueMapping::RWVMItem::~RWVMItem()
{
    DcmIODUtil::freeContainer(m_QuantityDefinitionSequence);
}

OFString FGRealWorldValueMapping::RWVMItem::getName() const
{
    return m_ModuleName;
}

int FGRealWorldValueMapping::RWVMItem::compare(const IODComponent& rhs) const
{
    const FGRealWorldValueMapping::RWVMItem& myRhs = OFstatic_cast(const FGRealWorldValueMapping::RWVMItem&, rhs);

    // Compare all attributes except the sequences, which are stored separately. The
    // items only contain them if the object has already been written.
    DcmItem thisItem(*m_Item);
    DcmItem rhsItem(*myRhs.m_Item);
    thisItem.findAndDeleteElement(DCM_MeasurementUnitsCodeSequence);
    thisItem.findAndDeleteElement(DCM_QuantityDefinitionSequence);
    rhsItem.findAndDeleteElement(DCM_MeasurementUnitsCodeSequence);
    rhsItem.findAndDeleteElement(DCM_QuantityDefinitionSequence);
    int result = thisItem.compare(rhsItem);

    // Compare sequences
    if (result == 0)
        result = m_MeasurementUnitsCode.compare(myRhs.m_MeasurementUnitsCode);
    if (result == 0)
        result = DcmIODUtil::compareContainer(m_QuantityDefinitionSequence, myRhs.m_QuantityDefinitionSequence);
    return result;
}

void FGRealWorldValueMapping::RWVMItem::resetRules()
{
    s_rwvmItemMutex.lock();
    if (!s_rwvmItemRules)
    {
        s_rwvmItemRules.reset(new IODRules());
        s_rwvmItemRules->addRule(
            new IODRule(DCM_RealWorldValueFirstValueMapped, "1", "1C", m_ModuleName, DcmIODTypes::IE_INSTANCE),
            OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_RealWorldValueLastValueMapped, "1", "1C", m_ModuleName, DcmIODTypes::IE_INSTANCE),
            OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_DoubleFloatRealWorldValueFirstValueMapped,
                        "1",
                        "1C",
                        m_ModuleName,
                        DcmIODTypes::IE_INSTANCE),
            OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_DoubleFloatRealWorldValueLastValueMapped,
                        "1",
                        "1C",
                        m_ModuleName,
                        DcmIODTypes::IE_INSTANCE),
            OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_RealWorldValueIntercept, "1", "1C", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_RealWorldValueSlope, "1", "1C", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_RealWorldValueLUTData, "1-n", "1C", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_LUTExplanation, "1", "1", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_LUTLabel, "1", "1", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_MeasurementUnitsCodeSequence, "1", "1", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
        s_rwvmItemRules->addRule(
            new IODRule(DCM_QuantityDefinitionSequence, "1-n", "3", m_ModuleName, DcmIODTypes::IE_INSTANCE), OFTrue);
    }
    s_rwvmItemMutex.unlock();
    if (!m_ExternalRules)
    {
        m_Rules       = s_rwvmItemRules;
        m_HasOwnRules = OFFalse;
    }
    else
    {
        IODRules::iterator it = s_rwvmItemRules->begin();
        while (it != s_rwvmItemRules->end())
        {
            m_Rules->addRule(it->second->clone(), OFTrue);
            ++it;
        }
    }
}

OFCondition FGRealWorldValueMapping::RWVMItem::read(DcmItem& source, const OFBool clearOldData)
{
    DcmIODUtil::readSingleItem(source, DCM_MeasurementUnitsCodeSequence, m_MeasurementUnitsCode, "1", m_ModuleName);
    DcmIODUtil::readSubSequence(source,
                                DCM_QuantityDefinitionSequence,
                                m_QuantityDefinitionSequence,
                                m_Rules->getByTag(DCM_QuantityDefinitionSequence));
    OFCondition result = IODComponent::read(source, clearOldData);
    resolveUSorSS(*m_Item, DCM_RealWorldValueFirstValueMapped, source);
    resolveUSorSS(*m_Item, DCM_RealWorldValueLastValueMapped, source);
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::write(DcmItem& destination)
{
    OFCondition result;
    DcmIODUtil::writeSingleItem(
        result, DCM_MeasurementUnitsCodeSequence, m_MeasurementUnitsCode, *m_Item, "1", m_ModuleName);
    DcmIODUtil::writeSubSequence(result,
                                 DCM_QuantityDefinitionSequence,
                                 m_QuantityDefinitionSequence,
                                 *m_Item,
                                 m_Rules->getByTag(DCM_QuantityDefinitionSequence));
    if (result.good())
        result = IODComponent::write(destination);
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::getRealWorldValueFirstValueMapped(Sint32& value,
                                                                                 const unsigned long pos) const
{
    return getUSorSS(*m_Item, DCM_RealWorldValueFirstValueMapped, pos, value);
}

OFCondition FGRealWorldValueMapping::RWVMItem::getRealWorldValueLastValueMapped(Sint32& value,
                                                                                const unsigned long pos) const
{
    return getUSorSS(*m_Item, DCM_RealWorldValueLastValueMapped, pos, value);
}

OFCondition
FGRealWorldValueMapping::RWVMItem::getDoubleFloatRealWorldValueFirstValueMapped(Float64& value,
                                                                                const unsigned long pos) const
{
    return (*m_Item).findAndGetFloat64(DCM_DoubleFloatRealWorldValueFirstValueMapped, value, pos);
}

OFCondition
FGRealWorldValueMapping::RWVMItem::getDoubleFloatRealWorldValueLastValueMapped(Float64& value,
                                                                               const unsigned long pos) const
{
    return (*m_Item).findAndGetFloat64(DCM_DoubleFloatRealWorldValueLastValueMapped, value, pos);
}

OFCondition FGRealWorldValueMapping::RWVMItem::getRealWorldValueLUTData(OFVector<Float64>& values) const
{
    DcmElement* elem   = NULL;
    OFCondition result = m_Item->findAndGetElement(DCM_RealWorldValueLUTData, elem);
    if (result.good())
    {
        size_t numValues = elem->getNumberOfValues();
        for (size_t n = 0; n < numValues; n++)
        {
            Float64 value;
            result = elem->getFloat64(value, OFstatic_cast(unsigned long, n));
            if (result.good())
                values.push_back(value);
        }
    }
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::getRealWorldValueLUTData(Float64& value, const unsigned long pos) const
{
    return m_Item->findAndGetFloat64(DCM_RealWorldValueLUTData, value, pos);
}

OFCondition FGRealWorldValueMapping::RWVMItem::getLUTExplanation(OFString& value, const signed long pos) const
{
    return DcmIODUtil::getStringValueFromItem(DCM_LUTExplanation, *m_Item, value, pos);
}

OFCondition FGRealWorldValueMapping::RWVMItem::getLUTLabel(OFString& value, const signed long pos) const
{
    return DcmIODUtil::getStringValueFromItem(DCM_LUTLabel, *m_Item, value, pos);
}

CodeSequenceMacro& FGRealWorldValueMapping::RWVMItem::getMeasurementUnitsCode()
{
    return m_MeasurementUnitsCode;
}

OFVector<ContentItemMacro*>& FGRealWorldValueMapping::RWVMItem::getEntireQuantityDefinitionSequence()
{
    return m_QuantityDefinitionSequence;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueFirstValueMappedUnsigned(const Uint16 value,
                                                                                         const OFBool checkValue)
{
    (void)checkValue;
    DcmUnsignedShort* us = new DcmUnsignedShort(DcmTag(DCM_RealWorldValueFirstValueMapped, EVR_US));
    OFCondition result   = us->putUint16(value);
    if (result.good())
        result = m_Item->insert(us, OFTrue /* replace old */);
    if (result.bad())
        delete us;
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueFirstValueMappedSigned(const Sint16& value,
                                                                                       const OFBool checkValue)
{
    (void)checkValue;
    DcmSignedShort* ss = new DcmSignedShort(DcmTag(DCM_RealWorldValueFirstValueMapped, EVR_SS));
    OFCondition result = ss->putSint16(value);
    if (result.good())
        result = m_Item->insert(ss, OFTrue /* replace old */);
    if (result.bad())
        delete ss;
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueLastValueMappedSigned(const Sint16& value,
                                                                                      const OFBool checkValue)
{
    (void)checkValue;
    DcmSignedShort* ss = new DcmSignedShort(DcmTag(DCM_RealWorldValueLastValueMapped, EVR_SS));
    OFCondition result = ss->putSint16(value);
    if (result.good())
        result = m_Item->insert(ss, OFTrue /* replace old */);
    if (result.bad())
        delete ss;
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueLastValueMappedUnsigned(const Uint16 value,
                                                                                        const OFBool checkValue)
{
    (void)checkValue;
    DcmUnsignedShort* us = new DcmUnsignedShort(DcmTag(DCM_RealWorldValueLastValueMapped, EVR_US));
    OFCondition result   = us->putUint16(value);
    if (result.good())
        result = m_Item->insert(us, OFTrue /* replace old */);
    if (result.bad())
        delete us;
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setDoubleFloatRealWorldValueFirstValueMapped(const Float64 value,
                                                                                            const OFBool checkValue)
{
    (void)checkValue;
    return (*m_Item).putAndInsertFloat64(DCM_DoubleFloatRealWorldValueFirstValueMapped, value);
}

OFCondition FGRealWorldValueMapping::RWVMItem::setDoubleFloatRealWorldValueLastValueMapped(const Float64 value,
                                                                                           const OFBool checkValue)
{
    (void)checkValue;
    return (*m_Item).putAndInsertFloat64(DCM_DoubleFloatRealWorldValueLastValueMapped, value);
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueIntercept(const Float64 value, const OFBool checkValue)
{
    (void)checkValue;
    return m_Item->putAndInsertFloat64(DCM_RealWorldValueIntercept, value);
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueSlope(const Float64 value, const OFBool checkValue)
{
    (void)checkValue;
    return m_Item->putAndInsertFloat64(DCM_RealWorldValueSlope, value);
}

OFCondition FGRealWorldValueMapping::RWVMItem::setRealWorldValueLUTData(const OFVector<Float64>& value,
                                                                        const OFBool checkValue)
{
    (void)checkValue;
    DcmElement* elem   = NULL;
    OFCondition result = m_Item->findAndGetElement(DCM_RealWorldValueLUTData, elem);
    if (result.good())
    {
        size_t count = value.size();
        for (size_t n = 0; n < count; n++)
        {
            if (result.good())
                result = elem->putFloat64(value[n], OFstatic_cast(unsigned long, n));
        }
    }
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setLUTExplanation(const OFString& value, const OFBool checkValue)
{
    OFCondition result = (checkValue) ? DcmLongString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = m_Item->putAndInsertOFStringArray(DCM_LUTExplanation, value);
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::setLUTLabel(const OFString& value, const OFBool checkValue)
{
    OFCondition result = (checkValue) ? DcmShortString::checkStringValue(value, "1") : EC_Normal;
    if (result.good())
        result = m_Item->putAndInsertOFStringArray(DCM_LUTLabel, value);
    return result;
}

OFCondition FGRealWorldValueMapping::RWVMItem::getUSorSS(DcmItem& item,
                                                         const DcmTagKey& key,
                                                         const unsigned long pos,
                                                         Sint32& value)
{
    DcmElement* elem   = NULL;
    OFCondition result = item.findAndGetElement(key, elem);
    if (result.good() && elem)
    {
        // use the type of the element since the VR of its tag may still be "xs"
        DcmEVR evr = elem->ident();
        if (evr == EVR_US)
        {
            Uint16 num;
            result = elem->getUint16(num, pos);
            if (result.good())
                value = num;
        }
        else if (evr == EVR_SS)
        {
            Sint16 num;
            result = elem->getSint16(num, pos);
            if (result.good())
                value = num;
        }
        else
        {
            DCMFG_ERROR("Illegal VR " << DcmVR(evr).getVRName() << " for tag " << DcmTag(key).getTagName());
            result = EC_UnexpectedVR;
        }
    }
    return result;
}
