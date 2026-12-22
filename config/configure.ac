dnl Process this file with autoconf to produce a configure script.
AC_INIT(dcmtk, 3.7.1, [bugs@dcmtk.org], [dcmtk-3.7.1], [https://www.dcmtk.org/])
AC_PREREQ(2.71)
AC_CONFIG_SRCDIR(Makefile.in)
AC_CONFIG_HEADERS(include/dcmtk/config/osconfig.h)

m4_include([stdcxx.m4])

dnl -------------------------------------------------------
dnl Additional Package Information
dnl -------------------------------------------------------

PACKAGE_VERSION_NUMBER=371
PACKAGE_VERSION_SUFFIX="+"
PACKAGE_DATE="DEV"
AC_DEFINE_UNQUOTED(PACKAGE_VERSION_NUMBER,${PACKAGE_VERSION_NUMBER},[Define to the version number of this package.])
AC_DEFINE_UNQUOTED(PACKAGE_VERSION_SUFFIX,"${PACKAGE_VERSION_SUFFIX}",[Define to the version suffix of this package.])
AC_DEFINE_UNQUOTED(PACKAGE_DATE,"${PACKAGE_DATE}",[Define to the release date of this package.])

AC_SUBST(PACKAGE_VERSION_NUMBER)
AC_SUBST(PACKAGE_VERSION_SUFFIX)
AC_SUBST(PACKAGE_DATE)

dnl -------------------------------------------------------
dnl Identify the host platform we're compiling for,
dnl using config.guess and config.sub
dnl -------------------------------------------------------

AC_CANONICAL_HOST
AC_DEFINE_UNQUOTED(CANONICAL_HOST_TYPE, "${host}", [Define the canonical host system type as a string constant.])

case "${host}" in
	*-*-cygwin)
	  BINEXT=".exe"
	  ;;
	*-*-mingw32)
	  BINEXT=".exe"
	  ;;
	*)
	  BINEXT=""
	  ;;
esac

dnl -------------------------------------------------------
dnl Configuration Utilities
dnl -------------------------------------------------------

if test "x$prefix" = xNONE ; then
AC_DEFINE_UNQUOTED(DCMTK_PREFIX, "${ac_default_prefix}", [Define the DCMTK default path.])
else
AC_DEFINE_UNQUOTED(DCMTK_PREFIX, "${prefix}", [Define the DCMTK default path.])
fi

DATA_DIR="${datadir}"
DATA_DIR=`(
	test "$prefix" = NONE && prefix=${ac_default_prefix}
	test "$exec_prefix" = NONE && exec_prefix=${prefix}
	eval eval echo "$DATA_DIR"
)`
AC_DEFINE_UNQUOTED(DCM_DICT_DEFAULT_PATH, "${DATA_DIR}/dicom.dic", [Define the default data dictionary path for the dcmdata library package.])
AC_DEFINE_UNQUOTED(DEFAULT_SUPPORT_DATA_DIR, "${DATA_DIR}/", [Define the default directory where support data files reside.])

CONF_DIR="${sysconfdir}"
CONF_DIR=`(
	test "$prefix" = NONE && prefix=${ac_default_prefix}
	test "$exec_prefix" = NONE && exec_prefix=${prefix}
	eval echo "$CONF_DIR"
)`
AC_DEFINE_UNQUOTED(DEFAULT_CONFIGURATION_DIR, "${CONF_DIR}/", [Define the default directory where configuration files reside.])

AH_VERBATIM([PATH_SEPARATOR], [/* Define path separator. */
#define PATH_SEPARATOR '/'])

AH_VERBATIM([ENVIRONMENT_PATH_SEPARATOR], [/* Define the environment variable path separator. */
#ifndef ENVIRONMENT_PATH_SEPARATOR
#define ENVIRONMENT_PATH_SEPARATOR ':'
#endif])

AH_TOP([#ifndef OSCONFIG_H
#define OSCONFIG_H

/*
** Define enclosures for include files with C linkage (mostly system headers).
*/
#ifdef __cplusplus
#define BEGIN_EXTERN_C extern "C" {
#define END_EXTERN_C }
#else
#define BEGIN_EXTERN_C
#define END_EXTERN_C
#endif

/* MinGW needs some special handling because it is a mixture of WIN32 and POSIX.
 * The following settings are not tested by configure but need to be set for MinGW.
 */
#ifdef __MINGW32__
#define HAVE_WINDOWS_H 1
#define HAVE_WINSOCK_H 1
#define ENVIRONMENT_PATH_SEPARATOR ';'
#endif

/* The C++11 STL header files are assumed to be present */
#define HAVE_STL_ALGORITHM 1
#define HAVE_STL_ATOMIC 1
#define HAVE_STL_LIST 1
#define HAVE_STL_MAP 1
#define HAVE_STL_MEMORY 1
#define HAVE_STL_STACK 1
#define HAVE_STL_STRING 1
#define HAVE_STL_SYSTEM_ERROR 1
#define HAVE_STL_TUPLE 1
#define HAVE_STL_TYPE_TRAITS 1
#define HAVE_STL_VECTOR 1
])

AH_BOTTOM([#if defined(HAVE_CXX11) && defined(__cplusplus) && __cplusplus < 201103L
#error \
DCMTK was configured to use C++11 features, but your compiler does not or was not configured to provide them.
#endif

#if defined(HAVE_CXX14) && defined(__cplusplus) && __cplusplus < 201402L
#error \
DCMTK was configured to use C++14 features, but your compiler does not or was not configured to provide them.
#endif

#if defined(HAVE_CXX17) && defined(__cplusplus) && __cplusplus < 201703L
#error \
DCMTK was configured to use C++17 features, but your compiler does not or was not configured to provide them.
#endif

#if defined(HAVE_CXX20) && defined(__cplusplus) && __cplusplus < 202002L
#error \
DCMTK was configured to use C++20 features, but your compiler does not or was not configured to provide them.
#endif

#endif /* OSCONFIG_H */])


dnl Include general file
sinclude(general.m4)dnl

AC_CONFIG_AUX_DIR([.])

dnl Checks for programs.

AC_PROG_INSTALL
AC_PROG_CC
AC_PROG_CPP
AC_CHECK_PROGS(CXX, $CCC c++ cc++ g++ gcc CC cxx, gcc)

pedantic=""
if test -f /bin/uname ; then
	os=`uname -s`
	rev=`uname -r`
	if test \( "$os" = SunOS \) ; then
		case "$rev" in
			# only use the -pedantic compiler option on
			# Solaris 2 machines.
			5.*) pedantic="-pedantic" ;;
		esac
	fi
fi
if test "${CXXFLAGS}set" = set ; then
	case "$CXX" in
		c++|g++|gcc)
		  CXXFLAGS="-Wall${pedantic:+ $pedantic}"
		  CFLAGS="-Wall${pedantic:+ $pedantic}"
		  ;;
		cc++)
		  CXXFLAGS="-Wall"
		  CFLAGS="-Wall"
		  ;;
		*)
		  CXXFLAGS=""
		  CFLAGS=""
		  ;;
	esac
fi

AC_PROG_CXXCPP
dnl The next test is equivalent to AC_PROG_RANLIB
dnl Do not use AC_PROG_RANLIB because this produces
dnl an error on LINUX-systems in the configure script
AC_CHECK_PROGS(RANLIB, ranlib, :)

dnl Check for "ar" and "libtool". On certain systems, e.g. NeXTStep, we must
dnl prefer "libtool" over "ar" if both are present. However, we don't use
dnl GNU libtool at the moment which is something completely different
dnl (not an "ar" replacement).
AC_CHECK_PROGS(AR, ar, :)
AC_CHECK_PROGS(LIBTOOL, libtool, :)
if test "${LIBTOOL}set" = libtoolset ; then
  AC_CHECK_GNU_LIBTOOL
  if test $ac_cv_check_gnu_libtool = yes ; then
    :
  else
    AR=$LIBTOOL
  fi
fi

case "$AR" in
libtool) ARFLAGS=-o ;;
ar) ARFLAGS=cruv ;;
esac

if test "${LIBEXT}set" = set ; then
	LIBEXT="a"
fi

AC_SUBST(ARFLAGS)
AC_SUBST(LIBEXT)
AC_SUBST(BINEXT)

# Try to find a strip utility
AC_CHECK_PROGS(STRIP, strip, :)

dnl -------------------------------------------------------
dnl Check special systems
dnl -------------------------------------------------------

AC_USE_SYSTEM_EXTENSIONS

dnl ----------------------------------------------------------
dnl Perform some tests with the C compiler, needed for dcmjpeg
dnl ----------------------------------------------------------

AC_MY_C_RIGHTSHIFT_UNSIGNED

dnl --------------------------------------------------------
dnl Check for some types and compiler features
dnl --------------------------------------------------------

AC_CHECK_TYPES(long long)
dnl variable-length arrays are only checked for external modules (DCMJP2K)
CHECK_VLA

dnl File access stuff
AC_CHECK_TYPES(fpos64_t)
AC_CHECK_TYPES(off64_t)

dnl stdint.h is only defined in ANSI C, not in C++
AC_CHECK_HEADERS(stdint.h)

dnl int64_t is only checked for external modules (DCMJP2K)
AC_CHECK_TYPES(int64_t)

dnl -------------------------------------------------------
dnl Check for libc library functions
dnl -------------------------------------------------------

AC_FUNC_MEMCMP
AC_CHECK_FUNCS(gethostid sysinfo)
AC_CHECK_FUNCS(atoll)
dnl mkstemp is only checked for external modules (DCMJP2K)
AC_CHECK_FUNCS(mkstemp)
AC_CHECK_FUNCS(uname cuserid getlogin getlogin_r)
AC_CHECK_FUNCS(usleep)
AC_CHECK_FUNCS(flock lockf)
AC_CHECK_FUNCS(gethostbyname_r)
AC_CHECK_FUNCS(gethostbyaddr_r getgrnam_r getpwnam_r)
AC_CHECK_FUNCS(waitpid)
AC_CHECK_FUNCS(getuid geteuid setuid getpwnam getgrnam)
AC_CHECK_FUNCS(sleep fork)
AC_CHECK_FUNCS(_findfirst)
AC_CHECK_FUNCS(strlcpy strlcat)
AC_CHECK_FUNCS(popen pclose)
AC_CHECK_FUNCS(readdir_r)
AC_FUNC_FSEEKO

dnl -------------------------------------------------------
dnl Check for header files and functions needed by oflog
dnl -------------------------------------------------------

AC_CHECK_FUNCS(ftime gmtime_r localtime_r lstat nanosleep fcntl)
AC_CHECK_HEADERS(netinet/in.h)
AC_CHECK_HEADERS(syslog.h)

AH_TEMPLATE(HAVE_ENAMETOOLONG, [Define if your system provides ENAMETOOLONG errno value.])
AC_COMPILE_IFELSE(
  [AC_LANG_PROGRAM([#include <errno.h>], [int value = ENAMETOOLONG;])],
  [AC_DEFINE(HAVE_ENAMETOOLONG)])

dnl -------------------------------------------------------
dnl Check for header files and functions needed by oficonv
dnl -------------------------------------------------------

AC_CHECK_HEADERS(err.h)
AC_CHECK_HEADERS(langinfo.h)
AC_CHECK_HEADERS(sys/mman.h)
AC_CHECK_HEADERS(sys/queue.h)

AC_CHECK_FUNCS(fgetln)

AC_CHECK_PROTOTYPE(strcasestr, string.h)

dnl -------------------------------------------------------
dnl Perform remaining tests with C++ compiler
dnl -------------------------------------------------------

AC_LANG(C++)

dnl -------------------------------------------------------
dnl Check for Debug Mode
dnl -------------------------------------------------------

DEBUG="-DNDEBUG"
DEBUGCXXFLAGS=
DEBUGCFLAGS=
AC_MSG_CHECKING(whether to compile in debug mode)
AC_ARG_ENABLE(debug,
[  --enable-debug          compile with debug code, don't optimize
  --disable-debug         compile without debug code (default)],
[ case "$enableval" in
  yes)
    AC_MSG_RESULT(yes)
    DEBUGCXXFLAGS="-g"
    DEBUGCFLAGS="-g"
    DEBUG="-DDEBUG"
    ;;
  *)
    AC_MSG_RESULT(no)
    DEBUGCXXFLAGS="-O"
    DEBUGCFLAGS="-O"
    ;;
  esac ],
  AC_MSG_RESULT(no)
  DEBUGCXXFLAGS="-O"
  DEBUGCFLAGS="-O"
)

dnl -------------------------------------------------------
dnl Check for sanitizer support
dnl -------------------------------------------------------

dnl --enable-sanitizers enables AddressSanitizer, UndefinedBehaviorSanitizer
dnl and (on Linux) LeakSanitizer when compiling and linking all DCMTK targets.
dnl This allows the unit tests to detect memory errors, memory leaks and
dnl undefined behavior, which OFCHECK assertions alone cannot detect.
dnl CFLAGS, CXXFLAGS and LDFLAGS are appended in place; they flow into the
dnl generated Makefiles via @CFLAGS@, @CXXFLAGS@, @LDFLAGS@.
AC_MSG_CHECKING(whether to enable sanitizers)
AC_ARG_ENABLE(sanitizers,
[  --enable-sanitizers     compile with ASan and UBSan (and LSan on Linux)
  --disable-sanitizers    compile without sanitizers (default)],
[ case "$enableval" in
  yes)
    dnl AddressSanitizer and UndefinedBehaviorSanitizer everywhere,
    dnl LeakSanitizer additionally on Linux (reliably supported there for
    dnl GCC/Clang; on macOS/*BSD it is missing or runtime-gated, so we do not
    dnl auto-enable it).
    SANITIZER_LIST="address,undefined"
    case "$host_os" in
      linux*)
        SANITIZER_LIST="$SANITIZER_LIST,leak"
        ;;
    esac
    SANITIZER_CFLAGS="-fsanitize=$SANITIZER_LIST -fno-omit-frame-pointer -g"
    dnl With UBSan, GCC reports spurious -Wnonnull warnings on the code path
    dnl that UBSan adds for continuing after a call with a null pointer for a
    dnl parameter declared "nonnull", e.g. for OFStandard::strlcpy() (see GCC
    dnl Bug 98109). Clang and other compilers that also define __GNUC__ are
    dnl excluded.
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__GNUC__) || defined(__clang__) || defined(__INTEL_COMPILER)
#error "not GCC"
#endif]], [])],
      [SANITIZER_CFLAGS="$SANITIZER_CFLAGS -Wno-nonnull"])
    dnl Probe the actual compiler rather than matching its name: the driver
    dnl may be c++, cc++, CC, a ccache wrapper, etc. Require a successful
    dnl compile AND link, since the sanitizer runtime is pulled in at link
    dnl time (a single compile-and-link invocation exercises both).
    echo 'int main(void){return 0;}' > conftest_san.cc
    if $CXX $SANITIZER_CFLAGS conftest_san.cc -o conftest_san >/dev/null 2>&1; then
      CFLAGS="${CFLAGS:+$CFLAGS }$SANITIZER_CFLAGS"
      CXXFLAGS="${CXXFLAGS:+$CXXFLAGS }$SANITIZER_CFLAGS"
      LDFLAGS="${LDFLAGS:+$LDFLAGS }$SANITIZER_CFLAGS"
      case "$host_os" in
        linux*)
          AC_MSG_RESULT([yes - AddressSanitizer, UndefinedBehaviorSanitizer and LeakSanitizer])
          ;;
        *)
          AC_MSG_RESULT([yes - AddressSanitizer and UndefinedBehaviorSanitizer (LeakSanitizer is only auto-enabled on Linux)])
          ;;
      esac
    else
      AC_MSG_RESULT(no)
      AC_MSG_WARN([$CXX does not accept $SANITIZER_CFLAGS; continuing without sanitizer flags])
    fi
    rm -f conftest_san.cc conftest_san conftest_san.o
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
  AC_MSG_RESULT(no)
)

dnl -------------------------------------------------------
dnl Check for thread support
dnl -------------------------------------------------------

THREADSUPPORT="auto"
AC_MSG_CHECKING(whether to enable thread support)
AC_ARG_ENABLE(threads,
[  --enable-threads=TYPE   compile with MT support (posix/solaris/auto=default)
  --disable-threads       compile without MT support],
[ case "$enableval" in
  yes|auto)
    AC_MSG_RESULT(automatic detection)
    ;;
  posix)
    AC_MSG_RESULT([yes, type=posix])
    THREADSUPPORT="posix"
    ;;
  solaris)
    AC_MSG_RESULT([yes, type=solaris])
    THREADSUPPORT="solaris"
    ;;
  no)
    AC_MSG_RESULT(no)
    THREADSUPPORT="no"
    ;;
  *)
    AC_MSG_RESULT([yes - type $enableval is unknown - using automatic detection])
    ;;
  esac ],
  AC_MSG_RESULT(automatic detection)
)

dnl -------------------------------------------------------
dnl Check for large file support
dnl -------------------------------------------------------

LFSSUPPORT="auto"
AC_MSG_CHECKING(whether to enable large file support)
AC_ARG_ENABLE(lfs,
[  --enable-lfs=TYPE       compile with LFS support (lfs/lfs64/auto=default)
  --disable-lfs           compile without LFS support],
[ case "$enableval" in
  yes|auto)
    AC_MSG_RESULT(automatic detection)
    ;;
  lfs)
    AC_MSG_RESULT([yes, type=LFS])
    LFSSUPPORT="lfs"
    ;;
  lfs64)
    AC_MSG_RESULT([yes, type=LFS64])
    LFSSUPPORT="lfs64"
    ;;
  no)
    AC_MSG_RESULT(no)
    LFSSUPPORT="no"
    ;;
  *)
    AC_MSG_RESULT([yes - type $enableval is unknown - using automatic detection])
    ;;
  esac ],
  AC_MSG_RESULT(automatic detection)
)

dnl -------------------------------------------------------
dnl Check for libraries
dnl -------------------------------------------------------

dnl Some newer versions of OpenSSL must be linked against libdl.
dnl We just check whether libdl exists and in this case always
dnl add -ldl to OPENSSLLIBS. The same applies for OPENJPEG.
OPENSSLLIBS=""
OPENJPEGLIBS=""
AC_CHECK_LIB(dl, main,[
OPENSSLLIBS="-ldl"
OPENJPEGLIBS="-ldl"
])
if test $ac_cv_lib_dl_main = no ; then
AC_CHECK_LIB(dl, dlopen,[
OPENSSLLIBS="-ldl"
OPENJPEGLIBS="-ldl"
])
fi

MATHLIBS=""
AC_CHECK_LIB(m, main,[
MATHLIBS="-lm"
])
if test $ac_cv_lib_m_main = no ; then
AC_CHECK_LIB(m, sin,[
MATHLIBS="-lm"
])
fi

dnl On MinGW we have to link against the winsock32 library
dnl
AC_CHECK_LIB(wsock32, main,[
LIBS="$LIBS -lwsock32"
])

dnl On MinGW we have to link against the netapi32 library
dnl
AC_CHECK_LIB(netapi32, main,[
LIBS="$LIBS -lnetapi32"
])

dnl -------------------------------------------------------
dnl Check for header files
dnl -------------------------------------------------------

AC_HEADER_SYS_WAIT
AC_HEADER_DIRENT
AC_CHECK_TCP_H
dnl alloca.h is only checked for external modules
AC_CHECK_HEADERS(alloca.h)
AC_CHECK_HEADERS(arpa/inet.h)
AC_CHECK_HEADERS(fnmatch.h)
AC_CHECK_HEADERS(grp.h)
AC_CHECK_HEADERS(io.h)
AC_CHECK_HEADERS(libc.h)
AC_CHECK_HEADERS(mqueue.h)
AC_CHECK_HEADERS(netdb.h)
AC_CHECK_HEADERS(pthread.h)
AC_CHECK_HEADERS(pwd.h)
AC_CHECK_HEADERS(semaphore.h)
AC_CHECK_HEADERS(strings.h)
AC_CHECK_HEADERS(synch.h)
AC_CHECK_HEADERS(sys/file.h)
AC_CHECK_HEADERS(sys/msg.h)
AC_CHECK_HEADERS(sys/param.h)
AC_CHECK_HEADERS(sys/resource.h)
AC_CHECK_HEADERS(sys/select.h)
AC_CHECK_HEADERS(sys/socket.h)
AC_CHECK_HEADERS(sys/syscall.h)
AC_CHECK_HEADERS(sys/systeminfo.h)
AC_CHECK_HEADERS(sys/time.h)
AC_CHECK_HEADERS(sys/timeb.h)
AC_CHECK_HEADERS(sys/un.h)
AC_CHECK_HEADERS(sys/utime.h)
AC_CHECK_HEADERS(sys/utsname.h)
AC_CHECK_HEADERS(thread.h)
AC_CHECK_HEADERS(unistd.h)
AC_CHECK_HEADERS(unix.h)
AC_CHECK_HEADERS(utime.h)

AC_CHECK_POLL_H

dnl --------------------------------------------------------
dnl Tests for pointer vs. integer types
dnl These tests REQUIRE as a prerequisite AC_CXX_STATIC_CAST
dnl --------------------------------------------------------

if test $ac_cv_header_pthread_h = yes ; then
  AC_CHECK_POINTER_TYPE(pthread_t, pthread.h)
fi

dnl -------------------------------------------------------
dnl Check for thread support
dnl -------------------------------------------------------

dnl
dnl in auto mode, check whether we use solaris or posix threads
dnl
if test $THREADSUPPORT = auto ; then
  if test $ac_cv_header_synch_h = yes ; then
    THREADSUPPORT="solaris"
  fi
fi
if test $THREADSUPPORT = auto ; then
  if test $ac_cv_header_pthread_h = yes ; then
    THREADSUPPORT="posix"
  fi
fi
if test $THREADSUPPORT = auto ; then
  THREADSUPPORT="no"
fi

dnl
dnl in solaris mode, check for -lthread
dnl

if test $THREADSUPPORT = solaris ; then
  AC_CHECK_LIB(thread, sema_init, [
  ac_tr_lib=HAVE_LIBTHREAD
  AC_DEFINE_UNQUOTED($ac_tr_lib)
  LIBS="-lthread $LIBS"
  ])
fi

if test $THREADSUPPORT = posix ; then
  dnl
  dnl check POSIX MT libraries -lrt and -lpthread.
  dnl OSF/1 re-#defines most of the pthread function names.
  dnl This is why we use pthread_key_create for the test.
  dnl
  AC_CHECK_LIB(pthread, pthread_key_create, [
  ac_tr_lib=HAVE_LIBPTHREAD
  AC_DEFINE_UNQUOTED($ac_tr_lib)
  LIBS="-lpthread $LIBS"
  ])

  AC_CHECK_LIB(rt, sem_init, [
  ac_tr_lib=HAVE_LIBRT
  AC_DEFINE_UNQUOTED($ac_tr_lib)
  LIBS="-lrt $LIBS"
  ], , $LIBS )

  dnl
  dnl check whether the compiler required the -pthread option
  dnl to correctly link code containing posix thread calls.
  dnl This is true on FreeBSD.
  dnl
  AC_CHECK_PTHREAD_OPTION

  dnl
  dnl check whether Posix read/write locks are available
  dnl
  POSIXRWLOCKSAVAILABLE="no"
  AC_CHECK_LIB(pthread, pthread_rwlock_init, [
    AC_DEFINE(HAVE_PTHREAD_RWLOCK, 1, [Define if your system supports POSIX read/write locks.])
    dnl
    dnl we're going to use POSIX threads with read/write locks.
    dnl Linux 2.2.x only declares all prototypes if _XOPEN_SOURCE=500 and _BSD_SOURCE
    dnl OSF/1 requires _XOPEN_SOURCE=500, _XOPEN_SOURCE_EXTENDED, _OSF_SOURCE and _POSIX_C_SOURCE=199506L
    dnl Irix 6.x does not like _XOPEN_SOURCE=500 and _POSIX_C_SOURCE=199506L
    dnl
    POSIXRWLOCKSAVAILABLE="yes"
    case "${host}" in
	mips-sgi-irix6*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT $CFLAGS"
	  ;;
	*-*-openbsd3*)
	  CXXFLAGS="-D_POSIX_C_SOURCE=199506L $CXXFLAGS"
	  CFLAGS="-D_POSIX_C_SOURCE=199506L $CFLAGS"
	  ;;
	*-*-openbsd4*)
	  ;;
	*-*-openbsd5*)
	  ;;
	*-*-freebsd*)
	  ;;
	*-*-netbsdelf2*)
	  ;;
	*-*-netbsd*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_NETBSD_SOURCE -D_BSD_COMPAT $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_NETBSD_SOURCE -D_BSD_COMPAT $CFLAGS"
	  ;;
	*-*-darwin*)
	  dnl On Mac OS X we need to have _DARWIN_C_SOURCE defined to enable UNIX standard API for system headers
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_DARWIN_C_SOURCE $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_DARWIN_C_SOURCE $CFLAGS"
	  ;;
	*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_XOPEN_SOURCE=500 -D_BSD_SOURCE -D_DEFAULT_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_POSIX_C_SOURCE=199506L $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_XOPEN_SOURCE=500 -D_BSD_SOURCE -D_DEFAULT_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_POSIX_C_SOURCE=199506L $CFLAGS"
	  ;;
    esac
  ],
  [
    dnl
    dnl We did not find pthread_rwlock_init in libpthread. Maybe it is somewhere else, e.g. in libc_r on FreeBSD.
    dnl We give it another try by just linking against the default libraries.
    dnl
    AC_MSG_CHECKING(for pthread_rwlock_init in default libraries)
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[extern "C" int pthread_rwlock_init(void *rwlock, void *attr);
      ]] , [[(void) pthread_rwlock_init(NULL, NULL);]])], [
    AC_MSG_RESULT(yes)
    AC_DEFINE(HAVE_PTHREAD_RWLOCK, 1, [Define if your system supports POSIX read/write locks.])
    dnl
    dnl we're going to use POSIX threads with read/write locks.
    dnl Linux 2.2.x only declares all prototypes if _XOPEN_SOURCE=500 and _BSD_SOURCE
    dnl OSF/1 requires _XOPEN_SOURCE=500, _XOPEN_SOURCE_EXTENDED, _OSF_SOURCE and _POSIX_C_SOURCE=199506L
    dnl Irix 6.x does not like _XOPEN_SOURCE=500 and _POSIX_C_SOURCE=199506L
    dnl
    POSIXRWLOCKSAVAILABLE="yes"
    case "${host}" in
	mips-sgi-irix6*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT $CFLAGS"
	  ;;
	*-*-openbsd3*)
	  CXXFLAGS="-D_POSIX_C_SOURCE=199506L $CXXFLAGS"
	  CFLAGS="-D_POSIX_C_SOURCE=199506L $CFLAGS"
	  ;;
	*-*-openbsd4*)
	  ;;
	*-*-openbsd5*)
	  ;;
	*-*-freebsd*)
	  ;;
	*-*-netbsdelf2*)
	  ;;
	*-*-netbsd*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_NETBSD_SOURCE -D_BSD_COMPAT $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_NETBSD_SOURCE -D_BSD_COMPAT $CFLAGS"
	  ;;
	*-*-darwin*)
	  dnl On Mac OS X we need to have _DARWIN_C_SOURCE source defined to enable UNIX standard API for system headers
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_DARWIN_C_SOURCE $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_BSD_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_DARWIN_C_SOURCE $CFLAGS"
	  ;;
	*)
	  CXXFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_XOPEN_SOURCE=500 -D_BSD_SOURCE -D_DEFAULT_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_POSIX_C_SOURCE=199506L $CXXFLAGS"
	  CFLAGS="-D_XOPEN_SOURCE_EXTENDED -D_XOPEN_SOURCE=500 -D_BSD_SOURCE -D_DEFAULT_SOURCE -D_BSD_COMPAT -D_OSF_SOURCE -D_POSIX_C_SOURCE=199506L $CFLAGS"
	  ;;
    esac
    ], AC_MSG_RESULT(no))
  ]
  )
else
  dnl
  dnl Even if support for POSIX threads is not enabled, check for library -lrt,
  dnl since it is also required for IPC (inter-process communication).
  dnl
  AC_CHECK_LIB(rt, mq_open, [
  ac_tr_lib=HAVE_LIBRT
  AC_DEFINE_UNQUOTED($ac_tr_lib)
  LIBS="-lrt $LIBS"
  ], , $LIBS )
fi

AC_MSG_CHECKING(multi-thread support)
case "$THREADSUPPORT" in
  solaris)
    AC_MSG_RESULT([yes, solaris threads])
    CXXFLAGS="-D_REENTRANT $CXXFLAGS"
    CFLAGS="-D_REENTRANT $CFLAGS"
    AC_DEFINE(WITH_THREADS, 1, [Define if we are compiling with any type of multi-thread support.])
    ;;
  posix)
    if test $POSIXRWLOCKSAVAILABLE = yes ; then
      AC_MSG_RESULT([yes, posix threads with rwlock])
    else
      AC_MSG_RESULT([yes, posix threads without rwlock])
    fi
    CXXFLAGS="-D_REENTRANT $CXXFLAGS"
    CFLAGS="-D_REENTRANT $CFLAGS"
    AC_DEFINE(WITH_THREADS, 1, [Define if we are compiling with any type of multi-thread support.])
    ;;
  *)
    AC_MSG_RESULT(none)
    ;;
esac

dnl -------------------------------------------------------
dnl Check for LFS support
dnl -------------------------------------------------------

if test $LFSSUPPORT = auto -o $LFSSUPPORT = lfs64; then
  AC_LFS64
  if test $ac_cv_lfs64_support = yes ; then
    LFSSUPPORT="lfs64"
  fi
fi

if test $LFSSUPPORT = auto -o $LFSSUPPORT = lfs; then
  MY_AC_SYS_LARGEFILE
fi

dnl ------------------------------------------------------------
dnl Check for typedefs, structures, and compiler characteristics
dnl ------------------------------------------------------------

AC_TYPEDEF(ssize_t, long)
AC_TYPEDEF(pid_t, int)
AC_CHECK_SIZEOF(long)
AC_MY_SYMBOL_EXISTS([__FUNCTION__])
AC_MY_SYMBOL_EXISTS([__PRETTY_FUNCTION__])
AC_MY_SYMBOL_EXISTS([__func__])

dnl -------------------------------------------------------
dnl Check for prototypes
dnl -------------------------------------------------------
dnl
dnl The following AC_CHECK_* macros _must_ have corresponding entries in
dnl the acconfig.h file.  This is because the macros are specific to the
dnl DCMTK project and are not supported by GNU autoheader.

AC_CHECK_PROTOTYPE(_stricmp, string.h)
AC_CHECK_PROTOTYPE(gethostbyname_r, libc.h unistd.h stdlib.h netdb.h)
AC_CHECK_PROTOTYPE(gethostbyaddr_r, libc.h unistd.h stdlib.h netdb.h)
AC_CHECK_PROTOTYPE(gethostid, libc.h unistd.h stdlib.h netdb.h)
AC_CHECK_PROTOTYPE(strerror_r, string.h)
if test $ac_cv_prototype_strerror_r = yes ; then
AC_CHECK_CHARP_STRERROR_R(string.h)
fi
AC_CHECK_PROTOTYPE(gettimeofday, sys/time.h unistd.h)
AC_CHECK_PROTOTYPE(strcasecmp, string.h)


dnl -------------------------------------------------------
dnl Check for the usage of standard C++ headers
dnl -------------------------------------------------------

AC_CHECK_TRY_COMPILE(std::vsnprintf, HAVE_PROTOTYPE_STD__VSNPRINTF, [#include <cstdarg>
#include <cstdio>], [char buf[256]; va_list ap; std::vsnprintf(buf, 0, "", ap);])


dnl -------------------------------------------------------
dnl Check whether to load a default dictionary
dnl -------------------------------------------------------

AC_MSG_CHECKING(whether to enable default dictionary)
AC_ARG_ENABLE(default-dict,
[  --enable-default-dict=TYPE
                          enable default dictionary and specify type
                          (external=default/builtin)
  --disable-default-dict  disable default dictionary],
[ case "$enableval" in
  external|yes)
    AC_MSG_RESULT([yes, type=external])
    AC_DEFINE(DCM_DICT_DEFAULT, 2, [Define the type of default dictionary that we want to use: \
       Do not load any default dictionary on startup (0), \
       load builtin dictionary on startup (1), or \
       load external (i.e. file-based) dictionary on startup (2).])
    ;;
  builtin)
    AC_MSG_RESULT([yes, type=builtin])
    AC_DEFINE(DCM_DICT_DEFAULT, 1, [Define the type of default dictionary that we want to use: \
       Do not load any default dictionary on startup (0), \
       load builtin dictionary on startup (1), or \
       load external (i.e. file-based) dictionary on startup (2).])
    ;;
  no)
    AC_MSG_RESULT(no)
    AC_DEFINE(DCM_DICT_DEFAULT, 0, [Define the type of default dictionary that we want to use: \
       Do not load any default dictionary on startup (0), \
       load builtin dictionary on startup (1), or \
       load external (i.e. file-based) dictionary on startup (2).])
    ;;
  esac ],
  AC_MSG_RESULT(yes)
  AC_DEFINE(DCM_DICT_DEFAULT, 2, [Define the type of default dictionary that we want to use: \
       Do not load any default dictionary on startup (0), \
       load builtin dictionary on startup (1), or \
       load external (i.e. file-based) dictionary on startup (2).])
)


dnl ----------------------------------------------------------
dnl Check whether to evaluate DCMDICTPATH environment variable
dnl ----------------------------------------------------------

AC_MSG_CHECKING(whether to evaluate DCMDICTPATH environment variable)
AC_ARG_ENABLE(dcmdictpath,
[  --enable-dcmdictpath    enable DCMDICTPATH environment variable (default)
  --disable-dcmdictpath   disable DCMDICTPATH environment variable],
[ case "$enableval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(DCM_DICT_USE_DCMDICTPATH, 1, [Define whether dictionaries defined through DCMDICTPATH environment variable should be loaded.])
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
  AC_MSG_RESULT(yes)
  AC_DEFINE(DCM_DICT_USE_DCMDICTPATH, 1, [Define whether dictionaries defined through DCMDICTPATH environment variable should be loaded.])
)


dnl -------------------------------------------------------
dnl Check for Private Tag support
dnl -------------------------------------------------------

AC_MSG_CHECKING(whether to enable private tag dictionary)
AC_ARG_ENABLE(private-tags,
[  --enable-private-tags   enable private tag dictionary
  --disable-private-tags  don't enable private tag dictionary (default)],
[ case "$enableval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(ENABLE_PRIVATE_TAGS, 1, [Define if we are compiling for enabling external private tag dictionary.])
    AC_DEFINE_UNQUOTED(DCM_DICT_DEFAULT_PATH, "${DATA_DIR}/dicom.dic:${DATA_DIR}/private.dic", [Define the default data dictionary path for the dcmdata library package.])
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
  AC_MSG_RESULT(no)
)


dnl -------------------------------------------------------
dnl Check for OpenSSL support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([openssl], [OpenSSL])

AC_MSG_CHECKING([whether to include OpenSSL support])
AH_TEMPLATE(WITH_OPENSSL, [Define if we are compiling with OpenSSL support.])
OPENSSL_WORKS=""
AC_ARG_WITH(openssl,
[AS_HELP_STRING([--with-openssl], [include OpenSSL support (default: auto)])
AS_HELP_STRING([--without-openssl], [don't include OpenSSL support])],
[ case "$withval" in
  yes)
      AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <openssl/ssl.h>]], [[
#if OPENSSL_VERSION_NUMBER < 0x10101000L
#error OpenSSL too old
#endif
]])],
   [ AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_OPENSSL)
    OPENSSL_WORKS="yes"
    OPENSSLLIBS="-lssl -lcrypto $OPENSSLLIBS" ],
   [ AC_MSG_RESULT(no - DCMTK requires OpenSSL version 1.1.1 or newer)] )
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  LIBS="$LIBS -lssl -lcrypto $OPENSSLLIBS"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <openssl/ssl.h>]], [[(void) TLS_method()]])],
    [
      AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <openssl/ssl.h>]], [[
#if OPENSSL_VERSION_NUMBER < 0x10101000L
#error OpenSSL too old
#endif
]])],
      [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_OPENSSL)
      OPENSSL_WORKS="yes"
      OPENSSLLIBS="-lssl -lcrypto $OPENSSLLIBS" ],
      [ AC_MSG_RESULT(no - DCMTK requires OpenSSL version 1.1.1 or newer)] )],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"] )

if test "$OPENSSL_WORKS" = "yes"; then

dnl the following header files are only checked for AC_CHECK_EXT_LIB_PROTOTYPE
AC_CHECK_HEADER(openssl/evp.h)
AC_CHECK_HEADER(openssl/rand.h)
AC_CHECK_HEADER(openssl/ssl.h)
AC_CHECK_HEADERS(openssl/provider.h)

dnl test presence of functions, constants and macros needed for the dcmtls module
AC_CHECK_EXT_LIB_COMPILES(NID_dsa_with_SHA512, OpenSSL, openssl/obj_mac.h, [NID_dsa_with_SHA512])
AC_CHECK_EXT_LIB_COMPILES(NID_ecdsa_with_SHA3_256, OpenSSL, openssl/obj_mac.h, [NID_ecdsa_with_SHA3_256])
AC_CHECK_EXT_LIB_COMPILES(NID_sha512_256WithRSAEncryption, OpenSSL, openssl/obj_mac.h, [NID_sha512_256WithRSAEncryption])
AC_CHECK_EXT_LIB_PROTOTYPE(RAND_egd, OpenSSL, openssl/rand.h)
AC_CHECK_EXT_LIB_PROTOTYPE(SSL_CTX_set0_tmp_dh_pkey, OpenSSL, openssl/ssl.h)
AC_CHECK_EXT_LIB_COMPILES(SSL_CTX_set1_sigalgs, OpenSSL, openssl/ssl.h, [SSL_CTX_set1_sigalgs(0,0,0)])
AC_CHECK_EXT_LIB_COMPILES(TLS1_TXT_ECDHE_ECDSA_WITH_AES_256_CCM_8, OpenSSL, openssl/ssl.h, [TLS1_TXT_ECDHE_ECDSA_WITH_AES_256_CCM_8])
AC_CHECK_EXT_LIB_COMPILES(TLS1_TXT_ECDHE_ECDSA_WITH_CAMELLIA_256_GCM_SHA384, OpenSSL, openssl/ssl.h, [TLS1_TXT_ECDHE_ECDSA_WITH_CAMELLIA_256_GCM_SHA384])
AC_CHECK_EXT_LIB_COMPILES(TS_VERIFY_CTX_SET0_STORE, OpenSSL, openssl/ts.h, [TS_VERIFY_CTX_set0_store(0,0)])
AC_CHECK_EXT_LIB_COMPILES(X509_CHECK_CERTIFICATE_TIMES, OpenSSL, openssl/x509.h, [X509_check_certificate_times(0,0,0)])

dnl test presence of functions, constants and macros needed for the dcmsign module
AC_CHECK_EXT_LIB_COMPILES(ASN1_STRING_GET_LENGTH, OpenSSL, openssl/asn1.h, [ASN1_STRING_get_length(0)])
AC_CHECK_EXT_LIB_COMPILES(ASN1_STRING_SET1_DATA, OpenSSL, openssl/asn1.h, [ASN1_STRING_set1_data(0,0,0)])
AC_CHECK_EXT_LIB_PROTOTYPE(EVP_PKEY_get_group_name, OpenSSL, openssl/evp.h)
AC_CHECK_EXT_LIB_PROTOTYPE(OSSL_PROVIDER_load, OpenSSL, openssl/provider.h)

dnl check if type EVP_MD_CTX is defined as typedef for "struct evp_md_ctx_st" (new) or "struct env_md_ctx_st" (old)
AC_MSG_CHECKING(whether OpenSSL defines the new typedef of EVP_MD_CTX as struct evp_md_ctx_st)
AH_TEMPLATE(HAVE_OPENSSL_DECLARATION_NEW_EVP_MD_CTX, [Define if OpenSSL provides the new typedef EVP_MD_CTX defined as struct evp_md_ctx_st.])
 AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <openssl/evp.h>]],
  [[struct evp_md_ctx_st *a; EVP_MD_CTX *b=a]])],
  [ AC_MSG_RESULT(yes)
    AC_DEFINE(HAVE_OPENSSL_DECLARATION_NEW_EVP_MD_CTX) ],
  [AC_MSG_RESULT(no)])
fi


dnl ---------------------------------------------------------------
dnl Check for libjpeg, which is needed by libtiff on some platforms
dnl ---------------------------------------------------------------

JPEGLIBS=""
AC_CHECK_LIB(jpeg, jpeg_set_defaults,[
JPEGLIBS="-ljpeg"
])
if test $ac_cv_lib_jpeg_jpeg_set_defaults = no ; then
AC_CHECK_LIB(jpeg, jSetDefaults,[
JPEGLIBS="-ljpeg"
])
fi


dnl -------------------------------------------------------
dnl Check for zlib support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([zlib])

ZLIBLIBS=""
AC_MSG_CHECKING(whether to include zlib support)
AH_TEMPLATE(WITH_ZLIB, [Define if we are compiling with zlib support.])
AC_ARG_WITH(zlib,
[AS_HELP_STRING([--with-zlib], [include zlib support (default: auto)])
AS_HELP_STRING([--without-zlib], [don't include zlib support])],
[ case "$withval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_ZLIB)
    ZLIBLIBS="-lz"
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  LIBS="$LIBS -lz"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <zlib.h>]], [[(void) zlibVersion()]])],
    [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_ZLIB)
      ZLIBLIBS="-lz" ],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"] )


dnl -------------------------------------------------------
dnl Check for libtiff support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libtiff])

TIFFLIBS=""
AC_MSG_CHECKING(whether to include libtiff support)
AH_TEMPLATE(WITH_LIBTIFF, [Define if we are compiling with libtiff support.])
AC_ARG_WITH(libtiff,
[AS_HELP_STRING([--with-libtiff], [include libtiff support (default: auto)])
AS_HELP_STRING([--without-libtiff], [don't include libtiff support])],
[ case "$withval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_LIBTIFF)
    TIFFLIBS="-ltiff $JPEGLIBS $ZLIBLIBS"
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  LIBS="$LIBS -ltiff $JPEGLIBS $ZLIBLIBS"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <tiffio.h>]], [[(void) TIFFGetVersion()]])],
    [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_LIBTIFF)
      TIFFLIBS="-ltiff $JPEGLIBS $ZLIBLIBS"
    ],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"] )


dnl -------------------------------------------------------
dnl Check for libpng support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libpng])

dnl perform check for <libpng/png.h> only after we have evaluated --with-libpnginc,
dnl and only if <png.h> is not available (prefer the header file from that directory)
AC_CHECK_HEADER(png.h, [], [AC_CHECK_HEADERS(libpng/png.h)])

PNGLIBS=""
AC_MSG_CHECKING(whether to include libpng support)
AH_TEMPLATE(WITH_LIBPNG, [Define if we are compiling with libpng support.])
AC_ARG_WITH(libpng,
[AS_HELP_STRING([--with-libpng], [include libpng support (default: auto)])
AS_HELP_STRING([--without-libpng], [don't include libpng support])],
[ case "$withval" in
  yes)
    if test "x$ZLIBLIBS" != x; then
        AC_MSG_RESULT(yes)
        AC_DEFINE(WITH_LIBPNG)
        PNGLIBS="-lpng"
    else
        AC_MSG_RESULT(no because libpng requires zlib)
    fi
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ if test "x$ZLIBLIBS" != x; then
      SAVELIBS="$LIBS"
      LIBS="$LIBS -lpng $ZLIBLIBS"

      AC_LINK_IFELSE([AC_LANG_PROGRAM([[#ifdef HAVE_LIBPNG_PNG_H
#include <libpng/png.h>
#else
#include <png.h>
#endif]], [[(void) png_access_version_number()]])],
        [ AC_MSG_RESULT(yes)
          AC_DEFINE(WITH_LIBPNG)
          PNGLIBS="-lpng" ],
        [AC_MSG_RESULT(no)])

      LIBS="$SAVELIBS"
  else
      AC_MSG_RESULT(no because libpng requires zlib)
  fi
] )


dnl -------------------------------------------------------
dnl Check for libxml support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libxml])

LIBXMLCFLAGS=`xml2-config --cflags 2>/dev/null`
dnl use -isystem (if supported) so that "make dependencies" ignores the libxml headers
if test "$GXX" = yes; then
  LIBXMLCFLAGS=`echo "$LIBXMLCFLAGS" | sed -e 's/^-I/-isystem /' -e 's/ -I/ -isystem /g'`
fi
LIBXMLLIBS=`xml2-config --libs 2>/dev/null`

XMLLIBS=""
use_libxml=no
AC_MSG_CHECKING(whether to include libxml support)
AH_TEMPLATE(WITH_LIBXML, [Define if we are compiling with libxml support.])
AC_ARG_WITH(libxml,
[AS_HELP_STRING([--with-libxml], [include libxml support (default: auto)])
AS_HELP_STRING([--without-libxml], [don't include libxml support])],
[ case "$withval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_LIBXML)
    XMLLIBS=$LIBXMLLIBS
    use_libxml=yes
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  SAVECXXFLAGS="$CXXFLAGS"
  LIBS="$LIBS $LIBXMLLIBS"
  CXXFLAGS="$LIBXMLCFLAGS $CXXFLAGS"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <libxml/parser.h>]], [[(void) xmlInitParser()]])],
    [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_LIBXML)
      XMLLIBS=$LIBXMLLIBS
      use_libxml=yes ],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"
  CXXFLAGS="$SAVECXXFLAGS"] )

dnl only use the compiler flags for libxml if support is enabled
if test "$use_libxml" = yes; then
  CXXFLAGS="$LIBXMLCFLAGS $CXXFLAGS"
  CFLAGS="$LIBXMLCFLAGS $CFLAGS"
fi

dnl -------------------------------------------------------
dnl Check for libwrap (TCP wrapper) support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libwrap])

TCPWRAPPERLIBS=""
AC_MSG_CHECKING(whether to include libwrap support)
AH_TEMPLATE(WITH_TCPWRAPPER, [Define if we are compiling with libwrap (TCP wrapper) support.])
AC_ARG_WITH(libwrap,
[AS_HELP_STRING([--with-libwrap], [include libwrap support (default: auto)])
AS_HELP_STRING([--without-libwrap], [don't include libwrap support])],
[ case "$withval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_TCPWRAPPER)
    TCPWRAPPERLIBS="-lwrap"
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  LIBS="-lwrap $LIBS"
  AC_LINK_IFELSE(
    [AC_LANG_PROGRAM([[#ifdef __cplusplus
    extern "C" {
    #endif
    /* on some platforms, tcpd.h needs stdio.h */
    #include <stdio.h>
    /* on some platforms, tcpd.h needs sys/types.h */
    #include <sys/types.h>
    #include <tcpd.h>
    #ifdef __cplusplus
    }
    #endif
    int deny_severity = 0;
    int allow_severity = 0;]], [[struct request_info r; (void) hosts_access(&r)]])],
    [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_TCPWRAPPER)
    TCPWRAPPERLIBS="-lwrap" ],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"] )


dnl -------------------------------------------------------
dnl Check for OpenJPEG support
dnl -------------------------------------------------------

AC_MY_OPENJPEG_PATH()

AC_MSG_CHECKING(whether to include OpenJPEG support)
AH_TEMPLATE(WITH_OPENJPEG, [Define if we are compiling with OpenJPEG support (only affects the dcmjp2k extension module)])
AC_ARG_WITH(openjpeg,
[AS_HELP_STRING([--with-openjpeg], [include OpenJPEG support (default: auto)])
AS_HELP_STRING([--without-openjpeg], [don't include OpenJPEG support])],
[ case "$withval" in
  yes)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_OPENJPEG)
    OPENJPEGLIBS="-lopenjp2 $OPENJPEGLIBS"
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
[ SAVELIBS="$LIBS"
  LIBS="-lopenjp2 $OPENJPEGLIBS $LIBS"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <openjpeg.h>]], [[(void) opj_version()]])],
    [ AC_MSG_RESULT(yes)
      AC_DEFINE(WITH_OPENJPEG)
    OPENJPEGLIBS="-lopenjp2 $OPENJPEGLIBS" ],
    [AC_MSG_RESULT(no)])
  LIBS="$SAVELIBS"] )


dnl -------------------------------------------------------
dnl Check for JasPer support
dnl -------------------------------------------------------

AC_MSG_CHECKING(whether to include JasPer support)

AC_ARG_ENABLE(jasper,
[  --enable-jasper         include JasPer support (default)
  --disable-jasper        don't include JasPer support],
[ case "$enableval" in
  no)
    AC_MSG_RESULT(no)
    ;;
  *)
    AC_MSG_RESULT(yes)
    AC_DEFINE(WITH_JASPER)
    ;;
  esac ],
  AC_MSG_RESULT(yes)
  AC_DEFINE(WITH_JASPER, 1, [Define if we are compiling with JasPer support (only affects the dcmjp2k extension module)])
)

dnl -------------------------------------------------------
dnl Check for libsndfile support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libsndfile])

SNDFILELIBS=""
AC_MSG_CHECKING(whether to include libsndfile support)
AH_TEMPLATE(WITH_SNDFILE, [Define if we are compiling with libsndfile support.])
AC_ARG_WITH(libsndfile,
  [AS_HELP_STRING([--with-libsndfile], [include libsndfile support (default: no)])
AS_HELP_STRING([--without-libsndfile], [don't include libsndfile support])],
  [ case "$withval" in
    yes)
      SAVELIBS="$LIBS"
      LIBS="$LIBS -lsndfile"
      AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <sndfile.h>]], [[char buffer [128]; sf_command (NULL, SFC_GET_LIB_VERSION, buffer, sizeof (buffer));]])],
        [ AC_MSG_RESULT(yes)
          AC_DEFINE(WITH_SNDFILE)
          SNDFILELIBS="-lsndfile" ],
        [ AC_MSG_RESULT(no) ])
      LIBS="$SAVELIBS"
      ;;
    *)
      AC_MSG_RESULT(no)
      ;;
    esac ],
  [ AC_MSG_RESULT(no) ]
)


dnl -------------------------------------------------------
dnl Check for libiconv support
dnl -------------------------------------------------------

AC_MY_LIB_PATH([libiconv])
WITH_LIBICONV=no
ICONVLIBS=""
AC_MSG_CHECKING(whether to include libiconv support)
AH_TEMPLATE(WITH_LIBICONV, [Define if we are compiling with libiconv support.])
AC_ARG_WITH(libiconv,
[AS_HELP_STRING([--with-libiconv], [include libiconv support (default: auto)])
AS_HELP_STRING([--without-libiconv], [don't include libiconv support])],
[],
[ with_libiconv=yes ])
dnl always check whether libiconv is available, even if "--with-libiconv" is given
AS_IF([test "$with_libiconv" = "yes"],
[ SAVELIBS="$LIBS"
  LIBS="$LIBS -liconv -lcharset"
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <iconv.h>]], [[iconv_t cd = iconv_open("", ""); iconv(cd, 0, 0, 0, 0); iconv_close(cd);]])],
    [ WITH_LIBICONV=yes
      AC_DEFINE(WITH_LIBICONV)
      ICONVLIBS="-liconv -lcharset" ])
  LIBS="$SAVELIBS"] )
AC_MSG_RESULT($WITH_LIBICONV)

AC_MSG_CHECKING(whether the second argument to iconv() is const)
AH_TEMPLATE(LIBICONV_SECOND_ARGUMENT_CONST, [Define if the second argument to iconv() is const.])
SAVELIBS="$LIBS"
LIBS="$LIBS $ICONVLIBS"
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <iconv.h>]], [[iconv_t cd = iconv_open("", ""); const char *in = 0; iconv(cd, &in, 0, 0, 0); iconv_close(cd);]])],
  [ AC_MSG_RESULT(yes)
    AC_DEFINE(LIBICONV_SECOND_ARGUMENT_CONST) ],
  [AC_MSG_RESULT(no)])
LIBS="$SAVELIBS"

dnl -------------------------------------------------------
dnl Check for iconv inside C standard library
dnl -------------------------------------------------------

WITH_STDLIBC_ICONV=no
AC_MSG_CHECKING(whether the C standard library provides iconv functionality)
SAVELIBS="$LIBS"
LIBS=""
AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <iconv.h>]], [[iconv_t cd=iconv_open("","");iconv(cd,0,0,0,0);iconv_close(cd);]])],
    [WITH_STDLIBC_ICONV=yes])
AC_MSG_RESULT($WITH_STDLIBC_ICONV)
LIBS="$SAVELIBS"

dnl -------------------------------------------------------
dnl Check for character set conversion support
dnl -------------------------------------------------------

AH_VERBATIM([DCMTK_CHARSET_CONVERSION_CONSTANTS], [/* character set conversion constants. */
#define DCMTK_CHARSET_CONVERSION_ICONV 2
#define DCMTK_CHARSET_CONVERSION_STDLIBC_ICONV 3
#define DCMTK_CHARSET_CONVERSION_OFICONV 4

/* LFS mode constants. */
#define DCMTK_LFS 1
#define DCMTK_LFS64 2])

CHARCONVINCLUDES=""
CHARCONVLIBS=""

AC_DEFUN([AC_CHOOSE_CHARSET_OFICONV],
[
    AC_MSG_RESULT([yes, type=oficonv])
    DCMTK_ENABLE_CHARSET_CONVERSION="DCMTK_CHARSET_CONVERSION_OFICONV"
])

AC_DEFUN([AC_CHOOSE_CHARSET_LIBICONV],
[
    AC_MSG_RESULT([yes, type=libiconv])
    if test "$WITH_LIBICONV" != "yes"; then
      AC_MSG_ERROR([libiconv selected with --enable-charconv, but not available])
    fi
    CHARCONVLIBS="$ICONVLIBS"
    DCMTK_ENABLE_CHARSET_CONVERSION="DCMTK_CHARSET_CONVERSION_ICONV"
])

AC_DEFUN([AC_CHOOSE_CHARSET_STDLIBC_ICONV],
[
    AC_MSG_RESULT([yes, type=stdlibc])
    if test "$WITH_STDLIBC_ICONV" != "yes"; then
      AC_MSG_ERROR([stdlibc selected with --enable-charconv, but iconv not available])
    fi
    DCMTK_ENABLE_CHARSET_CONVERSION="DCMTK_CHARSET_CONVERSION_STDLIBC_ICONV"
])

AC_DEFUN([AC_CHOOSE_CHARSET_IMPL],
[
dnl disabled automatic detection, now always choose "oficonv" as a default
dnl
dnl if test "$WITH_LIBICONV" = "yes"; then
dnl     AC_CHOOSE_CHARSET_LIBICONV()
dnl elif test "$WITH_STDLIBC_ICONV" = "yes"; then
dnl     AC_CHOOSE_CHARSET_STDLIBC_ICONV()
dnl else
dnl     AC_MSG_RESULT(no)
dnl fi

  AC_CHOOSE_CHARSET_OFICONV()
])

AC_MSG_CHECKING(fixed iconv conversion flags)
if test "$WITH_STDLIBC_ICONV" != "yes"; then
    SAVELIBS="$LIBS"
    LIBS="$LIBS $ICONVLIBS"
fi
AC_RUN_IFELSE(
    [AC_LANG_SOURCE([[#include "tests/iconv.cc"]])],
    [
        AC_DEFINE_UNQUOTED(DCMTK_FIXED_ICONV_CONVERSION_FLAGS, [`./conftest$EXEEXT`], [Try to define the iconv behavior as conversion flags.])
        AC_MSG_RESULT()
    ],
    [AC_MSG_RESULT([unknown])]
)
if test "$WITH_STDLIBC_ICONV" != "yes"; then
    LIBS="$SAVELIBS"
fi

if test "$WITH_STDLIBC_ICONV" = "yes"; then
    AC_MSG_CHECKING([whether iconv_open() accepts "" as an argument])
    AC_RUN_IFELSE(
        [AC_LANG_SOURCE([[#include "tests/lciconv.cc"]])],
        [
            AC_DEFINE(DCMTK_STDLIBC_ICONV_HAS_DEFAULT_ENCODING, 1, [Define if iconv_open() accepts "" as an argument.])
            AC_MSG_RESULT(yes)
        ],
        [AC_MSG_RESULT(no)]
    )
fi

AC_MSG_CHECKING(whether to enable character set conversion support)
AC_ARG_ENABLE(charconv,
[  --enable-charconv=TYPE  enable character set conversion support
                          (libiconv/stdlibc/oficonv=default)
  --disable-charconv      disable character set conversion support],
[ case "$enableval" in
  yes)
    AC_CHOOSE_CHARSET_IMPL()
    ;;
  oficonv)
    AC_CHOOSE_CHARSET_OFICONV()
    ;;
  libiconv)
    AC_CHOOSE_CHARSET_LIBICONV()
    ;;
  stdlibc)
    AC_CHOOSE_CHARSET_STDLIBC_ICONV()
    ;;
  no)
    AC_MSG_RESULT(no)
    ;;
  *)
    AC_CHOOSE_CHARSET_IMPL()
    ;;
  esac ],
  [AC_CHOOSE_CHARSET_IMPL()]
)

AC_SUBST(CHARCONVINCLUDES)
AC_SUBST(CHARCONVLIBS)

if [[ ! -z "$DCMTK_ENABLE_CHARSET_CONVERSION" ]]; then
  AC_DEFINE_UNQUOTED(DCMTK_ENABLE_CHARSET_CONVERSION,
    [$DCMTK_ENABLE_CHARSET_CONVERSION],
    [Define to select character set conversion implementation.])
fi

AC_MSG_CHECKING(whether to embed oficonv data files into oficonv library)
AC_ARG_ENABLE(builtin-oficonv,
[  --enable-builtin-oficonv
                          enable builtin oficonv data files
  --disable-builtin-oficonv
                          disable builtin oficonv data files (default)],
[ case "$enableval" in
  yes)
    AC_DEFINE(DCMTK_ENABLE_BUILTIN_OFICONV_DATA, 1, [Define to embed oficonv data files into oficonv library.])
    AC_MSG_RESULT(yes)
    ;;
  *)
    AC_MSG_RESULT(no)
    ;;
  esac ],
  AC_MSG_RESULT(no)
)


dnl -------------------------------------------------------
dnl Check for Graphviz (dot) for the HTML documentation
dnl -------------------------------------------------------

DOXYGEN_HAVE_DOT=NO
DOXYGEN_DOT_PATH=""
AC_ARG_WITH(graphviz,
[AS_HELP_STRING([--with-graphviz], [use Graphviz (dot) for diagrams in HTML documentation (default: auto)])
AS_HELP_STRING([--without-graphviz], [don't use Graphviz for HTML documentation])],
[], [with_graphviz=auto])
if test "$with_graphviz" != "no"; then
  AC_PATH_PROG(DOT, dot)
  if test -n "$DOT"; then
    DOXYGEN_HAVE_DOT=YES
    DOXYGEN_DOT_PATH=`dirname "$DOT"`
  elif test "$with_graphviz" = "yes"; then
    AC_MSG_WARN([Graphviz (dot) not found, diagrams in HTML documentation are disabled])
  fi
fi
AC_MSG_CHECKING(whether to use Graphviz for HTML documentation)
if test "$DOXYGEN_HAVE_DOT" = "YES"; then
  AC_MSG_RESULT(yes)
else
  AC_MSG_RESULT(no)
fi
AC_SUBST(DOXYGEN_HAVE_DOT)
AC_SUBST(DOXYGEN_DOT_PATH)


dnl -------------------------------------------------------
dnl C++ language version (C++11 or newer)
dnl -------------------------------------------------------

AC_MSG_CHECKING(which C++ language version to use)
AC_ARG_ENABLE(cxx-standard,
[AS_HELP_STRING([--enable-cxx-standard=VERSION], [use C++ language version (11/14/17/20, default: 11)])],
[ case "$enableval" in
    11|14|17|20)
      CXX_STANDARD=$enableval
      ;;
    *)
      AC_MSG_RESULT(invalid)
      AC_MSG_ERROR([invalid value "$enableval" for --enable-cxx-standard (use 11, 14, 17 or 20)])
      ;;
  esac ],
[ CXX_STANDARD=11 ])
AC_MSG_RESULT([C++$CXX_STANDARD])

AC_MSG_CHECKING(whether to enable compiler-specific C++ language extensions)
AC_ARG_ENABLE(cxx-extensions,
[AS_HELP_STRING([--enable-cxx-extensions], [enable C++ language extensions (e.g. gnu++11)])
AS_HELP_STRING([--disable-cxx-extensions], [disable C++ language extensions (default)])],
[ case "$enableval" in
    yes|no)
      CXX_EXTENSIONS=$enableval
      ;;
    *)
      AC_MSG_RESULT(invalid)
      AC_MSG_ERROR([invalid value "$enableval" for --enable-cxx-extensions (use yes or no)])
      ;;
  esac ],
[ CXX_EXTENSIONS=no ])
AC_MSG_RESULT([$CXX_EXTENSIONS])

dnl check whether the compiler supports the selected version (with the
dnl required compiler flag, either with or without language extensions)
dnl and define HAVE_CXX11 etc. up to this version
case "$CXX_STANDARD" in
  11)
    if test "$CXX_EXTENSIONS" = "yes"; then
      AX_CXX_COMPILE_STDCXX([11], [ext], [mandatory])
    else
      AX_CXX_COMPILE_STDCXX([11], [noext], [mandatory])
    fi
    ;;
  14)
    if test "$CXX_EXTENSIONS" = "yes"; then
      AX_CXX_COMPILE_STDCXX([14], [ext], [mandatory])
    else
      AX_CXX_COMPILE_STDCXX([14], [noext], [mandatory])
    fi
    AC_DEFINE(HAVE_CXX11)
    ;;
  17)
    if test "$CXX_EXTENSIONS" = "yes"; then
      AX_CXX_COMPILE_STDCXX([17], [ext], [mandatory])
    else
      AX_CXX_COMPILE_STDCXX([17], [noext], [mandatory])
    fi
    AC_DEFINE(HAVE_CXX11)
    AC_DEFINE(HAVE_CXX14)
    ;;
  20)
    if test "$CXX_EXTENSIONS" = "yes"; then
      AX_CXX_COMPILE_STDCXX([20], [ext], [mandatory])
    else
      AX_CXX_COMPILE_STDCXX([20], [noext], [mandatory])
    fi
    AC_DEFINE(HAVE_CXX11)
    AC_DEFINE(HAVE_CXX14)
    AC_DEFINE(HAVE_CXX17)
    ;;
esac

dnl -------------------------------------------------------
dnl Test for some additional functions and keywords
dnl -------------------------------------------------------

AC_CHECK_SYNC_FN([__sync_add_and_fetch],[HAVE_SYNC_ADD_AND_FETCH])
AC_CHECK_SYNC_FN([__sync_sub_and_fetch],[HAVE_SYNC_SUB_AND_FETCH])
AC_CHECK_DEFAULT_CONSTRUCTOR_DETECTION_VIA_SFINAE([HAVE_DEFAULT_CONSTRUCTOR_DETECTION_VIA_SFINAE])


dnl -------------------------------------------------------
dnl Test for some specific function declarations
dnl -------------------------------------------------------

AC_CHECK_TRY_COMPILE([[[deprecated]]], HAVE_CXX14_DEPRECATED_ATTRIBUTE, [[[deprecated]] void some_function();])
AC_CHECK_TRY_COMPILE([[[deprecated("message")]]], HAVE_CXX14_DEPRECATED_ATTRIBUTE_MSG, [[[deprecated("message")]] void some_function();])
AC_CHECK_TRY_COMPILE(__attribute__((deprecated)), HAVE_ATTRIBUTE_DEPRECATED, [__attribute__((deprecated)) void some_function();])
AC_CHECK_TRY_COMPILE(__attribute__((deprecated("message"))), HAVE_ATTRIBUTE_DEPRECATED_MSG, [__attribute__((deprecated("message"))) void some_function();])
AC_CHECK_TRY_COMPILE(__declspec(deprecated), HAVE_DECLSPEC_DEPRECATED, [__declspec(deprecated) void some_function();])
AC_CHECK_TRY_COMPILE(__declspec(deprecated("message")), HAVE_DECLSPEC_DEPRECATED_MSG, [__declspec(deprecated("message")) void some_function();])
AC_CHECK_TRY_COMPILE(static_assert, HAVE_STATIC_ASSERT, [], [static_assert(true, "good");])


dnl -------------------------------------------------------
dnl Test if passwd has the pw_gecos field
dnl -------------------------------------------------------

AC_MSG_CHECKING(whether struct pwd contains the field pw_gecos)
AH_TEMPLATE(HAVE_PASSWD_GECOS, [Define if passwd::pw_gecos is available.])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <pwd.h>]],
  [[&passwd::pw_gecos;]])],
  [ AC_MSG_RESULT(yes)
    AC_DEFINE(HAVE_PASSWD_GECOS) ],
  [AC_MSG_RESULT(no)])


dnl -------------------------------------------------------
dnl Test if SYS_gettid is available
dnl -------------------------------------------------------

AC_MSG_CHECKING(for SYS_gettid in sys/syscall.h)
AH_TEMPLATE(HAVE_SYS_GETTID, [Define if your system has a prototype for gettid.])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <sys/syscall.h>]],
  [[SYS_gettid;]])],
  [ AC_MSG_RESULT(yes)
    AC_DEFINE(HAVE_SYS_GETTID) ],
  [AC_MSG_RESULT(no)])


dnl -------------------------------------------------------
dnl Set optimizer and debug compiler flags
dnl -------------------------------------------------------

CFLAGS="$DEBUGCFLAGS $CFLAGS"
CXXFLAGS="$DEBUGCXXFLAGS $CXXFLAGS"


dnl -------------------------------------------------------
dnl Special definitions for output
dnl -------------------------------------------------------

AC_SUBST(CXXFLAGS)
AC_SUBST(OPENSSLLIBS)
AC_SUBST(TIFFLIBS)
AC_SUBST(PNGLIBS)
AC_SUBST(MATHLIBS)
AC_SUBST(ZLIBLIBS)
AC_SUBST(XMLLIBS)
AC_SUBST(TCPWRAPPERLIBS)
AC_SUBST(SNDFILELIBS)
AC_SUBST(ICONVLIBS)
AC_SUBST(OPENJPEGLIBS)
AC_SUBST(DEBUG)

AC_CONFIG_FILES([Makefile.def Makefile])
AC_OUTPUT

dnl disabled: AC_ARG_PROGRAM
