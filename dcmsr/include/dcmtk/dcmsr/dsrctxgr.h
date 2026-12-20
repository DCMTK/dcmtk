/*
 *
 *  Copyright (C) 2015-2026, J. Riesmeier, Oldenburg, Germany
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
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRContextGroup
 *
 */


#ifndef DSRCTXGR_H
#define DSRCTXGR_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrcodvl.h"

#include "dcmtk/ofstd/ofdeprec.h"


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class managing common information on a context group.
 *  This class is used as a base class only.
 */
class DCMTK_DCMSR_EXPORT DSRContextGroup
{

  public:

    /** structure for a range of standard coded entries that use the same coding scheme.
     *  This structure is used by the derived context group classes for searching their
     *  constant tables of standard coded entries (see findStandardCodedEntry()).
     */
    struct CodingSchemeRangeStruct
    {
        /// coding scheme designator of the coded entries in this range
        const char *CodingSchemeDesignator;
        /// index of the first coded entry in the sorted list of standard code indices
        Uint16 FirstIndex;
        /// number of coded entries in this range
        Uint16 NumberOfCodes;
    };

    /** conversion operator that returns the currently selected coded entry value
     *  (might be empty if none is selected)
     */
    operator const DSRCodedEntryValue &() const
    {
        return getSelectedValue();
    }

    /** clear list of extended coded entries and forget about the currently selected
     *  coded entry
     */
    virtual void clear();

    /** check whether context group is extensible
     ** @return OFTrue if extensible, OFFalse otherwise
     */
    inline OFBool isExtensible() const
    {
        return ExtensibleMode;
    }

    /** change mode specifying whether the context group is extensible or non-extensible
     ** @param  mode  set context group type to extensible if OFTrue (default)
     */
    inline void setExtensible(const OFBool mode = OFTrue)
    {
        ExtensibleMode = mode;
    }

    /** get context identifier
     ** @return identifier of the context group
     */
    inline const OFString &getIdentifier() const
    {
        return Identifier;
    }

    /** get mapping resource
     ** @return mapping resource that defines the context group
     */
    inline const OFString &getMappingResource() const
    {
        return MappingResource;
    }

    /** get context group name
     ** @return name of the context group (might be empty)
     */
    inline const OFString &getName() const
    {
        return Name;
    }

    /** get context group keyword
     ** @return keyword of the context group (might be empty)
     */
    inline const OFString &getKeyword() const
    {
        return Keyword;
    }

    /** get context group version (optional)
     ** @return version of the context group (might be empty)
     */
    inline const OFString &getVersion() const
    {
        return Version;
    }

    /** get context group UID (optional)
     ** @return unique identifier of the context group (might be empty)
     */
    inline const OFString &getUID() const
    {
        return UID;
    }

    /** check whether a coded entry is selected as the current value
     ** @return OFTrue if a value is selected, OFFalse otherwise
     */
    virtual OFBool hasSelectedValue() const;

    /** get currently selected coded entry value (optional)
     ** @return current value (might be empty if none is selected)
     */
    inline const DSRCodedEntryValue &getSelectedValue() const
    {
        return SelectedValue;
    }

    /** select a given coded entry as the current value
     ** @param  codedEntryValue      coded entry to be selected as the current value
     *  @param  check                if enabled, check 'codedEntryValue' for validity and
     *                               appropriateness before selecting it as the current
     *                               value.  See checkSelectedValue() for details.
     *  @param  definedContextGroup  flag indicating whether this context group is used as
     *                               a baseline (default) or defined context group.  The
     *                               first means that the list of coded entries in this
     *                               context group is just a suggestion.  The latter
     *                               means that one of the coded entries should be used.
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition selectValue(const DSRCodedEntryValue &codedEntryValue,
                                    const OFBool check = OFTrue,
                                    const OFBool definedContextGroup = OFFalse);

    /** check whether a given coded entry is contained in this context group.
     *  Internally, the method findCodedEntry() is used for this purpose.
     ** @param  codedEntryValue  coded entry to be checked
     ** @return OFTrue if coded entry is part of this context group, OFFalse otherwise
     */
    virtual OFBool hasCodedEntry(const DSRCodedEntryValue &codedEntryValue) const;

    /** search for a given coded entry in this context group.  If found, the type of the
     *  entry (standard or extension) is returned:
     *  - SR_EC_CodedEntryInStandardContextGroup
     *  - SR_EC_CodedEntryIsExtensionOfContextGroup
     *
     ** @param  codedEntryValue  coded entry to be searched for
     ** @return result of the search process, SR_EC_CodedEntryNotInContextGroup if coded
     *          entry could not be found.  Use OFCondition::good() or OFCondition::bad()
     *          if not interested in the type of the entry.
     */
    virtual OFCondition findCodedEntry(const DSRCodedEntryValue &codedEntryValue) const;

    /** check whether this context group has any extended coded entries.
     *  Extended coded entries are those non-standard codes added by addCodedEntry().
     ** @return OFTrue if there are any extended coded entries, OFFalse otherwise
     */
    virtual OFBool hasExtendedCodedEntries() const;

    /** add a coded entry to this context group as an extension, i.e.\ as a non-standard
     *  code.  Adding a new coded entry by this method only works for extensible context
     *  groups.  Please note that the 'codedEntryValue' is not checked for validity.
     ** @param  codedEntryValue  coded entry to be added to this context group
     ** @return status, EC_Normal if successful, an error code otherwise
     */
    virtual OFCondition addCodedEntry(const DSRCodedEntryValue &codedEntryValue);

    /** search for a given coded entry in this context group and, if found, replace its
     *  value with the one found in the context group.  This method can, therefore, be
     *  used to lookup the "official" code meaning or to set the "enhanced encoding mode".
     *  Please note that a coding scheme version (e.g. "01" for "DCM") is removed if the
     *  coded entry is found in the list of standard coded entries, since none is specified
     *  there.
     ** @param  codedEntryValue       coded entry to be searched for.  Should be a valid
     *                                code, i.e. at least the three mandatory components
     *                                have to be non-empty. Also used to store the retrieved
     *                                coded entry.
     *  @param  enhancedEncodingMode  set enhanced encoding mode for coded entry (if enabled)
     ** @return result of the search process, see findCodedEntry() for details
     */
    virtual OFCondition lookupCodedEntry(DSRCodedEntryValue &codedEntryValue,
                                         const OFBool enhancedEncodingMode = OFFalse) const;

    /** print contents of this context group, i.e.\ a general header, the currently
     *  selected coded entry value (if any) and all coded entries that are contained
     *  in this context group (both standard and extended ones).
     *  See DSRCodedEntryValue::print() for details of the coded entry output.
     ** @param  stream  stream to which the output should be printed
     */
    virtual void print(STD_NAMESPACE ostream &stream) const;

    /** check whether the currently selected coded entry is valid.
     *  Internally, the method hasCodedEntry() is used if 'definedContextGroup' is OFTrue.
     ** @param  definedContextGroup  flag indicating whether this context group is used as
     *                               a baseline (default) or defined context group.  The
     *                               first means that the list of coded entries in this
     *                               context group is just a suggestion.  The latter
     *                               means that one of the coded entries should be used.
     ** @return status, EC_Normal if either no coded entry is selected or the selected one
     *          is both valid and allowed for this context group, an error code otherwise
     */
    virtual OFCondition checkSelectedValue(const OFBool definedContextGroup = OFFalse) const;

  // --- static helper functions ---

    /** initialize this context group explicitly
     *  @deprecated There is no need to call this method anymore.
     *  @note The lists of standard coded entries of the derived classes (e.g.
     *    CID7012_BestInSet) are constant tables, so there is nothing to initialize.
     */
    OFdeprecated_msg("there is no need to call this method anymore")
    static void initialize();

    /** cleanup this context group
     *  @deprecated There is no need to call this method anymore.
     *  @note The lists of standard coded entries of the derived classes (e.g.
     *    CID7012_BestInSet) are constant tables, so there is nothing to clean up.
     */
    OFdeprecated_msg("there is no need to call this method anymore")
    static void cleanup();


  protected:

    /** constructor
     ** @param  contextIdentifier    identifier of the context group
     *  @param  mappingResource      mapping resource that defines the context group
     *  @param  contextGroupName     name of the context group (optional)
     *  @param  contextGroupKeyword  keyword of the context group (optional)
     *  @param  contextGroupVersion  version of the context group (optional)
     *  @param  contextGroupUID      unique identifier of the context group (optional)
     *  @param  selectedValue        coded entry to be selected as the current value
     *                               (optional)
     */
    DSRContextGroup(const OFString &contextIdentifier,
                    const OFString &mappingResource,
                    const OFString &contextGroupName = "",
                    const OFString &contextGroupKeyword = "",
                    const OFString &contextGroupVersion = "",
                    const OFString &contextGroupUID = "",
                    const DSRCodedEntryValue &selectedValue = DSRCodedEntryValue());

    /** copy constructor
     ** @param  contextGroup  context group to be copied
     */
    DSRContextGroup(const DSRContextGroup &contextGroup);

    /** destructor
     */
    virtual ~DSRContextGroup();

    /** print header with some general information on this context group
     ** @param  stream  stream to which the output should be printed
     */
    virtual void printHeader(STD_NAMESPACE ostream &stream) const;

    /** print details on coded entries that are contained in this context group.
     *  See DSRCodedEntryValue::print() for details of the coded entry output.
     ** @param  stream  stream to which the output should be printed
     */
    virtual void printCodes(STD_NAMESPACE ostream &stream) const;

    /** search for a given coded entry in this context group
     ** @param  searchForCodedEntry   coded entry to be searched for
     *  @param  foundCodedEntry       pointer to variable that will store the coded entry
     *                                (if found and pointer is not NULL)
     *  @param  enhancedEncodingMode  set enhanced encoding mode for coded entry
     *                                (not used for this class, only in derived classes)
     ** @return result of the search process, also defines the type of the entry
     */
    virtual OFCondition findCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                       DSRCodedEntryValue *foundCodedEntry,
                                       const OFBool enhancedEncodingMode = OFFalse) const;

    /** search for a given coded entry in a constant table of standard coded entries.
     *  This helper function is used by the derived context group classes.  It first
     *  determines the range of coded entries that use the coding scheme of the given
     *  coded entry (see DSRCodedEntryValue::hasCodingScheme() and
     *  DSRTypes::getDefaultCodingSchemeVersion()), and then performs a binary search for
     *  the code value within this range.  If the same code is listed more than once (e.g.
     *  synonyms with different code meanings), the entry with the same code meaning as the
     *  given coded entry is returned, or the first one if none matches.
     ** @param  searchForCodedEntry        coded entry to be searched for
     *  @param  standardCodes              table of standard coded entries.  The type 'T'
     *                                     has to provide the members 'CodeValue',
     *                                     'CodingSchemeDesignator' and 'CodeMeaning' (of
     *                                     type 'const char *').
     *  @param  numberOfStandardCodes      number of entries in 'standardCodes' (and in
     *                                     'sortedStandardCodeIndices').  Used to avoid
     *                                     reading beyond the end of these tables if they
     *                                     are inconsistent.
     *  @param  sortedStandardCodeIndices  indices of the standard coded entries, sorted by
     *                                     coding scheme designator and code value (in this
     *                                     order and based on a byte-wise comparison)
     *  @param  codingSchemeRanges         list of ranges of standard coded entries in
     *                                     'sortedStandardCodeIndices' (one per coding
     *                                     scheme)
     *  @param  numberOfCodingSchemeRanges number of entries in 'codingSchemeRanges'
     ** @return pointer to the matching entry in 'standardCodes' if found, NULL otherwise
     */
    template<typename T>
    static const T *findStandardCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                           const T *standardCodes,
                                           const size_t numberOfStandardCodes,
                                           const Uint16 *sortedStandardCodeIndices,
                                           const CodingSchemeRangeStruct *codingSchemeRanges,
                                           const size_t numberOfCodingSchemeRanges);

    /** search for a given keyword in a constant table of standard coded entries.
     *  This helper function is used by the derived context group classes that support
     *  keywords.  It performs a binary search based on the sorted list of indices.
     ** @param  keyword               keyword to be searched for (case-sensitive)
     *  @param  standardCodes         table of standard coded entries.  The type 'T' has to
     *                                provide the member 'Keyword' (of type 'const char *').
     *  @param  numberOfStandardCodes number of entries in 'standardCodes' (and in
     *                                'sortedKeywordIndices').  Used to avoid reading beyond
     *                                the end of these tables if they are inconsistent.
     *  @param  sortedKeywordIndices  indices of the standard coded entries, sorted by
     *                                keyword (based on a byte-wise comparison)
     ** @return pointer to the matching entry in 'standardCodes' if found, NULL otherwise
     */
    template<typename T>
    static const T *findStandardKeyword(const OFString &keyword,
                                        const T *standardCodes,
                                        const size_t numberOfStandardCodes,
                                        const Uint16 *sortedKeywordIndices);

    /** check whether a given coded entry is valid.
     *  Internally, the method hasCodedEntry() is used if 'definedContextGroup' is OFTrue.
     ** @param  codedEntryValue      coded entry to be checked
     *  @param  definedContextGroup  flag indicating whether this context group is used as
     *                               a baseline (default) or defined context group.  The
     *                               first means that the list of coded entries in this
     *                               context group is just a suggestion.  The latter
     *                               means that one of the coded entries should be used.
     ** @return status, EC_Normal if either no coded entry is selected or the selected one
     *          is both valid and allowed for this context group, an error code otherwise
     */
    virtual OFCondition checkCodedEntry(const DSRCodedEntryValue &codedEntryValue,
                                        const OFBool definedContextGroup) const;


  private:

    /// type used for storing and managing coded entries
    typedef OFList<DSRCodedEntryValue> CodeList;

    /// context identifier (VR=CS, mandatory)
    const OFString Identifier;
    /// mapping resource (VR=CS, mandatory)
    const OFString MappingResource;
    /// context group name (optional)
    const OFString Name;
    /// context group keyword (optional)
    const OFString Keyword;
    /// context group version (VR=DT, optional)
    const OFString Version;
    /// context group UID (VR=UI, optional)
    const OFString UID;

    /// coded entry selected as the current value (optional, might be empty)
    DSRCodedEntryValue SelectedValue;
    /// mode indicating whether context group is extensible (default: false)
    OFBool ExtensibleMode;
    /// extended coded entries (e.g. private or implementation-specific ones)
    CodeList ExtendedCodes;

 // --- declaration of default constructor and assignment operator

    DSRContextGroup();
    DSRContextGroup &operator=(const DSRContextGroup &);
};


/*------------------------*
 *  template definitions  *
 *------------------------*/

template<typename T>
const T *DSRContextGroup::findStandardCodedEntry(const DSRCodedEntryValue &searchForCodedEntry,
                                                 const T *standardCodes,
                                                 const size_t numberOfStandardCodes,
                                                 const Uint16 *sortedStandardCodeIndices,
                                                 const CodingSchemeRangeStruct *codingSchemeRanges,
                                                 const size_t numberOfCodingSchemeRanges)
{
    const T *result = NULL;
    OFString defaultVersion;
    const OFBool hasVersion = !searchForCodedEntry.getCodingSchemeVersion().empty();
    /* first, determine the range of coded entries for the given coding scheme */
    for (size_t i = 0; i < numberOfCodingSchemeRanges; ++i)
    {
        /* the coding scheme version of the given coded entry (if any) has to match the default */
        if (hasVersion)
            DSRTypes::getDefaultCodingSchemeVersion(codingSchemeRanges[i].CodingSchemeDesignator, defaultVersion);
        if (searchForCodedEntry.hasCodingScheme(codingSchemeRanges[i].CodingSchemeDesignator, defaultVersion))
        {
            const OFString &codeValue = searchForCodedEntry.getCodeValue();
            const OFString &codingScheme = searchForCodedEntry.getCodingSchemeDesignator();
            const size_t end = OFstatic_cast(size_t, codingSchemeRanges[i].FirstIndex) +
                               codingSchemeRanges[i].NumberOfCodes;
            /* make sure that the range is within the tables (should always be the case) */
            if (end <= numberOfStandardCodes)
            {
                size_t first = codingSchemeRanges[i].FirstIndex;
                size_t last = end;
                /* binary search for the first code value that is not less than the given one */
                while (first < last)
                {
                    const size_t middle = first + (last - first) / 2;
                    const size_t index = sortedStandardCodeIndices[middle];
                    /* stop searching in case of an invalid index (should never happen) */
                    if (index >= numberOfStandardCodes)
                    {
                        first = end;
                        break;
                    }
                    if (codeValue.compare(standardCodes[index].CodeValue) > 0)
                        first = middle + 1;
                    else
                        last = middle;
                }
                /* check whether the code value has been found (and the coding scheme matches) */
                if ((first < end) && (sortedStandardCodeIndices[first] < numberOfStandardCodes) &&
                    (codeValue == standardCodes[sortedStandardCodeIndices[first]].CodeValue) &&
                    (codingScheme == standardCodes[sortedStandardCodeIndices[first]].CodingSchemeDesignator))
                {
                    result = &standardCodes[sortedStandardCodeIndices[first]];
                    /* prefer the entry with the same code meaning (in case of duplicate codes) */
                    const OFString &codeMeaning = searchForCodedEntry.getCodeMeaning();
                    if (codeMeaning != result->CodeMeaning)
                    {
                        /* duplicate codes are stored next to each other (in table order) */
                        for (size_t next = first + 1; (next < end) &&
                             (sortedStandardCodeIndices[next] < numberOfStandardCodes); ++next)
                        {
                            const T *candidate = &standardCodes[sortedStandardCodeIndices[next]];
                            if ((codeValue != candidate->CodeValue) || (codingScheme != candidate->CodingSchemeDesignator))
                                break;
                            if (codeMeaning == candidate->CodeMeaning)
                            {
                                result = candidate;
                                break;
                            }
                        }
                    }
                }
            }
            /* each coding scheme is listed only once, so exit loop */
            break;
        }
    }
    return result;
}


template<typename T>
const T *DSRContextGroup::findStandardKeyword(const OFString &keyword,
                                              const T *standardCodes,
                                              const size_t numberOfStandardCodes,
                                              const Uint16 *sortedKeywordIndices)
{
    const T *result = NULL;
    size_t first = 0;
    size_t last = numberOfStandardCodes;
    /* binary search for the first keyword that is not less than the given one */
    while (first < last)
    {
        const size_t middle = first + (last - first) / 2;
        const size_t index = sortedKeywordIndices[middle];
        /* stop searching in case of an invalid index (should never happen) */
        if (index >= numberOfStandardCodes)
        {
            first = numberOfStandardCodes;
            break;
        }
        if (keyword.compare(standardCodes[index].Keyword) > 0)
            first = middle + 1;
        else
            last = middle;
    }
    /* check whether the keyword has been found (keywords are unique) */
    if ((first < numberOfStandardCodes) && (sortedKeywordIndices[first] < numberOfStandardCodes) &&
        (keyword == standardCodes[sortedKeywordIndices[first]].Keyword))
    {
        result = &standardCodes[sortedKeywordIndices[first]];
    }
    return result;
}


#endif
