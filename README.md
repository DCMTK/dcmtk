# DCMTK

[![Windows CI](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-win.yml/badge.svg?branch=master)](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-win.yml)
[![macOS CI](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-mac.yml/badge.svg?branch=master)](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-mac.yml)
[![Linux CI](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-linux.yml/badge.svg?branch=master)](https://github.com/DCMTK/dcmtk/actions/workflows/cmake-linux.yml)

This DICOM toolkit (DCMTK) package consists of source code, documentation and installation instructions for a set of software libraries and applications implementing part of the DICOM/MEDICOM Standard.

DCMTK consists of the following modules, each in its own sub-directory:

- **config**   - configuration utilities and general documentation
- **dcmapps**  - a collection of cross-module command line tools
- **dcmdata**  - a data encoding/decoding library and utility apps
- **dcmect**   - a library for working with Enhanced CT objects
- **dcmfg**    - a library for working with Functional Groups
- **dcmimage** - a color image processing library and utility apps
- **dcmimgle** - an image processing library and utility apps
- **dcmiod**   - a library for working with information objects and modules
- **dcmjpeg**  - a JPEG compression/decompression library and utility apps
- **dcmjpls**  - a JPEG-LS compression/decompression library and utility apps
- **dcmnet**   - a networking library and utility apps
- **dcmpmap**  - a library for working with Parametric Map objects
- **dcmpstat** - a Presentation State library and utility apps
- **dcmqrdb**  - an image database server
- **dcmrt**    - a radiation therapy library and utility apps
- **dcmseg**   - a library for working with Segmentation objects
- **dcmsign**  - a digital signature library and utility apps
- **dcmsr**    - a Structured Reporting library and utility apps
- **dcmtls**   - a TLS security library for the network module
- **dcmtract** - a library for working with Tractography Results
- **dcmwlm**   - a Modality Worklist database server
- **oficonv**  - a character set conversion library
- **oflog**    - a logging library based on log4cplus
- **ofstd**    - a library of general purpose classes

Most modules contain further sub-directories for application source code (_apps_), library source code (_libsrc_), library include files (_include_), configuration data (_etc_), documentation (_docs_), sample and support data (_data_) as well as test programs (_tests_).

In addition, there are the directories _CMake_ (build system files), _docs_ (release announcements and change logs) and _doxygen_ (configuration for the API documentation and manual pages).

To build and install the DCMTK package, see the [INSTALL](INSTALL) file.  For copyright information, see the [COPYRIGHT](COPYRIGHT) file.  For information about the history of this software, see the [HISTORY](HISTORY) file.  For answers to frequently asked questions, please consult the [FAQ](https://forum.dcmtk.org/faq/).

In addition to the API documentation, which is also available [online](https://support.dcmtk.org/docs/), there is a [Wiki](https://support.dcmtk.org/wiki/) system where further information (e.g. HOWTOs) can be found.

If you find bugs or other problems with this software, we would appreciate hearing about them.  Please send electronic mail to [bugs@dcmtk.org](mailto:bugs@dcmtk.org).  Please try to describe the problem in detail and, if possible, give a suggested fix.  For more details on how to contribute, see the [CONTRIBUTING.md](CONTRIBUTING.md) file.

For general questions on how to compile, install or use the toolkit, we recommend the [public discussion forum](https://forum.dcmtk.org/).
