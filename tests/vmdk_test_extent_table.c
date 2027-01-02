/*
 * Library extent_table type test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libcpath.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_extent_table.h"
#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_io_handle.h"
#include "../libvmdk/libvmdk_libuna.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_extent_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_extent_table_initialize(
	          NULL,
	          io_handle,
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

	extent_table = (libvmdk_extent_table_t *) 0x12345678UL;

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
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

	extent_table = NULL;

	result = libvmdk_extent_table_initialize(
	          &extent_table,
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

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_extent_table_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_initialize(
		          &extent_table,
		          io_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( extent_table != NULL )
			{
				libvmdk_extent_table_free(
				 &extent_table,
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
			 "extent_table",
			 extent_table );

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
		/* Test libvmdk_extent_table_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_extent_table_initialize(
		          &extent_table,
		          io_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( extent_table != NULL )
			{
				libvmdk_extent_table_free(
				 &extent_table,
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
			 "extent_table",
			 extent_table );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_extent_table_free(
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

/* Tests the libvmdk_extent_table_clear function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_clear(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_extent_table_clear(
	          extent_table,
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
	result = libvmdk_extent_table_clear(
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
	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_get_data_files_path_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_data_files_path_size(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	size_t path_size                     = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "test",
	          4,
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
	result = libvmdk_extent_table_get_data_files_path_size(
	          extent_table,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 5 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	path_size = 0;

	result = libvmdk_extent_table_get_data_files_path_size(
	          NULL,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_data_files_path_size(
	          extent_table,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_get_data_files_path function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_data_files_path(
     void )
{
	char path[ 32 ];

	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "test",
	          4,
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
	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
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

	/* Test error cases
	 */
	result = libvmdk_extent_table_get_data_files_path(
	          NULL,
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

	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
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

	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
	          path,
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

	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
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

	/* Clean up
	 */
	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_extent_table_get_data_files_path_size_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_data_files_path_size_wide(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	size_t path_size                     = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "test",
	          4,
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
	result = libvmdk_extent_table_get_data_files_path_size_wide(
	          extent_table,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 5 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	path_size = 0;

	result = libvmdk_extent_table_get_data_files_path_size_wide(
	          NULL,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_data_files_path_size_wide(
	          extent_table,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_get_data_files_path_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_data_files_path_wide(
     void )
{
	wchar_t path[ 32 ];

	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          L"test",
	          4,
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
	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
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

	/* Test error cases
	 */
	result = libvmdk_extent_table_get_data_files_path_wide(
	          NULL,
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

	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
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

	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
	          path,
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

	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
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

	/* Clean up
	 */
	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvmdk_extent_table_get_extent_data_file_path function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_extent_data_file_path(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	char *path                             = NULL;
	size_t filename_length                 = 0;
	size_t path_size                       = 0;
	int result                             = 0;
	int test_index                         = 0;

	static const char *test_filenames[ 5 ] = {
		"filename.vmdk",
#if defined( WINAPI ) || defined( __MINGW32__ )
		"a\\filename.vmdk",
		"\\very\\long\\directory\\path\\a.vmdk",
		"\\filename.vmdk",
		"dir\\"
#else
		"a/filename.vmdk",
		"/very/long/directory/path/a.vmdk",
		"/filename.vmdk",
		"dir/"
#endif
	};
	static const char *expected_paths[ 5 ] = {
		"filename.vmdk",
		"filename.vmdk",
		"a.vmdk",
		"filename.vmdk",
		""
	};
	static const char *expected_joined_paths[ 5 ] = {
#if defined( WINAPI ) || defined( __MINGW32__ )
		"test\\filename.vmdk",
		"test\\filename.vmdk",
		"test\\a.vmdk",
		"test\\filename.vmdk",
		"test\\"
#else
		"test/filename.vmdk",
		"test/filename.vmdk",
		"test/a.vmdk",
		"test/filename.vmdk",
		"test/"
#endif
	};
	static const size_t expected_path_sizes[ 5 ] = {
		14, 14, 7, 14, 1
	};
	static const size_t expected_joined_path_sizes[ 5 ] = {
		19, 19, 12, 19, 6
	};

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - extent values name without extent table data files path
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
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

		filename_length = narrow_string_length(
		                   test_filenames[ test_index ] );

		result = libvmdk_extent_values_set_filename(
		          extent_values,
		          test_filenames[ test_index ],
		          filename_length,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		path_size = 0;

		result = libvmdk_extent_table_get_extent_data_file_path(
		          extent_table,
		          extent_values,
		          &path,
		          &path_size,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		VMDK_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 expected_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = narrow_string_compare(
		          path,
		          expected_paths[ test_index ],
		          expected_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 path );

		path = NULL;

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
	}
	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "test",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - extent values name with extent table data files path
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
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

		filename_length = narrow_string_length(
		                   test_filenames[ test_index ] );

		result = libvmdk_extent_values_set_filename(
		          extent_values,
		          test_filenames[ test_index ],
		          filename_length,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		path_size = 0;

		result = libvmdk_extent_table_get_extent_data_file_path(
		          extent_table,
		          extent_values,
		          &path,
		          &path_size,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		VMDK_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 expected_joined_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = narrow_string_compare(
		          path,
		          expected_joined_paths[ test_index ],
		          expected_joined_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 path );

		path = NULL;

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
	}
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

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "filename.vmdk",
	          13,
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
	path_size = 0;

	result = libvmdk_extent_table_get_extent_data_file_path(
	          NULL,
	          extent_values,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          NULL,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          extent_values,
	          NULL,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          extent_values,
	          &path,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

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

	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_extent_table_get_extent_data_file_path_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_extent_data_file_path_wide(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	wchar_t *path                          = NULL;
	size_t filename_length                 = 0;
	size_t path_size                       = 0;
	int result                             = 0;
	int test_index                         = 0;

	static const char *test_filenames[ 5 ] = {
		"filename.vmdk",
#if defined( WINAPI ) || defined( __MINGW32__ )
		"a\\filename.vmdk",
		"\\very\\long\\directory\\path\\a.vmdk",
		"\\filename.vmdk",
		"dir\\"
#else
		"a/filename.vmdk",
		"/very/long/directory/path/a.vmdk",
		"/filename.vmdk",
		"dir/"
#endif
	};
	static const wchar_t *expected_paths[ 5 ] = {
		L"filename.vmdk",
		L"filename.vmdk",
		L"a.vmdk",
		L"filename.vmdk",
		L""
	};
	static const wchar_t *expected_joined_paths[ 5 ] = {
#if defined( WINAPI ) || defined( __MINGW32__ )
		L"test\\filename.vmdk",
		L"test\\filename.vmdk",
		L"test\\a.vmdk",
		L"test\\filename.vmdk",
		L"test\\"
#else
		L"test/filename.vmdk",
		L"test/filename.vmdk",
		L"test/a.vmdk",
		L"test/filename.vmdk",
		L"test/"
#endif
	};
	static const size_t expected_path_sizes[ 5 ] = {
		14, 14, 7, 14, 1
	};
	static const size_t expected_joined_path_sizes[ 5 ] = {
		19, 19, 12, 19, 6
	};

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - extent values name without extent table data files path
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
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

		filename_length = narrow_string_length(
		                   test_filenames[ test_index ] );

		result = libvmdk_extent_values_set_filename(
		          extent_values,
		          test_filenames[ test_index ],
		          filename_length,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		path_size = 0;

		result = libvmdk_extent_table_get_extent_data_file_path_wide(
		          extent_table,
		          extent_values,
		          &path,
		          &path_size,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		VMDK_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 expected_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wide_string_compare(
		          path,
		          expected_paths[ test_index ],
		          expected_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 path );

		path = NULL;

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
	}
	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          L"test",
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases - extent values name with extent table data files path
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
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

		filename_length = narrow_string_length(
		                   test_filenames[ test_index ] );

		result = libvmdk_extent_values_set_filename(
		          extent_values,
		          test_filenames[ test_index ],
		          filename_length,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		path_size = 0;

		result = libvmdk_extent_table_get_extent_data_file_path_wide(
		          extent_table,
		          extent_values,
		          &path,
		          &path_size,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		VMDK_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 expected_joined_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wide_string_compare(
		          path,
		          expected_joined_paths[ test_index ],
		          expected_joined_path_sizes[ test_index ] );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 path );

		path = NULL;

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
	}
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

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          "filename.vmdk",
	          13,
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
	path_size = 0;

	result = libvmdk_extent_table_get_extent_data_file_path_wide(
	          NULL,
	          extent_values,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path_wide(
	          extent_table,
	          NULL,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path_wide(
	          extent_table,
	          extent_values,
	          NULL,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_data_file_path_wide(
	          extent_table,
	          extent_values,
	          &path,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 0 );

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

	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvmdk_extent_table_set_data_files_path function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_set_data_files_path(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (initial set and overwrite)
	 */
	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "/path/one",
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "/path/two",
	          9,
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
	result = libvmdk_extent_table_set_data_files_path(
	          NULL,
	          "/path/one",
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          NULL,
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "/path/one",
	          (size_t) SSIZE_MAX,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	libvmdk_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvmdk_extent_table_set_data_files_path_wide function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_set_data_files_path_wide(
     void )
{
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (initial set and overwrite)
	 */
	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          L"/path/one",
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          L"/path/two",
	          9,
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
	result = libvmdk_extent_table_set_data_files_path_wide(
	          NULL,
	          L"/path/one",
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          NULL,
	          9,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_data_files_path_wide(
	          extent_table,
	          L"/path/one",
	          (size_t) SSIZE_MAX,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	libvmdk_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests initialize_extents, set_extent_storage_media_size_by_index,
 * get_extent_file_at_offset, and set_extent_by_extent_values
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_extents(
     void )
{
	libcerror_error_t *error               = NULL;
	libvmdk_extent_file_t *extent_file     = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	off64_t extent_file_data_offset        = 0;
	int extent_index                       = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test initialize_extents error cases
	 */
	result = libvmdk_extent_table_initialize_extents(
	          NULL,
	          1,
	          LIBVMDK_DISK_TYPE_MONOLITHIC_FLAT,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          1,
	          LIBVMDK_DISK_TYPE_UNDEFINED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          -1,
	          LIBVMDK_DISK_TYPE_MONOLITHIC_FLAT,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          -1,
	          LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test flat disk type + set_extent_by_extent_values
	 */
	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          2,
	          LIBVMDK_DISK_TYPE_MONOLITHIC_FLAT,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_values->type = LIBVMDK_EXTENT_TYPE_FLAT;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test flat error cases: mixed extent type, out-of-bounds offset/size, bad args
	 */
	extent_values->type = LIBVMDK_EXTENT_TYPE_SPARSE;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          1,
	          1,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_values->type = LIBVMDK_EXTENT_TYPE_VMFS_FLAT;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_values->type = LIBVMDK_EXTENT_TYPE_VMFS_SPARSE;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_values->type = LIBVMDK_EXTENT_TYPE_ZERO;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_values->type = LIBVMDK_EXTENT_TYPE_FLAT;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          -1,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          8192,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          NULL,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          NULL,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          -1,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	/* Test VMFS flat & VMFS sparse & sparse extent table operations
	 */
	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          1,
	          LIBVMDK_DISK_TYPE_VMFS_FLAT,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_values->type = LIBVMDK_EXTENT_TYPE_VMFS_FLAT;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          1,
	          LIBVMDK_DISK_TYPE_VMFS_SPARSE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_values->type = LIBVMDK_EXTENT_TYPE_FLAT;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_values->type = LIBVMDK_EXTENT_TYPE_VMFS_SPARSE;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          512,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          4096,
	          0,
	          4096,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_extent_storage_media_size_by_index and get_extent_file_at_offset
	 */
	result = libvmdk_extent_table_set_extent_storage_media_size_by_index(
	          extent_table,
	          0,
	          8192,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_set_extent_storage_media_size_by_index(
	          NULL,
	          0,
	          8192,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_set_extent_storage_media_size_by_index(
	          extent_table,
	          5,
	          8192,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_file_at_offset(
	          NULL,
	          0,
	          NULL,
	          &extent_index,
	          &extent_file_data_offset,
	          &extent_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_table_get_extent_file_at_offset(
	          extent_table,
	          999999,
	          NULL,
	          &extent_index,
	          &extent_file_data_offset,
	          &extent_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	libvmdk_io_handle_free(
	 &io_handle,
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
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests memory error and edge cases in libvmdk_extent_table
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_memory_and_edge_cases(
     void )
{
	char narrow_path[ 4 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_path[ 4 ];
	wchar_t *out_wide_path               = NULL;
#endif
	char *out_narrow_path                = NULL;
	libcerror_error_t *error             = NULL;
	libvmdk_extent_table_t *extent_table = NULL;
	libvmdk_extent_values_t *extent_vals = NULL;
	libvmdk_io_handle_t *io_handle       = NULL;
	size_t path_size                     = 0;
	int result                           = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                      = 0;
#endif

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_data_files_path(_size) when not set
	 */
	result = libvmdk_extent_table_get_data_files_path_size(
	          extent_table,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
	          narrow_path,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libvmdk_extent_table_get_data_files_path_size_wide(
	          extent_table,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
	          wide_path,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test get_data_files_path with buffer too small
	 */
	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "long_path_name",
	          14,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_get_data_files_path(
	          extent_table,
	          narrow_path,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libvmdk_extent_table_get_data_files_path_wide(
	          extent_table,
	          wide_path,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test get_extent_data_file_path(_wide) with extent_values lacking filename
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_vals,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          extent_vals,
	          &out_narrow_path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libvmdk_extent_table_get_extent_data_file_path_wide(
	          extent_table,
	          extent_vals,
	          &out_wide_path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libvmdk_extent_values_set_filename(
	          extent_vals,
	          "dir/ext.vmdk",
	          12,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test malloc failures in set_data_files_path(_wide), get_extent_data_file_path(_wide), initialize_extents
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_set_data_files_path(
		          extent_table,
		          "data_dir",
		          8,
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
	vmdk_test_memcpy_attempts_before_fail = 0;

	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "data_dir",
	          8,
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
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_set_data_files_path_wide(
		          extent_table,
		          L"data_dir",
		          8,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test get_extent_data_file_path(_wide) with data_files_path set and malloc failing
	 */
	result = libvmdk_extent_table_set_data_files_path(
	          extent_table,
	          "data_dir",
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		out_narrow_path = NULL;
		path_size       = 0;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_get_extent_data_file_path(
		          extent_table,
		          extent_vals,
		          &out_narrow_path,
		          &path_size,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( out_narrow_path != NULL )
			{
				memory_free(
				 out_narrow_path );

				out_narrow_path = NULL;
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
	     test_number < 8;
	     test_number++ )
	{
		out_wide_path = NULL;
		path_size     = 0;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_get_extent_data_file_path_wide(
		          extent_table,
		          extent_vals,
		          &out_wide_path,
		          &path_size,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( out_wide_path != NULL )
			{
				memory_free(
				 out_wide_path );

				out_wide_path = NULL;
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

	/* Test get_extent_data_file_path(_wide) WITHOUT data_files_path set and malloc failing
	 */
	libvmdk_extent_table_clear(
	 extent_table,
	 NULL );

	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		out_narrow_path = NULL;
		path_size       = 0;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_get_extent_data_file_path(
		          extent_table,
		          extent_vals,
		          &out_narrow_path,
		          &path_size,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( out_narrow_path != NULL )
			{
				memory_free(
				 out_narrow_path );

				out_narrow_path = NULL;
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
	     test_number < 6;
	     test_number++ )
	{
		out_wide_path = NULL;
		path_size     = 0;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_get_extent_data_file_path_wide(
		          extent_table,
		          extent_vals,
		          &out_wide_path,
		          &path_size,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( out_wide_path != NULL )
			{
				memory_free(
				 out_wide_path );

				out_wide_path = NULL;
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

	/* Test initialize_extents with malloc failing for flat and sparse
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		libvmdk_extent_table_clear(
		 extent_table,
		 NULL );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_initialize_extents(
		          extent_table,
		          2,
		          LIBVMDK_DISK_TYPE_FLAT_2GB_EXTENT,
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
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		libvmdk_extent_table_clear(
		 extent_table,
		 NULL );

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_initialize_extents(
		          extent_table,
		          2,
		          LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE,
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
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	libvmdk_extent_values_free(
	 &extent_vals,
	 NULL );
	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );
	libvmdk_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( out_narrow_path != NULL )
	{
		memory_free(
		 out_narrow_path );
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	if( out_wide_path != NULL )
	{
		memory_free(
		 out_wide_path );
	}
#endif
	if( extent_vals != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_vals,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_get_extent_data_file_path function with a narrow codepage
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_get_extent_data_file_path_codepage(
     void )
{
	const char *extent_filename            = "caf\xc3\xa9.vmdk";
	libcerror_error_t *error               = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	char *path                             = NULL;
	size_t path_size                       = 0;
	int codepage                           = 0;
	int result                             = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number                        = 0;
#endif

	/* Initialize test
	 */
	result = libvmdk_get_codepage(
	          &codepage,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          extent_filename,
	          narrow_string_length(
	           extent_filename ),
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases, the path is in the codepage
	 */
	result = libvmdk_set_codepage(
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          extent_values,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 10 );

	result = memory_compare(
	          path,
	          "caf\xe9.vmdk",
	          10 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test with each of the memory allocations failing
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_table_get_extent_data_file_path(
		          extent_table,
		          extent_values,
		          &path,
		          &path_size,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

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

		VMDK_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		libcerror_error_free(
		 &error );
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 16 );

	memory_free(
	 path );

	path = NULL;

#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvmdk_set_codepage(
	          codepage,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_free(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_io_handle_free(
	          &io_handle,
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
	if( codepage != 0 )
	{
		libvmdk_set_codepage(
		 codepage,
		 NULL );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_table_join_extent_data_file_path function with invalid arguments,
 * the path functions with a filename that is not valid UTF-8 and freeing with the locks failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_table_join_path_and_free_failures(
     void )
{
	uint8_t invalid_filename[ 3 ] = { 0xff, 0xfe, 0 };

	libcerror_error_t *error               = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	char *path                             = NULL;
	size_t path_size                       = 0;
	int codepage                           = 0;
	int result                             = 0;
	int test_number                        = 0;

#if defined( HAVE_VMDK_TEST_RWLOCK )
	int disk_type                          = 0;
	int image_index                        = 0;
#endif

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with: a missing extent table, filename, path or path size
	 * and a filename size of 0 or that exceeds the maximum
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = libvmdk_extent_table_join_extent_data_file_path(
		          ( test_number == 0 ) ? NULL : extent_table,
		          ( test_number == 1 ) ? NULL : "a.vmdk",
		          ( test_number == 4 ) ? 0 : ( ( test_number == 5 ) ? (size_t) SSIZE_MAX : 7 ),
		          ( test_number == 2 ) ? NULL : &path,
		          ( test_number == 3 ) ? NULL : &path_size,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		libcerror_error_free(
		 &error );
	}
	/* Test a filename that is not valid UTF-8 with a narrow codepage
	 */
	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_set_filename(
	          extent_values,
	          (char *) invalid_filename,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_get_codepage(
	          &codepage,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_set_codepage(
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_get_extent_data_file_path(
	          extent_table,
	          extent_values,
	          &path,
	          &path_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_set_codepage(
	          codepage,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_free(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_free(
	          &extent_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test libvmdk_extent_table_free with the lock of one of the lists, caches or streams failing to destroy
	 */
	for( image_index = 0;
	     image_index < 2;
	     image_index++ )
	{
		disk_type = LIBVMDK_DISK_TYPE_MONOLITHIC_FLAT;

		if( image_index == 1 )
		{
			disk_type = LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE;
		}
		for( test_number = 0;
		     test_number < 32;
		     test_number++ )
		{
			result = libvmdk_extent_table_initialize(
			          &extent_table,
			          io_handle,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libvmdk_extent_table_initialize_extents(
			          extent_table,
			          1,
			          disk_type,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			vmdk_test_pthread_rwlock_destroy_attempts_before_fail = test_number;

			result = libvmdk_extent_table_free(
			          &extent_table,
			          &error );

			if( vmdk_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
			{
				vmdk_test_pthread_rwlock_destroy_attempts_before_fail = -1;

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

			if( extent_table != NULL )
			{
				result = libvmdk_extent_table_free(
				          &extent_table,
				          &error );

				VMDK_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
		VMDK_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 32 );
	}
#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	result = libvmdk_io_handle_free(
	          &io_handle,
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
	if( codepage != 0 )
	{
		libvmdk_set_codepage(
		 codepage,
		 NULL );
	}
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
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
	 "libvmdk_extent_table_initialize",
	 vmdk_test_extent_table_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_free",
	 vmdk_test_extent_table_free );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_clear",
	 vmdk_test_extent_table_clear );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_data_files_path_size",
	 vmdk_test_extent_table_get_data_files_path_size );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_data_files_path",
	 vmdk_test_extent_table_get_data_files_path );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_set_data_files_path",
	 vmdk_test_extent_table_set_data_files_path );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_data_files_path_size_wide",
	 vmdk_test_extent_table_get_data_files_path_size_wide );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_data_files_path_wide",
	 vmdk_test_extent_table_get_data_files_path_wide );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_set_data_files_path_wide",
	 vmdk_test_extent_table_set_data_files_path_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_extent_data_file_path",
	 vmdk_test_extent_table_get_extent_data_file_path );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_extent_data_file_path_codepage",
	 vmdk_test_extent_table_get_extent_data_file_path_codepage );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_join_path_and_free_failures",
	 vmdk_test_extent_table_join_path_and_free_failures );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_get_extent_data_file_path_wide",
	 vmdk_test_extent_table_get_extent_data_file_path_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_extents",
	 vmdk_test_extent_table_extents );

	VMDK_TEST_RUN(
	 "libvmdk_extent_table_memory_and_edge_cases",
	 vmdk_test_extent_table_memory_and_edge_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

