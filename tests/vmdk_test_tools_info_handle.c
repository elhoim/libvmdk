/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include "vmdk_test_libc.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/info_handle.h"
#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_handle.h"
#include "../libvmdk/libvmdk_libcdata.h"

/* Helper to write a test descriptor file
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_info_handle_write_descriptor(
            const char *filename,
            const char *create_type,
            const char *parent_cid,
            const char *parent_filename,
            const char *extents )
{
	FILE *file_stream = NULL;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	fprintf(
	 file_stream,
	 "# Disk DescriptorFile\n"
	 "version=1\n"
	 "CID=12345678\n"
	 "parentCID=%s\n",
	 parent_cid );

	if( parent_filename != NULL )
	{
		fprintf(
		 file_stream,
		 "parentFileNameHint=\"%s\"\n",
		 parent_filename );
	}
	fprintf(
	 file_stream,
	 "createType=\"%s\"\n"
	 "\n"
	 "# Extent description\n"
	 "%s"
	 "\n"
	 "# The Disk Data Base\n"
	 "#DDB\n"
	 "\n"
	 "ddb.virtualHWVersion = \"9\"\n",
	 create_type,
	 extents );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Helper to remove a test file
 */
static void vmdk_test_tools_info_handle_remove_file(
             const char *filename )
{
	remove(
	 filename );
}

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_free(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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
	result = info_handle_free(
	          &info_handle,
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	/* Test regular case
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, close and file_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_file_fprint(
     void )
{
	system_character_t *filenames[ 1 ];
	const char *create_types[ 16 ] = {
		"twoGbMaxExtentFlat",
		"twoGbMaxExtentSparse",
		"custom",
		"fullDevice",
		"partitionedDevice",
		"monolithicFlat",
		"monolithicSparse",
		"streamOptimized",
		"vmfs",
		"vmfsPreallocated",
		"vmfsEagerZeroedThick",
		"vmfsRaw",
		"vmfsRawDeviceMap",
		"vmfsPassthroughRawDeviceMap",
		"vmfsSparse",
		"vmfsThin"
	};

	const char *all_extents    =
		"RW 8 FLAT \"flat.vmdk\" 0\n"
		"RDONLY 8 SPARSE \"sparse.vmdk\"\n"
		"NOACCESS 8 VMFS \"vmfs.vmdk\"\n"
		"RW 8 VMFSSPARSE \"vmfssparse.vmdk\"\n"
		"RW 8 VMFSRAW \"vmfsraw.vmdk\"\n"
		"RW 8 VMFSRDM \"vmfsrdm.vmdk\"\n"
		"RW 8 ZERO\n";
	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;
	int type_index             = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_info_handle.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	/* Test error cases
	 */
	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_ih.vmdk" );

	result = info_handle_open_input(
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

	result = info_handle_open_input(
	          info_handle,
	          NULL,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_fprint(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test all disk types and extent types
	 */
	for( type_index = 0;
	     type_index < 16;
	     type_index++ )
	{
		result = vmdk_test_tools_info_handle_write_descriptor(
		          "vmdk_test_ih.vmdk",
		          create_types[ type_index ],
		          ( type_index == 0 ) ? "abcdef01" : "ffffffff",
		          ( type_index == 0 ) ? "parent.vmdk" : NULL,
		          ( type_index == 0 ) ? all_extents : "RW 8 FLAT \"flat.vmdk\" 0\n" );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_open_input(
		          info_handle,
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

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_VMDK_TEST_MEMORY )
	/* Test info_handle_file_fprint with malloc failing on descriptor with parent and extents
	 */
	result = vmdk_test_tools_info_handle_write_descriptor(
	          "vmdk_test_ih.vmdk",
	          "twoGbMaxExtentFlat",
	          "abcdef01",
	          "parent.vmdk",
	          all_extents );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( type_index = 0;
	     type_index < 24;
	     type_index++ )
	{
		vmdk_test_malloc_attempts_before_fail = type_index;

		result = info_handle_file_fprint(
		          info_handle,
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
	info_handle_close(
	 info_handle,
	 NULL );
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Clean up
	 */
	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

	return( 0 );
}

/* Tests the info_handle functions with an unknown disk type and with library functions that fail
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_file_fprint_error_cases(
     void )
{
	system_character_t *filenames[ 1 ];

	FILE *file_stream              = NULL;
	info_handle_t *info_handle     = NULL;
	libcerror_error_t *error       = NULL;
	libvmdk_handle_t *input_handle = NULL;
	int result                     = 0;

#if defined( HAVE_VMDK_TEST_RWLOCK )
	int test_number                = 0;
#endif

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_info_handle.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	/* Test info_handle_file_fprint without input handle
	 */
	input_handle              = info_handle->input_handle;
	info_handle->input_handle = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->input_handle = input_handle;
	input_handle              = NULL;

	/* Test info_handle_file_fprint with an input handle that is not open
	 */
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_file_fprint with an unknown create type
	 */
	result = vmdk_test_tools_info_handle_write_descriptor(
	          "vmdk_test_ih.vmdk",
	          "bogus",
	          "abcdef01",
	          "parent.vmdk",
	          "RW 8 FLAT \"flat.vmdk\" 0\n" );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_ih.vmdk" );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test info_handle_file_fprint with each of the library functions failing to grab the lock
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		vmdk_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = info_handle_file_fprint(
		          info_handle,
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

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 64 );

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	result = info_handle_close(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test info_handle_free with the input handle failing to free
	 */
	vmdk_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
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
		 "info_handle",
		 info_handle );

		libcerror_error_free(
		 &error );
	}
#else
	result = info_handle_free(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		if( input_handle != NULL )
		{
			info_handle->input_handle = input_handle;
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the info_handle functions with an input handle that is damaged
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_info_handle_damaged_input_handle(
     void )
{
	system_character_t *filenames[ 1 ];
	char line[ 128 ];

	FILE *file_stream                          = NULL;
	info_handle_t *info_handle                 = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_extent_values_t *extent_values     = NULL;
	libvmdk_handle_t *input_handle             = NULL;
	libvmdk_internal_handle_t *internal_handle = NULL;
	libvmdk_io_handle_t *io_handle             = NULL;
	int extent_type                            = 0;
	int number_of_unknown_types                = 0;
	int result                                 = 0;

#if defined( HAVE_VMDK_TEST_LIBC )
	int test_number                            = 0;
#endif

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_info_handle.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	/* Test info_handle_open_input and info_handle_close without input handle
	 */
	input_handle              = info_handle->input_handle;
	info_handle->input_handle = NULL;

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_ih.vmdk" );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->input_handle = input_handle;
	input_handle              = NULL;

	/* Test info_handle_signal_abort with the input handle failing to signal abort
	 */
	internal_handle            = (libvmdk_internal_handle_t *) info_handle->input_handle;
	io_handle                  = internal_handle->io_handle;
	internal_handle->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	internal_handle->io_handle = io_handle;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vmdk_test_tools_info_handle_write_descriptor(
	          "vmdk_test_ih.vmdk",
	          "monolithicFlat",
	          "ffffffff",
	          NULL,
	          "RW 8 FLAT \"flat.vmdk\" 0\n" );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          filenames,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VMDK_TEST_LIBC )

	/* The sizes are printed without unit when the locale cannot be retrieved
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vmdk_test_localeconv_attempts_before_fail = test_number;

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		vmdk_test_localeconv_attempts_before_fail = -1;

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

	/* Test with an unknown extent type
	 */
	result = libcdata_array_get_entry_by_index(
	          internal_handle->extent_values_array,
	          0,
	          (intptr_t **) &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_type         = extent_values->type;
	extent_values->type = 0xff;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	extent_values->type = extent_type;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close(
	          info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Check that the unknown extent type was printed
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_info_handle.log",
	               FILE_STREAM_OPEN_READ );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	while( fgets(
	        line,
	        128,
	        file_stream ) != NULL )
	{
		if( narrow_string_compare(
		     line,
		     "\tType\t\t\t\t: Unknown",
		     18 ) == 0 )
		{
			number_of_unknown_types++;
		}
	}
	VMDK_TEST_ASSERT_EQUAL_INT(
	 "number_of_unknown_types",
	 number_of_unknown_types,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		if( input_handle != NULL )
		{
			info_handle->input_handle = input_handle;
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	vmdk_test_tools_info_handle_remove_file(
	 "vmdk_test_ih.vmdk" );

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

	VMDK_TEST_RUN(
	 "info_handle_initialize",
	 vmdk_test_tools_info_handle_initialize );

	VMDK_TEST_RUN(
	 "info_handle_free",
	 vmdk_test_tools_info_handle_free );

	VMDK_TEST_RUN(
	 "info_handle_signal_abort",
	 vmdk_test_tools_info_handle_signal_abort );

	VMDK_TEST_RUN(
	 "info_handle_file_fprint",
	 vmdk_test_tools_info_handle_file_fprint );

	VMDK_TEST_RUN(
	 "info_handle_file_fprint_error_cases",
	 vmdk_test_tools_info_handle_file_fprint_error_cases );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "info_handle_damaged_input_handle",
	 vmdk_test_tools_info_handle_damaged_input_handle );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
