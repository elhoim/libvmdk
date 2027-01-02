/*
 * Library descriptor_file type test program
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

#include "vmdk_test_libbfio.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_descriptor_file.h"
#include "../libvmdk/libvmdk_libcsplit.h"
#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_descriptor_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_initialize(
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

	descriptor_file = (libvmdk_descriptor_file_t *) 0x12345678UL;

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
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

	descriptor_file = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_descriptor_file_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libvmdk_descriptor_file_free(
				 &descriptor_file,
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
			 "descriptor_file",
			 descriptor_file );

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
		/* Test libvmdk_descriptor_file_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libvmdk_descriptor_file_free(
				 &descriptor_file,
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
			 "descriptor_file",
			 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_free(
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

/* Tests the libvmdk_descriptor_file_get_parent_content_identifier function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_parent_content_identifier(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	uint32_t parent_content_identifier         = 0;
	int parent_content_identifier_is_set       = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_parent_content_identifier(
	          descriptor_file,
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
	result = libvmdk_descriptor_file_get_parent_content_identifier(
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
		result = libvmdk_descriptor_file_get_parent_content_identifier(
		          descriptor_file,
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
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf8_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf8_parent_filename_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t utf8_parent_filename_size           = 0;
	int result                                 = 0;
	int utf8_parent_filename_size_is_set       = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
	          descriptor_file,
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
	result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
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
		result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
		          descriptor_file,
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
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf8_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf8_parent_filename(
     void )
{
	uint8_t utf8_parent_filename[ 512 ];

	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;
	int utf8_parent_filename_is_set            = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename(
	          descriptor_file,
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
	result = libvmdk_descriptor_file_get_utf8_parent_filename(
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
		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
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

		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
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

		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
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
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf16_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf16_parent_filename_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t utf16_parent_filename_size          = 0;
	int result                                 = 0;
	int utf16_parent_filename_size_is_set      = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
	          descriptor_file,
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
	result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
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
		result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
		          descriptor_file,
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
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf16_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf16_parent_filename(
     void )
{
	uint16_t utf16_parent_filename[ 512 ];

	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;
	int utf16_parent_filename_is_set           = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename(
	          descriptor_file,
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
	result = libvmdk_descriptor_file_get_utf16_parent_filename(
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
		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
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

		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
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

		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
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
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle           = NULL;
	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	const char *descriptor_data                = NULL;
	size_t descriptor_data_size                = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	descriptor_data =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"encoding=\"UTF-8\"\n"
		"CID=fffffffe\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 2048 SPARSE \"test.vmdk\"\n"
		"\n"
		"# Change Tracking File\n"
		"changeTrackPath=\"test-ctk.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"ddb.adapterType = \"ide\"\n"
		"ddb.geometry.cylinders = \"16\"\n"
		"ddb.geometry.heads = \"16\"\n"
		"ddb.geometry.sectors = \"63\"\n"
		"ddb.virtualHWVersion = \"4\"\n";
	descriptor_data_size = narrow_string_length(
	                        descriptor_data );

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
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
	          (uint8_t *) descriptor_data,
	          descriptor_data_size,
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

	/* Test regular case
	 */
	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "descriptor_file->disk_type",
	 descriptor_file->disk_type,
	 LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "descriptor_file->media_size",
	 descriptor_file->media_size,
	 (uint64_t) ( 2048 * 512 ) );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          NULL,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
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

	/* Test empty file error case
	 */
	libbfio_handle_close(
	 file_io_handle,
	 NULL );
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
	          (uint8_t *) descriptor_data,
	          0,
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

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          extents_values_array,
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
	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	libcdata_array_free(
	 &extents_values_array,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	 NULL );

	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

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
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_read_string function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_string(
     void )
{
	char buffer[ 512 ];

	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	const char *rich_descriptor                = NULL;
	int result                                 = 0;
	int test_index                             = 0;

	static const char *create_types[ 20 ] = {
		"vmfs",
		"custom",
		"vmfsRaw",
		"vmfsRDM",
		"vmfsRDMP",
		"vmfsThin",
		"fullDevice",
		"vmfsSparse",
		"monolithicFlat",
		"streamOptimized",
		"2GbMaxExtentFlat",
		"monolithicSparse",
		"vmfsPreallocated",
		"vmfsRawDeviceMap",
		"partitionedDevice",
		"2GbMaxExtentSparse",
		"twoGbMaxExtentFlat",
		"twoGbMaxExtentSparse",
		"vmfsEagerZeroedThick",
		"vmfsPassthroughRawDeviceMap"
	};
	static const char *encodings[ 5 ] = {
		"GBK",
		"Big5",
		"UTF-8",
		"Shift_JIS",
		"windows-1252"
	};
	static const char *invalid_descriptors[ 10 ] = {
		"Not a descriptor\n",
		"# Disk DescriptorFile\nCID=nothex\n# Extent description\n",
		"# Disk DescriptorFile\nCID=100000000\n# Extent description\n",
		"# Disk DescriptorFile\nversion=abc\n# Extent description\n",
		"# Disk DescriptorFile\nversion=99999999999999\n# Extent description\n",
		"# Disk DescriptorFile\nencoding=\"INVALID_CP_99999\"\n# Extent description\n",
		"# Disk DescriptorFile\nparentCID=nothex\n# Extent description\n",
		"# Disk DescriptorFile\nparentCID=100000000\n# Extent description\n",
		"# Disk DescriptorFile\n# Extent description\nBAD EXTENT LINE\n",
		"# Disk DescriptorFile\n# Extent description\nRW 1024 FLAT \"a.vmdk\"\n# Change Tracking File\nmalformed_line_without_equals\n"
	};

	/* Test rich descriptor with CRLF, whitespace, parentFileNameHint override,
	 * change tracking file, and disk database
	 */
	rich_descriptor =
		"  # Disk DescriptorFile  \r\n"
		"\r\n"
		"  version = 1  \r\n"
		"encoding=\"UTF-8\"\r\n"
		"CID=12345678\r\n"
		"parentCID=87654321\r\n"
		"createType=\"twoGbMaxExtentSparse\"\r\n"
		"parentFileNameHint=\"old_parent.vmdk\"\r\n"
		"parentFileNameHint=\"parent.vmdk\"\r\n"
		"unknownKey=\"ignored\"\r\n"
		"\r\n"
		"  # Extent description  \r\n"
		"\r\n"
		"  RW 1024 SPARSE \"disk-s001.vmdk\"  \r\n"
		"  NOACCESS 512 ZERO  \r\n"
		"\r\n"
		"  # Change Tracking File  \r\n"
		"\r\n"
		"  changeTrackPath = \"disk-ctk.vmdk\"  \r\n"
		"  otherCtkKey = \"val\"  \r\n"
		"\r\n"
		"  # The Disk Data Base  \r\n"
		"#DDB\r\n"
		"ddb.adapterType = \"lsilogic\"\r\n"
		"ddb.geometry.cylinders = \"10\"\r\n"
		"ddb.geometry.heads = \"16\"\r\n"
		"ddb.geometry.sectors = \"63\"\r\n"
		"ddb.longContentID = \"0123456789abcdef0123456789abcdef\"\r\n"
		"ddb.uuid = \"60 00 C2 9a 12 34 56 78-9a bc de f0 12 34 56 78\"\r\n"
		"ddb.virtualHWVersion = \"7\"\r\n";

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
	          extents_values_array,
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
	result = libvmdk_descriptor_file_read_string(
	          NULL,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          NULL,
	          10,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          0,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          (size_t) SSIZE_MAX + 1,
	          extents_values_array,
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

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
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

	libcdata_array_free(
	 &extents_values_array,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	 NULL );

	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	/* Test all createType values
	 */
	for( test_index = 0;
	     test_index < 20;
	     test_index++ )
	{
		narrow_string_snprintf(
		 buffer,
		 512,
		 "# Disk DescriptorFile\nversion=1\nCID=fffffffe\nparentCID=ffffffff\ncreateType=\"%s\"\n\n# Extent description\nRW 1024 FLAT \"test.vmdk\" 0\n\n# The Disk Data Base\n#DDB\n",
		 create_types[ test_index ] );

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          buffer,
		          narrow_string_length(
		           buffer ) + 1,
		          extents_values_array,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VMDK_TEST_ASSERT_NOT_EQUAL_INT(
		 "descriptor_file->disk_type",
		 descriptor_file->disk_type,
		 LIBVMDK_DISK_TYPE_UNDEFINED );

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	/* Test all encoding values
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
		narrow_string_snprintf(
		 buffer,
		 512,
		 "# Disk DescriptorFile\nversion=1\nencoding=\"%s\"\nCID=fffffffe\nparentCID=ffffffff\ncreateType=\"monolithicFlat\"\n\n# Extent description\nRW 1024 FLAT \"test.vmdk\" 0\n\n# The Disk Data Base\n#DDB\n",
		 encodings[ test_index ] );

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          buffer,
		          narrow_string_length(
		           buffer ) + 1,
		          extents_values_array,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	/* Test invalid descriptor strings
	 */
	for( test_index = 0;
	     test_index < 10;
	     test_index++ )
	{
		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          invalid_descriptors[ test_index ],
		          narrow_string_length(
		           invalid_descriptors[ test_index ] ) + 1,
		          extents_values_array,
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

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* The number of line read functions
 */
#define VMDK_TEST_DESCRIPTOR_FILE_NUMBER_OF_READ_FUNCTIONS	4

/* Calls a descriptor file line read function
 * Returns the return value of the function
 */
int vmdk_test_descriptor_file_call_read_function(
     libvmdk_descriptor_file_t *descriptor_file,
     int function_index,
     libcsplit_narrow_split_string_t *lines,
     int number_of_lines,
     int *line_index,
     libcdata_array_t *extents_values_array,
     libcerror_error_t **error )
{
	int result = 0;

	switch( function_index )
	{
		case 0:
			result = libvmdk_descriptor_file_read_header(
			          descriptor_file,
			          lines,
			          number_of_lines,
			          line_index,
			          error );
			break;

		case 1:
			result = libvmdk_descriptor_file_read_extents(
			          descriptor_file,
			          lines,
			          number_of_lines,
			          line_index,
			          extents_values_array,
			          error );
			break;

		case 2:
			result = libvmdk_descriptor_file_read_change_tracking_file(
			          descriptor_file,
			          lines,
			          number_of_lines,
			          line_index,
			          error );
			break;

		case 3:
			result = libvmdk_descriptor_file_read_disk_database(
			          descriptor_file,
			          lines,
			          number_of_lines,
			          line_index,
			          error );
			break;

		default:
			result = -1;
			break;
	}
	return( result );
}

/* Tests the error cases of the line read functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_functions(
     void )
{
	char lines_string[ 32 ] = "Unsupported\n";

	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libcsplit_narrow_split_string_t *lines     = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int function_index                         = 0;
	int line_index                             = 0;
	int number_of_lines                        = 0;
	int result                                 = 0;
	int test_number                            = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcsplit_narrow_string_split(
	          lines_string,
	          13,
	          '\n',
	          &lines,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcsplit_narrow_split_string_get_number_of_segments(
	          lines,
	          &number_of_lines,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvmdk_descriptor_file_read_signature error cases
	 */
	result = libvmdk_descriptor_file_read_signature(
	          lines,
	          number_of_lines,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_signature(
	          lines,
	          0,
	          &line_index,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test the other line read functions with invalid arguments
	 */
	for( function_index = 0;
	     function_index < VMDK_TEST_DESCRIPTOR_FILE_NUMBER_OF_READ_FUNCTIONS;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 5;
		     test_number++ )
		{
			line_index = 0;

			if( test_number == 3 )
			{
				line_index = -1;
			}
			else if( test_number == 4 )
			{
				line_index = number_of_lines;
			}
			result = vmdk_test_descriptor_file_call_read_function(
			          ( test_number == 0 ) ? NULL : descriptor_file,
			          function_index,
			          lines,
			          ( test_number == 2 ) ? 0 : number_of_lines,
			          ( test_number == 1 ) ? NULL : &line_index,
			          extents_values_array,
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
	}
	/* Test with a first line that is not a section signature
	 */
	for( function_index = 1;
	     function_index < VMDK_TEST_DESCRIPTOR_FILE_NUMBER_OF_READ_FUNCTIONS;
	     function_index++ )
	{
		line_index = 0;

		result = vmdk_test_descriptor_file_call_read_function(
		          descriptor_file,
		          function_index,
		          lines,
		          number_of_lines,
		          &line_index,
		          extents_values_array,
		          &error );

		/* The change tracking file section is optional
		 */
		if( function_index == 2 )
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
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
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "line_index",
		 line_index,
		 0 );

		/* Test with an empty first line
		 */
		line_index = number_of_lines - 1;

		result = vmdk_test_descriptor_file_call_read_function(
		          descriptor_file,
		          function_index,
		          lines,
		          number_of_lines,
		          &line_index,
		          extents_values_array,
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
	result = libcsplit_narrow_split_string_free(
	          &lines,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &extents_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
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
	if( lines != NULL )
	{
		libcsplit_narrow_split_string_free(
		 &lines,
		 NULL );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_read_string function with white space, quotes and lines without a value
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_string_white_space(
     void )
{
	char buffer[ 512 ];

	uint8_t parent_filename[ 32 ];

	const char *descriptor =
		"# Disk DescriptorFile\n"
		" \t \n"
		"version=1\n"
		"CID=12345678 \t\r\n"
		"parentCID = 9abcdef0\n"
		"encoding =   \n"
		"isNativeSnapshot\n"
		"createType='monolithicFlat'\n"
		"parentFileNameHint=\"parent.vmdk\"\t \n"
		"\n"
		"# Extent description\n"
		"\t\n"
		"RW 16 FLAT \"flat.vmdk\" 0 \n"
		"\n"
		"# Change Tracking File\n"
		" \n"
		"changeTrackPath\n"
		"changeTrackPath=  \n"
		"changeTrackPath='ctk.vmdk' \t\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		" \n"
		"ddb.adapterType\n"
		"ddb.adapterType=  \n"
		"ddb.adapterType = 'ide' \t\n";
	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t descriptor_size                     = 0;
	uint32_t parent_content_identifier         = 0;
	int number_of_extents                      = 0;
	int result                                 = 0;

	descriptor_size = narrow_string_length(
	                   descriptor ) + 1;

	memory_copy(
	 buffer,
	 descriptor,
	 descriptor_size );

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          buffer,
	          descriptor_size,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "descriptor_file->disk_type",
	 descriptor_file->disk_type,
	 LIBVMDK_DISK_TYPE_MONOLITHIC_FLAT );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "descriptor_file->content_identifier",
	 descriptor_file->content_identifier,
	 (uint32_t) 0x12345678UL );

	result = libvmdk_descriptor_file_get_parent_content_identifier(
	          descriptor_file,
	          &parent_content_identifier,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "parent_content_identifier",
	 parent_content_identifier,
	 (uint32_t) 0x9abcdef0UL );

	result = libvmdk_descriptor_file_get_utf8_parent_filename(
	          descriptor_file,
	          parent_filename,
	          32,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          parent_filename,
	          "parent.vmdk",
	          12 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcdata_array_get_number_of_entries(
	          extents_values_array,
	          &number_of_extents,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libcdata_array_free(
	          &extents_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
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
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* File IO handle open function
 */
int vmdk_test_descriptor_file_io_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     int access_flags VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( access_flags )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* File IO handle close function
 */
int vmdk_test_descriptor_file_io_close(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( 0 );
}

/* File IO handle is open function
 */
int vmdk_test_descriptor_file_io_is_open(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	return( 0 );
}

/* File IO handle read function that returns a descriptor once, which is less data than the size
 */
ssize_t vmdk_test_descriptor_file_io_read(
         intptr_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	const char *descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	size_t descriptor_size = 0;

	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	/* The value referred to by the IO handle is set when the descriptor was read
	 */
	if( *( (uint8_t *) io_handle ) != 0 )
	{
		return( 0 );
	}
	*( (uint8_t *) io_handle ) = 1;

	descriptor_size = narrow_string_length(
	                   descriptor ) + 1;

	if( size < descriptor_size )
	{
		return( 0 );
	}
	memory_copy(
	 buffer,
	 descriptor,
	 descriptor_size );

	return( (ssize_t) descriptor_size );
}

/* File IO handle seek offset function
 */
off64_t vmdk_test_descriptor_file_io_seek_offset(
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

/* File IO handle get size function that returns more than can be read
 */
int vmdk_test_descriptor_file_io_get_size(
     intptr_t *io_handle VMDK_TEST_ATTRIBUTE_UNUSED,
     size64_t *size,
     libcerror_error_t **error VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( io_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( error )

	*size = 512;

	return( 1 );
}

/* Tests the libvmdk_descriptor_file_read_file_io_handle function with a file IO handle that reads less data than its size
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_file_io_handle_short_read(
     void )
{
	uint8_t data[ 1 ]                          = { 0 };

	libbfio_handle_t *file_io_handle           = NULL;
	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) data,
	          NULL,
	          NULL,
	          &vmdk_test_descriptor_file_io_open,
	          &vmdk_test_descriptor_file_io_close,
	          &vmdk_test_descriptor_file_io_read,
	          NULL,
	          &vmdk_test_descriptor_file_io_seek_offset,
	          NULL,
	          &vmdk_test_descriptor_file_io_is_open,
	          &vmdk_test_descriptor_file_io_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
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

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          extents_values_array,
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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &extents_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the line read functions with lines that are missing or cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_functions_missing_lines(
     void )
{
	char lines_string[ 64 ];

	/* The first line of each of the sections, followed by a second line
	 */
	const char *section_strings[ 5 ] = {
		"version=1\nCID=12345678",
		"# Extent description\nRW 8 FLAT \"a.vmdk\" 0",
		"# Change Tracking File\nchangeTrackPath=\"a.vmdk\"",
		"# The Disk Data Base\n#DDB",
		"#\n# Disk DescriptorFile" };

	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libcsplit_narrow_split_string_t *lines     = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t string_size                         = 0;
	int function_index                         = 0;
	int line_index                             = 0;
	int number_of_lines                        = 0;
	int result                                 = 0;
	int test_number                            = 0;

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Function index 4 is the read signature function
	 */
	for( function_index = 0;
	     function_index < 5;
	     function_index++ )
	{
		/* Test with: the first line missing, the second line missing,
		 * a second line that cannot be retrieved and a first line that cannot be retrieved
		 */
		for( test_number = 0;
		     test_number < 4;
		     test_number++ )
		{
			/* The read signature function always starts at the first line
			 */
			if( ( function_index == 4 )
			 && ( test_number == 3 ) )
			{
				continue;
			}
			string_size = narrow_string_length(
			               section_strings[ function_index ] ) + 1;

			memory_copy(
			 lines_string,
			 section_strings[ function_index ],
			 string_size );

			/* Only keep the first line, so that the second line cannot be retrieved
			 */
			if( test_number == 2 )
			{
				string_size = 0;

				while( ( lines_string[ string_size ] != 0 )
				    && ( lines_string[ string_size ] != '\n' ) )
				{
					string_size++;
				}
				lines_string[ string_size++ ] = 0;
			}
			result = libcsplit_narrow_string_split(
			          lines_string,
			          string_size,
			          '\n',
			          &lines,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcsplit_narrow_split_string_get_number_of_segments(
			          lines,
			          &number_of_lines,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			line_index = 0;

			if( ( test_number == 0 )
			 || ( test_number == 1 ) )
			{
				result = libcsplit_narrow_split_string_set_segment_by_index(
				          lines,
				          test_number,
				          NULL,
				          0,
				          &error );

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			else if( test_number == 2 )
			{
				number_of_lines = number_of_lines + 1;
			}
			else
			{
				line_index      = number_of_lines;
				number_of_lines = number_of_lines + 1;
			}
			if( function_index < 4 )
			{
				result = vmdk_test_descriptor_file_call_read_function(
				          descriptor_file,
				          function_index,
				          lines,
				          number_of_lines,
				          &line_index,
				          extents_values_array,
				          &error );
			}
			else
			{
				result = libvmdk_descriptor_file_read_signature(
				          lines,
				          number_of_lines,
				          &line_index,
				          &error );
			}
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libcsplit_narrow_split_string_free(
			          &lines,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	result = libcdata_array_free(
	          &extents_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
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
	if( lines != NULL )
	{
		libcsplit_narrow_split_string_free(
		 &lines,
		 NULL );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Reads a descriptor string with a new descriptor file and extents values array
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_descriptor_file_read_string_once(
     const char *descriptor,
     libcerror_error_t **error )
{
	char buffer[ 1024 ];

	libcdata_array_t *extents_values_array     = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t descriptor_size                     = 0;
	int result                                 = -1;

	descriptor_size = narrow_string_length(
	                   descriptor ) + 1;

	memory_copy(
	 buffer,
	 descriptor,
	 descriptor_size );

	if( ( libvmdk_descriptor_file_initialize(
	       &descriptor_file,
	       error ) == 1 )
	 && ( libcdata_array_initialize(
	       &extents_values_array,
	       0,
	       error ) == 1 ) )
	{
		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          buffer,
		          descriptor_size,
		          extents_values_array,
		          error );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( result );
}

/* Tests the libvmdk_descriptor_file_read_string function with unusual values and with
 * the memory and lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_string_failures(
     void )
{
	const char *descriptor     =
		"\n"
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID  =  12345678\"\n"
		"parentCID=ffffffff\n"
		"createType=monolithicFlat\"\n"
		"parentFileNameHint=\"parent.vmdk\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"RW 16 FLAT \"flat.vmdk\" 0\n"
		"\n"
		"# Change Tracking File\n"
		"changeTrackPath  =  ctk.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"ddb.adapterType  =  ide\"\n"
		"ddb.toolsVersion = \"1\"\n";
	const char *cut_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 16 FLAT \"flat.vmdk\" 0";
	libcerror_error_t *error  = NULL;
	int *attempts_before_fail = NULL;
	int function_index        = 0;
	int result                = 0;
	int test_number           = 0;

	result = vmdk_test_descriptor_file_read_string_once(
	          descriptor,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_descriptor_file_read_string_once(
	          cut_descriptor,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	for( function_index = 0;
	     function_index < 6;
	     function_index++ )
	{
		attempts_before_fail = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )
		if( function_index == 0 )
		{
			attempts_before_fail = &vmdk_test_malloc_attempts_before_fail;
		}
		else if( function_index == 1 )
		{
			attempts_before_fail = &vmdk_test_realloc_attempts_before_fail;
		}
#if defined( OPTIMIZATION_DISABLED )
		else if( function_index == 2 )
		{
			attempts_before_fail = &vmdk_test_memset_attempts_before_fail;
		}
		else if( function_index == 3 )
		{
			attempts_before_fail = &vmdk_test_memcpy_attempts_before_fail;
		}
#endif
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
#if defined( HAVE_VMDK_TEST_RWLOCK )
		if( function_index == 4 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_rdlock_attempts_before_fail;
		}
		else if( function_index == 5 )
		{
			attempts_before_fail = &vmdk_test_pthread_rwlock_wrlock_attempts_before_fail;
		}
#endif
		if( attempts_before_fail == NULL )
		{
			continue;
		}
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			*attempts_before_fail = test_number;

			/* The read helper copies the descriptor with memcpy, which is not checked
			 */
			if( ( function_index == 3 )
			 && ( test_number == 0 ) )
			{
				*attempts_before_fail = 1;
			}
			result = vmdk_test_descriptor_file_read_string_once(
			          descriptor,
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
		 512 );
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

/* Tests the parent filename functions with a parent filename that is not valid UTF-8
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_invalid_parent_filename(
     void )
{
	uint8_t utf8_string[ 16 ];
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t string_size                         = 0;
	int result                                 = 0;

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	descriptor_file->parent_filename = (uint8_t *) memory_allocate(
	                                                sizeof( uint8_t ) * 3 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file->parent_filename",
	 descriptor_file->parent_filename );

	descriptor_file->parent_filename[ 0 ] = 0xff;
	descriptor_file->parent_filename[ 1 ] = 0xfe;
	descriptor_file->parent_filename[ 2 ] = 0;
	descriptor_file->parent_filename_size = 3;

	result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
	          descriptor_file,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_get_utf8_parent_filename(
	          descriptor_file,
	          utf8_string,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
	          descriptor_file,
	          &string_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_get_utf16_parent_filename(
	          descriptor_file,
	          utf16_string,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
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
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_disk_type function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_disk_type(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int disk_type                              = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	descriptor_file->disk_type = LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE;

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_disk_type(
	          descriptor_file,
	          &disk_type,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "disk_type",
	 disk_type,
	 LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_disk_type(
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

	result = libvmdk_descriptor_file_get_disk_type(
	          descriptor_file,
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
	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_media_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size64_t media_size                        = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	descriptor_file->media_size = 1048576;

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_media_size(
	          descriptor_file,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 1048576 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_media_size(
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

	result = libvmdk_descriptor_file_get_media_size(
	          descriptor_file,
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
	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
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
	VMDK_TEST_UNREFERENCED_PARAMETER( argc )
	VMDK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_initialize",
	 vmdk_test_descriptor_file_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_free",
	 vmdk_test_descriptor_file_free );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_file_io_handle",
	 vmdk_test_descriptor_file_read_file_io_handle );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_string",
	 vmdk_test_descriptor_file_read_string );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_string_white_space",
	 vmdk_test_descriptor_file_read_string_white_space );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_functions",
	 vmdk_test_descriptor_file_read_functions );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_file_io_handle_short_read",
	 vmdk_test_descriptor_file_read_file_io_handle_short_read );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_functions_missing_lines",
	 vmdk_test_descriptor_file_read_functions_missing_lines );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_string_failures",
	 vmdk_test_descriptor_file_read_string_failures );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_invalid_parent_filename",
	 vmdk_test_descriptor_file_invalid_parent_filename );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_parent_content_identifier",
	 vmdk_test_descriptor_file_get_parent_content_identifier );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf8_parent_filename_size",
	 vmdk_test_descriptor_file_get_utf8_parent_filename_size );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf8_parent_filename",
	 vmdk_test_descriptor_file_get_utf8_parent_filename );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf16_parent_filename_size",
	 vmdk_test_descriptor_file_get_utf16_parent_filename_size );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf16_parent_filename",
	 vmdk_test_descriptor_file_get_utf16_parent_filename );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_disk_type",
	 vmdk_test_descriptor_file_get_disk_type );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_media_size",
	 vmdk_test_descriptor_file_get_media_size );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

