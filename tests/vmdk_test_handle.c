/*
 * Library handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_functions.h"
#include "vmdk_test_getopt.h"
#include "vmdk_test_libbfio.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libcpath.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_handle.h"

#include "../libvmdk/cowd_sparse_file_header.h"
#include "../libvmdk/vmdk_sparse_file_header.h"

#if !defined( LIBVMDK_HAVE_BFIO )

LIBVMDK_EXTERN \
int libvmdk_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBVMDK_EXTERN \
int libvmdk_handle_open_file_io_handle(
     libvmdk_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libvmdk_error_t **error );

#endif /* !defined( LIBVMDK_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make vmdk_test_handle generate verbose output
#define VMDK_TEST_HANDLE_VERBOSE
 */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_handle_open_source(
     libvmdk_handle_t **handle,
     const system_character_t *source,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "vmdk_test_handle_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libvmdk_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
	result = libvmdk_handle_open_file_io_handle(
	          *handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	string_length = system_string_length(
	                 source );

	while( string_length > 0 )
	{
		if( source[ string_length - 1 ] == LIBCPATH_SEPARATOR )
		{
			break;
		}
		string_length--;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvmdk_handle_set_extent_data_files_path_wide(
	          *handle,
	          source,
	          string_length,
	          error );
#else
	result = libvmdk_handle_set_extent_data_files_path(
	          *handle,
	          source,
	          string_length,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set extent data files path.",
		 function );

		goto on_error;
	}
	if( libvmdk_handle_open_extent_data_files(
	     *handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open extent data files.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libvmdk_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Opens a source handle, without opening the extent data files
 * Make sure the handle is initialized
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_handle_open_source_without_extent_data_files(
      libvmdk_handle_t *handle,
      const system_character_t *source,
      libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	static char *function            = "vmdk_test_handle_open_source_without_extent_data_files";
	size_t string_length             = 0;
	int result                       = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libbfio_file_initialize(
	     &file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set name in file IO handle.",
		 function );

		goto on_error;
	}
	if( libvmdk_handle_open_file_io_handle(
	     handle,
	     file_io_handle,
	     LIBVMDK_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	while( string_length > 0 )
	{
		if( source[ string_length - 1 ] == LIBCPATH_SEPARATOR )
		{
			break;
		}
		string_length--;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvmdk_handle_set_extent_data_files_path_wide(
	          handle,
	          source,
	          string_length,
	          error );
#else
	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          source,
	          string_length,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set extent data files path.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_free(
	     &file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_handle_close_source(
     libvmdk_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "vmdk_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libvmdk_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libvmdk_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libvmdk_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvmdk_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_initialize(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	handle = (libvmdk_handle_t *) 0x12345678UL;

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	handle = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_handle_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_handle_initialize(
		          &handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libvmdk_handle_free(
				 &handle,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VMDK_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_handle_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_handle_initialize(
		          &handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libvmdk_handle_free(
				 &handle,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VMDK_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_free(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_open function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = vmdk_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvmdk_handle_open(
	          handle,
	          narrow_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_open(
	          NULL,
	          narrow_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open(
	          handle,
	          NULL,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open(
	          handle,
	          narrow_source,
	          -1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libvmdk_handle_open(
	          handle,
	          narrow_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = vmdk_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvmdk_handle_open_wide(
	          handle,
	          wide_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_open_wide(
	          NULL,
	          wide_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_wide(
	          handle,
	          NULL,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_wide(
	          handle,
	          wide_source,
	          -1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libvmdk_handle_open_wide(
	          handle,
	          wide_source,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvmdk_handle_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          -1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_close function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_close(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_open and libvmdk_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvmdk_handle_open_wide(
	          handle,
	          source,
	          LIBVMDK_OPEN_READ,
	          &error );
#else
	result = libvmdk_handle_open(
	          handle,
	          source,
	          LIBVMDK_OPEN_READ,
	          &error );
#endif

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_close(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvmdk_handle_open_wide(
	          handle,
	          source,
	          LIBVMDK_OPEN_READ,
	          &error );
#else
	result = libvmdk_handle_open(
	          handle,
	          source,
	          LIBVMDK_OPEN_READ,
	          &error );
#endif

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_close(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_signal_abort(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_signal_abort(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_signal_abort(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_open_extent_data_files function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_extent_data_files(
      libvmdk_handle_t *handle,
      const system_character_t *source )
{
	libcerror_error_t *error      = NULL;
	libvmdk_handle_t *test_handle = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_open_extent_data_files(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the missing descriptor file error case
	 */
	result = libvmdk_handle_initialize(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_open_extent_data_files(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_free(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the value already set error case
	 * Note that the handle is expected to have its extent data files opened
	 * by vmdk_test_handle_open_source()
	 */
	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libvmdk_handle_initialize(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vmdk_test_handle_open_source_without_extent_data_files(
	          test_handle,
	          source,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_open_extent_data_files(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the value already set error case
	 */
	result = libvmdk_handle_open_extent_data_files(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_close(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_handle != NULL )
	{
		libvmdk_handle_free(
		 &test_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_open_extent_data_files_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_extent_data_files_file_io_pool(
      libvmdk_handle_t *handle,
      const system_character_t *source )
{
	libcerror_error_t *error      = NULL;
	libvmdk_handle_t *test_handle = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          NULL,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the value already set error case
	 * Note that the handle is expected to have its extent data files opened
	 * by vmdk_test_handle_open_source()
	 */
	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the missing file IO pool error case
	 * Note that a file IO pool with a number of handles that matches the number
	 * of extents is required for the function to succeed, hence the pool based
	 * opening of extent data files is tested through the
	 * libvmdk_handle_open_extent_data_files function
	 */
	result = libvmdk_handle_initialize(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vmdk_test_handle_open_source_without_extent_data_files(
	          test_handle,
	          source,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          test_handle,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_close(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_handle != NULL )
	{
		libvmdk_handle_free(
		 &test_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_buffer(
     libvmdk_handle_t *handle )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Determine size
	 */
	result = libvmdk_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libvmdk_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( media_size > 16 )
	{
		read_count = libvmdk_handle_read_buffer(
		              handle,
		              buffer,
		              16,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Set offset to media_size - 8
		 */
		offset = libvmdk_handle_seek_offset(
		          handle,
		          -8,
		          SEEK_END,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) media_size - 8 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on media_size boundary
		 */
		read_count = libvmdk_handle_read_buffer(
		              handle,
		              buffer,
		              16,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libvmdk_handle_read_buffer(
		              handle,
		              buffer,
		              16,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Reset offset to 0
		 */
		offset = libvmdk_handle_seek_offset(
		          handle,
		          0,
		          SEEK_SET,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) 0 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libvmdk_handle_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer(
	              handle,
	              NULL,
	              16,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_buffer_at_offset(
     libvmdk_handle_t *handle )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	ssize_t read_count       = 0;
	int result               = 0;

	/* Determine size
	 */
	result = libvmdk_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( media_size > 16 )
	{
		read_count = libvmdk_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              16,
		              0,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on media_size boundary
		 */
		read_count = libvmdk_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              16,
		              media_size - 8,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libvmdk_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              16,
		              media_size + 8,
		              &error );

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              -1,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_seek_offset(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libvmdk_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libvmdk_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libvmdk_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libvmdk_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_offset(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int offset_is_set        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_offset(
	          NULL,
	          &offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( offset_is_set != 0 )
	{
		result = libvmdk_handle_get_offset(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_set_maximum_number_of_open_handles function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_set_maximum_number_of_open_handles(
      const system_character_t *source )
{
	libcerror_error_t *error      = NULL;
	libvmdk_handle_t *test_handle = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_set_maximum_number_of_open_handles(
	          NULL,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular case on a handle without an extent data file IO pool
	 * Note that the maximum number of open handles is used when the extent
	 * data file IO pool is created by the libvmdk_handle_open_extent_data_files
	 * function
	 */
	result = libvmdk_handle_initialize(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_set_maximum_number_of_open_handles(
	          test_handle,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases on a handle with an extent data file IO pool
	 * Note that the maximum number of open handles is set before opening the
	 * extent data files, hence the extent data file IO pool is created with
	 * a limited number of open handles; setting the maximum number of open
	 * handles on an unlimited extent data file IO pool leaves the already
	 * opened file IO handles untracked, which is a libbfio issue
	 */
	result = vmdk_test_handle_open_source_without_extent_data_files(
	          test_handle,
	          source,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_open_extent_data_files(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_set_maximum_number_of_open_handles(
	          test_handle,
	          2,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the invalid value error case
	 */
	result = libvmdk_handle_set_maximum_number_of_open_handles(
	          test_handle,
	          -1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_close(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_handle != NULL )
	{
		libvmdk_handle_free(
		 &test_handle,
		 NULL );
	}
	return( 0 );
}


/* Tests the libvmdk_handle_set_parent_handle function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_set_parent_handle(
     libvmdk_handle_t *handle,
     const system_character_t *source )
{
	libcerror_error_t *error      = NULL;
	libvmdk_handle_t *test_handle = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_set_parent_handle(
	          NULL,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_parent_handle(
	          handle,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the self-parent error case
	 */
	result = libvmdk_handle_set_parent_handle(
	          handle,
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the missing descriptor file error case
	 */
	result = libvmdk_handle_initialize(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_set_parent_handle(
	          test_handle,
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test parent handle without descriptor file error case
	 */
	result = libvmdk_handle_set_parent_handle(
	          handle,
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the mismatch in content identifier error case
	 * Note that a parent handle with a matching content identifier, e.g. the
	 * parent handle of a linked clone disk, is required for the function to
	 * succeed
	 */
	result = vmdk_test_handle_open_source_without_extent_data_files(
	          test_handle,
	          source,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_set_parent_handle(
	          handle,
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_handle_close(
	          test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &test_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "test_handle",
	 test_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_handle != NULL )
	{
		libvmdk_handle_free(
		 &test_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_disk_type function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_disk_type(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int disk_type            = 0;
	int disk_type_is_set     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_disk_type(
	          handle,
	          &disk_type,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	disk_type_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_disk_type(
	          NULL,
	          &disk_type,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( disk_type_is_set != 0 )
	{
		result = libvmdk_handle_get_disk_type(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_media_size(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	int media_size_is_set    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	media_size_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_media_size(
	          NULL,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( media_size_is_set != 0 )
	{
		result = libvmdk_handle_get_media_size(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_content_identifier function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_content_identifier(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error      = NULL;
	uint32_t content_identifier   = 0;
	int content_identifier_is_set = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_content_identifier(
	          handle,
	          &content_identifier,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	content_identifier_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_content_identifier(
	          NULL,
	          &content_identifier,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( content_identifier_is_set != 0 )
	{
		result = libvmdk_handle_get_content_identifier(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_parent_content_identifier function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_parent_content_identifier(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error             = NULL;
	uint32_t parent_content_identifier   = 0;
	int parent_content_identifier_is_set = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_parent_content_identifier(
	          handle,
	          &parent_content_identifier,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_content_identifier_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_parent_content_identifier(
	          NULL,
	          &parent_content_identifier,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( parent_content_identifier_is_set != 0 )
	{
		result = libvmdk_handle_get_parent_content_identifier(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_utf8_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_utf8_parent_filename_size(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error             = NULL;
	size_t utf8_parent_filename_size     = 0;
	int result                           = 0;
	int utf8_parent_filename_size_is_set = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_utf8_parent_filename_size(
	          handle,
	          &utf8_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_utf8_parent_filename_size(
	          NULL,
	          &utf8_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf8_parent_filename_size_is_set != 0 )
	{
		result = libvmdk_handle_get_utf8_parent_filename_size(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_utf8_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_utf8_parent_filename(
     libvmdk_handle_t *handle )
{
	uint8_t utf8_parent_filename[ 512 ];

	libcerror_error_t *error        = NULL;
	int result                      = 0;
	int utf8_parent_filename_is_set = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_utf8_parent_filename(
	          handle,
	          utf8_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_utf8_parent_filename(
	          NULL,
	          utf8_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf8_parent_filename_is_set != 0 )
	{
		result = libvmdk_handle_get_utf8_parent_filename(
		          handle,
		          NULL,
		          512,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_handle_get_utf8_parent_filename(
		          handle,
		          utf8_parent_filename,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_handle_get_utf8_parent_filename(
		          handle,
		          utf8_parent_filename,
		          (size_t) SSIZE_MAX + 1,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_utf16_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_utf16_parent_filename_size(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error              = NULL;
	size_t utf16_parent_filename_size     = 0;
	int result                            = 0;
	int utf16_parent_filename_size_is_set = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_utf16_parent_filename_size(
	          handle,
	          &utf16_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_utf16_parent_filename_size(
	          NULL,
	          &utf16_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf16_parent_filename_size_is_set != 0 )
	{
		result = libvmdk_handle_get_utf16_parent_filename_size(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_utf16_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_utf16_parent_filename(
     libvmdk_handle_t *handle )
{
	uint16_t utf16_parent_filename[ 512 ];

	libcerror_error_t *error         = NULL;
	int result                       = 0;
	int utf16_parent_filename_is_set = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_utf16_parent_filename(
	          handle,
	          utf16_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_utf16_parent_filename(
	          NULL,
	          utf16_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf16_parent_filename_is_set != 0 )
	{
		result = libvmdk_handle_get_utf16_parent_filename(
		          handle,
		          NULL,
		          512,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_handle_get_utf16_parent_filename(
		          handle,
		          utf16_parent_filename,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_handle_get_utf16_parent_filename(
		          handle,
		          utf16_parent_filename,
		          (size_t) SSIZE_MAX + 1,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_number_of_extents function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_number_of_extents(
     libvmdk_handle_t *handle )
{
	libcerror_error_t *error     = NULL;
	int number_of_extents        = 0;
	int number_of_extents_is_set = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libvmdk_handle_get_number_of_extents(
	          handle,
	          &number_of_extents,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_extents_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_handle_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_extents_is_set != 0 )
	{
		result = libvmdk_handle_get_number_of_extents(
		          handle,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_get_extent_descriptor function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_get_extent_descriptor(
      libvmdk_handle_t *handle )
{
	libcerror_error_t *error                       = NULL;
	libvmdk_extent_descriptor_t *extent_descriptor = NULL;
	int number_of_extents                          = 0;
	int number_of_extents_is_set                   = 0;
	int result                                     = 0;

	/* Test error cases
	 */
	result = libvmdk_handle_get_extent_descriptor(
	          NULL,
	          0,
	          &extent_descriptor,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Determine number of extents
	 */
	result = libvmdk_handle_get_number_of_extents(
	          handle,
	          &number_of_extents,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_extents_is_set = result;

	/* Test regular cases
	 */
	if( number_of_extents_is_set != 0 )
	{
		result = libvmdk_handle_get_extent_descriptor(
		          handle,
		          0,
		          &extent_descriptor,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "extent_descriptor",
		 extent_descriptor );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvmdk_extent_descriptor_free(
		          &extent_descriptor,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "extent_descriptor",
		 extent_descriptor );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test the value already set error case
		 */
		extent_descriptor = (libvmdk_extent_descriptor_t *) 0x12345678UL;

		result = libvmdk_handle_get_extent_descriptor(
		          handle,
		          0,
		          &extent_descriptor,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		extent_descriptor = NULL;

		/* Test the invalid extent index error case
		 */
		result = libvmdk_handle_get_extent_descriptor(
		          handle,
		          number_of_extents,
		          &extent_descriptor,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		/* Test the invalid extent descriptor error case
		 */
		result = libvmdk_handle_get_extent_descriptor(
		          handle,
		          0,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_descriptor != NULL )
	{
		libvmdk_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_handle_set_extent_data_files_path function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_set_extent_data_files_path(
     void )
{
	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          "/tmp",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_set_extent_data_files_path(
	          NULL,
	          "/tmp",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          NULL,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          "/tmp",
	          (size_t) SSIZE_MAX,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libvmdk_handle_free(
	 &handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_handle_set_extent_data_files_path_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_set_extent_data_files_path_wide(
     void )
{
	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libvmdk_handle_set_extent_data_files_path_wide(
	          handle,
	          L"/tmp",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_handle_set_extent_data_files_path_wide(
	          NULL,
	          L"/tmp",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_extent_data_files_path_wide(
	          handle,
	          NULL,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_extent_data_files_path_wide(
	          handle,
	          L"/tmp",
	          (size_t) SSIZE_MAX,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libvmdk_handle_free(
	 &handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests flat extent and linked-clone parent handle reading with in-memory images
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_synthetic_images(
     void )
{
	uint8_t child_image[ 512 * 24 ];
	uint8_t flat_data[ 512 * 64 ];
	uint8_t invalid_data[ 32 ];
	uint8_t read_buffer[ 16 ];

	libbfio_handle_t *child_file_io_handle  = NULL;
	libbfio_handle_t *extent_file_io_handle = NULL;
	libbfio_handle_t *parent_file_io_handle = NULL;
	libbfio_pool_t *child_file_io_pool      = NULL;
	libbfio_pool_t *parent_file_io_pool     = NULL;
	libcerror_error_t *error                = NULL;
	libvmdk_handle_t *child_handle          = NULL;
	libvmdk_handle_t *parent_handle         = NULL;
	vmdk_sparse_file_header_t *header       = NULL;
	const char *child_descriptor            = NULL;
	const char *flat_descriptor             = NULL;
	ssize_t read_count                      = 0;
	int result                              = 0;

	child_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=11111111\n"
		"createType=\"monolithicSparse\"\n"
		"parentFileNameHint=\"parent.vmdk\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"child.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";

	flat_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11111111\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 FLAT \"parent-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";

	/* Prepare parent flat data: fill grain 0 with 0x11 and grain 1 (offset 8192) with 0x22
	 */
	if( memory_set(
	     flat_data,
	     0x11,
	     512 * 16 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     &( flat_data[ 512 * 16 ] ),
	     0x22,
	     512 * 48 ) == NULL )
	{
		goto on_error;
	}

	/* Open parent monolithicFlat handle
	 */
	result = libvmdk_handle_initialize(
	          &parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &parent_file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          parent_file_io_handle,
	          (uint8_t *) flat_descriptor,
	          narrow_string_length(
	           flat_descriptor ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          parent_handle,
	          parent_file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &parent_file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &extent_file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          extent_file_io_handle,
	          flat_data,
	          sizeof( flat_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          parent_file_io_pool,
	          0,
	          extent_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_file_io_handle = NULL;

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          parent_handle,
	          parent_file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Read from parent flat extent
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              parent_handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x11 );

	/* Build child monolithicSparse image with grain 0 = 0x33 and grain 1 = sparse
	 */
	if( memory_set(
	     child_image,
	     0,
	     sizeof( child_image ) ) == NULL )
	{
		goto on_error;
	}
	header = (vmdk_sparse_file_header_t *) child_image;

	if( memory_copy(
	     header->signature,
	     "KDMV",
	     4 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID | LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY );
	byte_stream_copy_from_uint64_little_endian(
	 header->maximum_data_number_of_sectors,
	 (uint64_t) 64 );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 header->descriptor_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 header->descriptor_number_of_sectors,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 header->secondary_grain_directory_sector_number,
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 header->metadata_number_of_sectors,
	 (uint64_t) 4 );
	header->single_end_of_line_character        = (uint8_t) '\n';
	header->non_end_of_line_character           = (uint8_t) ' ';
	header->first_double_end_of_line_character  = (uint8_t) '\r';
	header->second_double_end_of_line_character = (uint8_t) '\n';

	if( memory_copy(
	     &( child_image[ 512 ] ),
	     child_descriptor,
	     narrow_string_length(
	      child_descriptor ) ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 512 * 2 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 512 * 3 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 512 * 4 ] ),
	 6 );
	if( memory_set(
	     &( child_image[ 512 * 6 ] ),
	     0x33,
	     512 * 16 ) == NULL )
	{
		goto on_error;
	}

	result = libvmdk_handle_initialize(
	          &child_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &child_file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          child_file_io_handle,
	          child_image,
	          sizeof( child_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          child_handle,
	          child_file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &child_file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &extent_file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          extent_file_io_handle,
	          child_image,
	          sizeof( child_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          child_file_io_pool,
	          0,
	          extent_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_file_io_handle = NULL;

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          child_handle,
	          child_file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Attach matching parent handle
	 */
	result = libvmdk_handle_set_parent_handle(
	          child_handle,
	          parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Grain 0 (offset 0) comes from child (0x33)
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              child_handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x33 );

	/* Grain 1 (offset 8192) is sparse in child -> falls back to parent (0x22)
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              child_handle,
	              read_buffer,
	              16,
	              512 * 16,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x22 );

	/* Grain 2 (offset 16384) is in sparse grain group -> falls back to parent (0x22)
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              child_handle,
	              read_buffer,
	              16,
	              512 * 32,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x22 );

	/* Test invalid signature error case on open_file_io_handle
	 */
	libvmdk_handle_close(
	 child_handle,
	 NULL );

	if( memory_set(
	     invalid_data,
	     'X',
	     sizeof( invalid_data ) ) == NULL )
	{
		goto on_error;
	}

	libbfio_handle_free(
	 &child_file_io_handle,
	 NULL );

	result = libbfio_memory_range_initialize(
	          &child_file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          child_file_io_handle,
	          invalid_data,
	          sizeof( invalid_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          child_handle,
	          child_file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_handle_free(
	 &child_handle,
	 NULL );

	libvmdk_handle_close(
	 parent_handle,
	 NULL );

	libvmdk_handle_free(
	 &parent_handle,
	 NULL );

	libbfio_pool_free(
	 &child_file_io_pool,
	 NULL );

	libbfio_pool_free(
	 &parent_file_io_pool,
	 NULL );

	libbfio_handle_free(
	 &child_file_io_handle,
	 NULL );

	libbfio_handle_free(
	 &parent_file_io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( child_handle != NULL )
	{
		libvmdk_handle_free(
		 &child_handle,
		 NULL );
	}
	if( parent_handle != NULL )
	{
		libvmdk_handle_free(
		 &parent_handle,
		 NULL );
	}
	if( extent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &extent_file_io_handle,
		 NULL );
	}
	if( child_file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &child_file_io_pool,
		 NULL );
	}
	if( parent_file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &parent_file_io_pool,
		 NULL );
	}
	if( child_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &child_file_io_handle,
		 NULL );
	}
	if( parent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &parent_file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_handle_open_extent_data_file function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_extent_data_file(
     libvmdk_handle_t *handle,
     const system_character_t *source )
{
	char narrow_source[ 512 ];

	libbfio_pool_t *file_io_pool = NULL;
	libcerror_error_t *error     = NULL;
	size_t source_length         = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvmdk_handle_open_extent_data_file(
	          NULL,
	          file_io_pool,
	          0,
	          "vmdk_test_nonexistent_extent.vmdk",
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_file(
	          (libvmdk_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_file(
	          (libvmdk_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          "vmdk_test_nonexistent_extent.vmdk",
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	source_length = system_string_length(
	                 source );

	if( source_length < sizeof( narrow_source ) )
	{
		result = vmdk_test_get_narrow_source(
		          source,
		          narrow_source,
		          sizeof( narrow_source ),
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_handle_open_extent_data_file(
		          (libvmdk_internal_handle_t *) handle,
		          file_io_pool,
		          0,
		          narrow_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test invalid pool index error case
		 */
		result = libvmdk_handle_open_extent_data_file(
		          (libvmdk_internal_handle_t *) handle,
		          file_io_pool,
		          -1,
		          narrow_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_handle_open_extent_data_file_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_extent_data_file_wide(
     libvmdk_handle_t *handle,
     const system_character_t *source )
{
	wchar_t wide_source[ 512 ];

	libbfio_pool_t *file_io_pool = NULL;
	libcerror_error_t *error     = NULL;
	size_t source_length         = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvmdk_handle_open_extent_data_file_wide(
	          NULL,
	          file_io_pool,
	          0,
	          L"vmdk_test_nonexistent_extent.vmdk",
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_file_wide(
	          (libvmdk_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_file_wide(
	          (libvmdk_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          L"vmdk_test_nonexistent_extent.vmdk",
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	source_length = system_string_length(
	                 source );

	if( source_length < 512 )
	{
		result = vmdk_test_get_wide_source(
		          source,
		          wide_source,
		          512,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_handle_open_extent_data_file_wide(
		          (libvmdk_internal_handle_t *) handle,
		          file_io_pool,
		          0,
		          wide_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test invalid pool index error case
		 */
		result = libvmdk_handle_open_extent_data_file_wide(
		          (libvmdk_internal_handle_t *) handle,
		          file_io_pool,
		          -1,
		          wide_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests synthetic COWD, stream-optimized compressed, 4 GiB sparse grain (timeout regression)
 * and error cases in libvmdk_handle
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_synthetic_edge_cases(
     void )
{
	uint8_t cowd_image[ 512 * 24 ];
	uint8_t large_grain_image[ 512 * 8 ];
	uint8_t stream_image[ 512 * 16 ];
	uint8_t read_buffer[ 512 ];
	uint8_t zlib_grain[ 32 ] = {
		0x78, 0x9c, 0xed, 0xc1, 0x01, 0x0d, 0x00, 0x00, 0x00, 0xc2, 0xa0, 0x94,
		0xef, 0x5f, 0xc5, 0x1c, 0x6e, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0xef, 0x06, 0x66, 0xe1, 0xa0, 0x97
	};

	const char *large_grain_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11111111\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 8388608 SPARSE \"large.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *stream_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"streamOptimized\"\n"
		"\n"
		"# Extent description\n"
		"RDONLY 32 SPARSE \"stream.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	cowd_sparse_file_header_t *cowd_header = NULL;
	libbfio_handle_t *extent_io_handle     = NULL;
	libbfio_handle_t *file_io_handle       = NULL;
	libbfio_pool_t *file_io_pool           = NULL;
	libcerror_error_t *error               = NULL;
	libvmdk_handle_t *handle               = NULL;
	vmdk_sparse_file_header_t *vmdk_header = NULL;
	void *memcpy_result                    = NULL;
	void *memset_result                    = NULL;
	ssize_t read_count                     = 0;
	int byte_index                         = 0;
	int result                             = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                        = 0;
#endif

	/* 1. Test 4 GiB grain_size sparse VMDK (regression test for i386 truncation timeout)
	 */
	memset_result = memory_set(
	                 large_grain_image,
	                 0,
	                 sizeof( large_grain_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	vmdk_header = (vmdk_sparse_file_header_t *) large_grain_image;

	memcpy_result = memory_copy(
	                 vmdk_header->signature,
	                 "KDMV",
	                 4 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->maximum_data_number_of_sectors,
	 (uint64_t) 0x00800000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->grain_number_of_sectors,
	 (uint64_t) 0x00800000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_number_of_sectors,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->secondary_grain_directory_sector_number,
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->primary_grain_directory_sector_number,
	 (uint64_t) 3 );
	vmdk_header->single_end_of_line_character        = (uint8_t) '\n';
	vmdk_header->non_end_of_line_character           = (uint8_t) ' ';
	vmdk_header->first_double_end_of_line_character  = (uint8_t) '\r';
	vmdk_header->second_double_end_of_line_character = (uint8_t) '\n';

	memcpy_result = memory_copy(
	                 &( large_grain_image[ 512 ] ),
	                 large_grain_descriptor,
	                 narrow_string_length(
	                  large_grain_descriptor ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          large_grain_image,
	          sizeof( large_grain_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &extent_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          extent_io_handle,
	          large_grain_image,
	          sizeof( large_grain_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          extent_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_io_handle = NULL;

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 read_buffer,
	                 0xaa,
	                 sizeof( read_buffer ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = libvmdk_handle_read_buffer(
	              handle,
	              read_buffer,
	              497,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 497 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( byte_index = 0;
	     byte_index < 497;
	     byte_index++ )
	{
		VMDK_TEST_ASSERT_EQUAL_UINT8(
		 "read_buffer[ byte_index ]",
		 read_buffer[ byte_index ],
		 (uint8_t) 0 );
	}
	/* Also test read_buffer with buffer_size 0 and invalid buffer
	 */
	read_count = libvmdk_handle_read_buffer(
	              handle,
	              read_buffer,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	libvmdk_handle_close(
	 handle,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	/* 2. Test COWD sparse extent image opened via descriptor file
	 */
	memset_result = memory_set(
	                 cowd_image,
	                 0,
	                 sizeof( cowd_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	cowd_header = (cowd_sparse_file_header_t *) cowd_image;

	memcpy_result = memory_copy(
	                 cowd_header->signature,
	                 "COWD",
	                 4 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->flags,
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->maximum_data_number_of_sectors,
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->grain_number_of_sectors,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->primary_grain_directory_sector_number,
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 cowd_header->number_of_grain_directory_entries,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( cowd_image[ 512 * 4 ] ),
	 5 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cowd_image[ 512 * 5 ] ),
	 8 );
	memset_result = memory_set(
	                 &( cowd_image[ 512 * 8 ] ),
	                 0x77,
	                 512 * 16 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Opening raw COWD file directly returns -1 (unsupported top-level file type)
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          cowd_image,
	          sizeof( cowd_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	/* 3. Test streamOptimized compressed VMDK with footer header and deflate grain
	 */
	memset_result = memory_set(
	                 stream_image,
	                 0,
	                 sizeof( stream_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	vmdk_header = (vmdk_sparse_file_header_t *) stream_image;

	memcpy_result = memory_copy(
	                 vmdk_header->signature,
	                 "KDMV",
	                 4 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->version,
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID
	 | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION
	 | LIBVMDK_FLAG_HAS_DATA_MARKERS );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->maximum_data_number_of_sectors,
	 (uint64_t) 32 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_number_of_sectors,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->secondary_grain_directory_sector_number,
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->primary_grain_directory_sector_number,
	 (uint64_t) UINT64_MAX );
	vmdk_header->single_end_of_line_character        = (uint8_t) '\n';
	vmdk_header->non_end_of_line_character           = (uint8_t) ' ';
	vmdk_header->first_double_end_of_line_character  = (uint8_t) '\r';
	vmdk_header->second_double_end_of_line_character = (uint8_t) '\n';
	byte_stream_copy_from_uint16_little_endian(
	 vmdk_header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_DEFLATE );

	memcpy_result = memory_copy(
	                 &( stream_image[ 512 ] ),
	                 stream_descriptor,
	                 narrow_string_length(
	                  stream_descriptor ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Compressed grain 0 at sector 2: 8-byte LBA (0) + 4-byte size (32) + zlib_grain
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( stream_image[ 512 * 2 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_image[ 512 * 2 + 8 ] ),
	 32 );
	memcpy_result = memory_copy(
	                 &( stream_image[ 512 * 2 + 12 ] ),
	                 zlib_grain,
	                 32 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Grain table at sector 4: grain 0 at sector 2, grain 1 sparse (0)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_image[ 512 * 4 ] ),
	 2 );

	/* Grain directory at sector 5: entry 0 -> sector 4
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_image[ 512 * 5 ] ),
	 4 );

	/* Footer header at file_size - 1024 (sector 14) with primary GD at sector 5
	 */
	memcpy_result = memory_copy(
	                 &( stream_image[ sizeof( stream_image ) - 1024 ] ),
	                 stream_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	vmdk_header = (vmdk_sparse_file_header_t *) &( stream_image[ sizeof( stream_image ) - 1024 ] );

	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->primary_grain_directory_sector_number,
	 (uint64_t) 5 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          stream_image,
	          sizeof( stream_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &extent_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          extent_io_handle,
	          stream_image,
	          sizeof( stream_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          extent_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_io_handle = NULL;

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              64,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x55 );

	libvmdk_handle_close(
	 handle,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test open_file_io_handle with malloc failing on sparse image
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          large_grain_image,
	          sizeof( large_grain_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBVMDK_OPEN_READ,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvmdk_handle_close(
				 handle,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	libvmdk_handle_free(
	 &handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	if( extent_io_handle != NULL )
	{
		libbfio_handle_free(
		 &extent_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Helper to write a temporary file for handle on-disk tests
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_write_temp_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = fopen(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = fwrite(
	               data,
	               1,
	               data_size,
	               file_stream );

	fclose(
	 file_stream );

	if( write_count != data_size )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests libvmdk_handle_open, open_wide, open_extent_data_files, flat read,
 * sparse parent fallback read, signal_abort, and signature edge cases
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_and_read_on_disk(
     void )
{
	uint8_t flat_data[ 4096 ];
	uint8_t sparse_parent_image[ 512 * 24 ];
	uint8_t sparse_child_image[ 512 * 8 ];
	uint8_t short_data[ 8 ] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
	uint8_t raw_data[ 64 ];
	uint8_t bad_comment_data[ 64 ];
	uint8_t read_buffer[ 512 ];

	const char *flat_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=aaaaaaaa\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_hdl_flat_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *sparse_parent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=bbbbbbbb\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 SPARSE \"vmdk_test_hdl_sp_parent.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *sparse_child_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=cccccccc\n"
		"parentCID=bbbbbbbb\n"
		"parentFileNameHint=\"vmdk_test_hdl_sp_parent.vmdk\"\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 SPARSE \"vmdk_test_hdl_sp_child.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *missing_ext_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=dddddddd\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_hdl_nonexistent_ext.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libvmdk_handle_t *child_handle         = NULL;
	libvmdk_handle_t *handle               = NULL;
	libvmdk_handle_t *parent_handle        = NULL;
	vmdk_sparse_file_header_t *vmdk_header = NULL;
	void *memcpy_result                    = NULL;
	void *memset_result                    = NULL;
	ssize_t read_count                     = 0;
	int result                             = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                        = 0;
#endif

	memset_result = memory_set(
	                 flat_data,
	                 0x3c,
	                 sizeof( flat_data ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 raw_data,
	                 0x11,
	                 sizeof( raw_data ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 bad_comment_data,
	                 '#',
	                 sizeof( bad_comment_data ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Build sparse parent image with 1 allocated grain filled with 0xaa
	 */
	memset_result = memory_set(
	                 sparse_parent_image,
	                 0,
	                 sizeof( sparse_parent_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	vmdk_header = (vmdk_sparse_file_header_t *) sparse_parent_image;

	memcpy_result = memory_copy(
	                 vmdk_header->signature,
	                 "KDMV",
	                 4 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->maximum_data_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_number_of_sectors,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->secondary_grain_directory_sector_number,
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->primary_grain_directory_sector_number,
	 (uint64_t) 3 );
	vmdk_header->single_end_of_line_character        = (uint8_t) '\n';
	vmdk_header->non_end_of_line_character           = (uint8_t) ' ';
	vmdk_header->first_double_end_of_line_character  = (uint8_t) '\r';
	vmdk_header->second_double_end_of_line_character = (uint8_t) '\n';

	memcpy_result = memory_copy(
	                 &( sparse_parent_image[ 512 ] ),
	                 sparse_parent_descriptor,
	                 narrow_string_length(
	                  sparse_parent_descriptor ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Primary & secondary GD at sectors 2 and 3 -> GT at sector 4
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_parent_image[ 512 * 2 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_parent_image[ 512 * 3 ] ),
	 4 );
	/* GT at sector 4 -> grain 0 at sector 8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_parent_image[ 512 * 4 ] ),
	 8 );
	memset_result = memory_set(
	                 &( sparse_parent_image[ 512 * 8 ] ),
	                 0xaa,
	                 512 * 16 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Build sparse child image with all sparse grains (falls back to parent)
	 */
	memset_result = memory_set(
	                 sparse_child_image,
	                 0,
	                 sizeof( sparse_child_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 sparse_child_image,
	                 sparse_parent_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( sparse_child_image[ 512 ] ),
	                 sparse_child_descriptor,
	                 narrow_string_length(
	                  sparse_child_descriptor ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Write temp files
	 */
	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_hdl_flat_data.vmdk",
	          flat_data,
	          sizeof( flat_data ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_hdl_flat.vmdk",
	          (const uint8_t *) flat_descriptor,
	          narrow_string_length(
	           flat_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_hdl_sp_parent.vmdk",
	          sparse_parent_image,
	          sizeof( sparse_parent_image ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_hdl_sp_child.vmdk",
	          sparse_child_image,
	          sizeof( sparse_child_image ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_hdl_missing_ext.vmdk",
	          (const uint8_t *) missing_ext_descriptor,
	          narrow_string_length(
	           missing_ext_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Test flat VMDK open, open_extent_data_files, and stream read (including past-EOF clamping)
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open(
	          handle,
	          "vmdk_test_hdl_flat.vmdk",
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling open_extent_data_files a second time returns -1
	 */
	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              64,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x3c );

	/* Read straddling EOF on flat extent
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              128,
	              4064,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	/* Read at EOF returns 0
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              64,
	              4096,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	libvmdk_handle_close(
	 handle,
	 NULL );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	/* 2. Test libvmdk_handle_open_wide on flat VMDK
	 */
	result = libvmdk_handle_open_wide(
	          handle,
	          L"vmdk_test_hdl_flat.vmdk",
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libvmdk_handle_close(
	 handle,
	 NULL );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* 3. Test open_extent_data_files with missing extent file
	 */
	result = libvmdk_handle_open(
	          handle,
	          "vmdk_test_hdl_missing_ext.vmdk",
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libvmdk_handle_close(
	 handle,
	 NULL );

	/* 4. Test sparse child + parent handle fallback read AND signal_abort during read
	 */
	result = libvmdk_handle_initialize(
	          &parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open(
	          parent_handle,
	          "vmdk_test_hdl_sp_parent.vmdk",
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_extent_data_files(
	          parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_initialize(
	          &child_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open(
	          child_handle,
	          "vmdk_test_hdl_sp_child.vmdk",
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_extent_data_files(
	          child_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_set_parent_handle(
	          child_handle,
	          parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              child_handle,
	              read_buffer,
	              64,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0xaa );

	/* Test signal_abort breaks out of read loop cleanly
	 */
	result = libvmdk_handle_signal_abort(
	          child_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              child_handle,
	              read_buffer,
	              64,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libvmdk_handle_close(
	 child_handle,
	 NULL );
	libvmdk_handle_free(
	 &child_handle,
	 NULL );
	libvmdk_handle_close(
	 parent_handle,
	 NULL );
	libvmdk_handle_free(
	 &parent_handle,
	 NULL );

	/* 5. Test signature edge cases (short file, raw data, bad comment)
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          short_data,
	          sizeof( short_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          raw_data,
	          sizeof( raw_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          bad_comment_data,
	          sizeof( bad_comment_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* 6. Test malloc failures in handle_open, handle_open_wide, open_extent_data_files
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_handle_open(
		          handle,
		          "vmdk_test_hdl_flat.vmdk",
		          LIBVMDK_OPEN_READ,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvmdk_handle_close(
				 handle,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_handle_open_wide(
		          handle,
		          L"vmdk_test_hdl_flat.vmdk",
		          LIBVMDK_OPEN_READ,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvmdk_handle_close(
				 handle,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		result = libvmdk_handle_open(
		          handle,
		          "vmdk_test_hdl_sp_parent.vmdk",
		          LIBVMDK_OPEN_READ,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_handle_open_extent_data_files(
		          handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
		libvmdk_handle_close(
		 handle,
		 NULL );
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	libvmdk_handle_free(
	 &handle,
	 NULL );

	remove(
	 "vmdk_test_hdl_missing_ext.vmdk" );
	remove(
	 "vmdk_test_hdl_sp_child.vmdk" );
	remove(
	 "vmdk_test_hdl_sp_parent.vmdk" );
	remove(
	 "vmdk_test_hdl_flat.vmdk" );
	remove(
	 "vmdk_test_hdl_flat_data.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( child_handle != NULL )
	{
		libvmdk_handle_free(
		 &child_handle,
		 NULL );
	}
	if( parent_handle != NULL )
	{
		libvmdk_handle_free(
		 &parent_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	remove(
	 "vmdk_test_hdl_missing_ext.vmdk" );
	remove(
	 "vmdk_test_hdl_sp_child.vmdk" );
	remove(
	 "vmdk_test_hdl_sp_parent.vmdk" );
	remove(
	 "vmdk_test_hdl_flat.vmdk" );
	remove(
	 "vmdk_test_hdl_flat_data.vmdk" );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = vmdk_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VMDK_TEST_HANDLE_VERBOSE )
	libvmdk_notify_set_verbose(
	 1 );
	libvmdk_notify_set_stream(
	 stderr,
	 NULL );
#endif

	VMDK_TEST_RUN(
	 "libvmdk_handle_initialize",
	 vmdk_test_handle_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_handle_free",
	 vmdk_test_handle_free );

	VMDK_TEST_RUN(
	 "libvmdk_handle_set_extent_data_files_path",
	 vmdk_test_handle_set_extent_data_files_path );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	VMDK_TEST_RUN(
	 "libvmdk_handle_set_extent_data_files_path_wide",
	 vmdk_test_handle_set_extent_data_files_path_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	VMDK_TEST_RUN(
	 "libvmdk_handle_read_synthetic_images",
	 vmdk_test_handle_read_synthetic_images );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "libvmdk_handle_read_synthetic_edge_cases",
	 vmdk_test_handle_read_synthetic_edge_cases );

	VMDK_TEST_RUN(
	 "libvmdk_handle_open_and_read_on_disk",
	 vmdk_test_handle_open_and_read_on_disk );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

		result = libvmdk_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open",
		 vmdk_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_wide",
		 vmdk_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_file_io_handle",
		 vmdk_test_handle_open_file_io_handle,
		 source );

		VMDK_TEST_RUN(
		 "libvmdk_handle_close",
		 vmdk_test_handle_close );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_close",
		 vmdk_test_handle_open_close,
		 source );

		/* Initialize handle for tests
		 */
		result = vmdk_test_handle_open_source(
		          &handle,
		          source,
		          file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_signal_abort",
		 vmdk_test_handle_signal_abort,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_extent_data_files",
		 vmdk_test_handle_open_extent_data_files,
		 handle,
		 source );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_extent_data_files_file_io_pool",
		 vmdk_test_handle_open_extent_data_files_file_io_pool,
		 handle,
		 source );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_extent_data_file",
		 vmdk_test_handle_open_extent_data_file,
		 handle,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_open_extent_data_file_wide",
		 vmdk_test_handle_open_extent_data_file_wide,
		 handle,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_read_buffer",
		 vmdk_test_handle_read_buffer,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_read_buffer_at_offset",
		 vmdk_test_handle_read_buffer_at_offset,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_seek_offset",
		 vmdk_test_handle_seek_offset,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_offset",
		 vmdk_test_handle_get_offset,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_set_maximum_number_of_open_handles",
		 vmdk_test_handle_set_maximum_number_of_open_handles,
		 source );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_set_parent_handle",
		 vmdk_test_handle_set_parent_handle,
		 handle,
		 source );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_disk_type",
		 vmdk_test_handle_get_disk_type,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_media_size",
		 vmdk_test_handle_get_media_size,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_content_identifier",
		 vmdk_test_handle_get_content_identifier,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_parent_content_identifier",
		 vmdk_test_handle_get_parent_content_identifier,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_utf8_parent_filename_size",
		 vmdk_test_handle_get_utf8_parent_filename_size,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_utf8_parent_filename",
		 vmdk_test_handle_get_utf8_parent_filename,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_utf16_parent_filename_size",
		 vmdk_test_handle_get_utf16_parent_filename_size,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_utf16_parent_filename",
		 vmdk_test_handle_get_utf16_parent_filename,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_number_of_extents",
		 vmdk_test_handle_get_number_of_extents,
		 handle );

		VMDK_TEST_RUN_WITH_ARGS(
		 "libvmdk_handle_get_extent_descriptor",
		 vmdk_test_handle_get_extent_descriptor,
		 handle );

		/* Clean up
		 */
		result = vmdk_test_handle_close_source(
		          &handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

