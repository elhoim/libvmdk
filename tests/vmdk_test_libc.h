/*
 * C library functions for testing
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _VMDK_TEST_LIBC_H )
#define _VMDK_TEST_LIBC_H

#include <common.h>

#if defined( __cplusplus )
extern "C" {
#endif

/* The C library function tests require memory tests, dlsym and the GNU C library,
 * and cannot be used in combination with DLLs or CygWin
 */
#if defined( HAVE_MEMORY_TESTS ) && defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && defined( __gnu_linux__ )
#if !defined( LIBVMDK_DLL_IMPORT ) && !defined( __CYGWIN__ )

#define HAVE_VMDK_TEST_LIBC	1

#endif /* !defined( LIBVMDK_DLL_IMPORT ) && !defined( __CYGWIN__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) && defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && defined( __gnu_linux__ ) */

#if defined( HAVE_VMDK_TEST_LIBC )

extern int vmdk_test_close_attempts_before_fail;

extern int vmdk_test_setvbuf_attempts_before_fail;

extern int vmdk_test_signal_attempts_before_fail;

extern int vmdk_test_fclose_attempts_before_fail;

extern int vmdk_test_localeconv_attempts_before_fail;

#if defined( HAVE_CLOCK_GETTIME )
extern int vmdk_test_clock_gettime_attempts_before_fail;
#endif

#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VMDK_TEST_LIBC_H ) */

