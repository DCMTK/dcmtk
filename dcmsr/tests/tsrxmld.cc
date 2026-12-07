/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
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
 *    test program for class DSRXMLDocument
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/ofstd/oftest.h"

#ifdef WITH_LIBXML

#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/oftempf.h"

#include "dcmtk/dcmsr/dsrxmld.h"


/* sample XML document with sibling nodes of the same name (and other nodes in between) */
static const char *SampleXMLDocument =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<report xmlns=\"" DCMSR_XML_NAMESPACE_URI "\">\n"
    "  <document>\n"
    "    <content>\n"
    "      <container>\n"
    "        <text>first</text>\n"
    "        <!-- comment -->\n"
    "        <text>second</text>\n"
    "        <code>third</code>\n"
    "        <container>\n"
    "          <text>fourth</text>\n"
    "        </container>\n"
    "        <container>\n"
    "          <text>fifth</text>\n"
    "          <text>sixth</text>\n"
    "        </container>\n"
    "      </container>\n"
    "    </content>\n"
    "  </document>\n"
    "</report>\n";


// helper class providing access to protected methods of the class DSRXMLDocument
class SRTestXMLDocument
  : public DSRXMLDocument
{

  public:

    using DSRXMLDocument::getFullNodePath;
};

#endif /* WITH_LIBXML */


OFTEST(dcmsr_getFullNodePath)
{
#ifdef WITH_LIBXML
    /* write sample XML document to a temporary file */
    OFString tmpFile;
    if (OFTempFile::createFile(tmpFile, NULL /*fd_out*/, O_RDWR, "" /*dir*/, "tsrxmld_" /*prefix*/, ".xml" /*postfix*/).good())
    {
        STD_NAMESPACE ofstream stream(tmpFile.c_str());
        stream << SampleXMLDocument;
        OFCHECK(stream.good());
        stream.close();
        /* read XML document from file */
        SRTestXMLDocument doc;
        OFCHECK(doc.read(tmpFile).good());
        OFStandard::deleteFile(tmpFile);
        /* check path to root node */
        OFString path;
        DSRXMLCursor cursor = doc.getRootNode();
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path, OFTrue /*omitCurrent*/), ".");
        /* check path to nodes without siblings of the same name */
        cursor = doc.getNamedChildNode(doc.getNamedChildNode(cursor, "document"), "content");
        const DSRXMLCursor container = doc.getNamedChildNode(cursor, "container");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(container, path), "/report/document/content/container");
        /* check path to nodes with siblings of the same name (ignoring the comment) */
        cursor = doc.getNamedChildNode(container, "text");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/text[1]");
        cursor = doc.getNamedNode(cursor.getNext(), "text");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/text[2]");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path, OFTrue /*omitCurrent*/), "/report/document/content/container");
        cursor = doc.getNamedNode(cursor.getNext(), "code");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/code");
        /* check path to nested nodes */
        cursor = doc.getNamedNode(cursor.getNext(), "container");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/container[1]");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(doc.getNamedChildNode(cursor, "text"), path), "/report/document/content/container/container[1]/text");
        cursor = doc.getNamedNode(cursor.getNext(), "container");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/container[2]");
        cursor = doc.getNamedNode(doc.getNamedChildNode(cursor, "text").getNext(), "text");
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(cursor, path), "/report/document/content/container/container[2]/text[2]");
        /* check invalid cursor */
        OFCHECK_EQUAL(SRTestXMLDocument::getFullNodePath(DSRXMLCursor(), path), "<invalid>");
    } else
        OFCHECK_FAIL("cannot create temporary file");
#else
    OFTEST_LOG_SKIPPED("libxml");
#endif /* WITH_LIBXML */
}
