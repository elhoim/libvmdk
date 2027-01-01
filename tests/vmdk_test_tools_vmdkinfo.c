/*
 * Tools vmdkinfo test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libc.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

/* The tool is included, so that its main function can be called by the tests
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define wmain	vmdk_test_tools_vmdkinfo_main
#else
#define main	vmdk_test_tools_vmdkinfo_main
#endif

#include "../vmdktools/vmdkinfo.c"

#undef main
#undef wmain

/* Writes a test fixture file
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_vmdkinfo_write_file(
            const char *filename,
            const char *string )
{
	FILE *file_stream  = NULL;
	size_t string_size = 0;
	size_t write_count = 0;

	string_size = narrow_string_length(
	               string );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               string,
	               string_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != string_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Calls the main function of the tool with up to 2 arguments
 * Returns the exit status of the tool
 */
static int vmdk_test_tools_vmdkinfo_run(
            const system_character_t *first_argument,
            const system_character_t *second_argument )
{
	system_character_t *argument_values[ 4 ];

	int argument_count = 1;

	argument_values[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vmdkinfo" );
	argument_values[ 1 ] = NULL;
	argument_values[ 2 ] = NULL;
	argument_values[ 3 ] = NULL;

	if( first_argument != NULL )
	{
		argument_values[ argument_count++ ] = (system_character_t *) first_argument;
	}
	if( second_argument != NULL )
	{
		argument_values[ argument_count++ ] = (system_character_t *) second_argument;
	}
	/* Restart the parsing of the options
	 */
#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	return( vmdk_test_tools_vmdkinfo_main(
	         argument_count,
	         argument_values ) );
}

/* Determines if a line of the file to which stderr is redirected starts with a message
 * Returns 1 if found, 0 if not or -1 on error
 */
static int vmdk_test_tools_vmdkinfo_has_message(
            const char *message )
{
	char line[ 512 ];

	FILE *file_stream = NULL;
	int result        = 0;

	fflush(
	 stderr );

	file_stream = file_stream_open(
	               "vmdk_test_tools_vmdkinfo.log",
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	while( fgets(
	        line,
	        512,
	        file_stream ) != NULL )
	{
		if( narrow_string_compare(
		     line,
		     message,
		     narrow_string_length(
		      message ) ) == 0 )
		{
			result = 1;
		}
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Tests the main function of vmdkinfo
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkinfo_run_main(
     void )
{
	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_vi-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	int result                = 0;

#if defined( HAVE_VMDK_TEST_LIBC ) || defined( HAVE_VMDK_TEST_RWLOCK )
	int test_number           = 0;
#endif
#if defined( HAVE_VMDK_TEST_RWLOCK )
	int *attempts_before_fail = NULL;
	int lock_function_index   = 0;
#endif

	result = vmdk_test_tools_vmdkinfo_write_file(
	          "vmdk_test_vi.vmdk",
	          descriptor );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "-h" ),
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "-V" ),
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "vmdk_test_vi.vmdk" ),
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VMDK_TEST_ASSERT_IS_NULL(
	 "vmdkinfo_info_handle",
	 vmdkinfo_info_handle );

	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "-v" ),
	          _SYSTEM_STRING( "vmdk_test_vi.vmdk" ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	libvmdk_notify_set_verbose(
	 0 );

	/* Test error cases
	 */
	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "-Z" ),
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkinfo_run(
	          NULL,
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkinfo_has_message(
	          "Missing source image." );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_vmdkinfo_run(
	          _SYSTEM_STRING( "vmdk_test_vi_missing.vmdk" ),
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VMDK_TEST_ASSERT_IS_NULL(
	 "vmdkinfo_info_handle",
	 vmdkinfo_info_handle );

#if defined( HAVE_VMDK_TEST_LIBC )

	/* Test with setvbuf of stdout and stderr failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vmdk_test_setvbuf_attempts_before_fail = test_number;

		result = vmdk_test_tools_vmdkinfo_run(
		          _SYSTEM_STRING( "vmdk_test_vi.vmdk" ),
		          NULL );

		vmdk_test_setvbuf_attempts_before_fail = -1;

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test with each of the lock functions of the library failing
	 */
	for( lock_function_index = 0;
	     lock_function_index < 4;
	     lock_function_index++ )
	{
		attempts_before_fail = &vmdk_test_pthread_rwlock_rdlock_attempts_before_fail;

		if( lock_function_index == 1 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_wrlock_attempts_before_fail;
		}
		else if( lock_function_index == 2 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_unlock_attempts_before_fail;
		}
		else if( lock_function_index == 3 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_destroy_attempts_before_fail;
		}
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			*attempts_before_fail = test_number;

			result = vmdk_test_tools_vmdkinfo_run(
			          _SYSTEM_STRING( "vmdk_test_vi.vmdk" ),
			          NULL );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				break;
			}
			/* A failure to destroy a lock of the libraries used by the handle can be ignored
			 */
			if( lock_function_index != 3 )
			{
				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_FAILURE );
			}
			VMDK_TEST_ASSERT_IS_NULL(
			 "vmdkinfo_info_handle",
			 vmdkinfo_info_handle );
		}
		VMDK_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 256 );
	}
#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	remove(
	 "vmdk_test_vi.vmdk" );

	return( 1 );

on_error:
	remove(
	 "vmdk_test_vi.vmdk" );

	return( 0 );
}

/* Tests the main function of vmdkinfo with the memory functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkinfo_run_main_memory_failures(
     void )
{
#if defined( HAVE_VMDK_TEST_MEMORY )
	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_vi-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	int number_of_failures = 0;
	int result             = 0;
	int test_number        = 0;

	result = vmdk_test_tools_vmdkinfo_write_file(
	          "vmdk_test_vi.vmdk",
	          descriptor );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 512;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = vmdk_test_tools_vmdkinfo_run(
		          _SYSTEM_STRING( "vmdk_test_vi.vmdk" ),
		          NULL );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			break;
		}
		/* Some allocations, such as those of error messages, are optional
		 */
		if( result == EXIT_FAILURE )
		{
			number_of_failures++;
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );
		}
		VMDK_TEST_ASSERT_IS_NULL(
		 "vmdkinfo_info_handle",
		 vmdkinfo_info_handle );
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 512 );

	/* When malloc cannot be intercepted, such as with valgrind, no failures occur
	 */
	if( test_number > 0 )
	{
		VMDK_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_failures",
		 number_of_failures,
		 0 );
	}
	remove(
	 "vmdk_test_vi.vmdk" );

	return( 1 );

on_error:
	remove(
	 "vmdk_test_vi.vmdk" );

	return( 0 );
#else
	return( 1 );
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
}

/* Tests the signal handler of vmdkinfo
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkinfo_signal_handler(
     void )
{
	info_handle_t *info_handle     = NULL;
	libcerror_error_t *error       = NULL;
	libvmdk_handle_t *input_handle = NULL;
	int result                     = 0;

	/* Without info handle only the abort value is set, note that the handler closes stdin
	 */
	vmdkinfo_abort = 0;

	vmdkinfo_signal_handler(
	 0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "vmdkinfo_abort",
	 vmdkinfo_abort,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing stdin a second time fails
	 */
	vmdkinfo_info_handle = info_handle;

	vmdkinfo_signal_handler(
	 0 );

	/* Test with the info handle failing to signal abort
	 */
	input_handle              = info_handle->input_handle;
	info_handle->input_handle = NULL;

	vmdkinfo_signal_handler(
	 0 );

	info_handle->input_handle = input_handle;
	vmdkinfo_info_handle      = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdkinfo_info_handle = NULL;

	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VMDK_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VMDK_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VMDK_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VMDK_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VMDK_TEST_UNREFERENCED_PARAMETER( argc )
	VMDK_TEST_UNREFERENCED_PARAMETER( argv )

	/* The tool writes to stdout and stderr, which the test suite requires to be empty
	 */
	if( freopen(
	     "vmdk_test_tools_vmdkinfo.log",
	     "w",
	     stderr ) == NULL )
	{
		return( EXIT_FAILURE );
	}
	if( freopen(
	     "vmdk_test_tools_vmdkinfo_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( EXIT_FAILURE );
	}

	VMDK_TEST_RUN(
	 "vmdkinfo_main",
	 vmdk_test_tools_vmdkinfo_run_main );

	VMDK_TEST_RUN(
	 "vmdkinfo_main_memory_failures",
	 vmdk_test_tools_vmdkinfo_run_main_memory_failures );

	/* This test closes stdin, hence it is run last
	 */
	VMDK_TEST_RUN(
	 "vmdkinfo_signal_handler",
	 vmdk_test_tools_vmdkinfo_signal_handler );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

