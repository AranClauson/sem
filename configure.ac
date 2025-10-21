#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.72])
AC_INIT(sem, 1.0, aran@100acres.us)
AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([sem.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_FILES([Makefile])

# Checks for programs.
AC_PROG_CC

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([fcntl.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_MODE_T

# Checks for library functions.
AC_SEARCH_LIBS([sem_open], [rt pthread], [], [
  AC_MSG_ERROR([unable to find the sem_open() function])
])

AC_OUTPUT
