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
#include "vmdk_test_libc.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libcpath.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_handle.h"
#include "../libvmdk/libvmdk_libcdata.h"

#include "../libvmdk/cowd_sparse_file_header.h"
#include "../libvmdk/vmdk_sparse_file_header.h"

#if defined( WINAPI )
#define VMDK_TEST_HANDLE_SEPARATOR	"\\"
#else
#define VMDK_TEST_HANDLE_SEPARATOR	"/"
#endif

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

/* Opens a synthetic image from memory ranges
 * The extent data files are only opened if an extent file IO pool is requested
 * Returns 1 if successful, 0 if the handle cannot be opened or -1 if the extent data files cannot be opened
 */
int vmdk_test_handle_open_synthetic_image(
     libvmdk_handle_t **handle,
     libbfio_handle_t **file_io_handle,
     libbfio_pool_t **file_io_pool,
     const char *descriptor,
     uint8_t *first_extent_data,
     size_t first_extent_data_size,
     uint8_t *second_extent_data,
     size_t second_extent_data_size )
{
	libbfio_handle_t *extent_file_io_handle = NULL;
	libcerror_error_t *error                = NULL;
	uint8_t *extent_data                    = NULL;
	size_t extent_data_size                 = 0;
	int extent_index                        = 0;
	int number_of_extents                   = 1;
	int result                              = 0;

	if( second_extent_data != NULL )
	{
		number_of_extents = 2;
	}
	if( ( libvmdk_handle_initialize(
	       handle,
	       &error ) != 1 )
	 || ( libbfio_memory_range_initialize(
	       file_io_handle,
	       &error ) != 1 )
	 || ( libbfio_memory_range_set(
	       *file_io_handle,
	       (uint8_t *) descriptor,
	       narrow_string_length(
	        descriptor ),
	       &error ) != 1 )
	 || ( libvmdk_handle_open_file_io_handle(
	       *handle,
	       *file_io_handle,
	       LIBVMDK_OPEN_READ,
	       &error ) != 1 )
	 || ( libbfio_pool_initialize(
	       file_io_pool,
	       number_of_extents,
	       0,
	       &error ) != 1 ) )
	{
		goto on_error;
	}
	for( extent_index = 0;
	     extent_index < number_of_extents;
	     extent_index++ )
	{
		extent_data      = ( extent_index == 0 ) ? first_extent_data : second_extent_data;
		extent_data_size = ( extent_index == 0 ) ? first_extent_data_size : second_extent_data_size;

		if( ( libbfio_memory_range_initialize(
		       &extent_file_io_handle,
		       &error ) != 1 )
		 || ( libbfio_memory_range_set(
		       extent_file_io_handle,
		       extent_data,
		       extent_data_size,
		       &error ) != 1 )
		 || ( libbfio_pool_set_handle(
		       *file_io_pool,
		       extent_index,
		       extent_file_io_handle,
		       LIBBFIO_OPEN_READ,
		       &error ) != 1 ) )
		{
			goto on_error;
		}
		extent_file_io_handle = NULL;
	}
	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          *handle,
	          *file_io_pool,
	          &error );

	if( result != 1 )
	{
		libcerror_error_free(
		 &error );

		return( -1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &extent_file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Closes a synthetic image
 */
void vmdk_test_handle_close_synthetic_image(
      libvmdk_handle_t **handle,
      libbfio_handle_t **file_io_handle,
      libbfio_pool_t **file_io_pool )
{
	if( *handle != NULL )
	{
		libvmdk_handle_free(
		 handle,
		 NULL );
	}
	if( *file_io_pool != NULL )
	{
		libbfio_pool_free(
		 file_io_pool,
		 NULL );
	}
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
}

/* Builds a synthetic VMDK sparse extent of 24 sectors
 * The extent has 4 grains of 16 sectors, of which only the first one is stored, filled with value
 */
void vmdk_test_handle_build_sparse_extent(
      uint8_t *extent_data,
      uint8_t value )
{
	vmdk_sparse_file_header_t *header = NULL;

	memory_set(
	 extent_data,
	 0,
	 512 * 24 );

	header = (vmdk_sparse_file_header_t *) extent_data;

	memory_copy(
	 header->signature,
	 "KDMV",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID );
	byte_stream_copy_from_uint64_little_endian(
	 header->maximum_data_number_of_sectors,
	 (uint64_t) 64 );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 512 );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 header->metadata_number_of_sectors,
	 (uint64_t) 8 );
	header->single_end_of_line_character        = (uint8_t) '\n';
	header->non_end_of_line_character           = (uint8_t) ' ';
	header->first_double_end_of_line_character  = (uint8_t) '\r';
	header->second_double_end_of_line_character = (uint8_t) '\n';

	/* The grain directory in sector 1 refers to the grain table in sector 2
	 * and the first entry of the grain table to the grain data in sector 8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( extent_data[ 512 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( extent_data[ 1024 ] ),
	 8 );

	memory_set(
	 &( extent_data[ 512 * 8 ] ),
	 value,
	 512 * 16 );
}

/* Values of the failing file IO handle functions
 */
int vmdk_test_handle_io_is_open_result = 0;
int vmdk_test_handle_io_close_result   = 0;

/* File IO handle is open function that returns the configured value
 */
int vmdk_test_handle_io_is_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )

	if( vmdk_test_handle_io_is_open_result == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "vmdk_test_handle_io_is_open: unable to determine if is open." );
	}
	return( vmdk_test_handle_io_is_open_result );
}

/* File IO handle open function
 */
int vmdk_test_handle_io_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     int access_flags VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( access_flags )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* File IO handle close function that returns the configured value
 */
int vmdk_test_handle_io_close(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )

	if( vmdk_test_handle_io_close_result != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "vmdk_test_handle_io_close: unable to close." );
	}
	return( vmdk_test_handle_io_close_result );
}

/* File IO handle read function that always fails
 */
ssize_t vmdk_test_handle_io_read(
         intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
         uint8_t *buffer VMDK_TEST_ATTRIBUTE_UNUSED,
         size_t size VMDK_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( buffer )
	VMDK_TEST_UNREFERENCED_PARAMETER( size )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_IO,
	 LIBCERROR_IO_ERROR_READ_FAILED,
	 "vmdk_test_handle_io_read: unable to read." );

	return( -1 );
}

/* File IO handle seek offset function
 */
off64_t vmdk_test_handle_io_seek_offset(
         intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
         off64_t offset,
         int whence VMDK_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( whence )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( offset );
}

/* Tests the handle open functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_with_failing_file_io_handle(
     void )
{
	uint8_t file_data[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	int result                       = 0;
	int test_number                  = 0;

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) file_data,
	          NULL,
	          NULL,
	          &vmdk_test_handle_io_open,
	          &vmdk_test_handle_io_close,
	          &vmdk_test_handle_io_read,
	          NULL,
	          &vmdk_test_handle_io_seek_offset,
	          NULL,
	          &vmdk_test_handle_io_is_open,
	          NULL,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with is open failing, read failing and with read and close failing
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		vmdk_test_handle_io_is_open_result = ( test_number == 0 ) ? -1 : 0;
		vmdk_test_handle_io_close_result   = ( test_number == 2 ) ? -1 : 0;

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

		result = libvmdk_check_file_signature_file_io_handle(
		          file_io_handle,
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
	vmdk_test_handle_io_close_result = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_free(
	          &handle,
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
	vmdk_test_handle_io_is_open_result = 0;
	vmdk_test_handle_io_close_result   = 0;

	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* The number of functions called by vmdk_test_handle_call_descriptor_function
 */
#define VMDK_TEST_HANDLE_NUMBER_OF_DESCRIPTOR_FUNCTIONS	8

/* Calls a handle function that requires the descriptor file
 * Returns the return value of the function
 */
int vmdk_test_handle_call_descriptor_function(
     libvmdk_handle_t *handle,
     int function_index,
     size_t string_size,
     libcerror_error_t **error )
{
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libvmdk_extent_descriptor_t *extent_descriptor = NULL;
	size_t value_size                              = 0;
	uint32_t value_32bit                           = 0;
	int value                                      = 0;
	int result                                     = 0;

	switch( function_index )
	{
		case 0:
			result = libvmdk_handle_get_content_identifier(
			          handle,
			          &value_32bit,
			          error );
			break;

		case 1:
			result = libvmdk_handle_get_parent_content_identifier(
			          handle,
			          &value_32bit,
			          error );
			break;

		case 2:
			result = libvmdk_handle_get_utf8_parent_filename_size(
			          handle,
			          &value_size,
			          error );
			break;

		case 3:
			result = libvmdk_handle_get_utf8_parent_filename(
			          handle,
			          utf8_string,
			          string_size,
			          error );
			break;

		case 4:
			result = libvmdk_handle_get_utf16_parent_filename_size(
			          handle,
			          &value_size,
			          error );
			break;

		case 5:
			result = libvmdk_handle_get_utf16_parent_filename(
			          handle,
			          utf16_string,
			          string_size,
			          error );
			break;

		case 6:
			result = libvmdk_handle_get_number_of_extents(
			          handle,
			          &value,
			          error );
			break;

		case 7:
			result = libvmdk_handle_get_extent_descriptor(
			          handle,
			          0,
			          &extent_descriptor,
			          error );
			break;

		default:
			result = -1;
			break;
	}
	if( extent_descriptor != NULL )
	{
		libvmdk_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );
	}
	return( result );
}

/* Tests the error cases of the handle functions with synthetic images
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_synthetic_error_cases(
     void )
{
	uint8_t extent_data[ 512 * 32 ];
	uint8_t parent_extent_data[ 512 * 32 ];
	uint8_t read_buffer[ 512 * 32 ];

	const char *flat_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11111111\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"parentFileNameHint=\"parent.vmdk\"\n"
		"\n"
		"# Extent description\n"
		"RW 32 FLAT \"flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *sparse_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"sparse.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *child_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=33333333\n"
		"parentCID=11111111\n"
		"createType=\"monolithicSparse\"\n"
		"parentFileNameHint=\"parent.vmdk\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"child.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_handle_t *parent_file_io_handle    = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libbfio_pool_t *parent_file_io_pool        = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_handle_t *handle                   = NULL;
	libvmdk_handle_t *parent_handle            = NULL;
	libvmdk_internal_handle_t *internal_handle = NULL;
	size64_t media_size                        = 0;
	off64_t offset                             = 0;
	ssize_t read_count                         = 0;
	int function_index                         = 0;
	int result                                 = 0;

	/* Test the functions that require the descriptor file on a handle that is not open
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < VMDK_TEST_HANDLE_NUMBER_OF_DESCRIPTOR_FUNCTIONS;
	     function_index++ )
	{
		result = vmdk_test_handle_call_descriptor_function(
		          handle,
		          function_index,
		          64,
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
	internal_handle = (libvmdk_internal_handle_t *) handle;

	/* The access flags are checked before the descriptor file
	 */
	internal_handle->access_flags = LIBVMDK_ACCESS_FLAG_READ;

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          (libbfio_pool_t *) extent_data,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = 0;

	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a handle of which the extent data files were not opened
	 */
	memory_set(
	 extent_data,
	 0x5a,
	 512 * 32 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          flat_descriptor,
	          extent_data,
	          512 * 32,
	          extent_data,
	          512 * 32 );

	/* The number of extents does not match the number of file IO handles
	 */
	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	internal_handle = (libvmdk_internal_handle_t *) handle;

	read_count = libvmdk_handle_read_buffer(
	              handle,
	              read_buffer,
	              16,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libvmdk_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* A descriptor can only be read once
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

	libcerror_error_free(
	 &error );

	/* Test unsupported access flags
	 */
	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_ACCESS_FLAG_READ | LIBVMDK_ACCESS_FLAG_WRITE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = 0;

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = LIBVMDK_ACCESS_FLAG_READ | LIBVMDK_ACCESS_FLAG_WRITE;

	result = libvmdk_handle_open_extent_data_files(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a flat image
	 */
	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          flat_descriptor,
	          extent_data,
	          512 * 32,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The parent filename does not fit in a string of 4 characters
	 */
	for( function_index = 3;
	     function_index <= 5;
	     function_index += 2 )
	{
		result = vmdk_test_handle_call_descriptor_function(
		          handle,
		          function_index,
		          4,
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
	offset = libvmdk_handle_seek_offset(
	          handle,
	          0,
	          88,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a flat extent data file that is smaller than described
	 */
	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          flat_descriptor,
	          extent_data,
	          512,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a sparse image
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 (uint64_t) media_size,
	 (uint64_t) 32768 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16384,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16384 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 8191 ]",
	 read_buffer[ 8191 ],
	 (uint8_t) 0x33 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 8192 ]",
	 read_buffer[ 8192 ],
	 (uint8_t) 0 );

#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test with memset failing while filling a sparse grain
	 */
	vmdk_test_memset_attempts_before_fail = 0;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              8192,
	              &error );

	if( vmdk_test_memset_attempts_before_fail != -1 )
	{
		vmdk_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		libcerror_error_free(
		 &error );
	}
	/* Test with memcpy failing while copying a stored grain
	 */
	vmdk_test_memcpy_attempts_before_fail = 0;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	if( vmdk_test_memcpy_attempts_before_fail != -1 )
	{
		vmdk_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a sparse image with a grain that is stored outside the extent data file
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( extent_data[ 1024 ] ),
	 4096 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a sparse image with a grain table that is stored outside the extent data file
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	byte_stream_copy_from_uint32_little_endian(
	 &( extent_data[ 512 ] ),
	 4096 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a sparse image with a grain directory that is stored outside the extent data file
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->primary_grain_directory_sector_number,
	 (uint64_t) 4096 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test grain compression, which is only supported for stream optimized disks
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION );
	byte_stream_copy_from_uint16_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->compression_method,
	 1 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test an extent data file that is not a sparse extent
	 */
	memory_set(
	 extent_data,
	 0,
	 512 * 24 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a child with a parent that is smaller
	 */
	memory_set(
	 parent_extent_data,
	 0x11,
	 512 * 32 );

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          child_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_open_synthetic_image(
	          &parent_handle,
	          &parent_file_io_handle,
	          &parent_file_io_pool,
	          flat_descriptor,
	          parent_extent_data,
	          512 * 32,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Reading a sparse grain requires the parent
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              8192,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_handle_set_parent_handle(
	          handle,
	          parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              8192,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0x11 );

	/* The third grain is beyond the end of the parent
	 */
	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              16384,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* A parent of which the extent data files are not open cannot be read
	 */
	result = libvmdk_handle_close(
	          parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              8192,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	vmdk_test_handle_close_synthetic_image(
	 &parent_handle,
	 &parent_file_io_handle,
	 &parent_file_io_pool );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	vmdk_test_handle_close_synthetic_image(
	 &parent_handle,
	 &parent_file_io_handle,
	 &parent_file_io_pool );

	return( 0 );
}

/* A memory based file IO handle that can fail a specific read or signal a handle to abort
 */
typedef struct vmdk_test_handle_data_io vmdk_test_handle_data_io_t;

struct vmdk_test_handle_data_io
{
	/* The data
	 */
	uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* The number of reads before a read fails, -1 to not fail
	 */
	int reads_before_fail;

	/* The handle to signal to abort on read, NULL if not set
	 */
	libvmdk_handle_t *abort_handle;
};

/* File IO handle read function of the data IO handle
 */
ssize_t vmdk_test_handle_data_io_read(
         intptr_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error )
{
	vmdk_test_handle_data_io_t *data_io = (vmdk_test_handle_data_io_t *) io_handle;

	if( data_io->reads_before_fail == 0 )
	{
		data_io->reads_before_fail = -1;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "vmdk_test_handle_data_io_read: unable to read." );

		return( -1 );
	}
	else if( data_io->reads_before_fail > 0 )
	{
		data_io->reads_before_fail--;
	}
	if( data_io->abort_handle != NULL )
	{
		if( libvmdk_handle_signal_abort(
		     data_io->abort_handle,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( ( data_io->offset < 0 )
	 || ( (size_t) data_io->offset >= data_io->data_size ) )
	{
		return( 0 );
	}
	if( size > ( data_io->data_size - (size_t) data_io->offset ) )
	{
		size = data_io->data_size - (size_t) data_io->offset;
	}
	memory_copy(
	 buffer,
	 &( data_io->data[ data_io->offset ] ),
	 size );

	data_io->offset += (off64_t) size;

	return( (ssize_t) size );
}

/* File IO handle seek offset function of the data IO handle
 */
off64_t vmdk_test_handle_data_io_seek_offset(
         intptr_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	vmdk_test_handle_data_io_t *data_io = (vmdk_test_handle_data_io_t *) io_handle;

	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += data_io->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) data_io->data_size;
	}
	data_io->offset = offset;

	return( offset );
}

/* File IO handle get size function of the data IO handle
 */
int vmdk_test_handle_data_io_get_size(
     intptr_t *io_handle,
     size64_t *size,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	*size = (size64_t) ( (vmdk_test_handle_data_io_t *) io_handle )->data_size;

	return( 1 );
}

/* Opens a sparse image of which the extent data file is read by the data IO handle
 * Returns 1 if successful, -1 if the extent data files cannot be opened or 0 on another error
 */
int vmdk_test_handle_open_data_io_image(
     libvmdk_handle_t **handle,
     libbfio_handle_t **file_io_handle,
     libbfio_pool_t **file_io_pool,
     const char *descriptor,
     vmdk_test_handle_data_io_t *data_io )
{
	libbfio_handle_t *extent_file_io_handle = NULL;
	libcerror_error_t *error                = NULL;
	int result                              = 0;

	if( ( libvmdk_handle_initialize(
	       handle,
	       &error ) != 1 )
	 || ( libbfio_memory_range_initialize(
	       file_io_handle,
	       &error ) != 1 )
	 || ( libbfio_memory_range_set(
	       *file_io_handle,
	       (uint8_t *) descriptor,
	       narrow_string_length(
	        descriptor ),
	       &error ) != 1 )
	 || ( libvmdk_handle_open_file_io_handle(
	       *handle,
	       *file_io_handle,
	       LIBVMDK_OPEN_READ,
	       &error ) != 1 )
	 || ( libbfio_pool_initialize(
	       file_io_pool,
	       1,
	       0,
	       &error ) != 1 )
	 || ( libbfio_handle_initialize(
	       &extent_file_io_handle,
	       (intptr_t *) data_io,
	       NULL,
	       NULL,
	       &vmdk_test_handle_io_open,
	       &vmdk_test_handle_io_close,
	       &vmdk_test_handle_data_io_read,
	       NULL,
	       &vmdk_test_handle_data_io_seek_offset,
	       NULL,
	       &vmdk_test_handle_io_is_open,
	       &vmdk_test_handle_data_io_get_size,
	       LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	       &error ) != 1 )
	 || ( libbfio_pool_set_handle(
	       *file_io_pool,
	       0,
	       extent_file_io_handle,
	       LIBBFIO_OPEN_READ,
	       &error ) != 1 ) )
	{
		libcerror_error_free(
		 &error );

		if( extent_file_io_handle != NULL )
		{
			libbfio_handle_free(
			 &extent_file_io_handle,
			 NULL );
		}
		return( 0 );
	}
	result = libvmdk_handle_open_extent_data_files_file_io_pool(
	          *handle,
	          *file_io_pool,
	          &error );

	if( result != 1 )
	{
		libcerror_error_free(
		 &error );

		return( -1 );
	}
	return( 1 );
}

/* Tests reading a sparse image of which reads of the extent data file fail
 * and that is signalled to abort while reading
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_with_failing_extent_data_file(
     void )
{
	vmdk_test_handle_data_io_t data_io;
	uint8_t extent_data[ 512 * 24 ];
	uint8_t read_buffer[ 512 * 64 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"sparse.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	ssize_t read_count               = 0;
	int number_of_open_failures      = 0;
	int number_of_read_failures      = 0;
	int result                       = 0;
	int test_number                  = 0;

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	/* Test with the read of the extent data file failing at every possible read
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		data_io.data              = extent_data;
		data_io.data_size         = 512 * 24;
		data_io.offset            = 0;
		data_io.reads_before_fail = test_number;
		data_io.abort_handle      = NULL;

		vmdk_test_handle_io_is_open_result = 1;

		result = vmdk_test_handle_open_data_io_image(
		          &handle,
		          &file_io_handle,
		          &file_io_pool,
		          descriptor,
		          &data_io );

		VMDK_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		if( result != 1 )
		{
			number_of_open_failures++;
		}
		else
		{
			read_count = libvmdk_handle_read_buffer_at_offset(
			              handle,
			              read_buffer,
			              16,
			              0,
			              &error );

			if( read_count != 16 )
			{
				VMDK_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) -1 );

				libcerror_error_free(
				 &error );

				number_of_read_failures++;
			}
		}
		result = ( data_io.reads_before_fail != -1 );

		data_io.reads_before_fail = -1;

		vmdk_test_handle_close_synthetic_image(
		 &handle,
		 &file_io_handle,
		 &file_io_pool );

		if( result != 0 )
		{
			break;
		}
	}
	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_open_failures",
	 number_of_open_failures,
	 0 );

	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_read_failures",
	 number_of_read_failures,
	 0 );

	/* Test signal abort while reading, which stops the read after the first grain
	 */
	data_io.data              = extent_data;
	data_io.data_size         = 512 * 24;
	data_io.offset            = 0;
	data_io.reads_before_fail = -1;
	data_io.abort_handle      = NULL;

	result = vmdk_test_handle_open_data_io_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          descriptor,
	          &data_io );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_io.abort_handle = handle;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              512 * 64,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8192 );

	data_io.abort_handle = NULL;

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	vmdk_test_handle_io_is_open_result = 0;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	vmdk_test_handle_io_is_open_result = 0;

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) && defined( HAVE_VMDK_TEST_RWLOCK )

/* The number of functions called by vmdk_test_handle_call_locked_function
 */
#define VMDK_TEST_HANDLE_NUMBER_OF_LOCKED_FUNCTIONS	19

/* Calls a handle function that uses the read/write lock
 * Returns the return value of the function
 */
int vmdk_test_handle_call_locked_function(
     libvmdk_handle_t *handle,
     int function_index,
     libcerror_error_t **error )
{
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];
	uint8_t read_buffer[ 16 ];

	libvmdk_extent_descriptor_t *extent_descriptor = NULL;
	size64_t media_size                            = 0;
	size_t string_size                             = 0;
	off64_t offset                                 = 0;
	uint32_t value_32bit                           = 0;
	int value                                      = 0;
	int result                                     = 0;

	switch( function_index )
	{
		case 0:
			result = (int) libvmdk_handle_read_buffer(
			                handle,
			                read_buffer,
			                16,
			                error );
			break;

		case 1:
			result = (int) libvmdk_handle_read_buffer_at_offset(
			                handle,
			                read_buffer,
			                16,
			                0,
			                error );
			break;

		case 2:
			result = (int) libvmdk_handle_seek_offset(
			                handle,
			                16,
			                SEEK_SET,
			                error );
			break;

		case 3:
			result = libvmdk_handle_get_offset(
			          handle,
			          &offset,
			          error );
			break;

		case 4:
			result = libvmdk_handle_set_maximum_number_of_open_handles(
			          handle,
			          4,
			          error );
			break;

		case 5:
			result = libvmdk_handle_get_disk_type(
			          handle,
			          &value,
			          error );
			break;

		case 6:
			result = libvmdk_handle_get_media_size(
			          handle,
			          &media_size,
			          error );
			break;

		case 7:
			result = libvmdk_handle_get_content_identifier(
			          handle,
			          &value_32bit,
			          error );
			break;

		case 8:
			result = libvmdk_handle_get_parent_content_identifier(
			          handle,
			          &value_32bit,
			          error );
			break;

		case 9:
			result = libvmdk_handle_get_utf8_parent_filename_size(
			          handle,
			          &string_size,
			          error );
			break;

		case 10:
			result = libvmdk_handle_get_utf8_parent_filename(
			          handle,
			          utf8_string,
			          64,
			          error );
			break;

		case 11:
			result = libvmdk_handle_get_utf16_parent_filename_size(
			          handle,
			          &string_size,
			          error );
			break;

		case 12:
			result = libvmdk_handle_get_utf16_parent_filename(
			          handle,
			          utf16_string,
			          64,
			          error );
			break;

		case 13:
			result = libvmdk_handle_get_number_of_extents(
			          handle,
			          &value,
			          error );
			break;

		case 14:
			result = libvmdk_handle_get_extent_descriptor(
			          handle,
			          0,
			          &extent_descriptor,
			          error );
			break;

		case 15:
			result = libvmdk_handle_set_extent_data_files_path(
			          handle,
			          "data",
			          4,
			          error );
			break;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
		case 16:
			result = libvmdk_handle_set_extent_data_files_path_wide(
			          handle,
			          L"data",
			          4,
			          error );
			break;
#endif
		case 17:
			result = libvmdk_handle_close(
			          handle,
			          error );
			break;

		case 18:
			result = libvmdk_handle_signal_abort(
			          handle,
			          error );
			break;

		default:
			result = -1;
			break;
	}
	if( extent_descriptor != NULL )
	{
		libvmdk_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );
	}
	return( result );
}

/* Tests the handle functions with read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_write_lock_failures(
     void )
{
	uint8_t extent_data[ 4096 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=11111111\n"
		"createType=\"monolithicFlat\"\n"
		"parentFileNameHint=\"parent.vmdk\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"child-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *parent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11111111\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"parent-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle        = NULL;
	libbfio_handle_t *parent_file_io_handle = NULL;
	libbfio_pool_t *file_io_pool            = NULL;
	libbfio_pool_t *parent_file_io_pool     = NULL;
	libcerror_error_t *error                = NULL;
	libvmdk_handle_t *handle                = NULL;
	libvmdk_handle_t *parent_handle         = NULL;
	int *attempts_before_fail               = NULL;
	int expected_number_of_failures         = 0;
	int function_index                      = 0;
	int lock_function_index                 = 0;
	int number_of_failures                  = 0;
	int result                              = 0;
	int test_number                         = 0;

	memory_set(
	 extent_data,
	 0,
	 4096 );

	/* Test libvmdk_handle_initialize with pthread_rwlock_init failing
	 */
	vmdk_test_pthread_rwlock_init_attempts_before_fail = 0;

	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	if( vmdk_test_pthread_rwlock_init_attempts_before_fail != -1 )
	{
		vmdk_test_pthread_rwlock_init_attempts_before_fail = -1;

		libvmdk_handle_free(
		 &handle,
		 NULL );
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
	/* Test the functions with grabbing and releasing of the lock failing
	 */
	for( function_index = 0;
	     function_index < VMDK_TEST_HANDLE_NUMBER_OF_LOCKED_FUNCTIONS;
	     function_index++ )
	{
#if !defined( HAVE_WIDE_CHARACTER_TYPE )
		if( function_index == 16 )
		{
			continue;
		}
#endif
		number_of_failures = 0;

		for( lock_function_index = 0;
		     lock_function_index < 3;
		     lock_function_index++ )
		{
			if( lock_function_index == 0 )
			{
				attempts_before_fail = &vmdk_test_pthread_rwlock_rdlock_attempts_before_fail;
			}
			else if( lock_function_index == 1 )
			{
				attempts_before_fail = &vmdk_test_pthread_rwlock_wrlock_attempts_before_fail;
			}
			else
			{
				attempts_before_fail = &vmdk_test_pthread_rwlock_unlock_attempts_before_fail;
			}
			result = vmdk_test_handle_open_synthetic_image(
			          &handle,
			          &file_io_handle,
			          &file_io_pool,
			          descriptor,
			          extent_data,
			          4096,
			          NULL,
			          0 );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = 0;

			result = vmdk_test_handle_call_locked_function(
			          handle,
			          function_index,
			          &error );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;
			}
			else
			{
				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				VMDK_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				number_of_failures++;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			result = libvmdk_handle_free(
			          &handle,
			          &error );

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			libbfio_pool_free(
			 &file_io_pool,
			 NULL );
			libbfio_handle_free(
			 &file_io_handle,
			 NULL );
		}
		/* signal_abort does not use the lock, the other functions grab and release it
		 */
		expected_number_of_failures = 2;

		if( function_index == 18 )
		{
			expected_number_of_failures = 0;
		}
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "number_of_failures",
		 number_of_failures,
		 expected_number_of_failures );
	}
	/* Test libvmdk_handle_open_file_io_handle with the lock failing
	 */
	for( lock_function_index = 0;
	     lock_function_index < 2;
	     lock_function_index++ )
	{
		attempts_before_fail = ( lock_function_index == 0 ) ? &vmdk_test_pthread_rwlock_wrlock_attempts_before_fail : &vmdk_test_pthread_rwlock_unlock_attempts_before_fail;

		for( test_number = 0;
		     test_number < 32;
		     test_number++ )
		{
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
			          (uint8_t *) descriptor,
			          narrow_string_length(
			           descriptor ),
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number;

			result = libvmdk_handle_open_file_io_handle(
			          handle,
			          file_io_handle,
			          LIBVMDK_OPEN_READ,
			          &error );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				test_number = 32;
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
			libvmdk_handle_free(
			 &handle,
			 NULL );
			libbfio_handle_free(
			 &file_io_handle,
			 NULL );
		}
	}
	/* Test libvmdk_handle_set_parent_handle with the lock failing
	 */
	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          descriptor,
	          extent_data,
	          4096,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_open_synthetic_image(
	          &parent_handle,
	          &parent_file_io_handle,
	          &parent_file_io_pool,
	          parent_descriptor,
	          extent_data,
	          4096,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libvmdk_handle_set_parent_handle(
	          handle,
	          parent_handle,
	          &error );

	if( vmdk_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		vmdk_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
	/* The first release of a lock is that of the content identifier of the parent
	 */
	vmdk_test_pthread_rwlock_unlock_attempts_before_fail = 1;

	result = libvmdk_handle_set_parent_handle(
	          handle,
	          parent_handle,
	          &error );

	if( vmdk_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vmdk_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
	/* Test libvmdk_handle_free with pthread_rwlock_destroy failing
	 */
	vmdk_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libvmdk_handle_free(
	          &handle,
	          &error );

	if( vmdk_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		vmdk_test_pthread_rwlock_destroy_attempts_before_fail = -1;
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

		libcerror_error_free(
		 &error );
	}
	result = libvmdk_handle_free(
	          &parent_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );
	libbfio_pool_free(
	 &parent_file_io_pool,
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
	libvmdk_handle_free(
	 &handle,
	 NULL );
	libvmdk_handle_free(
	 &parent_handle,
	 NULL );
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
	if( parent_file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &parent_file_io_pool,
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

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) && defined( HAVE_VMDK_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Opens, reads and closes an image on disk
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_handle_open_read_close_image(
     const char *filename,
     libcerror_error_t **error )
{
	uint8_t read_buffer[ 16 ];

	libvmdk_handle_t *handle = NULL;
	int result               = -1;

	if( libvmdk_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ( libvmdk_handle_open(
	       handle,
	       filename,
	       LIBVMDK_OPEN_READ,
	       error ) == 1 )
	 && ( libvmdk_handle_open_extent_data_files(
	       handle,
	       error ) == 1 )
	 && ( libvmdk_handle_read_buffer_at_offset(
	       handle,
	       read_buffer,
	       16,
	       0,
	       error ) == 16 )
	 && ( libvmdk_handle_close(
	       handle,
	       error ) == 0 ) )
	{
		result = 1;
	}
	if( libvmdk_handle_free(
	     &handle,
	     ( result == 1 ) ? error : NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Returns the attempts before fail value of a memory or lock function, or NULL if not available
 */
int *vmdk_test_handle_get_attempts_before_fail(
      int function_index VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( function_index )

#if defined( HAVE_VMDK_TEST_MEMORY )
	if( function_index == 0 )
	{
		return( &vmdk_test_malloc_attempts_before_fail );
	}
	else if( function_index == 1 )
	{
		return( &vmdk_test_realloc_attempts_before_fail );
	}
#if defined( OPTIMIZATION_DISABLED )
	else if( function_index == 2 )
	{
		return( &vmdk_test_memset_attempts_before_fail );
	}
	else if( function_index == 3 )
	{
		return( &vmdk_test_memcpy_attempts_before_fail );
	}
#endif
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
#if defined( HAVE_VMDK_TEST_RWLOCK )
	if( function_index == 4 )
	{
		return( &vmdk_test_pthread_rwlock_init_attempts_before_fail );
	}
	else if( function_index == 5 )
	{
		return( &vmdk_test_pthread_rwlock_destroy_attempts_before_fail );
	}
	else if( function_index == 6 )
	{
		return( &vmdk_test_pthread_rwlock_rdlock_attempts_before_fail );
	}
	else if( function_index == 7 )
	{
		return( &vmdk_test_pthread_rwlock_wrlock_attempts_before_fail );
	}
	else if( function_index == 8 )
	{
		return( &vmdk_test_pthread_rwlock_unlock_attempts_before_fail );
	}
#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */
	return( NULL );
}

/* Tests opening and reading images with each of the memory and lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_read_close_failures(
     void )
{
	uint8_t embedded_data[ 512 * 24 ];
	uint8_t extent_data[ 512 * 24 ];

	/* A sparse extent with a descriptor file
	 */
	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"vmdk_test_handle_sweep-s001.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	/* A monolithic sparse extent with a descriptor file that refers to another name
	 */
	const char *monolithic_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"vmdk_test_handle_sweep-s001.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	/* The descriptor embedded in a monolithic sparse extent
	 */
	const char *embedded_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"vmdk_test_handle_sweep-embedded.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *filenames[ 3 ] = {
		"." VMDK_TEST_HANDLE_SEPARATOR "vmdk_test_handle_sweep.vmdk",
		"." VMDK_TEST_HANDLE_SEPARATOR "vmdk_test_handle_sweep-monolithic.vmdk",
		"." VMDK_TEST_HANDLE_SEPARATOR "vmdk_test_handle_sweep-embedded.vmdk" };

	libcerror_error_t *error  = NULL;
	int *attempts_before_fail = NULL;
	int function_index        = 0;
	int image_index           = 0;
	int result                = 0;
	int test_number           = 0;

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	/* The embedded descriptor is stored in sectors 6 and 7, after the grain table
	 */
	vmdk_test_handle_build_sparse_extent(
	 embedded_data,
	 0x33 );

	memory_copy(
	 &( embedded_data[ 512 * 6 ] ),
	 embedded_descriptor,
	 narrow_string_length(
	  embedded_descriptor ) );

	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) embedded_data )->descriptor_sector_number,
	 (uint64_t) 6 );
	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) embedded_data )->descriptor_number_of_sectors,
	 (uint64_t) 2 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_sweep.vmdk",
	          (const uint8_t *) descriptor,
	          narrow_string_length(
	           descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_sweep-monolithic.vmdk",
	          (const uint8_t *) monolithic_descriptor,
	          narrow_string_length(
	           monolithic_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_sweep-s001.vmdk",
	          extent_data,
	          512 * 24 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_sweep-embedded.vmdk",
	          embedded_data,
	          512 * 24 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( image_index = 0;
	     image_index < 3;
	     image_index++ )
	{
		result = vmdk_test_handle_open_read_close_image(
		          filenames[ image_index ],
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( function_index = 0;
		     function_index < 9;
		     function_index++ )
		{
			attempts_before_fail = vmdk_test_handle_get_attempts_before_fail(
			                        function_index );

			if( attempts_before_fail == NULL )
			{
				continue;
			}
			for( test_number = 0;
			     test_number < 1024;
			     test_number++ )
			{
				*attempts_before_fail = test_number;

				result = vmdk_test_handle_open_read_close_image(
				          filenames[ image_index ],
				          &error );

				if( error != NULL )
				{
					libcerror_error_free(
					 &error );

					VMDK_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );
				}
				else
				{
					VMDK_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					break;
				}
			}
			VMDK_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 1024 );
		}
	}
	remove(
	 "vmdk_test_handle_sweep.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-monolithic.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-s001.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-embedded.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "vmdk_test_handle_sweep.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-monolithic.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-s001.vmdk" );
	remove(
	 "vmdk_test_handle_sweep-embedded.vmdk" );

	return( 0 );
}

/* Tests the open functions with unsupported access flags, extents and descriptor read failures
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_unsupported_images(
     void )
{
	vmdk_test_handle_data_io_t data_io;
	uint8_t extent_data[ 512 * 24 ];
	uint8_t second_extent_data[ 512 * 24 ];
	uint8_t stream_data[ 512 * 4 ];

	const char *two_extents_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"s001.vmdk\"\n"
		"RW 64 SPARSE \"s002.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *zero_extent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 ZERO\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *stream_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"streamOptimized\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"stream.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle    = NULL;
	libbfio_pool_t *file_io_pool        = NULL;
	libcerror_error_t *error            = NULL;
	libvmdk_handle_t *handle            = NULL;
	vmdk_sparse_file_header_t *header   = NULL;
	size_t stream_data_size             = 0;
	int access_flags                    = 0;
	int result                          = 0;
	int test_number                     = 0;

	/* Test libvmdk_handle_open with unsupported access flags
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		access_flags = 0;

		if( test_number == 1 )
		{
			access_flags = LIBVMDK_ACCESS_FLAG_READ | LIBVMDK_ACCESS_FLAG_WRITE;
		}
		result = libvmdk_handle_open(
		          handle,
		          "vmdk_test_handle_missing.vmdk",
		          access_flags,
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
	/* Test reading the descriptor with each of the reads failing
	 */
	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &data_io,
	          NULL,
	          NULL,
	          &vmdk_test_handle_io_open,
	          &vmdk_test_handle_io_close,
	          &vmdk_test_handle_data_io_read,
	          NULL,
	          &vmdk_test_handle_data_io_seek_offset,
	          NULL,
	          &vmdk_test_handle_io_is_open,
	          &vmdk_test_handle_data_io_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_io.data         = (uint8_t *) zero_extent_descriptor;
	data_io.data_size    = narrow_string_length(
	                        zero_extent_descriptor );
	data_io.abort_handle = NULL;

	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		data_io.offset            = 0;
		data_io.reads_before_fail = test_number;

		result = libvmdk_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBVMDK_OPEN_READ,
		          &error );

		if( data_io.reads_before_fail != -1 )
		{
			data_io.reads_before_fail = -1;

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			break;
		}
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libvmdk_handle_free(
		          &handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_handle_initialize(
		          &handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "test_number",
	 test_number,
	 0 );

	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 16 );

	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test sparse extents of which the grain sizes do not match
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	vmdk_test_handle_build_sparse_extent(
	 second_extent_data,
	 0x44 );

	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) second_extent_data )->grain_number_of_sectors,
	 (uint64_t) 32 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          two_extents_descriptor,
	          extent_data,
	          512 * 24,
	          second_extent_data,
	          512 * 24 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a ZERO extent, which is not supported
	 */
	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          zero_extent_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a stream optimized extent that refers to a footer,
	 * with data too small to contain it and with an invalid footer
	 */
	memory_set(
	 stream_data,
	 0,
	 512 * 4 );

	memory_copy(
	 stream_data,
	 extent_data,
	 512 );

	header = (vmdk_sparse_file_header_t *) stream_data;

	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION );
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) UINT64_MAX );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		stream_data_size = 512;

		if( test_number == 1 )
		{
			stream_data_size = 512 * 4;
		}
		result = vmdk_test_handle_open_synthetic_image(
		          &handle,
		          &file_io_handle,
		          &file_io_pool,
		          stream_descriptor,
		          stream_data,
		          stream_data_size,
		          NULL,
		          0 );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		vmdk_test_handle_close_synthetic_image(
		 &handle,
		 &file_io_handle,
		 &file_io_pool );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	return( 0 );
}

/* File IO handle get size function that fails
 */
int vmdk_test_handle_data_io_get_size_failing(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     size64_t *size VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( size )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_IO,
	 LIBCERROR_IO_ERROR_GENERIC,
	 "vmdk_test_handle_data_io_get_size_failing: unable to retrieve size." );

	return( -1 );
}

/* Tests the internal handle functions and the public functions with an invalid handle state
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_internal_functions(
     void )
{
	uint8_t extent_data[ 512 * 16 ];
	uint8_t read_buffer[ 1024 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11111111\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	vmdk_test_handle_data_io_t data_io;

	libbfio_handle_t *extent_file_io_handle    = NULL;
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcdata_array_t *empty_array              = NULL;
	libcdata_array_t *extent_values_array      = NULL;
	libcdata_array_t *null_entry_array         = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	libvmdk_extent_table_t *extent_table       = NULL;
	libvmdk_handle_t *handle                   = NULL;
	libvmdk_internal_handle_t *internal_handle = NULL;
	libvmdk_io_handle_t *io_handle             = NULL;
	off64_t offset                             = 0;
	ssize_t read_count                         = 0;
	int entry_index                            = 0;
	int result                                 = 0;
	int test_number                            = 0;

#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	uint8_t file_type                          = 0;
#endif

	memory_set(
	 extent_data,
	 0x5a,
	 512 * 16 );

	/* Test a handle that has not been opened
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libvmdk_internal_handle_t *) handle;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          (uint8_t *) descriptor,
	          narrow_string_length(
	           descriptor ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* libvmdk_handle_open_file_io_handle with: a missing file IO handle, no access flags,
	 * write access and a missing IO handle
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		io_handle = internal_handle->io_handle;

		if( test_number == 3 )
		{
			internal_handle->io_handle = NULL;
		}
		result = libvmdk_handle_open_file_io_handle(
		          handle,
		          ( test_number == 0 ) ? NULL : file_io_handle,
		          ( test_number == 1 ) ? 0 : ( ( test_number == 2 ) ? LIBVMDK_ACCESS_FLAG_READ | LIBVMDK_ACCESS_FLAG_WRITE : LIBVMDK_OPEN_READ ),
		          &error );

		internal_handle->io_handle = io_handle;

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
	/* libvmdk_internal_handle_open_read with: a missing handle and a missing IO handle
	 */
	result = libvmdk_internal_handle_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle                  = internal_handle->io_handle;
	internal_handle->io_handle = NULL;

	result = libvmdk_internal_handle_open_read(
	          internal_handle,
	          file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* libvmdk_handle_signal_abort and libvmdk_internal_handle_seek_offset with a missing IO handle
	 */
	result = libvmdk_handle_signal_abort(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	offset = libvmdk_internal_handle_seek_offset(
	          internal_handle,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	internal_handle->io_handle = io_handle;

	offset = libvmdk_internal_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* libvmdk_internal_handle_open_read_signature with a missing file type
	 */
	result = libvmdk_internal_handle_open_read_signature(
	          file_io_handle,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	vmdk_test_memset_attempts_before_fail = 0;

	result = libvmdk_internal_handle_open_read_signature(
	          file_io_handle,
	          &file_type,
	          &error );

	if( vmdk_test_memset_attempts_before_fail != -1 )
	{
		vmdk_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Read the descriptor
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

	result = libvmdk_internal_handle_open_read(
	          internal_handle,
	          file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_io.data              = extent_data;
	data_io.data_size         = 512 * 16;
	data_io.offset            = 0;
	data_io.reads_before_fail = -1;
	data_io.abort_handle      = NULL;

	vmdk_test_handle_io_is_open_result = 1;

	/* The first file IO handle fails to retrieve its size
	 */
	result = libbfio_handle_initialize(
	          &extent_file_io_handle,
	          (intptr_t *) &data_io,
	          NULL,
	          NULL,
	          &vmdk_test_handle_io_open,
	          &vmdk_test_handle_io_close,
	          &vmdk_test_handle_data_io_read,
	          NULL,
	          &vmdk_test_handle_data_io_seek_offset,
	          NULL,
	          &vmdk_test_handle_io_is_open,
	          &vmdk_test_handle_data_io_get_size_failing,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          extent_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_file_io_handle = NULL;

	result = libcdata_array_initialize(
	          &empty_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &null_entry_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          null_entry_array,
	          &entry_index,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* libvmdk_internal_handle_open_read_extent_data_files with:
	 * a missing handle, IO handle or descriptor file,
	 * a grain table or grains cache that is already set,
	 * a missing or empty extent values array, a missing entry and a size that cannot be retrieved
	 */
	io_handle           = internal_handle->io_handle;
	descriptor_file     = internal_handle->descriptor_file;
	extent_values_array = internal_handle->extent_values_array;

	for( test_number = 0;
	     test_number < 9;
	     test_number++ )
	{
		if( test_number == 1 )
		{
			internal_handle->io_handle = NULL;
		}
		else if( test_number == 2 )
		{
			internal_handle->descriptor_file = NULL;
		}
		else if( test_number == 3 )
		{
			internal_handle->grain_table = (libvmdk_grain_table_t *) read_buffer;
		}
		else if( test_number == 4 )
		{
			internal_handle->grains_cache = (libfcache_cache_t *) read_buffer;
		}
		else if( test_number == 5 )
		{
			internal_handle->extent_values_array = NULL;
		}
		else if( test_number == 6 )
		{
			internal_handle->extent_values_array = empty_array;
		}
		else if( test_number == 7 )
		{
			internal_handle->extent_values_array = null_entry_array;
		}
		result = libvmdk_internal_handle_open_read_extent_data_files(
		          ( test_number == 0 ) ? NULL : internal_handle,
		          file_io_pool,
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

		internal_handle->io_handle           = io_handle;
		internal_handle->descriptor_file     = descriptor_file;
		internal_handle->extent_values_array = extent_values_array;

		if( ( test_number == 3 )
		 || ( test_number == 4 ) )
		{
			internal_handle->grain_table  = NULL;
			internal_handle->grains_cache = NULL;
		}
		else if( test_number == 8 )
		{
			/* The grain table and grains cache are created before the size is retrieved
			 */
			result = libvmdk_handle_close(
			          handle,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	result = libvmdk_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVMDK_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_values_array = internal_handle->extent_values_array;

	/* libvmdk_handle_open_extent_data_files with: a missing extent values array,
	 * an empty extent values array and a missing entry
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		if( test_number == 0 )
		{
			internal_handle->extent_values_array = NULL;
		}
		else if( test_number == 1 )
		{
			internal_handle->extent_values_array = empty_array;
		}
		else
		{
			internal_handle->extent_values_array = null_entry_array;
		}
		result = libvmdk_handle_open_extent_data_files(
		          handle,
		          &error );

		internal_handle->extent_values_array = extent_values_array;

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* libvmdk_handle_set_extent_data_files_path with a missing extent table
	 */
	extent_table                  = internal_handle->extent_table;
	internal_handle->extent_table = NULL;

	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          "path",
	          4,
	          &error );

	internal_handle->extent_table = extent_table;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	internal_handle->extent_table = NULL;

	result = libvmdk_handle_set_extent_data_files_path_wide(
	          handle,
	          L"path",
	          4,
	          &error );

	internal_handle->extent_table = extent_table;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Open the extent data file
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	internal_handle = NULL;

	result = vmdk_test_handle_open_data_io_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          descriptor,
	          &data_io );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libvmdk_internal_handle_t *) handle;
	io_handle       = internal_handle->io_handle;
	descriptor_file = internal_handle->descriptor_file;

	/* libvmdk_internal_handle_read_buffer_from_file_io_pool with:
	 * a missing handle, IO handle or descriptor file and a negative current offset
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		if( test_number == 1 )
		{
			internal_handle->io_handle = NULL;
		}
		else if( test_number == 2 )
		{
			internal_handle->descriptor_file = NULL;
		}
		else if( test_number == 3 )
		{
			internal_handle->current_offset = -1;
		}
		read_count = libvmdk_internal_handle_read_buffer_from_file_io_pool(
		              ( test_number == 0 ) ? NULL : internal_handle,
		              file_io_pool,
		              read_buffer,
		              16,
		              &error );

		internal_handle->io_handle       = io_handle;
		internal_handle->descriptor_file = descriptor_file;
		internal_handle->current_offset  = 0;

		VMDK_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		libcerror_error_free(
		 &error );
	}
	/* Test with the extent data file being cut after it was opened
	 */
	data_io.data_size = 512;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              1024,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	result = libcdata_array_free(
	          &null_entry_array,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &empty_array,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_handle_io_is_open_result = 0;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &extent_file_io_handle,
		 NULL );
	}
	/* Restore the IO handle, so that it is freed with the handle
	 */
	if( ( internal_handle != NULL )
	 && ( internal_handle->io_handle == NULL ) )
	{
		internal_handle->io_handle = io_handle;
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	if( null_entry_array != NULL )
	{
		libcdata_array_free(
		 &null_entry_array,
		 NULL,
		 NULL );
	}
	if( empty_array != NULL )
	{
		libcdata_array_free(
		 &empty_array,
		 NULL,
		 NULL );
	}
	vmdk_test_handle_io_is_open_result = 0;

	return( 0 );
}

/* Tests reading a compressed grain that decompresses to less than the grain size
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_read_short_compressed_grain(
     void )
{
	uint8_t extent_data[ 512 * 24 ];
	uint8_t read_buffer[ 512 ];

	/* A grain header with a compressed data size of 27 bytes
	 * and a zlib stream with a stored block of 16 bytes
	 */
	uint8_t compressed_grain[ 39 ] = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00,
		0x78, 0x01, 0x01, 0x10, 0x00, 0xef, 0xff,
		'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A',
		0x22, 0x98, 0x04, 0x11 };

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"streamOptimized\"\n"
		"\n"
		"# Extent description\n"
		"RDONLY 64 SPARSE \"stream.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	ssize_t read_count               = 0;
	off64_t offset                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION );
	byte_stream_copy_from_uint16_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->compression_method,
	 1 );

	memory_copy(
	 &( extent_data[ 512 * 8 ] ),
	 compressed_grain,
	 39 );

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 15 ]",
	 read_buffer[ 15 ],
	 (uint8_t) 'A' );

	/* A read size and a grain data offset that exceed the decompressed data
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		offset = 0;

		if( test_number == 1 )
		{
			offset = 100;
		}
		read_count = libvmdk_handle_read_buffer_at_offset(
		              handle,
		              read_buffer,
		              512,
		              offset,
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
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	return( 0 );
}

/* Opens an image on disk including its extent data files
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_image_on_disk(
     libvmdk_handle_t **handle,
     const char *filename )
{
	libcerror_error_t *error = NULL;

	if( ( libvmdk_handle_initialize(
	       handle,
	       &error ) != 1 )
	 || ( libvmdk_handle_open(
	       *handle,
	       filename,
	       LIBVMDK_OPEN_READ,
	       &error ) != 1 )
	 || ( libvmdk_handle_open_extent_data_files(
	       *handle,
	       &error ) != 1 ) )
	{
		libcerror_error_free(
		 &error );

		return( 0 );
	}
	return( 1 );
}

/* Tests closing and freeing an open handle with each of the memory and close functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_close_and_free_failures(
     void )
{
	uint8_t extent_data[ 512 * 24 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"vmdk_test_handle_close-s001.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *filename      = "." VMDK_TEST_HANDLE_SEPARATOR "vmdk_test_handle_close.vmdk";
	libcerror_error_t *error  = NULL;
	libvmdk_handle_t *handle  = NULL;
	int *attempts_before_fail = NULL;
	int expected_result       = 0;
	int function_index        = 0;
	int number_of_failures    = 0;
	int result                = 0;
	int should_close          = 0;
	int test_number           = 0;

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_close.vmdk",
	          (const uint8_t *) descriptor,
	          narrow_string_length(
	           descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_handle_write_temp_file(
	          "vmdk_test_handle_close-s001.vmdk",
	          extent_data,
	          512 * 24 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( should_close = 0;
	     should_close < 2;
	     should_close++ )
	{
		for( function_index = 0;
		     function_index < 5;
		     function_index++ )
		{
			attempts_before_fail = NULL;

			if( function_index < 4 )
			{
				attempts_before_fail = vmdk_test_handle_get_attempts_before_fail(
				                        function_index );
			}
#if defined( HAVE_VMDK_TEST_LIBC )
			if( function_index == 4 )
			{
				attempts_before_fail = &vmdk_test_close_attempts_before_fail;
			}
#endif
			if( attempts_before_fail == NULL )
			{
				continue;
			}
			number_of_failures = 0;

			for( test_number = 0;
			     test_number < 256;
			     test_number++ )
			{
				result = vmdk_test_handle_open_image_on_disk(
				          &handle,
				          filename );

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				if( should_close != 0 )
				{
					expected_result = 0;

					result = libvmdk_handle_close(
					          handle,
					          &error );
				}
				else
				{
					expected_result = 1;

					result = libvmdk_handle_free(
					          &handle,
					          &error );
				}
				if( error != NULL )
				{
					libcerror_error_free(
					 &error );

					expected_result = -1;

					number_of_failures++;
				}
				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 expected_result );

				result = ( *attempts_before_fail != -1 );

				*attempts_before_fail = -1;

				if( handle != NULL )
				{
					libvmdk_handle_free(
					 &handle,
					 NULL );
				}
				if( result != 0 )
				{
					break;
				}
			}
			VMDK_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 256 );

			/* Closing the extent data file is the only function that is always called
			 */
			if( function_index == 4 )
			{
				VMDK_TEST_ASSERT_GREATER_THAN_INT(
				 "number_of_failures",
				 number_of_failures,
				 0 );
			}
		}
	}
	remove(
	 "vmdk_test_handle_close.vmdk" );
	remove(
	 "vmdk_test_handle_close-s001.vmdk" );

	return( 1 );

on_error:
	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = -1;
	}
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
	remove(
	 "vmdk_test_handle_close.vmdk" );
	remove(
	 "vmdk_test_handle_close-s001.vmdk" );

	return( 0 );
}

/* Tests the handle with values at the limits of the extents and the IO handle
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_extent_limits(
     void )
{
	uint8_t extent_data[ 512 * 24 ];
	uint8_t read_buffer[ 512 ];
	char long_path[ 8192 ];

	const char *raw_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"vmfsRaw\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 VMFSRAW \"raw.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *raw_sparse_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 VMFSRAW \"raw.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *sparse_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"sparse.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_handle_t *handle                   = NULL;
	libvmdk_internal_handle_t *internal_handle = NULL;
	size64_t media_size                        = 0;
	ssize_t read_count                         = 0;
	uint8_t file_type                          = 0;
	int result                                 = 0;
	int test_number                            = 0;

	/* Test extent types that cannot be read
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		result = vmdk_test_handle_open_synthetic_image(
		          &handle,
		          &file_io_handle,
		          &file_io_pool,
		          ( test_number == 0 ) ? raw_descriptor : raw_sparse_descriptor,
		          extent_data,
		          512 * 24,
		          NULL,
		          0 );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		vmdk_test_handle_close_synthetic_image(
		 &handle,
		 &file_io_handle,
		 &file_io_pool );
	}
	/* Test a dirty extent
	 */
	( (vmdk_sparse_file_header_t *) extent_data )->is_dirty = 1;

	result = vmdk_test_handle_open_synthetic_image(
	          &handle,
	          &file_io_handle,
	          &file_io_pool,
	          sparse_descriptor,
	          extent_data,
	          512 * 24,
	          NULL,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libvmdk_internal_handle_t *) handle;

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "internal_handle->io_handle->is_dirty",
	 internal_handle->io_handle->is_dirty,
	 (uint8_t) 1 );

	/* The read is limited to the media size
	 */
	media_size = internal_handle->io_handle->media_size;

	internal_handle->io_handle->media_size = 100;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              512,
	              0,
	              &error );

	internal_handle->io_handle->media_size = media_size;

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 100 );

	/* Test a grain size of 0
	 */
	internal_handle->io_handle->grain_size = 0;

	read_count = libvmdk_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	/* Test a signature that is not recognized
	 */
	memory_set(
	 extent_data,
	 0,
	 512 * 24 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          extent_data,
	          2048,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_internal_handle_open_read_signature(
	          file_io_handle,
	          &file_type,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	/* Test a sparse extent with an embedded descriptor that exceeds the maximum allocation size
	 */
	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->descriptor_sector_number,
	 (uint64_t) 6 );
	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) extent_data )->descriptor_number_of_sectors,
	 (uint64_t) 0x00100000UL );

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
	          extent_data,
	          512 * 24,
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

	/* Test a data files path that is too long to determine if the extent data file exists
	 */
	memory_set(
	 long_path,
	 'a',
	 8191 );

	long_path[ 8191 ] = 0;

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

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
	          (uint8_t *) sparse_descriptor,
	          narrow_string_length(
	           sparse_descriptor ),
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

	result = libvmdk_handle_set_extent_data_files_path(
	          handle,
	          long_path,
	          8191,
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

	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

	return( 0 );
}

/* Tests opening the extent data files of a file IO pool with each of the lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_handle_open_pool_failures(
     void )
{
	uint8_t extent_data[ 512 * 24 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=22222222\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 64 SPARSE \"sparse.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libvmdk_handle_t *handle         = NULL;
	int *attempts_before_fail        = NULL;
	int function_index               = 0;
	int number_of_failures           = 0;
	int result                       = 0;
	int test_number                  = 0;

	vmdk_test_handle_build_sparse_extent(
	 extent_data,
	 0x33 );

	for( function_index = 4;
	     function_index < 9;
	     function_index++ )
	{
		attempts_before_fail = vmdk_test_handle_get_attempts_before_fail(
		                        function_index );

		if( attempts_before_fail == NULL )
		{
			continue;
		}
		number_of_failures = 0;

		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			*attempts_before_fail = test_number;

			/* The result depends on the function that fails
			 */
			result = vmdk_test_handle_open_synthetic_image(
			          &handle,
			          &file_io_handle,
			          &file_io_pool,
			          descriptor,
			          extent_data,
			          512 * 24,
			          NULL,
			          0 );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				break;
			}
			if( result != 1 )
			{
				number_of_failures++;
			}
			vmdk_test_handle_close_synthetic_image(
			 &handle,
			 &file_io_handle,
			 &file_io_pool );
		}
		VMDK_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 256 );

		/* Not all of the lock functions are called when opening
		 */
		if( test_number > 0 )
		{
			VMDK_TEST_ASSERT_GREATER_THAN_INT(
			 "number_of_failures",
			 number_of_failures,
			 0 );
		}
		vmdk_test_handle_close_synthetic_image(
		 &handle,
		 &file_io_handle,
		 &file_io_pool );
	}
	return( 1 );

on_error:
	vmdk_test_handle_close_synthetic_image(
	 &handle,
	 &file_io_handle,
	 &file_io_pool );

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

	VMDK_TEST_RUN(
	 "libvmdk_handle_open_with_failing_file_io_handle",
	 vmdk_test_handle_open_with_failing_file_io_handle );

	VMDK_TEST_RUN(
	 "libvmdk_handle_synthetic_error_cases",
	 vmdk_test_handle_synthetic_error_cases );

	VMDK_TEST_RUN(
	 "libvmdk_handle_read_with_failing_extent_data_file",
	 vmdk_test_handle_read_with_failing_extent_data_file );

	VMDK_TEST_RUN(
	 "libvmdk_handle_open_read_close_failures",
	 vmdk_test_handle_open_read_close_failures );

	VMDK_TEST_RUN(
	 "libvmdk_handle_open_unsupported_images",
	 vmdk_test_handle_open_unsupported_images );

	VMDK_TEST_RUN(
	 "libvmdk_handle_internal_functions",
	 vmdk_test_handle_internal_functions );

	VMDK_TEST_RUN(
	 "libvmdk_handle_read_short_compressed_grain",
	 vmdk_test_handle_read_short_compressed_grain );

	VMDK_TEST_RUN(
	 "libvmdk_handle_close_and_free_failures",
	 vmdk_test_handle_close_and_free_failures );

	VMDK_TEST_RUN(
	 "libvmdk_handle_extent_limits",
	 vmdk_test_handle_extent_limits );

	VMDK_TEST_RUN(
	 "libvmdk_handle_open_pool_failures",
	 vmdk_test_handle_open_pool_failures );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	VMDK_TEST_RUN(
	 "libvmdk_handle_read_write_lock_failures",
	 vmdk_test_handle_read_write_lock_failures );

#endif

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

