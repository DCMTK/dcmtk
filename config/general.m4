dnl This file is included into configure.in and confmod.in

dnl Get configuration directory
AC_PROG_MAKE_SET
AC_PREFIX_DEFAULT(/usr/local)
common_makefile=Makefile.def
AC_SUBST(common_makefile)
