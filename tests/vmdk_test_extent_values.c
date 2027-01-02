/*
 * Library extent_values type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_libuna.h"

uint8_t vmdk_test_extent_values_data1[ 32 ] = {
	0x52, 0x57, 0x20, 0x31, 0x36, 0x37, 0x37, 0x37, 0x32, 0x31, 0x36, 0x20, 0x53, 0x50, 0x41, 0x52,
	0x53, 0x45, 0x20, 0x22, 0x74, 0x65, 0x73, 0x74, 0x31, 0x2e, 0x76, 0x6d, 0x64, 0x6b, 0x22, 0x0a };

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_extent_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_initialize(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	int result                             = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 1;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_values_free(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_extent_values_initialize(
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

	extent_values = (libvmdk_extent_values_t *) 0x12345678UL;

	result = libvmdk_extent_values_initialize(
	          &extent_values,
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

	extent_values = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_extent_values_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_values_initialize(
		          &extent_values,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( extent_values != NULL )
			{
				libvmdk_extent_values_free(
				 &extent_values,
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
			 "extent_values",
			 extent_values );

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
		/* Test libvmdk_extent_values_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_extent_values_initialize(
		          &extent_values,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( extent_values != NULL )
			{
				libvmdk_extent_values_free(
				 &extent_values,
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
			 "extent_values",
			 extent_values );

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
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_extent_values_free(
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

/* Tests the libvmdk_extent_values_read function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_read(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_extent_values_t *test_values   = NULL;
	int result                             = 0;
	int test_index                         = 0;

	static const char *valid_extents[ 8 ] = {
		"RDONLY 1024 FLAT \"flat.vmdk\" 512",
		"NOACCESS 2048 ZERO",
		"RW 4096 VMFS \"vmfs.vmdk\" 0",
		"RW 4096 VMFSRAW \"vmfsraw.vmdk\"",
		"RW 4096 VMFSRDM \"vmfsrdm.vmdk\"",
		"RW 4096 VMFSSPARSE \"vmfssparse.vmdk\"",
		"RW 1024 SPARSE 'single quoted.vmdk'",
		"RW 1024 FLAT \"flat_extra.vmdk\" 16 extra1 extra2"
	};
	static const char *invalid_extents[ 9 ] = {
		"RW 1024 SPARSE \"unterminated.vmdk",
		"RW 1024 \"missing_type.vmdk\"",
		"INVALID 1024 SPARSE \"bad_access.vmdk\"",
		"RW abc SPARSE \"bad_sectors.vmdk\"",
		"RW 999999999999999999 SPARSE \"overflow.vmdk\"",
		"RW 1024 UNKNOWN \"bad_type.vmdk\"",
		"RW 1024 SPARSE",
		"RW 1024 FLAT \"bad_offset.vmdk\" abc",
		"RW 1024 FLAT \"huge_offset.vmdk\" 9223372036854775808"
	};

	/* Initialize test
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_extent_values_read(
	          extent_values,
	          (const char *) vmdk_test_extent_values_data1,
	          32,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case when filename is already set
	 */
	result = libvmdk_extent_values_read(
	          extent_values,
	          (const char *) vmdk_test_extent_values_data1,
	          32,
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

	/* Test additional valid extent types, access modes, and offsets
	 */
	for( test_index = 0;
	     test_index < 8;
	     test_index++ )
	{
		result = libvmdk_extent_values_initialize(
		          &test_values,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_extent_values_read(
		          test_values,
		          valid_extents[ test_index ],
		          narrow_string_length(
		           valid_extents[ test_index ] ) + 1,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		libvmdk_extent_values_free(
		 &test_values,
		 NULL );
	}
	for( test_index = 0;
	     test_index < 9;
	     test_index++ )
	{
		result = libvmdk_extent_values_initialize(
		          &test_values,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_extent_values_read(
		          test_values,
		          invalid_extents[ test_index ],
		          narrow_string_length(
		           invalid_extents[ test_index ] ) + 1,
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

		libvmdk_extent_values_free(
		 &test_values,
		 NULL );
	}

	/* Test error cases
	 */
	result = libvmdk_extent_values_read(
	          NULL,
	          (const char *) vmdk_test_extent_values_data1,
	          32,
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

	result = libvmdk_extent_values_read(
	          extent_values,
	          NULL,
	          32,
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

	result = libvmdk_extent_values_read(
	          extent_values,
	          (const char *) vmdk_test_extent_values_data1,
	          0,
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

	result = libvmdk_extent_values_read(
	          extent_values,
	          (const char *) vmdk_test_extent_values_data1,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libvmdk_extent_values_free(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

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
	if( test_values != NULL )
	{
		libvmdk_extent_values_free(
		 &test_values,
		 NULL );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values_get_type function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_type(
     libvmdk_extent_values_t *extent_values )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	int type                 = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_type(
	          extent_values,
	          &type,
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
	result = libvmdk_extent_values_get_type(
	          NULL,
	          &type,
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

	result = libvmdk_extent_values_get_type(
	          extent_values,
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

/* Tests the libvmdk_extent_values_get_range function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_range(
     libvmdk_extent_values_t *extent_values )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_range(
	          extent_values,
	          &offset,
	          &size,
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
	result = libvmdk_extent_values_get_range(
	          NULL,
	          &offset,
	          &size,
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

	result = libvmdk_extent_values_get_range(
	          extent_values,
	          NULL,
	          &size,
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

	result = libvmdk_extent_values_get_range(
	          extent_values,
	          &offset,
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

/* Tests the libvmdk_extent_values_get_utf8_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_utf8_filename_size(
     libvmdk_extent_values_t *extent_values )
{
	libcerror_error_t *error  = NULL;
	size_t utf8_filename_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_utf8_filename_size(
	          extent_values,
	          &utf8_filename_size,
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
	result = libvmdk_extent_values_get_utf8_filename_size(
	          NULL,
	          &utf8_filename_size,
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

	result = libvmdk_extent_values_get_utf8_filename_size(
	          extent_values,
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

/* Tests the libvmdk_extent_values_get_utf8_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_utf8_filename(
     libvmdk_extent_values_t *extent_values )
{
	uint8_t utf8_filename[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
	          512,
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
	result = libvmdk_extent_values_get_utf8_filename(
	          NULL,
	          utf8_filename,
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

	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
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

	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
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

	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values_get_utf16_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_utf16_filename_size(
     libvmdk_extent_values_t *extent_values )
{
	libcerror_error_t *error   = NULL;
	size_t utf16_filename_size = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_utf16_filename_size(
	          extent_values,
	          &utf16_filename_size,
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
	result = libvmdk_extent_values_get_utf16_filename_size(
	          NULL,
	          &utf16_filename_size,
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

	result = libvmdk_extent_values_get_utf16_filename_size(
	          extent_values,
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

/* Tests the libvmdk_extent_values_get_utf16_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_get_utf16_filename(
     libvmdk_extent_values_t *extent_values )
{
	uint16_t utf16_filename[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
	          512,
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
	result = libvmdk_extent_values_get_utf16_filename(
	          NULL,
	          utf16_filename,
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

	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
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

	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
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

	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values_set_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_set_filename(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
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
	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "test.vmdk",
	          9,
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
	result = libvmdk_extent_values_set_filename(
	          NULL,
	          "test.vmdk",
	          9,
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

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "test.vmdk",
	          9,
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

	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          NULL,
	          9,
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

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "test.vmdk",
	          0,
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

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "test.vmdk",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE,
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

	/* Clean up
	 */
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values_set_alternate_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_set_alternate_filename(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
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
	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          "alt.vmdk",
	          8,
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
	result = libvmdk_extent_values_set_alternate_filename(
	          NULL,
	          "alt.vmdk",
	          8,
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

	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          "alt.vmdk",
	          8,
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

	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          NULL,
	          8,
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

	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          "alt.vmdk",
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

	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          "alt.vmdk",
	          (size_t) SSIZE_MAX,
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
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_extent_values_set_alternate_filename_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_set_alternate_filename_wide(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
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
	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          L"alt.vmdk",
	          8,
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
	result = libvmdk_extent_values_set_alternate_filename_wide(
	          NULL,
	          L"alt.vmdk",
	          8,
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

	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          L"alt.vmdk",
	          8,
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

	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          NULL,
	          8,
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

	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          L"alt.vmdk",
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

	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          L"alt.vmdk",
	          (size_t) SSIZE_MAX,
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
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests memory error and edge cases in libvmdk_extent_values
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_memory_and_edge_cases(
     void )
{
	uint8_t utf8_filename[ 4 ];
	uint16_t utf16_filename[ 4 ];

	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	size_t string_size                     = 0;
	int result                             = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                        = 0;
#endif

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_utf8/16_filename(_size) when filename is not set
	 */
	result = libvmdk_extent_values_get_utf8_filename_size(
	          extent_values,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_values_get_utf16_filename_size(
	          extent_values,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test set_filename with malloc and memcpy failing
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_values_set_filename(
		          extent_values,
		          "filename.vmdk",
		          13,
		          0,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			libvmdk_extent_values_free(
			 &extent_values,
			 NULL );
			libvmdk_extent_values_initialize(
			 &extent_values,
			 NULL );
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
#if defined( OPTIMIZATION_DISABLED )
	vmdk_test_memcpy_attempts_before_fail = 0;

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "filename.vmdk",
	          13,
	          0,
	          &error );

	if( vmdk_test_memcpy_attempts_before_fail != -1 )
	{
		vmdk_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
	/* Test set_alternate_filename with malloc and memcpy failing
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
		libvmdk_extent_values_initialize(
		 &extent_values,
		 NULL );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_values_set_alternate_filename(
		          extent_values,
		          "alternate.vmdk",
		          14,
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
	}
#if defined( OPTIMIZATION_DISABLED )
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );
	libvmdk_extent_values_initialize(
	 &extent_values,
	 NULL );

	vmdk_test_memcpy_attempts_before_fail = 0;

	result = libvmdk_extent_values_set_alternate_filename(
	          extent_values,
	          "alternate.vmdk",
	          14,
	          &error );

	if( vmdk_test_memcpy_attempts_before_fail != -1 )
	{
		vmdk_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
		libvmdk_extent_values_initialize(
		 &extent_values,
		 NULL );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_values_set_alternate_filename_wide(
		          extent_values,
		          L"alternate.vmdk",
		          14,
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
	}
#if defined( OPTIMIZATION_DISABLED )
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );
	libvmdk_extent_values_initialize(
	 &extent_values,
	 NULL );

	vmdk_test_memcpy_attempts_before_fail = 0;

	result = libvmdk_extent_values_set_alternate_filename_wide(
	          extent_values,
	          L"alternate.vmdk",
	          14,
	          &error );

	if( vmdk_test_memcpy_attempts_before_fail != -1 )
	{
		vmdk_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_values functions with invalid values and a filename in a codepage
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_values_invalid_values_and_codepage(
     void )
{
	uint8_t codepage_filename[ 5 ] = { 'c', 'a', 'f', 0xe9, 0 };
	uint8_t utf8_filename[ 16 ];
	uint16_t utf16_filename[ 16 ];

	const char *extent_line                = "RW 8 FLAT \"a.vmdk\" 0";
	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	size_t string_size                     = 0;
	int result                             = 0;
	int test_number                        = 0;

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a value string that is missing, too small or exceeds the maximum
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = libvmdk_extent_values_read(
		          extent_values,
		          ( test_number == 0 ) ? NULL : extent_line,
		          ( test_number == 1 ) ? 9 : ( ( test_number == 2 ) ? (size_t) SSIZE_MAX + 1 : 22 ),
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
	}
	/* Test a filename stored in the Windows 1252 codepage
	 */
	extent_values->filename = (uint8_t *) memory_allocate(
	                                       sizeof( uint8_t ) * 5 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values->filename",
	 extent_values->filename );

	memory_copy(
	 extent_values->filename,
	 codepage_filename,
	 5 );

	extent_values->filename_size     = 5;
	extent_values->filename_encoding = LIBUNA_CODEPAGE_WINDOWS_1252;

	result = libvmdk_extent_values_get_utf8_filename_size(
	          extent_values,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 6 );

	result = libvmdk_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_filename,
	          "caf\xc3\xa9",
	          6 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_values_get_utf16_filename_size(
	          extent_values,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 5 );

	result = libvmdk_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_filename[ 3 ]",
	 utf16_filename[ 3 ],
	 (uint16_t) 0x00e9 );

	result = libvmdk_extent_values_free(
	          &extent_values,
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
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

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
#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	libcerror_error_t *error               = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	int result                             = 0;

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	VMDK_TEST_UNREFERENCED_PARAMETER( argc )
	VMDK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_initialize",
	 vmdk_test_extent_values_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_free",
	 vmdk_test_extent_values_free );

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_read",
	 vmdk_test_extent_values_read );

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_set_filename",
	 vmdk_test_extent_values_set_filename );

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_set_alternate_filename",
	 vmdk_test_extent_values_set_alternate_filename );

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_invalid_values_and_codepage",
	 vmdk_test_extent_values_invalid_values_and_codepage );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_set_alternate_filename_wide",
	 vmdk_test_extent_values_set_alternate_filename_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	VMDK_TEST_RUN(
	 "libvmdk_extent_values_memory_and_edge_cases",
	 vmdk_test_extent_values_memory_and_edge_cases );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize extent_values for tests
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_values_read(
	          extent_values,
	          (const char *) vmdk_test_extent_values_data1,
	          32,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_type",
	 vmdk_test_extent_values_get_type,
	 extent_values );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_range",
	 vmdk_test_extent_values_get_range,
	 extent_values );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_utf8_filename_size",
	 vmdk_test_extent_values_get_utf8_filename_size,
	 extent_values );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_utf8_filename",
	 vmdk_test_extent_values_get_utf8_filename,
	 extent_values );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_utf16_filename_size",
	 vmdk_test_extent_values_get_utf16_filename_size,
	 extent_values );

	VMDK_TEST_RUN_WITH_ARGS(
	 "libvmdk_extent_values_get_utf16_filename",
	 vmdk_test_extent_values_get_utf16_filename,
	 extent_values );

	/* Clean up
	 */
	result = libvmdk_extent_values_free(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */
}

