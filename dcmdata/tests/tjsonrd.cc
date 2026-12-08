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
 *  Author:  Michael Onken
 *
 *  Purpose: test program for class DcmJSONReader
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/offile.h"
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/oftempf.h"
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcerror.h"
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmdata/dcjsonrd.h"
#include "dcmtk/dcmdata/dcsequen.h"
#include "dcmtk/dcmdata/dctest.h"     /* for DCMDATA_REQUIRE_DICTIONARY() */


/** Convert a JSON document with DcmJSONReader. Since the reader only reads
 *  from a file (or stdin), the document is written to a temporary file first.
 *  @param json JSON document, does not have to be valid
 *  @param stopOnError "stop on error" policy to be used by the reader
 *  @param fileformat receives the result of the conversion
 *  @param arrayHandling array handling policy to be used by the reader
 *  @return status returned by the reader, or the error that occurred
 *    while creating the temporary file
 */
static OFCondition convertJSON(
    const char *json,
    const OFBool stopOnError,
    DcmFileFormat& fileformat,
    const signed long arrayHandling = -1)
{
    // create an empty temporary file
    OFString tmpFile;
    OFCondition result = OFTempFile::createFile(tmpFile, NULL /* fd_out */, O_RDWR,
        "" /* dir */, "tjsonrd_" /* prefix */, ".json" /* postfix */);
    if (result.bad())
    {
        OFCHECK_FAIL("cannot create temporary file: " << result.text());
        return result;
    }

    // write the document to this file
    OFFile file;
    OFBool written = file.fopen(tmpFile.c_str(), "wb");
    if (written)
    {
        written = (file.fputs(json) != EOF);
        if (file.fclose() != 0) written = OFFalse;
    }
    if (written)
    {
        // let the reader convert the file
        DcmJSONReader reader;
        reader.setStopOnErrorPolicy(stopOnError);
        reader.setArrayHandlingPolicy(arrayHandling);
        result = reader.readAndConvertJSONFile(fileformat, tmpFile.c_str());
    }
    else
    {
        OFCHECK_FAIL("cannot write temporary file '" << tmpFile << "'");
        result = EC_InvalidStream;
    }
    // clean up
    OFStandard::deleteFile(tmpFile);
    return result;
}


/** Check that a string element of the given dataset has the expected value.
 *  @param dataset dataset to be checked
 *  @param tagKey tag of the element
 *  @param expected expected value of the element
 */
static void checkString(
    DcmItem& dataset,
    const DcmTagKey& tagKey,
    const char *expected)
{
    OFString value;
    if (dataset.findAndGetOFStringArray(tagKey, value).good())
        OFCHECK_EQUAL(value, expected);
    else
        OFCHECK_FAIL("element " << tagKey << " is missing");
}


/* Feeds documents to the reader in which a JSON object or array announces
 * more members than there are tokens left in the token array, either because
 * colons are missing (which the JSON tokenizer accepts) or because the
 * tokenizer has given up on the document. If errors were ignored, the reader
 * used to continue behind the end of the token array in that case. Such a
 * read is only detected reliably when the test is run with a memory checker
 * like ASan or valgrind. Apart from that, the test checks for each document
 * and each array handling policy that the reader reports an error if it
 * stops on errors, and that it terminates normally if it ignores them.
 */
OFTEST(dcmdata_jsonReader_tokenBounds)
{
    const char *documents[] =
    {
        // documents that the tokenizer rejects (unclosed or mismatched brackets)
        "{\"\"{\"vr\"2",
        "[{\"\"{\"vr\"2",
        "{\"00100010\":{\"vr\":\"PN\"]},\"00100020\":{\"vr\":\"LO\"},\"00100030\":{\"vr\":\"DA\"}}",
        // documents that the tokenizer accepts: members without colon
        "{\"00100010\" {\"vr\" \"PN\"}}",
        "{\"00100010\" {\"vr\" \"PN\"} \"00100020\"}",
        "{\"00100020\":{\"Value\"}}",
        "{\"00100020\":{\"InlineBinary\"}}",
        "{\"00100010\"}",
        "{\"00100010\" \"00100020\" \"00100030\"}",
        // person names that announce more component groups than there are tokens
        "{\"00100010\":{\"vr\":\"PN\",\"Value\":[{\"Alphabetic\" \"Alphabetic\" \"Alphabetic\"} \"x\"]}}",
        "{\"00100010\":{\"vr\":\"PN\",\"Value\":[{\"Alphabetic\" \"A\" \"Phonetic\"}]}}",
        // sequence item that announces more elements than there are tokens
        "{\"00081140\":{\"vr\":\"SQ\",\"Value\":[{\"00081150\" \"00081155\"} 1]}}",
        // arrays of datasets
        "[{\"00100010\" {\"vr\" \"PN\"}}]",
        "[{\"00100010\" \"00100020\"} {\"00100010\" {\"vr\" \"PN\"}}]"
    };
    const size_t numDocuments = sizeof(documents) / sizeof(documents[0]);

    // array handling policies: reject arrays with multiple datasets (-1),
    // store them as a sequence (0), select dataset 1, 2 or 3
    for (signed long arrayHandling = -1; arrayHandling <= 3; ++arrayHandling)
    {
        for (size_t i = 0; i < numDocuments; ++i)
        {
            // none of the documents is valid, so this must fail
            DcmFileFormat stopFile;
            if (convertJSON(documents[i], OFTrue /* stopOnError */, stopFile, arrayHandling).good())
                OFCHECK_FAIL("conversion should have failed: " << documents[i]);

            // the reader has to get through the document without stopping
            DcmFileFormat ignoreFile;
            if (convertJSON(documents[i], OFFalse /* stopOnError */, ignoreFile, arrayHandling).bad())
                OFCHECK_FAIL("conversion should have succeeded: " << documents[i]);
        }
    }
}


/* Converts documents that end in the middle of a dataset. The JSON tokenizer
 * rejects such a document, but still provides the tokens found. The test
 * checks that the conversion fails if the reader stops on errors, and that
 * the elements present in the document are converted, including the last
 * and incomplete one, if the reader ignores errors.
 */
OFTEST(dcmdata_jsonReader_incompleteDocument)
{
    // document ends after the "vr" attribute of the third element
    const char *endsInElement =
        "{\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID\"]},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"]},"
        "\"00100040\":{\"vr\":\"CS\"";
    DcmFileFormat stopFile;
    OFCHECK(convertJSON(endsInElement, OFTrue /* stopOnError */, stopFile).bad());
    DcmFileFormat ignoreFile;
    OFCHECK(convertJSON(endsInElement, OFFalse /* stopOnError */, ignoreFile).good());
    // two elements with value, the third one is empty
    DcmDataset *dataset = ignoreFile.getDataset();
    OFCHECK_EQUAL(dataset->card(), 3u);
    checkString(*dataset, DCM_PatientID, "ID");
    checkString(*dataset, DCM_PatientBirthDate, "20200101");
    checkString(*dataset, DCM_PatientSex, "");

    // document ends within the value array of the second element
    const char *endsInValue =
        "{\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID\"]},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"";
    DcmFileFormat stopFile2;
    OFCHECK(convertJSON(endsInValue, OFTrue /* stopOnError */, stopFile2).bad());
    DcmFileFormat ignoreFile2;
    OFCHECK(convertJSON(endsInValue, OFFalse /* stopOnError */, ignoreFile2).good());
    // both elements with value
    dataset = ignoreFile2.getDataset();
    OFCHECK_EQUAL(dataset->card(), 2u);
    checkString(*dataset, DCM_PatientID, "ID");
    checkString(*dataset, DCM_PatientBirthDate, "20200101");
}


/* Converts a JSON array with three datasets, using the different array
 * handling policies. In order to select a single dataset, the reader has to
 * skip all tokens of the preceding datasets, including the nested ones. The
 * test checks that each of the three datasets can be selected, that the
 * selection of a fourth one fails, that all datasets can be stored as the
 * items of a sequence, and that the array is rejected by default.
 */
OFTEST(dcmdata_jsonReader_selectDataset)
{
    // the first two datasets contain nested tokens (sequence, person name)
    const char *document =
        "[{\"00081140\":{\"vr\":\"SQ\",\"Value\":[{\"00081150\":{\"vr\":\"UI\",\"Value\":[\"1.2.3\"]}},{}]},"
        "\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID1\"]}},"
        "{\"00100010\":{\"vr\":\"PN\",\"Value\":[{\"Alphabetic\":\"Doe^John\"}]},"
        "\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID2\"]}},"
        "{\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID3\"]}}]";
    const char *patientID[] = { "ID1", "ID2", "ID3" };

    // select dataset 1, 2 and 3
    for (signed long i = 1; i <= 3; ++i)
    {
        DcmFileFormat fileformat;
        OFCHECK(convertJSON(document, OFTrue /* stopOnError */, fileformat, i).good());
        checkString(*fileformat.getDataset(), DCM_PatientID, patientID[i - 1]);
    }

    // there is no dataset 4
    DcmFileFormat noFile;
    OFCHECK(convertJSON(document, OFTrue /* stopOnError */, noFile, 4).bad());

    // store all datasets in a private sequence
    DcmFileFormat sequenceFile;
    OFCHECK(convertJSON(document, OFTrue /* stopOnError */, sequenceFile, 0).good());
    DcmSequenceOfItems *sequence = NULL;
    OFCHECK(sequenceFile.getDataset()->findAndGetSequence(DcmTagKey(0x0009, 0x1000), sequence).good());
    if (sequence != NULL)
    {
        OFCHECK_EQUAL(sequence->card(), 3u);
        for (unsigned long i = 0; i < sequence->card(); ++i)
            checkString(*sequence->getItem(i), DCM_PatientID, patientID[i]);
    }

    // reject arrays with more than one dataset
    DcmFileFormat rejectFile;
    OFCHECK(convertJSON(document, OFTrue /* stopOnError */, rejectFile, -1).bad());
}


/* Converts documents in which the value of a JSON attribute is an empty
 * string. The reader accepts an empty "vr" (the VR is then taken from the
 * data dictionary) and an empty "InlineBinary" (the element remains empty).
 * It used to take the empty string for the name of the next attribute or
 * for the tag of the next element, though, so the conversion failed or, if
 * errors were ignored, elements were lost. The test checks that all three
 * elements of each document are converted, with both error policies.
 */
OFTEST(dcmdata_jsonReader_emptyString)
{
    // Check that the data dictionary is loaded (required by this test)
    DCMDATA_REQUIRE_DICTIONARY();

    const char *documents[] =
    {
        // empty "InlineBinary" as the last attribute of an element
        "{\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID\"]},"
        "\"00420011\":{\"vr\":\"OB\",\"InlineBinary\":\"\"},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"]}}",
        // empty "InlineBinary" followed by another attribute
        "{\"00100020\":{\"vr\":\"LO\",\"Value\":[\"ID\"]},"
        "\"00420011\":{\"InlineBinary\":\"\",\"vr\":\"OB\"},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"]}}",
        // empty "vr" followed by the value
        "{\"00100020\":{\"vr\":\"\",\"Value\":[\"ID\"]},"
        "\"00420011\":{\"vr\":\"OB\"},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"]}}",
        // empty "vr" as the last attribute of an element
        "{\"00100020\":{\"Value\":[\"ID\"],\"vr\":\"\"},"
        "\"00420011\":{\"vr\":\"OB\"},"
        "\"00100030\":{\"vr\":\"DA\",\"Value\":[\"20200101\"]}}"
    };
    const size_t numDocuments = sizeof(documents) / sizeof(documents[0]);

    for (size_t i = 0; i < numDocuments; ++i)
    {
        // the result must not depend on the "stop on error" policy
        for (int stopOnError = 0; stopOnError < 2; ++stopOnError)
        {
            DcmFileFormat fileformat;
            const OFCondition result = convertJSON(documents[i], (stopOnError != 0), fileformat);
            if (result.bad())
                OFCHECK_FAIL("conversion failed (" << result.text() << "): " << documents[i]);
            // two elements with value, EncapsulatedDocument is empty
            DcmDataset *dataset = fileformat.getDataset();
            OFCHECK_EQUAL(dataset->card(), 3u);
            checkString(*dataset, DCM_PatientID, "ID");
            checkString(*dataset, DCM_PatientBirthDate, "20200101");
            OFCHECK(dataset->tagExists(DCM_EncapsulatedDocument));
            OFCHECK(!dataset->tagExistsWithValue(DCM_EncapsulatedDocument));
        }
    }
}


/* Tests DcmJSONReader::urlDecode() with incomplete and invalid URL codes,
 * which must be rejected, and with valid ones. The method used to access
 * characters behind the end of the string if a URL code was incomplete, and
 * it decoded a '%' that was the result of decoding "%25" a second time.
 */
OFTEST(dcmdata_jsonReader_urlDecode)
{
    const DcmJSONReader reader;

    // '%' not followed by two hex digits: must be rejected
    const char *invalid[] = { "%", "%4", "abc%", "abc%4", "%zz", "%4z", "a%%41", "%41%" };
    for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i)
    {
        OFString uri(invalid[i]);
        if (reader.urlDecode(uri) != EC_UnsupportedURIType)
            OFCHECK_FAIL("URL decoding should have failed: " << invalid[i]);
    }

    // pairs of encoded and decoded string: each code is decoded exactly once
    const char *valid[][2] =
    {
        { "", "" },
        { "abc", "abc" },
        { "hello%20world", "hello world" },
        { "%41%42%43", "ABC" },
        { "%4a%4B", "JK" },
        { "100%25", "100%" },
        { "%25%25", "%%" },
        { "%2520", "%20" },
        { "%252520", "%2520" }
    };
    for (size_t i = 0; i < sizeof(valid) / sizeof(valid[0]); ++i)
    {
        OFString uri(valid[i][0]);
        if (reader.urlDecode(uri).good())
            OFCHECK_EQUAL(uri, valid[i][1]);
        else
            OFCHECK_FAIL("URL decoding failed: " << valid[i][0]);
    }
}


/* Tests the methods of DcmJSONReader that classify a BulkDataURI and convert
 * a file URI to a file path. isHttpURI() and fileURItoPath() used to access
 * characters behind the end of URIs that are shorter than the prefix checked
 * or that have no path, so the test contains such URIs in particular.
 */
OFTEST(dcmdata_jsonReader_fileURI)
{
    const DcmJSONReader reader;

    // classification of URIs, including URIs shorter than "http://"
    OFCHECK(reader.isHttpURI("http://"));
    OFCHECK(reader.isHttpURI("http://host/path"));
    OFCHECK(reader.isHttpURI("https://host/path"));
    OFCHECK(!reader.isHttpURI(""));
    OFCHECK(!reader.isHttpURI("abc"));
    OFCHECK(!reader.isHttpURI("http:/"));
    OFCHECK(!reader.isHttpURI("https:/"));
    OFCHECK(!reader.isHttpURI("file:/path"));
    OFCHECK(reader.isFileURI("file:/path"));
    OFCHECK(!reader.isFileURI(""));
    OFCHECK(!reader.isFileURI("file"));

    OFString path;
    size_t offset = 0;
    size_t length = 0;

    // URIs without path, with incomplete URL code or for another host:
    // must be rejected
    OFCHECK(reader.fileURItoPath("file:/", path, offset, length) == EC_UnsupportedURIType);
    OFCHECK(reader.fileURItoPath("file:/?offset=1", path, offset, length) == EC_UnsupportedURIType);
    OFCHECK(reader.fileURItoPath("file://?offset=1", path, offset, length) == EC_UnsupportedURIType);
    OFCHECK(reader.fileURItoPath("file:///tmp/x%", path, offset, length) == EC_UnsupportedURIType);
    OFCHECK(reader.fileURItoPath("file:///tmp/x?offset=%3", path, offset, length) == EC_UnsupportedURIType);
    OFCHECK(reader.fileURItoPath("file://example.com/tmp/x", path, offset, length) == EC_UnsupportedURIType);

    // valid URIs: check path (which uses the path separator of the
    // operating system), offset and length
    OFString expected;
    expected += PATH_SEPARATOR;
    expected += "tmp";
    expected += PATH_SEPARATOR;

    OFCHECK(reader.fileURItoPath("file:///tmp/a%20b?offset=1&length=2", path, offset, length).good());
    OFCHECK_EQUAL(path, expected + "a b");
    OFCHECK_EQUAL(offset, 1u);
    OFCHECK_EQUAL(length, 2u);

    OFCHECK(reader.fileURItoPath("file:/tmp/100%25", path, offset, length).good());
    OFCHECK_EQUAL(path, expected + "100%");
    OFCHECK_EQUAL(offset, 0u);
    OFCHECK_EQUAL(length, 0u);

    OFCHECK(reader.fileURItoPath("file://localhost/tmp/a%2520b", path, offset, length).good());
    OFCHECK_EQUAL(path, expected + "a%20b");
}
