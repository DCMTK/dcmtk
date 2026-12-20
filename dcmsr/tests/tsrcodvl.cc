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
 *    test program for classes DSRBasicCodedEntry and DSRCodedEntryValue
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */

#include "dcmtk/dcmsr/dsrcodvl.h"


OFTEST(dcmsr_validCompleteOrEmptyCode)
{
    /* first, define some code constants (disable check if needed) */
    const DSRCodedEntryValue code1("0815", "99TEST", "some test code");
    const DSRCodedEntryValue code2("0816", "99TEST", "", DSRTypes::CVT_Short, OFFalse /*check*/);
    const DSRCodedEntryValue code3("a little too long\\with VM>1", "99TEST", "some invalid test code", DSRTypes::CVT_Short, OFFalse /*check*/);
    const DSRCodedEntryValue code4("", "", "");
    const DSRCodedEntryValue code5("urn:0817", "" /* empty coding scheme designator */, "some other code");
    const DSRCodedEntryValue code6("urn:0817", "" /* empty coding scheme designator */, "1.0" /* non-empty coding scheme version */, "some other code", DSRTypes::CVT_URN, OFFalse /*check*/);
    /* then, perform some tests with these codes */
    OFCHECK(code1.isValid());
    OFCHECK(code1.isComplete());
    OFCHECK(!code1.isEmpty());
    OFCHECK(!code2.isValid());
    OFCHECK(!code2.isComplete());
    //OFCHECK(!code2.isEmpty());    // doesn't work because incomplete codes are never accepted
    OFCHECK(!code3.isValid());
    OFCHECK(code3.isComplete());
    OFCHECK(!code3.isEmpty());
    OFCHECK(!code4.isValid());
    OFCHECK(!code4.isComplete());
    OFCHECK(code4.isEmpty());
    OFCHECK(code5.isValid());
    OFCHECK(code5.isComplete());
    OFCHECK(!code5.isEmpty());
    OFCHECK(!code6.isValid());
    OFCHECK(code6.isComplete());
    OFCHECK(!code6.isEmpty());
}


OFTEST(dcmsr_setCodeValueType)
{
    /* first, try the standard case (short code value) */
    DSRCodedEntryValue codedEntry("121206", "DCM", "Distance", DSRTypes::CVT_Short);
    OFCHECK(codedEntry.isValid());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
    /* then, set a long code value */
    OFCHECK(codedEntry.setCode("621566751000087104", "SCT", "Invasive diagnostic procedure", DSRTypes::CVT_Long).good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Long);
    /* and finally, set a URN code value */
    OFCHECK(codedEntry.setCode("urn:lex:us:federal:codified.regulation:2013-04-25;45CFR164", "", "HIPAA Privacy Rule", DSRTypes::CVT_URN).good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
}


OFTEST(dcmsr_determineCodeValueType)
{
    /* first, try the standard case (short code value) */
    DSRCodedEntryValue codedEntry("121206", "DCM", "Distance");
    OFCHECK(codedEntry.isValid());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
    /* then, set a long code value */
    OFCHECK(codedEntry.setCode("621566751000087104", "SCT", "Invasive diagnostic procedure").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Long);
    /* and finally, set a URN/URL code value */
    OFCHECK(codedEntry.setCode("urn:lex:us:federal:codified.regulation:2013-04-25;45CFR164", "99TEST", "HIPAA Privacy Rule").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    OFCHECK(codedEntry.setCode("http://dcmtk.org/code/0815", "99TEST", "URL test code").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    /* the scheme name of a URN is case-insensitive */
    OFCHECK(codedEntry.setCode("URN:oid:1.2.840.10008.2.16.4", "99TEST", "URN test code").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    OFCHECK(codedEntry.setCode("Urn:oid:1.2.3", "99TEST", "Short URN test code").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    /* also check an empty code */
    codedEntry.clear();
    OFCHECK(!codedEntry.isValid());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
    /* and a very short code value */
    OFCHECK(codedEntry.setCode("0", "99TEST", "-").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
}


OFTEST(dcmsr_setCodeFromString)
{
    DSRCodedEntryValue codedEntry;
    /* first, try the standard notation */
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,\"Of Interest\")").good());
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "113000");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "DCM");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeVersion(), "" /*empty*/);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Of Interest");
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
    /* leading and trailing spaces of each component are ignored (except within the quotation marks) */
    OFCHECK(codedEntry.setCodeFromString(" ( 113001 , DCM , \"Rejected for Quality Reasons\" ) ").good());
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "113001");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "DCM");
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Rejected for Quality Reasons");
    OFCHECK(codedEntry.setCodeFromString("(0815,99TEST,\" Test, with \"comma\" \")", OFFalse /*check*/).good());
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), " Test, with \"comma\" ");
    /* with coding scheme version */
    OFCHECK(codedEntry.setCodeFromString("(4711,99TEST [ 1.0 ],\"Versioned code\")").good());
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "4711");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "99TEST");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeVersion(), "1.0");
    /* long code value and URN (without coding scheme designator) */
    OFCHECK(codedEntry.setCodeFromString("(621566751000087104,SCT,\"Invasive diagnostic procedure\")").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Long);
    OFCHECK(codedEntry.setCodeFromString("(urn:oid:1.2.840.10008.2.16.4,,\"DCM\")").good());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "" /*empty*/);
    /* then, try some invalid formats (the code remains unchanged) */
    const DSRCodedEntryValue validCode("113000", "DCM", "Of Interest");
    codedEntry = validCode;
    OFCHECK(codedEntry.setCodeFromString("") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("113000,DCM,\"Of Interest\"") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,Of Interest)") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,\"Of Interest)") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,\"Of Interest\"") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(,DCM,\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,\"\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM[],\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM[01,\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM]01[,\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM[01]x,\"Of Interest\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("(113000,DCM,\")") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry.setCodeFromString("()") == SR_EC_InvalidCodeFormat);
    OFCHECK(codedEntry == validCode);
    OFCHECK(codedEntry.setCodeFromString("(113000,[01],\"Of Interest\")") == SR_EC_InvalidValue);
    OFCHECK(codedEntry == validCode);
    /* and finally, a code that is only invalid if checked (multiple values) */
    OFCHECK(codedEntry.setCodeFromString("(1234,99TEST\\CODE,\"Test\")") == EC_ValueMultiplicityViolated);
    OFCHECK(codedEntry == validCode);
    OFCHECK(codedEntry.setCodeFromString("(1234,99TEST\\CODE,\"Test\")", OFFalse /*check*/).good());
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "99TEST\\CODE");
}


OFTEST(dcmsr_writeCodeSequence)
{
    /* check that the data dictionary is loaded (required by this test) */
    DCMDATA_REQUIRE_DICTIONARY();

    DcmDataset dataset;
    /* first, try the standard case (short code value) */
    DSRCodedEntryValue codedEntry("121206", "DCM", "Distance", DSRTypes::CVT_Short);
    OFCHECK(codedEntry.writeSequence(dataset, DCM_ConceptNameCodeSequence).good());
    OFCHECK(dataset.tagExistsWithValue(DCM_CodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(!dataset.tagExists(DCM_LongCodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(!dataset.tagExists(DCM_URNCodeValue, OFTrue /*searchIntoSub*/));
    /* then, set a long code value */
    dataset.clear();
    OFCHECK(codedEntry.setCode("621566751000087104", "SCT", "Invasive diagnostic procedure", DSRTypes::CVT_Long).good());
    OFCHECK(codedEntry.writeSequence(dataset, DCM_ConceptNameCodeSequence).good());
    OFCHECK(!dataset.tagExists(DCM_CodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(dataset.tagExistsWithValue(DCM_LongCodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(!dataset.tagExists(DCM_URNCodeValue, OFTrue /*searchIntoSub*/));
    /* and finally, set a URN code value */
    dataset.clear();
    OFCHECK(codedEntry.setCode("urn:lex:us:federal:codified.regulation:2013-04-25;45CFR164", "" /*empty */, "HIPAA Privacy Rule", DSRTypes::CVT_URN).good());
    OFCHECK(codedEntry.writeSequence(dataset, DCM_ConceptNameCodeSequence).good());
    OFCHECK(!dataset.tagExists(DCM_CodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(!dataset.tagExists(DCM_LongCodeValue, OFTrue /*searchIntoSub*/));
    OFCHECK(dataset.tagExistsWithValue(DCM_URNCodeValue, OFTrue /*searchIntoSub*/));
}


OFTEST(dcmsr_compareCodedEntry)
{
    DSRCodedEntryValue codedEntry("121206", "DCM", "Distance");
    OFCHECK(codedEntry == DSRCodedEntryValue("121206", "DCM", "Wrong meaning"));
    OFCHECK(!(codedEntry == DSRCodedEntryValue("" /*empty*/, "DCM", "Distance")));
    OFCHECK(codedEntry != DSRCodedEntryValue("" /*empty*/, "DCM", "Distance"));
    /* compare with basic coded entry (with and without default coding scheme version) */
    const DSRBasicCodedEntry basicCode1("121206", "DCM", "Distance");
    const DSRBasicCodedEntry basicCode2("121206", "DCM", "01", "Distance");
    OFCHECK(codedEntry.isEqual(basicCode1));
    OFCHECK(codedEntry.isEqual(basicCode1, "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.isNotEqual(basicCode2));
    OFCHECK(codedEntry.isNotEqual(basicCode2, "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.setCode("121206", "DCM", "01", "Distance").good());
    OFCHECK(codedEntry.isNotEqual(basicCode1));
    OFCHECK(codedEntry.isEqual(basicCode1, "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.isNotEqual(basicCode1, "02" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.isEqual(basicCode2));
    OFCHECK(codedEntry.isEqual(basicCode2, "02" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.isNotEqual(DSRBasicCodedEntry("121206", "99TEST", "Distance"), "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry.isNotEqual(DSRBasicCodedEntry("121207", "DCM", "Height"), "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(codedEntry == basicCode2);
    OFCHECK(codedEntry != basicCode1);
}


OFTEST(dcmsr_hasCodingScheme)
{
    DSRCodedEntryValue codedEntry("121206", "DCM", "Distance");
    OFCHECK(codedEntry.hasCodingScheme("DCM"));
    OFCHECK(codedEntry.hasCodingScheme("DCM", "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(!codedEntry.hasCodingScheme("SCT"));
    OFCHECK(!codedEntry.hasCodingScheme("" /*empty*/));
    /* the same with coding scheme version */
    OFCHECK(codedEntry.setCode("121206", "DCM", "01", "Distance").good());
    OFCHECK(!codedEntry.hasCodingScheme("DCM"));
    OFCHECK(codedEntry.hasCodingScheme("DCM", "01" /*defaultCodingSchemeVersion*/));
    OFCHECK(!codedEntry.hasCodingScheme("DCM", "02" /*defaultCodingSchemeVersion*/));
    OFCHECK(!codedEntry.hasCodingScheme("SCT", "01" /*defaultCodingSchemeVersion*/));
}


OFTEST(dcmsr_getDefaultCodingSchemeVersion)
{
    OFString codingSchemeVersion;
    OFCHECK_EQUAL(DSRTypes::getDefaultCodingSchemeVersion("DCM", codingSchemeVersion), "01");
    OFCHECK(DSRTypes::getDefaultCodingSchemeVersion("SCT", codingSchemeVersion).empty());
    OFCHECK(DSRTypes::getDefaultCodingSchemeVersion("" /*empty*/, codingSchemeVersion).empty());
}


OFTEST(dcmsr_useBasicCodedEntry)
{
    /* first, define some code constants */
    const DSRBasicCodedEntry code1("121206", "DCM", "Distance");
    const DSRBasicCodedEntry code2("621566751000087104", "SCT", "Invasive diagnostic procedure", DSRTypes::CVT_auto);
    const DSRBasicCodedEntry code3("urn:lex:us:federal:codified.regulation:2013-04-25;45CFR164", "" /* empty */, "HIPAA Privacy Rule", DSRTypes::CVT_auto);
    /* then, use them as a coded entry value */
    DSRCodedEntryValue codedEntry(code1);
    OFCHECK(codedEntry.isValid());
    OFCHECK(!codedEntry.usesEnhancedEncodingMode());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Short);
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "121206");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "DCM");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeVersion(), "" /*empty*/);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Distance");
    /* use setCode() method */
    OFCHECK(codedEntry.setCode(code2, OFTrue /*check*/).good());
    OFCHECK(codedEntry.isValid());
    OFCHECK(!codedEntry.usesEnhancedEncodingMode());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_Long);
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "621566751000087104");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "SCT");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeVersion(), "" /*empty*/);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "Invasive diagnostic procedure");
    /* use assignment operator (implicitly convert DSRBasicCodedEntry to DSRCodedEntryValue) */
    codedEntry = code3;
    OFCHECK(codedEntry.isValid());
    OFCHECK(!codedEntry.usesEnhancedEncodingMode());
    OFCHECK_EQUAL(codedEntry.getCodeValueType(), DSRTypes::CVT_URN);
    OFCHECK_EQUAL(codedEntry.getCodeValue(), "urn:lex:us:federal:codified.regulation:2013-04-25;45CFR164");
    OFCHECK_EQUAL(codedEntry.getCodingSchemeDesignator(), "" /*empty*/);
    OFCHECK_EQUAL(codedEntry.getCodingSchemeVersion(), "" /*empty*/);
    OFCHECK_EQUAL(codedEntry.getCodeMeaning(), "HIPAA Privacy Rule");
}
