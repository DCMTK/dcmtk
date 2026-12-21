/*
 *
 *  Copyright (C) 2026, J. Riesmeier, Oldenburg, Germany
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  Source file for command line tool dsrmkkos, which creates a DICOM
 *  Key Object Selection Document from a list of DICOM files
 *
 *  Author: Joerg Riesmeier
 *
 */


#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/cmr/iodkos.h"   /* for class DSRKeyObjectSelectionDocumentIOD */
#include "dcmtk/dcmsr/cmr/cid7010.h"  /* for document titles */
#include "dcmtk/dcmsr/cmr/cid7011.h"  /* for document title modifiers */
#include "dcmtk/dcmsr/cmr/cid7012.h"
#include "dcmtk/dcmsr/cmr/tid2010.h"  /* for content of the document */
#include "dcmtk/dcmsr/codes/dcm.h"    /* for DICOM codes */

#include "dcmtk/dcmdata/cmdlnarg.h"   /* for prepareCmdLineArgs */
#include "dcmtk/dcmdata/dcdeftag.h"   /* for tag constants */
#include "dcmtk/dcmdata/dcdict.h"     /* for global data dictionary */
#include "dcmtk/dcmdata/dcfilefo.h"   /* for DcmFileFormat */
#include "dcmtk/dcmdata/dcmetinf.h"   /* for DcmMetaInfo */
#include "dcmtk/dcmdata/dcspchrs.h"   /* for DcmSpecificCharacterSet */
#include "dcmtk/dcmdata/dctagnam.h"   /* for DcmTagWithName */
#include "dcmtk/dcmdata/dcuid.h"      /* for dcmtk version name and dcmIsaStorageSOPClassUID */

#include "dcmtk/ofstd/ofchrenc.h"     /* for OFCharacterEncoding */
#include "dcmtk/ofstd/ofstd.h"        /* for OFStandard functions */
#include "dcmtk/ofstd/ofstream.h"
#include "dcmtk/ofstd/ofvector.h"
#include "dcmtk/ofstd/ofconapp.h"

#ifdef WITH_ZLIB
#include <zlib.h>                     /* for zlibVersion() */
#endif

#if defined(HAVE_WINDOWS_H) || defined(HAVE_FNMATCH_H)
#define PATTERN_MATCHING_AVAILABLE
#endif

#define OFFIS_CONSOLE_APPLICATION "dsrmkkos"

static OFLogger dsrmkkosLogger = OFLog::getLogger("dcmtk.apps." OFFIS_CONSOLE_APPLICATION);

static char rcsid[] = "$dcmtk: " OFFIS_CONSOLE_APPLICATION " v"
  OFFIS_DCMTK_VERSION " " OFFIS_DCMTK_RELEASEDATE " $";

/* exit codes for this command line tool */
/* (common codes are defined in "ofexit.h" included from "ofconapp.h") */

// input file errors
#define EXITCODE_INCONSISTENT_INPUT_FILES 34

// processing errors
#define EXITCODE_CANNOT_CREATE_DOCUMENT   80


// ********************************************


// use the filenames in the log messages of the consistency checks, since the default names
// (i.e. "document" and the SOP Instance UID) are not very helpful for the user of this tool
class InputFileChecker
  : public DSRSingleStudyConsistencyChecker
{
  public:

    // only store references to the filenames, since they change while processing the files
    InputFileChecker(const OFFilename &sourceFile,
                     const OFFilename &currentFile)
      : SourceFile(sourceFile),
        CurrentFile(currentFile)
    {
    }

  protected:

    // the document contains the patient and study information from this file
    virtual OFString getDocumentName() const
    {
        return getQuotedName(SourceFile);
    }

    // the given dataset always belongs to the current file
    virtual OFString getDatasetName(DcmItem & /*dataset*/) const
    {
        return getQuotedName(CurrentFile);
    }

  private:

    // quotation marks are needed, since the filename might contain spaces
    static OFString getQuotedName(const OFFilename &filename)
    {
        return "\"" + OFString(OFSTRING_GUARD(filename.getCharPointer())) + "\"";
    }

    // file from which the patient and study information is taken
    const OFFilename &SourceFile;
    // file that is currently processed
    const OFFilename &CurrentFile;
};


// ********************************************


// list the keywords and codes of all entries of the given context group (template parameter)
template<typename T>
static void listContextGroup(STD_NAMESPACE ostream &out,
                             const OFString &title)
{
    const int count = OFstatic_cast(int, T::last) + 1;
    /* determine width of the first column */
    size_t width = 0;
    for (int i = 0; i < count; ++i)
    {
        const size_t length = strlen(T::getKeyword(OFstatic_cast(typename T::EnumType, i)));
        if (length > width)
            width = length;
    }
    out << title << " (CID " << T().getIdentifier() << "):" << OFendl << OFendl;
    out << "  Keyword" << OFString(width - 7, ' ') << "  Code" << OFendl;
    out << "  -------" << OFString(width - 7, ' ') << "  ----" << OFendl;
    for (int i = 0; i < count; ++i)
    {
        const typename T::EnumType type = OFstatic_cast(typename T::EnumType, i);
        const OFString keyword(T::getKeyword(type));
        out << "  " << keyword << OFString(width - keyword.length(), ' ') << "  " << T::getCodedEntry(type) << OFendl;
    }
}


// check whether the given command line value is a (complete) code, since keywords and
// code values never contain any parentheses (the format of the code is checked later)
static OFBool isCode(const OFString &value)
{
    return (value.find_first_of("()") != OFString_npos);
}


// check whether any of the given values contains non-ASCII characters
static OFBool containsNonASCIICharacters(const OFList<OFString> &values,
                                         const OFString &charset)
{
    OFBool result = OFFalse;
    OFListConstIterator(OFString) iter = values.begin();
    while (!result && (iter != values.end()))
    {
        result = DcmSpecificCharacterSet::containsNonASCIICharacters(*iter, charset);
        ++iter;
    }
    return result;
}


// get coded entry for the given keyword, code value or code, report a warning if the code is not
// part of the context group (template parameter) or if its code meaning is different
template<typename T>
static OFCondition getCodedEntry(const OFString &value,
                                 DSRCodedEntryValue &codedEntry)
{
    OFCondition result = EC_Normal;
    if (isCode(value))
    {
        result = codedEntry.setCodeFromString(value);
        if (result.good())
        {
            const T contextGroup;
            DSRCodedEntryValue standardEntry(codedEntry);
            if (contextGroup.lookupCodedEntry(standardEntry).bad())
            {
                OFLOG_WARN(dsrmkkosLogger, "code " << codedEntry << " not contained in CID " << contextGroup.getIdentifier()
                    << " (" << contextGroup.getName() << "), using it anyway");
            }
            else if (standardEntry.getCodeMeaning() != codedEntry.getCodeMeaning())
            {
                OFLOG_WARN(dsrmkkosLogger, "code meaning of " << codedEntry << " differs from " << standardEntry
                    << " in CID " << contextGroup.getIdentifier() << ", using it anyway");
            }
        }
    } else {
        typename T::EnumType type;
        result = T::findKeyword(value, type);
        /* if this is not a keyword, search for an entry with this code value */
        for (int i = 0; (i <= T::last) && result.bad(); ++i)
        {
            type = OFstatic_cast(typename T::EnumType, i);
            if (T::getCodedEntry(type).getCodeValue() == value)
                result = EC_Normal;
        }
        if (result.good())
            codedEntry = T::getCodedEntry(type);
    }
    return result;
}


// check whether the attributes that identify the patient and study have the correct VR,
// since their value could not be used otherwise (if not, the reason is returned)
static OFBool checkIdentifiers(DcmDataset &dataset,
                               OFString &reason)
{
    static const OFVector<DcmTagKey> tagKeys = { DCM_PatientID, DCM_IssuerOfPatientID, DCM_StudyInstanceUID };
    reason.clear();
    for (size_t i = 0; (i < tagKeys.size()) && reason.empty(); ++i)
    {
        DcmElement *element = NULL;
        if (dataset.findAndGetElement(tagKeys[i], element).good())
        {
            /* this can only be checked with a data dictionary */
            if (!element->getTag().hasDictionaryVR() && dcmDataDict.isDictionaryLoaded())
                reason = DcmTagWithName(tagKeys[i]).toString() + " has unexpected VR " + element->getTag().getVRName();
        }
    }
    return reason.empty();
}


// load the given DICOM file and check whether it contains an object that can be referenced
// (if not, the reason is returned)
static OFBool loadInputFile(const OFFilename &filename,
                            const E_FileReadMode readMode,
                            const E_TransferSyntax xfer,
                            DcmFileFormat &fileformat,
                            OFString &reason)
{
    reason.clear();
    const OFCondition status = fileformat.loadFile(filename, xfer, EGL_noChange, DCM_MaxReadLength, readMode);
    if (status.good())
    {
        DcmDataset &dataset = *fileformat.getDataset();
        if (!dataset.tagExistsWithValue(DCM_SOPClassUID))
            reason = "value of SOP Class UID missing";
        else if (!dataset.tagExistsWithValue(DCM_SOPInstanceUID))
            reason = "value of SOP Instance UID missing";
        else if (!dataset.tagExistsWithValue(DCM_StudyInstanceUID))
            reason = "value of Study Instance UID missing";
        else if (!dataset.tagExistsWithValue(DCM_SeriesInstanceUID))
            reason = "value of Series Instance UID missing";
        else {
            OFString sopClassUID;
            dataset.findAndGetOFString(DCM_SOPClassUID, sopClassUID);
            if (!dcmIsaStorageSOPClassUID(sopClassUID.c_str()))
                reason = "unknown or unsupported SOP Class";
            else
                checkIdentifiers(dataset, reason);
        }
    } else
        reason = status.text();
    return reason.empty();
}


// check whether the given output file can be written, i.e. whether it does not exist or may be
// overwritten and whether the required permissions are available (if not, an error is reported)
static OFBool checkOutputFile(const OFFilename &filename,
                              const OFBool overwriteFile)
{
    OFBool result = OFFalse;
    /* no checks needed for standard output */
    if (filename.isStandardStream())
        result = OFTrue;
    else if (filename.isEmpty())
        OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": invalid output filename: <empty string>");
    else if (OFStandard::dirExists(filename))
        OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": output file is a directory: " << filename);
    else if (OFStandard::fileExists(filename))
    {
        if (!overwriteFile)
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": output file already exists (use --overwrite-file to replace it): " << filename);
        else if (!OFStandard::isWriteable(filename))
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": output file is not writable: " << filename);
        else
            result = OFTrue;
    } else {
        /* determine directory name (which is empty for the root and the current directory) */
        OFFilename dirName;
        OFStandard::getDirNameFromPath(dirName, filename, OFFalse /*assumeDirName*/);
        if (dirName.isEmpty())
        {
            const char firstChar = filename.getCharPointer()[0];
            dirName = ((firstChar == PATH_SEPARATOR) || (firstChar == '/')) ? "/" : ".";
        }
        if (!OFStandard::isWriteable(dirName))
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": output directory does not exist or is not writable: " << dirName);
        else
            result = OFTrue;
    }
    return result;
}


// determine the names of the input files from the given number of command line parameters
// (directories are either searched for input files or ignored)
static void determineInputFiles(OFCommandLine &cmd,
                                const int paramCount,
                                const OFBool scanDir,
                                const OFFilename &scanPattern,
                                const OFBool recurse,
                                OFList<OFFilename> &inputFiles)
{
    OFFilename paramValue;
    if (scanDir)
        OFLOG_INFO(dsrmkkosLogger, "determining input files ...");
    for (int i = 1; i <= paramCount; ++i)
    {
        cmd.getParam(i, paramValue);
        /* search directory recursively (if required) */
        if (OFStandard::dirExists(paramValue))
        {
            if (scanDir)
                OFStandard::searchDirectoryRecursively(paramValue, inputFiles, scanPattern, "" /*dirPrefix*/, recurse);
            else
                OFLOG_WARN(dsrmkkosLogger, "ignoring directory because option --scan-directories is not set: " << paramValue);
        } else
            inputFiles.push_back(paramValue);
    }
}


// create a new document with the given title and modifiers (if any)
static OFCondition createDocument(DSRKeyObjectSelectionDocumentIOD &document,
                                  const DSRCodedEntryValue &title,
                                  const DSRCodedEntryValue &titleModifier,
                                  const OFList<DSRCodedEntryValue> &furtherModifiers)
{
    OFCondition result = document.createNewDocument(title);
    if (result.good() && !titleModifier.isEmpty())
    {
        /* the context group depends on the document title (TID 2010 - Row 3 and 4) */
        if (title == CODE_DCM_BestInSet)
            result = document.getTemplateContent().setDocumentTitleModifier(CID7012_BestInSet(titleModifier));
        else
            result = document.getTemplateContent().setDocumentTitleModifier(CID7011_RejectedForQualityReason(titleModifier));
    }
    OFListConstIterator(DSRCodedEntryValue) iter = furtherModifiers.begin();
    while (result.good() && (iter != furtherModifiers.end()))
    {
        result = document.getTemplateContent().addDocumentTitleModifier(*iter);
        ++iter;
    }
    return result;
}


// set the given character set in the dataset if the declared one is missing or invalid
static void setDefaultCharacterSet(const OFFilename &filename,
                                   DcmDataset &dataset,
                                   const OFString &defaultCharset)
{
    OFString charset;
    dataset.findAndGetOFStringArray(DCM_SpecificCharacterSet, charset);
    /* a valid character set is never replaced */
    if (!defaultCharset.empty() && (charset.empty() || !DcmSpecificCharacterSet::isValidCharacterSet(charset)))
    {
        OFLOG_INFO(dsrmkkosLogger, "assuming character set \"" << defaultCharset << "\" for file: " << filename);
        dataset.putAndInsertOFStringArray(DCM_SpecificCharacterSet, defaultCharset);
    }
}


// read the patient and study information from the given dataset, including the character set
// (the resulting character set of the document is also returned)
static OFCondition readPatientStudyData(DSRKeyObjectSelectionDocumentIOD &document,
                                        DcmDataset &dataset,
                                        const OFBool convertToUTF8,
                                        const size_t readFlags,
                                        OFString &charset)
{
    /* otherwise, the character set is taken over from the dataset */
    if (convertToUTF8)
        document.setSpecificCharacterSetType(DSRTypes::CS_UTF8);
    OFCondition result = document.readStudyData(dataset, readFlags);
    if ((result == SR_EC_MissingCharacterSet) || (result == SR_EC_InvalidCharacterSet))
        OFLOG_DEBUG(dsrmkkosLogger, "use option --charset-assume to manually specify an appropriate character set");
    document.getSpecificCharacterSet(charset, -1 /* all components */);
    return result;
}


// check whether the given status means that a file belongs to a different patient or study
// (or that this cannot be determined)
static OFBool isInconsistentFile(const OFCondition &status)
{
    return (status == SR_EC_DifferentPatient) ||
           (status == SR_EC_CannotCheckPatientIdentity) ||
           (status == SR_EC_DifferentStudy);
}


// check whether the given command line values match the character set of the document,
// which is taken from the given file (if not, an error is reported)
static OFBool checkCharacterSet(const OFList<OFString> &commandLineValues,
                                const OFString &charset,
                                const OFFilename &filename)
{
    OFBool result = OFTrue;
    if (charset == "ISO_IR 192")
    {
        OFListConstIterator(OFString) iter = commandLineValues.begin();
        while (result && (iter != commandLineValues.end()))
        {
            if (!OFCharacterEncoding::isValidUTF8String(*iter))
            {
                OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": command line value not encoded in UTF-8, "
                    << "which is the character set of the document: " << *iter);
                result = OFFalse;
            }
            ++iter;
        }
    }
    else if (containsNonASCIICharacters(commandLineValues, charset))
    {
        if (charset.empty())
        {
            /* the document would not conform to the DICOM standard */
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": command line values contain non-ASCII characters "
                << "but no extended character set is declared (use --charset-assume to specify it) in file: " << filename);
            result = OFFalse;
        } else {
            /* other character sets cannot be checked, so only report a warning */
            OFLOG_WARN(dsrmkkosLogger, "command line values contain characters that might not match the character set of the document: " << charset);
        }
    }
    return result;
}


#define SHORTCOL 4
#define LONGCOL 22


// this macro either expands to main() or wmain()
DCMTK_MAIN_FUNCTION
{
    /* input options */
    E_FileReadMode opt_readMode = ERM_autoDetect;          /* default: detect file format or data set automatically */
    E_TransferSyntax opt_ixfer = EXS_Unknown;              /* default: detect transfer syntax automatically */
    OFBool opt_scanDir = OFFalse;                          /* default: do not scan directories for input files */
    OFBool opt_recurse = OFFalse;                          /* default: do not recurse within directories */
    OFFilename opt_scanPattern;                            /* default: no pattern, i.e. all files */
    OFBool opt_skipInvalidFiles = OFFalse;                 /* default: stop at the first invalid file */
    OFBool opt_skipInconsistentFiles = OFFalse;            /* default: stop at the first inconsistent file */

    /* processing options */
    DSRCodedEntryValue opt_title(CODE_DCM_OfInterest);     /* default: Of Interest */
    DSRCodedEntryValue opt_titleModifier;                  /* default: none, otherwise a code from CID 7011 or 7012 */
    OFList<DSRCodedEntryValue> opt_furtherModifiers;       /* default: none, otherwise codes without a specific context group */
    const char *opt_description = NULL;                    /* default: no key object description */
    OFBool opt_usePatientStudyFile = OFFalse;              /* default: use the first valid input file */
    OFFilename opt_patientStudyFile;                       /* no default, only used if the above option is enabled */
    OFString opt_defaultCharset;                           /* default: none, i.e. require declaration of valid charset */
    OFBool opt_convertToUTF8 = OFFalse;                    /* default: keep character set of the patient and study data */
    size_t opt_readFlags = 0;                              /* default: no flags for reading patient and study data */

    /* output options */
    OFFilename opt_ofname;                                 /* no default, given as last parameter or with --output-file */
    OFBool opt_overwriteFile = OFFalse;                    /* default: report an error if the file already exists */
    OFBool opt_suppressOutput = OFFalse;                   /* default: write the output file */
    E_FileWriteMode opt_writeMode = EWM_fileformat;        /* default: write file format */
    E_TransferSyntax opt_oxfer = EXS_LittleEndianExplicit; /* default: write with explicit VR little endian */

    /* other variables that are determined from the command line */
    int inputParamCount = 0;                               /* number of parameters used as input */
    OFList<OFFilename> inputFiles;                         /* includes files from scanned directories */
    OFList<OFString> commandLineValues;                    /* values to be checked for the character set */

    OFConsoleApplication app(OFFIS_CONSOLE_APPLICATION, "Create DICOM Key Object Selection Document", rcsid);
    OFCommandLine cmd;
    cmd.setOptionColumns(LONGCOL, SHORTCOL);
    cmd.setParamColumn(LONGCOL + SHORTCOL + 4);

    cmd.addParam("dcmfile-in",  "DICOM file or directory to be referenced", OFCmdParam::PM_MultiMandatory);
    cmd.addParam("dsrfile-out", "DICOM SR output filename (\"-\" for stdout),\nnot with --output-file", OFCmdParam::PM_Optional);

    cmd.addGroup("general options:", LONGCOL, SHORTCOL + 2);
      cmd.addOption("--help",                   "-h",      "print this help text and exit", OFCommandLine::AF_Exclusive);
      cmd.addOption("--version",                           "print version information and exit", OFCommandLine::AF_Exclusive);
      OFLog::addOptions(cmd);

    cmd.addGroup("input options:");
      cmd.addSubGroup("input file format:");
        cmd.addOption("--read-file",            "+f",      "read file format or data set (default)");
        cmd.addOption("--read-file-only",       "+fo",     "read file format only");
        cmd.addOption("--read-dataset",         "-f",      "read data set without file meta information");
      cmd.addSubGroup("input transfer syntax:");
        cmd.addOption("--read-xfer-auto",       "-t=",     "use TS recognition (default)");
        cmd.addOption("--read-xfer-detect",     "-td",     "ignore TS specified in the file meta header");
        cmd.addOption("--read-xfer-little",     "-te",     "read with explicit VR little endian TS");
        cmd.addOption("--read-xfer-big",        "-tb",     "read with explicit VR big endian TS");
        cmd.addOption("--read-xfer-implicit",   "-ti",     "read with implicit VR little endian TS");
      cmd.addSubGroup("input files:");
        cmd.addOption("--scan-directories",     "+sd",     "scan directories for input files (dcmfile-in)");
#ifdef PATTERN_MATCHING_AVAILABLE
        cmd.addOption("--scan-pattern",         "+sp",  1, "[p]attern: string (only w/ --scan-directories)",
                                                           "pattern for filename matching (wildcards)");
#endif
        cmd.addOption("--no-recurse",           "-r",      "do not recurse within directories (default)");
        cmd.addOption("--recurse",              "+r",      "recurse within specified directories");
      cmd.addSubGroup("error handling:");
        cmd.addOption("--stop-on-invalid",      "+siv",    "stop at first invalid input file (default)");
        cmd.addOption("--skip-invalid",         "-siv",    "skip invalid input files with a warning");
        cmd.addOption("--stop-on-inconsistent", "+sic",    "stop at first file of a different patient or\nstudy (default)");
        cmd.addOption("--skip-inconsistent",    "-sic",    "skip files of a different patient or study\nwith a warning");
        cmd.addOption("--no-halt",              "-nh",     "do not halt on invalid or inconsistent files,\nsame as --skip-invalid and --skip-inconsistent");

    cmd.addGroup("processing options:");
      cmd.addSubGroup("document title:");
        cmd.addOption("--list-titles",          "-lt",     "list keywords and codes of all document titles\n(CID 7010) and exit", OFCommandLine::AF_Exclusive);
        cmd.addOption("--document-title",       "-dt",  1, "[t]itle: keyword, code value or code",
                                                           "set document title (default: OfInterest)");
      cmd.addSubGroup("document title modifier:");
        cmd.addOption("--list-title-modifiers", "-ltm",    "list keywords and codes of all title modifiers\n(CID 7011 and 7012) and exit", OFCommandLine::AF_Exclusive);
        cmd.addOption("--set-title-modifier",   "-dtm", 1, "[m]odifier: keyword, code value or code",
                                                           "set document title modifier (CID 7011 or 7012,\ndepending on the document title)");
        cmd.addOption("--add-title-modifier",   "-atm", 1, "[m]odifier: code",
                                                           "add further document title modifier");
      cmd.addSubGroup("document content:");
        cmd.addOption("--description",          "-kd",  1, "[t]ext: string",
                                                           "set key object description");
      cmd.addSubGroup("patient and study information:");
        cmd.addOption("--read-study-data",      "-rst", 1, "[f]ilename: string",
                                                           "read patient and study data from DICOM file f\n(default: first valid input file)");
      cmd.addSubGroup("specific character set:");
        cmd.addOption("--charset-require",      "+Cr",     "require declaration of valid charset (default)");
        cmd.addOption("--charset-assume",       "+Ca",  1, "[c]harset: string",
                                                           "assume charset c if declared one is missing\nor invalid");
        cmd.addOption("--charset-ignore",       "+Ci",     "ignore missing or invalid charset, just warn");
        cmd.addOption("--charset-keep",         "+Ck",     "use charset of patient and study data for the\ndocument (default)");
#ifdef DCMTK_ENABLE_CHARSET_CONVERSION
        cmd.addOption("--convert-to-utf8",      "+U8",     "convert patient and study data to UTF-8");
#endif

    cmd.addGroup("output options:");
      cmd.addSubGroup("output file:");
        cmd.addOption("--output-file",          "-of",  1, "[f]ilename: string",
                                                           "write document to file f (\"-\" for stdout),\nall parameters are treated as input files");
        cmd.addOption("--dont-overwrite-file",  "-ow",     "do not overwrite existing file (default)");
        cmd.addOption("--overwrite-file",       "+ow",     "overwrite existing file");
        cmd.addOption("--no-output",            "-o",      "do not write document, only check whether it\ncould be created");
      cmd.addSubGroup("output file format:");
        cmd.addOption("--write-file",           "+F",      "write file format (default)");
        cmd.addOption("--write-dataset",        "-F",      "write data set without file meta information");
      cmd.addSubGroup("output transfer syntax:");
        cmd.addOption("--write-xfer-little",    "+te",     "write with explicit VR little endian TS (def.)");
        cmd.addOption("--write-xfer-big",       "+tb",     "write with explicit VR big endian TS");
        cmd.addOption("--write-xfer-implicit",  "+ti",     "write with implicit VR little endian TS");

    /* evaluate command line */
    prepareCmdLineArgs(argc, argv, OFFIS_CONSOLE_APPLICATION);
    if (app.parseCommandLine(cmd, argc, argv))
    {
        /* check exclusive options first */
        if (cmd.hasExclusiveOption())
        {
            if (cmd.findOption("--version"))
            {
                app.printHeader(OFTrue /*print host identifier*/);
                COUT << OFendl << "External libraries used:";
#if !defined(WITH_ZLIB) && !defined(DCMTK_ENABLE_CHARSET_CONVERSION)
                COUT << " none" << OFendl;
#else
                COUT << OFendl;
#endif
#ifdef WITH_ZLIB
                COUT << "- ZLIB, Version " << zlibVersion() << OFendl;
#endif
#ifdef DCMTK_ENABLE_CHARSET_CONVERSION
                COUT << "- " << OFCharacterEncoding::getLibraryVersionString() << OFendl;
#endif
                return 0;
            }
            if (cmd.findOption("--list-titles"))
            {
                app.printHeader(OFFalse /*print host identifier*/);
                COUT << OFendl;
                listContextGroup<CID7010_KeyObjectSelectionDocumentTitle>(COUT, "Document Titles");
                return 0;
            }
            if (cmd.findOption("--list-title-modifiers"))
            {
                app.printHeader(OFFalse /*print host identifier*/);
                COUT << OFendl;
                listContextGroup<CID7011_RejectedForQualityReason>(COUT,
                    "Modifiers for \"" + OFString(CODE_DCM_RejectedForQualityReasons.CodeMeaning) + "\" and \"" +
                    CODE_DCM_QualityIssue.CodeMeaning + "\"");
                COUT << OFendl;
                listContextGroup<CID7012_BestInSet>(COUT, "Modifiers for \"" + OFString(CODE_DCM_BestInSet.CodeMeaning) + "\"");
                return 0;
            }
        }

        /* general options */
        OFLog::configureFromCommandLine(cmd, app);

        /* input options */
        cmd.beginOptionBlock();
        if (cmd.findOption("--read-file"))
            opt_readMode = ERM_autoDetect;
        if (cmd.findOption("--read-file-only"))
            opt_readMode = ERM_fileOnly;
        if (cmd.findOption("--read-dataset"))
            opt_readMode = ERM_dataset;
        cmd.endOptionBlock();

        cmd.beginOptionBlock();
        if (cmd.findOption("--read-xfer-auto"))
            opt_ixfer = EXS_Unknown;
        if (cmd.findOption("--read-xfer-detect"))
            dcmAutoDetectDatasetXfer.set(OFTrue);
        if (cmd.findOption("--read-xfer-little"))
        {
            app.checkDependence("--read-xfer-little", "--read-dataset", opt_readMode == ERM_dataset);
            opt_ixfer = EXS_LittleEndianExplicit;
        }
        if (cmd.findOption("--read-xfer-big"))
        {
            app.checkDependence("--read-xfer-big", "--read-dataset", opt_readMode == ERM_dataset);
            opt_ixfer = EXS_BigEndianExplicit;
        }
        if (cmd.findOption("--read-xfer-implicit"))
        {
            app.checkDependence("--read-xfer-implicit", "--read-dataset", opt_readMode == ERM_dataset);
            opt_ixfer = EXS_LittleEndianImplicit;
        }
        cmd.endOptionBlock();

        if (cmd.findOption("--scan-directories"))
            opt_scanDir = OFTrue;
#ifdef PATTERN_MATCHING_AVAILABLE
        if (cmd.findOption("--scan-pattern"))
        {
            app.checkDependence("--scan-pattern", "--scan-directories", opt_scanDir);
            app.checkValue(cmd.getValue(opt_scanPattern));
        }
#endif
        cmd.beginOptionBlock();
        if (cmd.findOption("--no-recurse"))
            opt_recurse = OFFalse;
        if (cmd.findOption("--recurse"))
        {
            app.checkDependence("--recurse", "--scan-directories", opt_scanDir);
            opt_recurse = OFTrue;
        }
        cmd.endOptionBlock();

        /* "--no-halt" is a combination of two options and, therefore, part of both blocks */
        cmd.beginOptionBlock();
        if (cmd.findOption("--stop-on-invalid"))
            opt_skipInvalidFiles = OFFalse;
        if (cmd.findOption("--skip-invalid"))
            opt_skipInvalidFiles = OFTrue;
        if (cmd.findOption("--no-halt"))
            opt_skipInvalidFiles = OFTrue;
        cmd.endOptionBlock();

        cmd.beginOptionBlock();
        if (cmd.findOption("--stop-on-inconsistent"))
            opt_skipInconsistentFiles = OFFalse;
        if (cmd.findOption("--skip-inconsistent"))
            opt_skipInconsistentFiles = OFTrue;
        if (cmd.findOption("--no-halt"))
            opt_skipInconsistentFiles = OFTrue;
        cmd.endOptionBlock();

        /* processing options */
        OFString value;
        if (cmd.findOption("--document-title"))
        {
            app.checkValue(cmd.getValue(value));
            if (getCodedEntry<CID7010_KeyObjectSelectionDocumentTitle>(value, opt_title).bad())
                app.printError(("invalid document title: " + value).c_str());
            commandLineValues.push_back(value);
        }
        if (cmd.findOption("--set-title-modifier"))
        {
            app.checkValue(cmd.getValue(value));
            OFCondition status = EC_Normal;
            /* the context group depends on the document title (TID 2010 - Row 3 and 4) */
            if (opt_title == CODE_DCM_BestInSet)
                status = getCodedEntry<CID7012_BestInSet>(value, opt_titleModifier);
            else if ((opt_title == CODE_DCM_RejectedForQualityReasons) || (opt_title == CODE_DCM_QualityIssue))
                status = getCodedEntry<CID7011_RejectedForQualityReason>(value, opt_titleModifier);
            else
                app.printError(("--set-title-modifier not allowed with document title \"" + opt_title.getCodeMeaning() + "\"").c_str());
            if (status.bad())
                app.printError(("invalid modifier for document title \"" + opt_title.getCodeMeaning() + "\": " + value).c_str());
            commandLineValues.push_back(value);
        }
        /* only required for this document title, otherwise optional or not allowed */
        else if (opt_title == CODE_DCM_BestInSet)
            app.printError(("document title \"" + opt_title.getCodeMeaning() + "\" requires --set-title-modifier").c_str());

        /* no context group is defined for these modifiers (TID 2010 - Row 2), so only codes are accepted */
        if (cmd.findOption("--add-title-modifier", 0, OFCommandLine::FOM_FirstFromLeft))
        {
            do {
                DSRCodedEntryValue modifier;
                app.checkValue(cmd.getValue(value));
                if (modifier.setCodeFromString(value).bad())
                    app.printError(("invalid code for document title modifier: " + value).c_str());
                opt_furtherModifiers.push_back(modifier);
                commandLineValues.push_back(value);
            } while (cmd.findOption("--add-title-modifier", 0, OFCommandLine::FOM_NextFromLeft));
        }

        if (cmd.findOption("--description"))
        {
            app.checkValue(cmd.getValue(opt_description));
            commandLineValues.push_back(opt_description);
        }

        if (cmd.findOption("--read-study-data"))
        {
            app.checkValue(cmd.getValue(opt_patientStudyFile));
            opt_usePatientStudyFile = OFTrue;
        }

        cmd.beginOptionBlock();
        if (cmd.findOption("--charset-require"))
            opt_defaultCharset.clear();
        if (cmd.findOption("--charset-assume"))
        {
            app.checkValue(cmd.getValue(opt_defaultCharset));
            if (opt_defaultCharset.empty() || !DcmSpecificCharacterSet::isValidCharacterSet(opt_defaultCharset))
                app.printError(("invalid character set for --charset-assume: " + opt_defaultCharset).c_str());
        }
        if (cmd.findOption("--charset-ignore"))
        {
            opt_defaultCharset.clear();
            opt_readFlags |= DSRTypes::RF_acceptInvalidCharacterSet;
        }
        cmd.endOptionBlock();

        cmd.beginOptionBlock();
        if (cmd.findOption("--charset-keep"))
            opt_convertToUTF8 = OFFalse;
#ifdef DCMTK_ENABLE_CHARSET_CONVERSION
        if (cmd.findOption("--convert-to-utf8"))
        {
            opt_convertToUTF8 = OFTrue;
            opt_readFlags |= DSRTypes::RF_convertCharacterSet;
        }
#endif
        cmd.endOptionBlock();

        /* output options */
        if (cmd.findOption("--output-file"))
            app.checkValue(cmd.getValue(opt_ofname));

        cmd.beginOptionBlock();
        if (cmd.findOption("--dont-overwrite-file"))
            opt_overwriteFile = OFFalse;
        if (cmd.findOption("--overwrite-file"))
            opt_overwriteFile = OFTrue;
        cmd.endOptionBlock();

        if (cmd.findOption("--no-output"))
            opt_suppressOutput = OFTrue;

        cmd.beginOptionBlock();
        if (cmd.findOption("--write-file"))
            opt_writeMode = EWM_fileformat;
        if (cmd.findOption("--write-dataset"))
            opt_writeMode = EWM_dataset;
        cmd.endOptionBlock();

        cmd.beginOptionBlock();
        if (cmd.findOption("--write-xfer-little"))
            opt_oxfer = EXS_LittleEndianExplicit;
        if (cmd.findOption("--write-xfer-big"))
            opt_oxfer = EXS_BigEndianExplicit;
        if (cmd.findOption("--write-xfer-implicit"))
            opt_oxfer = EXS_LittleEndianImplicit;
        cmd.endOptionBlock();

        /* command line parameters */
        inputParamCount = cmd.getParamCount();
        if (!cmd.findOption("--output-file"))
        {
            /* the last parameter is the output file */
            if (inputParamCount < 2)
                app.printError("missing output filename (either as last parameter or with --output-file)");
            cmd.getParam(inputParamCount--, opt_ofname);
        }
    }

    /* print resource identifier */
    OFLOG_DEBUG(dsrmkkosLogger, rcsid << OFendl);

    /* make sure data dictionary is loaded */
    if (!dcmDataDict.isDictionaryLoaded())
    {
        OFLOG_WARN(dsrmkkosLogger, "no data dictionary loaded, check environment variable: "
            << DCM_DICT_ENVIRONMENT_VARIABLE);
    }

    int exitCode = EXITCODE_NO_ERROR;

    /* check output file first, i.e. before processing any input file */
    if (!checkOutputFile(opt_ofname, opt_overwriteFile))
        exitCode = EXITCODE_CANNOT_WRITE_OUTPUT_FILE;
    else {
        /* determine input files */
        determineInputFiles(cmd, inputParamCount, opt_scanDir, opt_scanPattern, opt_recurse, inputFiles);
        /* check whether there are any input files at all */
        if (inputFiles.empty())
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": no input files to be processed");
            exitCode = EXITCODE_NO_INPUT_FILES;
        }
    }

    DSRKeyObjectSelectionDocumentIOD document;
    OFCondition status = EC_Normal;

    /* create new document with title and modifiers */
    if (exitCode == EXITCODE_NO_ERROR)
    {
        OFLOG_INFO(dsrmkkosLogger, "creating Key Object Selection Document with title " << opt_title);
        status = createDocument(document, opt_title, opt_titleModifier, opt_furtherModifiers);
        if (status.bad())
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": cannot create document with title " << opt_title << ": " << status.text());
            exitCode = EXITCODE_CANNOT_CREATE_DOCUMENT;
        }
    }

    /* an existing output file is overwritten, so make sure that its content is not referenced */
    OFString outputInstanceUID;
    if ((exitCode == EXITCODE_NO_ERROR) && OFStandard::fileExists(opt_ofname))
    {
        DcmFileFormat fileformat;
        OFLOG_INFO(dsrmkkosLogger, "checking existing output file: " << opt_ofname);
        /* prefer to read the meta-header only, since this is more efficient */
        if (fileformat.loadFile(opt_ofname, EXS_Unknown, EGL_noChange, DCM_MaxReadLength, ERM_metaOnly).good())
            fileformat.getMetaInfo()->findAndGetOFString(DCM_MediaStorageSOPInstanceUID, outputInstanceUID);
        /* if the UID is missing or empty, use the one from the data set */
        if (outputInstanceUID.empty() && fileformat.loadFile(opt_ofname).good())
            fileformat.getDataset()->findAndGetOFString(DCM_SOPInstanceUID, outputInstanceUID);
    }

    /* read patient and study information from the given file, which is not referenced */
    OFFilename sourceFile, currentFile;
    OFBool sourceKnown = OFFalse;
    OFString charset;
    if ((exitCode == EXITCODE_NO_ERROR) && opt_usePatientStudyFile)
    {
        DcmFileFormat fileformat;
        DcmDataset &dataset = *fileformat.getDataset();
        OFString reason;
        OFLOG_INFO(dsrmkkosLogger, "reading patient and study information from file: " << opt_patientStudyFile);
        status = fileformat.loadFile(opt_patientStudyFile, opt_ixfer, EGL_noChange, DCM_MaxReadLength, opt_readMode);
        if (status.good() && checkIdentifiers(dataset, reason))
        {
            setDefaultCharacterSet(opt_patientStudyFile, dataset, opt_defaultCharset);
            sourceFile = opt_patientStudyFile;
            OFString studyInstanceUID;
            dataset.findAndGetOFString(DCM_StudyInstanceUID, studyInstanceUID);
            if (studyInstanceUID.empty())
                reason = DcmTagWithName(DCM_StudyInstanceUID).toString() + " missing or empty";
            else
                status = readPatientStudyData(document, dataset, opt_convertToUTF8, opt_readFlags, charset);
            sourceKnown = OFTrue;
        }
        if (status.bad())
            reason = status.text();
        if (!reason.empty())
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": cannot read patient and study information ("
                << reason << ") from file: " << opt_patientStudyFile);
            exitCode = EXITCODE_INVALID_INPUT_FILE;
        }
    }

    /* all objects have to belong to the same patient and study, which is checked when adding them */
    document.setConsistencyChecker(DSRUniqueConsistencyChecker(new InputFileChecker(sourceFile, currentFile)));

    /* add references to all input files */
    unsigned long numReferences = 0;
    unsigned long numSkippedFiles = 0;
    OFListConstIterator(OFFilename) fileIter = inputFiles.begin();
    while ((exitCode == EXITCODE_NO_ERROR) && (fileIter != inputFiles.end()))
    {
        const OFFilename &filename = *fileIter;
        DcmFileFormat fileformat;
        OFString reason;
        OFLOG_INFO(dsrmkkosLogger, "processing input file: " << filename);
        if (loadInputFile(filename, opt_readMode, opt_ixfer, fileformat, reason))
        {
            DcmDataset &dataset = *fileformat.getDataset();
            setDefaultCharacterSet(filename, dataset, opt_defaultCharset);
            OFString instanceUID;
            dataset.findAndGetOFString(DCM_SOPInstanceUID, instanceUID);
            currentFile = filename;
            if (instanceUID == outputInstanceUID)
            {
                OFLOG_WARN(dsrmkkosLogger, "ignoring file, object from output file cannot be referenced: " << filename);
            } else {
                status = EC_Normal;
                /* by default, the first valid file is used for the patient and study information */
                if (!sourceKnown)
                {
                    sourceFile = filename;
                    status = readPatientStudyData(document, dataset, opt_convertToUTF8, opt_readFlags, charset);
                }
                if (status.good())
                    status = document.addObjectReference(dataset);
                if (status == CMR_EC_DuplicateObjectReference)
                {
                    OFLOG_WARN(dsrmkkosLogger, "ignoring file, object already referenced: " << filename);
                }
                else if (sourceKnown && isInconsistentFile(status))
                {
                    /* further details have already been reported to the logger (if any) */
                    if (opt_skipInconsistentFiles)
                    {
                        OFLOG_WARN(dsrmkkosLogger, "ignoring input file (" << status.text() << "): " << filename);
                        ++numSkippedFiles;
                    } else {
                        OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": file cannot be used together with the previous ones ("
                            << status.text() << "): " << filename);
                        exitCode = EXITCODE_INCONSISTENT_INPUT_FILES;
                    }
                    if (status == SR_EC_CannotCheckPatientIdentity)
                        OFLOG_DEBUG(dsrmkkosLogger, "use option --read-study-data to specify a file with complete patient information");
                }
                else if (status.bad())
                {
                    reason = status.text();
                    /* patient and study data of this file might already be set, so start with a new document */
                    if (!sourceKnown)
                        createDocument(document, opt_title, opt_titleModifier, opt_furtherModifiers);
                } else {
                    ++numReferences;
                    if (!sourceKnown)
                    {
                        OFLOG_INFO(dsrmkkosLogger, "using patient and study information from this file");
                        sourceKnown = OFTrue;
                    }
                }
            }
        }
        /* check whether the file could not be referenced */
        if (!reason.empty())
        {
            if (opt_skipInvalidFiles)
            {
                OFLOG_WARN(dsrmkkosLogger, "ignoring invalid input file (" << reason << "): " << filename);
                ++numSkippedFiles;
            } else {
                OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": invalid input file (" << reason << "): " << filename);
                exitCode = EXITCODE_INVALID_INPUT_FILE;
            }
        }
        ++fileIter;
    }

    if (exitCode == EXITCODE_NO_ERROR)
    {
        if (numReferences == 0)
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": no valid input files, document not created");
            exitCode = EXITCODE_NO_VALID_INPUT_FILES;
        }
        else if (numSkippedFiles > 0)
            OFLOG_WARN(dsrmkkosLogger, numSkippedFiles << " file(s) cannot be referenced");
    }

    /* check whether the command line values match the character set of the document (which is known now) */
    if ((exitCode == EXITCODE_NO_ERROR) && !checkCharacterSet(commandLineValues, charset, sourceFile))
        exitCode = EXITCODE_CANNOT_CREATE_DOCUMENT;

    if ((exitCode == EXITCODE_NO_ERROR) && (opt_description != NULL))
    {
        status = document.getTemplateContent().setKeyObjectDescription(opt_description);
        if (status.bad())
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": cannot set key object description: " << status.text());
            exitCode = EXITCODE_CANNOT_CREATE_DOCUMENT;
        }
    }

    /* write document to output file */
    if (exitCode == EXITCODE_NO_ERROR)
    {
        DcmFileFormat fileformat;
        status = document.write(*fileformat.getDataset());
        if (status.bad())
        {
            OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": cannot create document: " << status.text());
            exitCode = EXITCODE_CANNOT_CREATE_DOCUMENT;
        }
        else if (opt_suppressOutput)
            OFLOG_INFO(dsrmkkosLogger, "not writing output file with " << numReferences << " reference(s) because of option --no-output: " << opt_ofname);
        else {
            OFLOG_INFO(dsrmkkosLogger, "writing output file with " << numReferences << " reference(s): " << opt_ofname);
            status = fileformat.saveFile(opt_ofname, opt_oxfer, EET_ExplicitLength, EGL_recalcGL, EPD_withoutPadding, 0, 0, opt_writeMode);
            if (status.bad())
            {
                OFLOG_FATAL(dsrmkkosLogger, OFFIS_CONSOLE_APPLICATION << ": cannot write output file (" << status.text() << "): " << opt_ofname);
                exitCode = EXITCODE_CANNOT_WRITE_OUTPUT_FILE;
            }
        }
    }

    return exitCode;
}
