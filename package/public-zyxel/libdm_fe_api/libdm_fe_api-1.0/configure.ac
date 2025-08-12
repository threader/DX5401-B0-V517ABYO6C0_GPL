#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

m4_define([package_major_version],    [1])
m4_define([package_patch_version],    [0])
m4_define([package_minor_version],    [0])

AC_PREREQ([2.69])
AC_INIT([libdm_fe_api], [package_major_version.package_patch_version.package_minor_version], [zyxel])
AC_CONFIG_SRCDIR([dm_fe_api.h])
AC_CONFIG_HEADERS([config.h])
AM_INIT_AUTOMAKE
AM_PROG_LIBTOOL

PACKAGE_MAJOR_VERSION=package_major_version
PACKAGE_MINOR_VERSION=package_minor_version
PACKAGE_PATCH_VERSION=package_patch_version

AC_SUBST(PACKAGE_MAJOR_VERSION)
AC_SUBST(PACKAGE_MINOR_VERSION)
AC_SUBST(PACKAGE_PATCH_VERSION)
# Checks for programs.
AC_PROG_CC

# Checks for libraries.
# FIXME: Replace `main' with a function in `-ljson-c':
AC_CHECK_LIB([json-c], [main])
# FIXME: Replace `main' with a function in `-lzcfg_fe_rdm_access':
AC_CHECK_LIB([zcfg_fe_rdm_access], [main])
# FIXME: Replace `main' with a function in `-lzcfg_fe_rdm_string':
AC_CHECK_LIB([zcfg_fe_rdm_string], [main])
# FIXME: Replace `main' with a function in `-lzcfg_fe_schema':
AC_CHECK_LIB([zcfg_fe_schema], [main])
# FIXME: Replace `main' with a function in `-lzcfg_msg':
AC_CHECK_LIB([zcfg_msg], [main])
# FIXME: Replace `main' with a function in `-lzos':
AC_CHECK_LIB([zos], [main])

# Checks for header files.
AC_CHECK_HEADERS([stdlib.h string.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_CHECK_HEADER_STDBOOL

# Checks for library functions.
AC_CHECK_FUNCS([strchr strncasecmp strrchr strtoul strtoull])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
