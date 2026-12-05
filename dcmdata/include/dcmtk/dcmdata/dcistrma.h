/*
 *
 *  Copyright (C) 1994-2026, OFFIS e.V.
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
 *  Author:  Marco Eichelberg
 *
 *  Purpose: base classes for input streams
 *
 */

#ifndef DCISTRMA_H
#define DCISTRMA_H

#include "dcmtk/config/osconfig.h"
#include "dcmtk/ofstd/oftypes.h"  /* for OFBool */
#include "dcmtk/ofstd/ofcond.h"   /* for OFCondition */
#include "dcmtk/ofstd/offile.h"   /* for offile_off_t */
#include "dcmtk/dcmdata/dcxfer.h"   /* for E_StreamCompression */

class DcmInputStream;

// include this file in doxygen documentation

/** @file dcistrma.h
 *  @brief base classes for input streams
 */

/** pure virtual abstract base class for producers, i.e.\ the initial node
 *  of a filter chain in an input stream.
 */
class DCMTK_DCMDATA_EXPORT DcmProducer
{
public:

  /// destructor
  virtual ~DcmProducer()
  {
  }

  /** returns the status of the producer. Unless the status is good,
   *  the producer will not permit any operation.
   *  @return status, true if good
   */
  virtual OFBool good() const = 0;

  /** returns the status of the producer as an OFCondition object.
   *  Unless the status is good, the producer will not permit any operation.
   *  @return status, EC_Normal if good
   */
  virtual OFCondition status() const = 0;

  /** returns true if the producer is at the end of stream.
   *  @return true if end of stream, false otherwise
   */
  virtual OFBool eos() = 0;

  /** returns the minimum number of bytes that can be read with the
   *  next call to read(). The DcmObject read methods rely on avail
   *  to return a value > 0 if there is no I/O suspension since certain
   *  data such as tag and length are only read "en bloc", i.e. all
   *  or nothing.
   *  @return minimum of data available in producer
   */
  virtual offile_off_t avail() = 0;

  /** reads as many bytes as possible into the given block.
   *  @param buf pointer to memory block, must not be NULL
   *  @param buflen length of memory block
   *  @return number of bytes actually read.
   */
  virtual offile_off_t read(void *buf, offile_off_t buflen) = 0;

  /** skips over the given number of bytes (or less)
   *  @param skiplen number of bytes to skip
   *  @return number of bytes actually skipped.
   */
  virtual offile_off_t skip(offile_off_t skiplen) = 0;

  /** resets the stream to the position by the given number of bytes.
   *  @param num number of bytes to putback. If the putback operation
   *    fails, the producer status becomes bad.
   */
  virtual void putback(offile_off_t num) = 0;

};


/** pure virtual abstract base class for input filters,
 *  i.e.\ intermediate nodes of a filter chain in an input stream.
 */
class DCMTK_DCMDATA_EXPORT DcmInputFilter: public DcmProducer
{
public:

  /// destructor
  virtual ~DcmInputFilter()
  {
  }

  /** determines the producer from which the filter is supposed
   *  to read it's input. Once a producer for the input filter has
   *  been defined, it cannot be changed anymore during the lifetime
   *  of the object.
   *  @param producer reference to producer, must not be circular chain
   */
  virtual void append(DcmProducer& producer) = 0;
};

/** this enum identifies subclasses of class DcmInputStreamFactory.
 */
enum DcmInputStreamFactoryType
{
  /// class DcmInputFileStreamFactory
  DFT_DcmInputFileStreamFactory,

  /// class DcmInputTempFileStreamFactory
  DFT_DcmInputTempFileStreamFactory,

  /// class DcmInputFileHandleStreamFactory
  DFT_DcmInputFileHandleStreamFactory
};

/** pure virtual abstract base class for input stream factories,
 *  i.e.\ objects that can create a new input stream
 */
class DCMTK_DCMDATA_EXPORT DcmInputStreamFactory
{
public:

  /// destructor
  virtual ~DcmInputStreamFactory()
  {
  }

  /** create a new input stream object
   *  @return pointer to new input stream object
   */
  virtual DcmInputStream *create() const = 0;

  /** returns a pointer to a copy of this object
   *  @return pointer to a copy of this object
   */
  virtual DcmInputStreamFactory *clone() const = 0;

  /** returns an enum describing the class to which this instance belongs
   *  @return class to which this instance belongs
   */
  virtual DcmInputStreamFactoryType ident() const = 0;
};


/** abstract base class for input streams.
 */
class DCMTK_DCMDATA_EXPORT DcmInputStream
{
public:

  /// destructor
  virtual ~DcmInputStream();

  /** returns the status of the stream. Unless the status is good,
   *  the stream will not permit any operation.
   *  @return status, true if good
   */
  virtual OFBool good() const;

  /** returns the status of the stream as an OFCondition object.
   *  Unless the status is good, the stream will not permit any operation.
   *  @return status, EC_Normal if good
   */
  virtual OFCondition status() const;

  /** returns true if the producer is at the end of stream.
   *  @return true if end of stream, false otherwise
   */
  virtual OFBool eos();

  /** returns the minimum number of bytes that can be read with the
   *  next call to read(). The DcmObject read methods rely on avail
   *  to return a value > 0 if there is no I/O suspension since certain
   *  data such as tag and length are only read "en bloc", i.e. all
   *  or nothing.
   *  @return minimum of data available in producer
   */
  virtual offile_off_t avail();

  /** reads as many bytes as possible into the given block.
   *  @param buf pointer to memory block, must not be NULL
   *  @param buflen length of memory block
   *  @return number of bytes actually read.
   */
  virtual offile_off_t read(void *buf, offile_off_t buflen);

  /** skips over the given number of bytes (or less)
   *  @param skiplen number of bytes to skip
   *  @return number of bytes actually skipped.
   */
  virtual offile_off_t skip(offile_off_t skiplen);

  /** returns the total number of bytes read from the stream so far
   *  @return total number of bytes read from the stream
   */
  virtual offile_off_t tell() const;

  /** installs a compression filter for the given stream compression type,
   *  which should be neither ESC_none nor ESC_unsupported. Once a compression
   *  filter is active, it cannot be deactivated or replaced during the
   *  lifetime of the stream.
   *  @param filterType type of compression filter
   *  @return EC_Normal if successful, an error code otherwise
   */
  virtual OFCondition installCompressionFilter(E_StreamCompression filterType);

  /** creates a new factory object for the current stream
   *  and stream position.  When activated, the factory will be
   *  able to create new DcmInputStream delivering the same
   *  data as the current stream.  Used to defer loading of
   *  value fields until accessed.
   *  If no factory object can be created (e.g. because the
   *  stream is not seekable), returns NULL.
   *  @return pointer to new factory object if successful, NULL otherwise.
   */
  virtual DcmInputStreamFactory *newFactory() const = 0;

  /** returns the current sequence nesting depth.
   *  This counter is used to prevent stack overflow from deeply nested
   *  DICOM sequences in malicious input files.
   *  @return current nesting depth
   */
  Uint32 nestingDepth() const;

  /** increments the sequence nesting depth counter.
   *  @return the new nesting depth after incrementing
   */
  Uint32 incrementNestingDepth();

  /** decrements the sequence nesting depth counter.
   *  Does nothing if the counter is already zero.
   */
  void decrementNestingDepth();

  /** returns the maximum permitted sequence nesting depth for this stream.
   *  A value of 0 means the compile-time default (DCMTK_MAX_SEQUENCE_NESTING) applies.
   *  A value of -1 means the check is disabled (unlimited nesting).
   *  @return maximum nesting depth setting
   */
  Sint32 maxNestingDepth() const;

  /** sets the maximum permitted sequence nesting depth for this stream.
   *  Must be called before parsing begins.
   *  - Value 0 (default): apply the compile-time default
   *    (DCMTK_MAX_SEQUENCE_NESTING, default is 64)
   *  - Value -1: disable the check (allow unlimited nesting)
   *  - Value > 0: use this value as the maximum permitted nesting depth
   *  @param maxDepth maximum nesting depth setting
   */
  void setMaxNestingDepth(Sint32 maxDepth);

  /** returns the maximum permitted element value length for parsing.
   *  A value of 0 means the compile-time default (DCMTK_MAX_ELEMENT_LENGTH)
   *  applies.
   *  @return maximum element value length setting
   */
  Uint32 maxElementLength() const;

  /** sets the maximum permitted element value length for parsing.
   *  An element whose value length field exceeds this limit is rejected
   *  with EC_ElementLengthLimitExceeded before a value buffer of the
   *  declared size is allocated (memory exhaustion protection).
   *  Must be called before parsing begins.
   *  - Value 0 (default): apply the compile-time default
   *    (DCMTK_MAX_ELEMENT_LENGTH, default is 0xFFFFFFFE, the maximum
   *    defined value length permitted in DICOM, i.e. no additional
   *    restriction)
   *  - Value > 0: use this value as the maximum permitted element length
   *  @param maxLength maximum element value length setting
   */
  void setMaxElementLength(Uint32 maxLength);

  /** returns the threshold for the incremental loading of element values.
   *  A value of 0 means the compile-time default
   *  (DCMTK_INCREMENTAL_LOAD_THRESHOLD) applies.
   *  @return incremental load threshold setting
   */
  Sint32 incrementalLoadThreshold() const;

  /** sets the threshold for the incremental loading of element values.
   *  When an element value is read from this stream and the stream cannot
   *  deliver all value bytes right away (e.g. a network stream that is fed
   *  fragment by fragment, stdin, a deflated stream or a truncated file),
   *  the value is staged in a buffer that grows with the data that actually
   *  arrives instead of allocating the full announced value length up front
   *  (memory exhaustion protection).  Must be called before parsing begins.
   *  - Value 0 (default): apply the compile-time default
   *    (DCMTK_INCREMENTAL_LOAD_THRESHOLD, default is 65536)
   *  - Value -1: disable incremental loading, i.e. always allocate a buffer
   *    of the full announced value length before reading (historic behavior)
   *  - Value > 0: values up to this number of bytes are read into a buffer
   *    of their final size right away; the staging buffer for larger values
   *    starts at this size.  A larger threshold reduces the number of buffer
   *    growth steps (and thus the amount of data copied) for large values at
   *    the price of allocating up to this amount of memory before the data
   *    has actually arrived.
   *  @param threshold incremental load threshold setting
   */
  void setIncrementalLoadThreshold(Sint32 threshold);

  /** marks the current stream position for a later putback operation,
   *  overwriting a possibly existing prior putback mark.
   *  The DcmObject read methods rely on the possibility to putback
   *  up to 132 bytes for transfer syntax detection, parse error recovery etc.
   *  Implementations of this class should guarantee a putback capability
   *  of at least 1 kbyte.
   */
  virtual void mark();

  /** resets the stream to the position previously marked with
   *  setPutbackMark(). If the putback operation fails (no putback mark
   *  set or putback buffer exceeded), status of the producer switches to bad.
   */
  virtual void putback();

protected:

  /** protected constructor, to be called from derived class constructor
   *  @param initial initial pointer to first node in filter chain
   *     The pointer is not dereferenced in the constructor, so the
   *     object pointed to may be initialized later in the subclass
   *     constructor.
   */
  DcmInputStream(DcmProducer *initial);

  /** returns pointer to current producer object
   */
  const DcmProducer *currentProducer() const;

private:

  /// private unimplemented copy constructor
  DcmInputStream(const DcmInputStream&);

  /// private unimplemented copy assignment operator
  DcmInputStream& operator=(const DcmInputStream&);

  /// pointer to first node in filter chain
  DcmProducer *current_;

  /// pointer to compression filter, NULL if no compression
  DcmInputFilter *compressionFilter_;

  /// counter for number of bytes read so far
  offile_off_t tell_;

  /// putback marker
  offile_off_t mark_;

  /// current sequence nesting depth (for stack overflow protection)
  Uint32 nestingDepth_;

  /// maximum permitted sequence nesting depth (0 = default 64, -1 = unlimited)
  Sint32 maxNestingDepth_;

  /// maximum permitted element value length (0 = compile-time default DCMTK_MAX_ELEMENT_LENGTH)
  Uint32 maxElementLength_;

  /// threshold for the incremental loading of element values
  /// (0 = compile-time default DCMTK_INCREMENTAL_LOAD_THRESHOLD, -1 = disabled)
  Sint32 incrementalLoadThreshold_;
};



#endif
