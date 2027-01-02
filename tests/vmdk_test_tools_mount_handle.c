/*
 * Tools mount_handle type test program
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

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/mount_file_entry.h"
#include "../vmdktools/mount_handle.h"
#include "../vmdktools/mount_file_system.h"

/* Helper to write a test fixture file
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_mount_handle_write_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != data_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Helper to remove a test fixture file
 */
static void vmdk_test_tools_mount_handle_remove_file(
             const char *filename )
{
	remove(
	 filename );
}

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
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

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test mount_handle_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
		/* Test mount_handle_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_free(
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

	/* Test free of NULL pointer
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the mount_handle_signal_abort, set_basename and set_path_prefix functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_setters(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_basename error cases
	 */
	result = mount_handle_set_basename(
	          NULL,
	          _SYSTEM_STRING( "./" ),
	          3,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          NULL,
	          3,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          (size_t) SSIZE_MAX,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VMDK_TEST_MEMORY )

	vmdk_test_malloc_attempts_before_fail = 0;

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          3,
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
#if defined( OPTIMIZATION_DISABLED )
	vmdk_test_memcpy_attempts_before_fail = 0;

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          3,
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
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test set_basename regular and already-set cases
	 */
	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          3,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "./" ),
	          3,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix
	 */
	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_open, open_parent, close and get_file_entry_by_path functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_open_and_close(
     void )
{
	uint8_t extent_data[ 4096 ];
	system_character_t *filenames[ 2 ];

	const char *parent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_parent_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *child_descriptor  =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"vmdk_test_mh_parent.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_child_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *custom_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"custom\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_parent_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *child_custom_parent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"vmdk_test_mh_custom.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_child_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *grandchild_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=11223344\n"
		"parentCID=87654321\n"
		"parentFileNameHint=\"vmdk_test_mh_child.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_child_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	const char *no_parent_hint_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=33445566\n"
		"parentCID=12345678\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_child_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	mount_handle_t *mount_handle   = NULL;
	void *memset_result            = NULL;
	int result                     = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                = 0;
#endif

	memset_result = memory_set(
	                 extent_data,
	                 0x5a,
	                 4096 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Write fixture files
	 */
	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_parent_data.vmdk",
	          extent_data,
	          4096 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_child_data.vmdk",
	          extent_data,
	          4096 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_parent.vmdk",
	          (const uint8_t *) parent_descriptor,
	          narrow_string_length(
	           parent_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_child.vmdk",
	          (const uint8_t *) child_descriptor,
	          narrow_string_length(
	           child_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_custom.vmdk",
	          (const uint8_t *) custom_descriptor,
	          narrow_string_length(
	           custom_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_child_custom.vmdk",
	          (const uint8_t *) child_custom_parent_descriptor,
	          narrow_string_length(
	           child_custom_parent_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open error cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_parent.vmdk" );
	filenames[ 1 ] = _SYSTEM_STRING( "vmdk_test_mh_child.vmdk" );

	result = mount_handle_open(
	          NULL,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          2,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_nonexistent.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open_parent(
	          NULL,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported disk type returns 0
	 */
	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_custom.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test child referencing unsupported parent disk type returns 0
	 */
	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_child_custom.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open child with parent (with directory basename "./")
	 */
	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( WINAPI ) || defined( __MINGW32__ )
	filenames[ 0 ] = _SYSTEM_STRING( ".\\vmdk_test_mh_child.vmdk" );
#else
	filenames[ 0 ] = _SYSTEM_STRING( "./vmdk_test_mh_child.vmdk" );
#endif
	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk1" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk2" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/nonexistent" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk9" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close and free
	 */
	result = mount_handle_close(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open child with parent WITHOUT basename
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_child.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test child referencing missing parent file
	 */
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent.vmdk" );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_child.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test trailing slash path handling in mount_handle_get_file_entry_by_path
	 */
	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_parent.vmdk",
	          (const uint8_t *) parent_descriptor,
	          narrow_string_length(
	           parent_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_parent.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vmdk1/" ),
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test 3-level snapshot chain (grandchild -> child -> parent)
	 */
	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_grandchild.vmdk",
	          (const uint8_t *) grandchild_descriptor,
	          narrow_string_length(
	           grandchild_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          2,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_grandchild.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test parent with missing extent data file
	 */
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent_data.vmdk" );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_child.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test child with parentCID set but no parentFileNameHint
	 */
	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_no_hint.vmdk",
	          (const uint8_t *) no_parent_hint_descriptor,
	          narrow_string_length(
	           no_parent_hint_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_no_hint.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open with missing extent data file on top-level descriptor
	 */
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent_data.vmdk" );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_parent.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Restore parent data file for malloc failure tests
	 */
	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_parent_data.vmdk",
	          extent_data,
	          4096 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test mount_handle_open and mount_handle_open_parent with malloc failing
	 */
	for( test_number = 0;
	     test_number < 80;
	     test_number++ )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_basename(
		          mount_handle,
		          _SYSTEM_STRING( "." ),
		          2,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_child.vmdk" );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          filenames,
		          1,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				mount_handle_close(
				 mount_handle,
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
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	/* Test mount_handle_get_file_entry_by_path with malloc failing
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_parent.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_malloc_attempts_before_fail = 0;

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	if( vmdk_test_malloc_attempts_before_fail != -1 )
	{
		vmdk_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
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
	mount_handle_close(
	 mount_handle,
	 NULL );
	mount_handle_free(
	 &mount_handle,
	 NULL );

#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Clean up fixture files
	 */
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_no_hint.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_grandchild.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child_data.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent_data.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_no_hint.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_grandchild.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_child_data.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_parent_data.vmdk" );

	return( 0 );
}

#if defined( HAVE_VMDK_TEST_RWLOCK )

/* Tests the mount_handle_open function with each of the lock functions of the library failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_lock_failures(
     void )
{
	uint8_t extent_data[ 4096 ];
	system_character_t *filenames[ 1 ];

	const char *parent_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_lock_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *child_descriptor  =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"vmdk_test_mh_lock_parent.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_lock_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *custom_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"custom\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_lock_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *child_custom_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"vmdk_test_mh_lock_custom.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_lock_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int *attempts_before_fail    = NULL;
	int image_index              = 0;
	int lock_function_index      = 0;
	int open_consumed_failure    = 0;
	int result                   = 0;
	int test_number              = 0;

	memory_set(
	 extent_data,
	 0,
	 4096 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_lock_data.vmdk",
	          extent_data,
	          4096 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_lock_parent.vmdk",
	          (const uint8_t *) parent_descriptor,
	          narrow_string_length(
	           parent_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_lock_child.vmdk",
	          (const uint8_t *) child_descriptor,
	          narrow_string_length(
	           child_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_lock_custom.vmdk",
	          (const uint8_t *) custom_descriptor,
	          narrow_string_length(
	           custom_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_handle_write_file(
	          "vmdk_test_mh_lock_child_custom.vmdk",
	          (const uint8_t *) child_custom_descriptor,
	          narrow_string_length(
	           child_custom_descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Open an image with a parent, one with an unsupported disk type
	 * and one with a parent of an unsupported disk type
	 */
	for( image_index = 0;
	     image_index < 3;
	     image_index++ )
	{
		filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_lock_child.vmdk" );

		if( image_index == 1 )
		{
			filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_lock_custom.vmdk" );
		}
		else if( image_index == 2 )
		{
			filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_lock_child_custom.vmdk" );
		}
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
				result = mount_handle_initialize(
				          &mount_handle,
				          &error );

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				result = mount_handle_open(
				          mount_handle,
				          filenames,
				          1,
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
					VMDK_TEST_ASSERT_NOT_EQUAL_INT(
					 "result",
					 result,
					 -1 );
				}
				open_consumed_failure = ( *attempts_before_fail == -1 );

				*attempts_before_fail = -1;

				mount_handle_close(
				 mount_handle,
				 NULL );
				mount_handle_free(
				 &mount_handle,
				 NULL );

				if( open_consumed_failure == 0 )
				{
					break;
				}
			}
			VMDK_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 256 );
		}
	}
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_child_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_parent.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_data.vmdk" );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_child_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_custom.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_parent.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_lock_data.vmdk" );

	return( 0 );
}

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

/* Tests the mount_handle functions with a handles array that is missing and other unusual states
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_handle_unusual_states(
     void )
{
	uint8_t extent_data[ 4096 ];
	system_character_t *filenames[ 1 ];

	const char *parent_descriptor  =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_state_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *child_descriptor   =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"vmdk_test_mh_state.vmdk\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_state_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	const char *empty_hint_descriptor =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=87654321\n"
		"parentCID=12345678\n"
		"parentFileNameHint=\"\"\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mh_state_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";
	libcdata_array_t *handles_array = NULL;
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;
	int test_number                 = 0;

	memory_set(
	 extent_data,
	 0,
	 4096 );

	if( ( vmdk_test_tools_mount_handle_write_file(
	       "vmdk_test_mh_state_data.vmdk",
	       extent_data,
	       4096 ) != 1 )
	 || ( vmdk_test_tools_mount_handle_write_file(
	       "vmdk_test_mh_state.vmdk",
	       (const uint8_t *) parent_descriptor,
	       narrow_string_length(
	        parent_descriptor ) ) != 1 )
	 || ( vmdk_test_tools_mount_handle_write_file(
	       "vmdk_test_mh_state_child.vmdk",
	       (const uint8_t *) child_descriptor,
	       narrow_string_length(
	        child_descriptor ) ) != 1 )
	 || ( vmdk_test_tools_mount_handle_write_file(
	       "vmdk_test_mh_state_empty_hint.vmdk",
	       (const uint8_t *) empty_hint_descriptor,
	       narrow_string_length(
	        empty_hint_descriptor ) ) != 1 ) )
	{
		goto on_error;
	}
	/* Test mount_handle_open with: a parent filename hint that is empty,
	 * a basename that is already set, and a handles array that is missing
	 * when appending the handle and when appending the parent handle
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		handles_array = mount_handle->file_system->handles_array;

		if( test_number == 0 )
		{
			filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_state_empty_hint.vmdk" );
		}
		else if( test_number == 1 )
		{
			result = mount_handle_set_basename(
			          mount_handle,
			          _SYSTEM_STRING( "." ),
			          2,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

#if defined( WINAPI )
			filenames[ 0 ] = _SYSTEM_STRING( ".\\vmdk_test_mh_state.vmdk" );
#else
			filenames[ 0 ] = _SYSTEM_STRING( "./vmdk_test_mh_state.vmdk" );
#endif
		}
		else
		{
			mount_handle->file_system->handles_array = NULL;

			filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_state.vmdk" );

			if( test_number == 3 )
			{
				filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_state_child.vmdk" );
			}
		}
		result = mount_handle_open(
		          mount_handle,
		          filenames,
		          1,
		          &error );

		mount_handle->file_system->handles_array = handles_array;

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		mount_handle_close(
		 mount_handle,
		 NULL );

		result = mount_handle_free(
		          &mount_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test mount_handle_signal_abort and mount_handle_close with a handles array that is missing
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mh_state.vmdk" );

	result = mount_handle_open(
	          mount_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	handles_array                            = mount_handle->file_system->handles_array;
	mount_handle->file_system->handles_array = NULL;

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	mount_handle->file_system->handles_array = handles_array;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_empty_hint.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_data.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		if( handles_array != NULL )
		{
			mount_handle->file_system->handles_array = handles_array;
		}
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_empty_hint.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_child.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state.vmdk" );
	vmdk_test_tools_mount_handle_remove_file(
	 "vmdk_test_mh_state_data.vmdk" );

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

	VMDK_TEST_RUN(
	 "mount_handle_initialize",
	 vmdk_test_tools_mount_handle_initialize );

	VMDK_TEST_RUN(
	 "mount_handle_free",
	 vmdk_test_tools_mount_handle_free );

	VMDK_TEST_RUN(
	 "mount_handle_setters",
	 vmdk_test_tools_mount_handle_setters );

	VMDK_TEST_RUN(
	 "mount_handle_open_and_close",
	 vmdk_test_tools_mount_handle_open_and_close );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	VMDK_TEST_RUN(
	 "mount_handle_lock_failures",
	 vmdk_test_tools_mount_handle_lock_failures );

#endif

	VMDK_TEST_RUN(
	 "mount_handle_unusual_states",
	 vmdk_test_tools_mount_handle_unusual_states );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
