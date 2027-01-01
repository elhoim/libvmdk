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

#include <common.h>
#include <file_stream.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VMDK_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VMDK_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VMDK_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vmdk_test_libc.h"

#if defined( HAVE_VMDK_TEST_LIBC )

#include <locale.h>
#include <signal.h>
#include <time.h>

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

typedef void (*vmdk_test_signal_handler_t)( int );

static int (*vmdk_test_real_close)(int) = NULL;
int vmdk_test_close_attempts_before_fail = -1;

/* Custom close for testing error cases
 * Returns the result of close or an error value
 */
int close(
     int file_descriptor )
{
	if( vmdk_test_real_close == NULL )
	{
		vmdk_test_real_close = dlsym(
		                        RTLD_NEXT,
		                        "close" );

		if( vmdk_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( vmdk_test_close_attempts_before_fail == 0 )
	{
		vmdk_test_close_attempts_before_fail = -1;

		/* The file descriptor is closed, so that it does not leak
		 */
		vmdk_test_real_close(
		 file_descriptor );

		errno = EIO;

		return( -1 );
	}
	else if( vmdk_test_close_attempts_before_fail > 0 )
	{
		vmdk_test_close_attempts_before_fail--;
	}
	return( vmdk_test_real_close(
	         file_descriptor ) );
}

static int (*vmdk_test_real_setvbuf)(FILE *, char *, int, size_t) = NULL;
int vmdk_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing error cases
 * Returns the result of setvbuf or an error value
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( vmdk_test_real_setvbuf == NULL )
	{
		vmdk_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( vmdk_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( vmdk_test_setvbuf_attempts_before_fail == 0 )
	{
		vmdk_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vmdk_test_setvbuf_attempts_before_fail > 0 )
	{
		vmdk_test_setvbuf_attempts_before_fail--;
	}
	return( vmdk_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

static vmdk_test_signal_handler_t (*vmdk_test_real_signal)(int, vmdk_test_signal_handler_t) = NULL;
int vmdk_test_signal_attempts_before_fail = -1;

/* Custom signal for testing error cases
 * Returns the result of signal or an error value
 */
vmdk_test_signal_handler_t signal(
     int signal_number,
     vmdk_test_signal_handler_t signal_handler )
{
	if( vmdk_test_real_signal == NULL )
	{
		vmdk_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( vmdk_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vmdk_test_signal_attempts_before_fail == 0 )
	{
		vmdk_test_signal_attempts_before_fail = -1;

		errno = EINVAL;

		return( SIG_ERR );
	}
	else if( vmdk_test_signal_attempts_before_fail > 0 )
	{
		vmdk_test_signal_attempts_before_fail--;
	}
	return( vmdk_test_real_signal(
	         signal_number,
	         signal_handler ) );
}

static int (*vmdk_test_real_fclose)(FILE *) = NULL;
int vmdk_test_fclose_attempts_before_fail = -1;

/* Custom fclose for testing error cases
 * Returns the result of fclose or an error value
 */
int fclose(
     FILE *stream )
{
	if( vmdk_test_real_fclose == NULL )
	{
		vmdk_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( vmdk_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vmdk_test_fclose_attempts_before_fail == 0 )
	{
		vmdk_test_fclose_attempts_before_fail = -1;

		/* The stream is not closed, so that it can be closed by a next call
		 */
		errno = EBADF;

		return( EOF );
	}
	else if( vmdk_test_fclose_attempts_before_fail > 0 )
	{
		vmdk_test_fclose_attempts_before_fail--;
	}
	return( vmdk_test_real_fclose(
	         stream ) );
}

static struct lconv *(*vmdk_test_real_localeconv)(void) = NULL;
int vmdk_test_localeconv_attempts_before_fail = -1;

/* Custom localeconv for testing error cases
 * Returns the result of localeconv or an error value
 */
struct lconv *localeconv(
     void )
{
	if( vmdk_test_real_localeconv == NULL )
	{
		vmdk_test_real_localeconv = dlsym(
		                             RTLD_NEXT,
		                             "localeconv" );

		if( vmdk_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( vmdk_test_localeconv_attempts_before_fail == 0 )
	{
		vmdk_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( vmdk_test_localeconv_attempts_before_fail > 0 )
	{
		vmdk_test_localeconv_attempts_before_fail--;
	}
	return( vmdk_test_real_localeconv() );
}

#if defined( HAVE_CLOCK_GETTIME )

static int (*vmdk_test_real_clock_gettime)(clockid_t, struct timespec *) = NULL;
int vmdk_test_clock_gettime_attempts_before_fail = -1;

/* Custom clock_gettime for testing error cases
 * Returns the result of clock_gettime or an error value
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_specification )
{
	if( vmdk_test_real_clock_gettime == NULL )
	{
		vmdk_test_real_clock_gettime = dlsym(
		                                RTLD_NEXT,
		                                "clock_gettime" );

		if( vmdk_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( vmdk_test_clock_gettime_attempts_before_fail == 0 )
	{
		vmdk_test_clock_gettime_attempts_before_fail = -1;

		errno = EINVAL;

		return( -1 );
	}
	else if( vmdk_test_clock_gettime_attempts_before_fail > 0 )
	{
		vmdk_test_clock_gettime_attempts_before_fail--;
	}
	return( vmdk_test_real_clock_gettime(
	         clock_identifier,
	         time_specification ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

