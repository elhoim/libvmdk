/*
 * Library support functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_functions.h"
#include "vmdk_test_getopt.h"
#include "vmdk_test_libbfio.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#if !defined( LIBVMDK_HAVE_BFIO )

LIBVMDK_EXTERN \
int libvmdk_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBVMDK_HAVE_BFIO ) */

/* Tests the libvmdk_get_version function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libvmdk_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBVMDK_VERSION_STRING,
	          9 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvmdk_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libvmdk_get_access_flags_read();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBVMDK_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvmdk_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libvmdk_get_codepage(
	          &codepage,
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
	result = libvmdk_get_codepage(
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

/* Tests the libvmdk_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libvmdk_set_codepage(
	          0,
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
	result = libvmdk_set_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_check_file_signature function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_check_file_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libvmdk_check_file_signature(
		          narrow_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvmdk_check_file_signature(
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

	result = libvmdk_check_file_signature(
	          "",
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

	if( source != NULL )
	{
#if defined( HAVE_VMDK_TEST_MEMORY )

		/* Test libvmdk_check_file_signature with malloc failing in libbfio_file_initialize
		 */
		vmdk_test_malloc_attempts_before_fail = 0;

		result = libvmdk_check_file_signature(
		          narrow_source,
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

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_check_file_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_check_file_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libvmdk_check_file_signature_wide(
		          wide_source,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvmdk_check_file_signature_wide(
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

	result = libvmdk_check_file_signature_wide(
	          L"",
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

	if( source != NULL )
	{
#if defined( HAVE_VMDK_TEST_MEMORY )

		/* Test libvmdk_check_file_signature_wide with malloc failing in libbfio_file_initialize
		 */
		vmdk_test_malloc_attempts_before_fail = 0;

		result = libvmdk_check_file_signature_wide(
		          wide_source,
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

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvmdk_check_file_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_check_file_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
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

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libvmdk_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvmdk_check_file_signature_file_io_handle(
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
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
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

		VMDK_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check file signature with data too small
	 */
	result = vmdk_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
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

	result = vmdk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with empty block
	 */
	result = vmdk_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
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

	result = libvmdk_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vmdk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_check_file_signature_file_io_handle function with the supported signatures
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_check_file_signature_variants(
     void )
{
	uint8_t data[ 2048 ];

	const char *signatures[ 4 ]      = { "KDMV", "COWD", "# Disk DescriptorFile\n", "# Disk Descriptorfail\n" };
	int expected_results[ 4 ]        = { 1, 1, 1, 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;
	int test_number                  = 0;

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		memory_set(
		 data,
		 0,
		 2048 );

		memory_copy(
		 data,
		 signatures[ test_number ],
		 narrow_string_length(
		  signatures[ test_number ] ) );

		result = libbfio_memory_range_initialize(
		          &file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_set(
		          file_io_handle,
		          data,
		          2048,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_results[ test_number ] );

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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Values of the file IO handle functions used to test libvmdk_check_file_signature_file_io_handle
 */
static int vmdk_test_support_io_open_result  = 1;
static int vmdk_test_support_io_close_result = 0;

/* File IO handle open function that returns the configured value
 */
int vmdk_test_support_io_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     int access_flags VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( vmdk_test_support_io_open_result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "vmdk_test_support_io_open: unable to open." );
	}
	return( vmdk_test_support_io_open_result );
}

/* File IO handle close function that returns the configured value
 */
int vmdk_test_support_io_close(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )

	if( vmdk_test_support_io_close_result != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "vmdk_test_support_io_close: unable to close." );
	}
	return( vmdk_test_support_io_close_result );
}

/* File IO handle is open function
 */
int vmdk_test_support_io_is_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( 0 );
}

/* File IO handle read function that returns a sparse extent signature
 */
ssize_t vmdk_test_support_io_read(
         intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	memory_set(
	 buffer,
	 0,
	 size );

	if( size >= 4 )
	{
		memory_copy(
		 buffer,
		 "KDMV",
		 4 );
	}
	return( (ssize_t) size );
}

/* File IO handle seek offset function
 */
off64_t vmdk_test_support_io_seek_offset(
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

/* Tests the libvmdk_check_file_signature functions with a file that cannot be read
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_check_file_signature_failures(
     void )
{
	uint8_t data[ 1 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int *attempts_before_fail        = NULL;
	FILE *file_stream                = NULL;
	int function_index               = 0;
	int result                       = 0;
	int test_number                  = 0;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) data,
	          NULL,
	          NULL,
	          &vmdk_test_support_io_open,
	          &vmdk_test_support_io_close,
	          &vmdk_test_support_io_read,
	          NULL,
	          &vmdk_test_support_io_seek_offset,
	          NULL,
	          &vmdk_test_support_io_is_open,
	          NULL,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with open failing and with close failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vmdk_test_support_io_open_result  = ( test_number == 0 ) ? -1 : 1;
		vmdk_test_support_io_close_result = ( test_number == 1 ) ? -1 : 0;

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
	vmdk_test_support_io_close_result = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A directory can be opened on some platforms but not read
	 */
	result = libvmdk_check_file_signature(
	          ".",
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvmdk_check_file_signature with the memory and lock functions failing
	 */
	file_stream = file_stream_open(
	               "vmdk_test_support.signature",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 (size_t) file_stream_write(
	           file_stream,
	           "KDMV",
	           4 ),
	 (size_t) 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		attempts_before_fail = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )
		if( function_index == 0 )
		{
			attempts_before_fail = &vmdk_test_malloc_attempts_before_fail;
		}
#if defined( OPTIMIZATION_DISABLED )
		else if( function_index == 1 )
		{
			attempts_before_fail = &vmdk_test_memcpy_attempts_before_fail;
		}
#endif
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
#if defined( HAVE_VMDK_TEST_RWLOCK )
		if( function_index == 2 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_destroy_attempts_before_fail;
		}
#endif
		if( attempts_before_fail == NULL )
		{
			continue;
		}
		for( test_number = 0;
		     test_number < 32;
		     test_number++ )
		{
			*attempts_before_fail = test_number;

			result = libvmdk_check_file_signature(
			          "vmdk_test_support.signature",
			          &error );

			if( error != NULL )
			{
				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				libcerror_error_free(
				 &error );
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
		 32 );
	}
	remove(
	 "vmdk_test_support.signature" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_support_io_open_result  = 1;
	vmdk_test_support_io_close_result = 0;

	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "vmdk_test_support.signature" );

	return( 0 );
}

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
	system_character_t *source = NULL;
	system_integer_t option    = 0;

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
	VMDK_TEST_RUN(
	 "libvmdk_get_version",
	 vmdk_test_get_version );

	VMDK_TEST_RUN(
	 "libvmdk_get_access_flags_read",
	 vmdk_test_get_access_flags_read );

	VMDK_TEST_RUN(
	 "libvmdk_get_codepage",
	 vmdk_test_get_codepage );

	VMDK_TEST_RUN(
	 "libvmdk_set_codepage",
	 vmdk_test_set_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	VMDK_TEST_RUN(
	 "libvmdk_check_file_signature_variants",
	 vmdk_test_check_file_signature_variants );

	VMDK_TEST_RUN(
	 "libvmdk_check_file_signature_failures",
	 vmdk_test_check_file_signature_failures );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_check_file_signature",
	 vmdk_test_check_file_signature,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_check_file_signature_wide",
	 vmdk_test_check_file_signature_wide,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_check_file_signature_file_io_handle",
	 vmdk_test_check_file_signature_file_io_handle,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

