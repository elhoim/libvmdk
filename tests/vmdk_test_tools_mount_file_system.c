/*
 * Tools mount_file_system type test program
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
#include "vmdk_test_libc.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/mount_file_system.h"
#include "../vmdktools/vmdktools_libcdata.h"

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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
		/* Test mount_file_system_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		/* Test mount_file_system_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

	/* Test free without an initialized file system
	 */
	result = mount_file_system_free(
	          &file_system,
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

/* Tests the mount_file_system_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_signal_abort(
     void )
{
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *vmdk_handle    = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_signal_abort(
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

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_initialize(
	          &vmdk_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_append_handle(
	          file_system,
	          vmdk_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &vmdk_handle,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( vmdk_handle != NULL )
	{
		libvmdk_handle_free(
		 &vmdk_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_set_path_prefix function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_set_path_prefix(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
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
	result = mount_file_system_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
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

	result = mount_file_system_set_path_prefix(
	          file_system,
	          NULL,
	          6,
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

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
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

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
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

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test mount_file_system_set_path_prefix with malloc and memcpy failing
	 */
	vmdk_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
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
#if defined( OPTIMIZATION_DISABLED )
	vmdk_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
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

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already set error case
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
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
	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_mounted_timestamp function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_get_mounted_timestamp(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	uint64_t mounted_timestamp       = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	/* Test error cases
	 */
	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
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

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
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
	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system handle access and path functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_handles(
     void )
{
	system_character_t path[ 32 ];

	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *safe_handle    = NULL;
	libvmdk_handle_t *vmdk_handle    = NULL;
	mount_file_system_t *file_system = NULL;
	int compare_result               = 0;
	int number_of_handles            = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_initialize(
	          &vmdk_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test missing path prefix error cases
	 */
	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &safe_handle,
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

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          32,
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

	/* Set path prefix and append handle
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_append_handle(
	          file_system,
	          vmdk_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_number_of_handles
	 */
	result = mount_file_system_get_number_of_handles(
	          file_system,
	          &number_of_handles,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "number_of_handles",
	 number_of_handles,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_handle_by_index
	 */
	result = mount_file_system_get_handle_by_index(
	          file_system,
	          0,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INTPTR(
	 "safe_handle",
	 (intptr_t) safe_handle,
	 (intptr_t) vmdk_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_handle_by_path: root, matching handle, non-matching paths
	 */
	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "safe_handle",
	 safe_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vmdk1" ),
	          6,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INTPTR(
	 "safe_handle",
	 (intptr_t) safe_handle,
	 (intptr_t) vmdk_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vm" ),
	          3,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/other1" ),
	          7,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vmdka" ),
	          6,
	          &safe_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vmdk9" ),
	          6,
	          &safe_handle,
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

	/* Test get_path_from_handle_index
	 */
	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compare_result = system_string_compare(
	                  path,
	                  _SYSTEM_STRING( "/vmdk1" ),
	                  6 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test error cases
	 */
	result = mount_file_system_get_number_of_handles(
	          NULL,
	          &number_of_handles,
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

	result = mount_file_system_get_number_of_handles(
	          file_system,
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

	result = mount_file_system_get_handle_by_index(
	          NULL,
	          0,
	          &safe_handle,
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

	result = mount_file_system_get_handle_by_index(
	          file_system,
	          -1,
	          &safe_handle,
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

	result = mount_file_system_get_handle_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &safe_handle,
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

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          NULL,
	          1,
	          &safe_handle,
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

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          (size_t) SSIZE_MAX,
	          &safe_handle,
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

	result = mount_file_system_get_handle_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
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

	result = mount_file_system_append_handle(
	          NULL,
	          vmdk_handle,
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

	result = mount_file_system_get_path_from_handle_index(
	          NULL,
	          0,
	          path,
	          32,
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

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          NULL,
	          32,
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

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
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

	result = mount_file_system_get_path_from_handle_index(
	          file_system,
	          0,
	          path,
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

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_handle_free(
	          &vmdk_handle,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( vmdk_handle != NULL )
	{
		libvmdk_handle_free(
		 &vmdk_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_VMDK_TEST_LIBC ) && defined( HAVE_CLOCK_GETTIME )

/* Tests the mount_file_system_initialize function with clock_gettime failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_initialize_clock_failure(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	vmdk_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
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

	VMDK_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_clock_gettime_attempts_before_fail = -1;

	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_VMDK_TEST_LIBC ) && defined( HAVE_CLOCK_GETTIME ) */

/* Tests the mount_file_system functions with the lock functions failing and with a missing handle
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_file_system_lock_failures(
     void )
{
	libcerror_error_t *error         = NULL;
	libvmdk_handle_t *handle         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_VMDK_TEST_RWLOCK )
	int test_number                  = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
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

#if defined( HAVE_VMDK_TEST_RWLOCK )

	vmdk_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = mount_file_system_append_handle(
	          file_system,
	          handle,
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
#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	result = mount_file_system_append_handle(
	          file_system,
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test signal abort with each of the read locks failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vmdk_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = mount_file_system_signal_abort(
		          file_system,
		          &error );

		if( vmdk_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			vmdk_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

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
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 8 );

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	/* A missing handle fails to signal abort
	 */
	result = libcdata_array_set_entry_by_index(
	          file_system->handles_array,
	          0,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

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

#if defined( HAVE_VMDK_TEST_RWLOCK )

	vmdk_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_file_system_free(
	          &file_system,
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

		libcerror_error_free(
		 &error );
	}
#else
	result = mount_file_system_free(
	          &file_system,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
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
	 "mount_file_system_initialize",
	 vmdk_test_tools_mount_file_system_initialize );

	VMDK_TEST_RUN(
	 "mount_file_system_free",
	 vmdk_test_tools_mount_file_system_free );

	VMDK_TEST_RUN(
	 "mount_file_system_signal_abort",
	 vmdk_test_tools_mount_file_system_signal_abort );

	VMDK_TEST_RUN(
	 "mount_file_system_set_path_prefix",
	 vmdk_test_tools_mount_file_system_set_path_prefix );

	VMDK_TEST_RUN(
	 "mount_file_system_get_mounted_timestamp",
	 vmdk_test_tools_mount_file_system_get_mounted_timestamp );

	VMDK_TEST_RUN(
	 "mount_file_system_handles",
	 vmdk_test_tools_mount_file_system_handles );

#if defined( HAVE_VMDK_TEST_LIBC ) && defined( HAVE_CLOCK_GETTIME )

	VMDK_TEST_RUN(
	 "mount_file_system_initialize_clock_failure",
	 vmdk_test_tools_mount_file_system_initialize_clock_failure );

#endif

	VMDK_TEST_RUN(
	 "mount_file_system_lock_failures",
	 vmdk_test_tools_mount_file_system_lock_failures );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
