/*
 * Library extent_file type test program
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
#include "../libvmdk/libvmdk_extent_file.h"
#include "../libvmdk/libvmdk_io_handle.h"
#include "../libvmdk/libvmdk_libfcache.h"
#include "../libvmdk/libvmdk_libfdata.h"

#include "../libvmdk/cowd_sparse_file_header.h"
#include "../libvmdk/vmdk_sparse_file_header.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_extent_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	int result                         = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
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
	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_file",
	 extent_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_free(
	          &extent_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_file",
	 extent_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_extent_file_initialize(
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

	extent_file = (libvmdk_extent_file_t *) 0x12345678UL;

	result = libvmdk_extent_file_initialize(
	          &extent_file,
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

	extent_file = NULL;

	result = libvmdk_extent_file_initialize(
	          &extent_file,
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
		/* Test libvmdk_extent_file_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_file_initialize(
		          &extent_file,
		          io_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( extent_file != NULL )
			{
				libvmdk_extent_file_free(
				 &extent_file,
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
			 "extent_file",
			 extent_file );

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
		/* Test libvmdk_extent_file_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_extent_file_initialize(
		          &extent_file,
		          io_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( extent_file != NULL )
			{
				libvmdk_extent_file_free(
				 &extent_file,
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
			 "extent_file",
			 extent_file );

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
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests the libvmdk_extent_file_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_extent_file_free(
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

/* Helper to initialize a valid VMDK sparse file header in a 512-byte buffer
 */
void vmdk_test_extent_file_build_vmdk_header(
      uint8_t *header_data )
{
	vmdk_sparse_file_header_t *header = (vmdk_sparse_file_header_t *) header_data;

	if( memory_set(
	     header_data,
	     0,
	     sizeof( vmdk_sparse_file_header_t ) ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     header->signature,
	     "KDMV",
	     4 ) == NULL )
	{
		return;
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
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_NONE );
}

/* Helper to initialize a valid COWD sparse file header in a 2048-byte buffer
 */
void vmdk_test_extent_file_build_cowd_header(
      uint8_t *header_data )
{
	cowd_sparse_file_header_t *header = (cowd_sparse_file_header_t *) header_data;

	if( memory_set(
	     header_data,
	     0,
	     sizeof( cowd_sparse_file_header_t ) ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     header->signature,
	     "COWD",
	     4 ) == NULL )
	{
		return;
	}
	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 header->maximum_data_number_of_sectors,
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 header->grain_number_of_sectors,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 header->primary_grain_directory_sector_number,
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_directory_entries,
	 1 );
}

/* Helper to open a single-entry memory range file IO pool
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_extent_file_open_file_io_pool(
     libbfio_pool_t **file_io_pool,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	int entry_index                  = 0;

	if( libbfio_pool_initialize(
	     file_io_pool,
	     1,
	     1,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_pool_set_handle(
	     *file_io_pool,
	     entry_index,
	     file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	file_io_handle = NULL;

	if( libbfio_pool_open(
	     *file_io_pool,
	     entry_index,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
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
	if( *file_io_pool != NULL )
	{
		libbfio_pool_free(
		 file_io_pool,
		 NULL );
	}
	return( -1 );
}

/* Tests the libvmdk_extent_file_check_for_empty_block function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_check_for_empty_block(
     void )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test uniform small and large (aligned and unaligned) blocks
	 */
	if( memory_set(
	     data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          64,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_check_for_empty_block(
	          &( data[ 1 ] ),
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-uniform small block
	 */
	data[ 4 ] = 0x55;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-uniform unaligned prefix
	 */
	result = libvmdk_extent_file_check_for_empty_block(
	          &( data[ 1 ] ),
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	data[ 4 ] = 0;

	/* Test non-uniform aligned body
	 */
	data[ 32 ] = 0xaa;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          64,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	data[ 32 ] = 0;

	/* Test non-uniform tail
	 */
	data[ 62 ] = 0xbb;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvmdk_extent_file_check_for_empty_block(
	          NULL,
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

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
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

/* Tests the libvmdk_extent_file_read_file_header_data function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_file_header_data(
     void )
{
	uint8_t cowd_header_data[ sizeof( cowd_sparse_file_header_t ) ];
	uint8_t vmdk_header_data[ sizeof( vmdk_sparse_file_header_t ) ];

	libcerror_error_t *error           = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	vmdk_sparse_file_header_t *header  = NULL;
	int result                         = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid VMDK sparse header
	 */
	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "extent_file->file_type",
	 extent_file->file_type,
	 LIBVMDK_FILE_TYPE_VMDK_SPARSE_DATA );

	/* Test valid compressed VMDK sparse header with primary GD offset = -1
	 */
	header = (vmdk_sparse_file_header_t *) vmdk_header_data;

	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) -1 );
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_DEFLATE );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test valid COWD sparse header
	 */
	vmdk_test_extent_file_build_cowd_header(
	 cowd_header_data );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          cowd_header_data,
	          sizeof( cowd_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "extent_file->file_type",
	 extent_file->file_type,
	 LIBVMDK_FILE_TYPE_COWD_SPARSE_DATA );

	/* Test error cases: invalid arguments
	 */
	result = libvmdk_extent_file_read_file_header_data(
	          NULL,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          NULL,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test COWD / VMDK too small and unsupported signature
	 */
	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          cowd_header_data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_header_data[ 0 ] = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid grain sizes, gt_entries, EOL bytes, compression, offsets
	 */
	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 0 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 8 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 12 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 0 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->single_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->non_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->first_double_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->second_double_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 99 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) -1 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_extent_file_free(
	 &extent_file,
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
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests reading file header, descriptor, grain directories, grain groups, and segments
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_sparse_image(
     void )
{
	uint8_t descriptor_buffer[ 512 ];
	uint8_t image_data[ 512 * 24 ];
	uint8_t segment_buffer[ 16 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libbfio_pool_t *file_io_pool       = NULL;
	libcerror_error_t *error           = NULL;
	libfdata_list_t *grains_list       = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	off64_t grain_group_data_offset    = 0;
	off64_t seek_offset                = 0;
	ssize_t read_count                 = 0;
	int grain_group_index              = 0;
	int result                         = 0;

	/* Build a synthetic 24-sector VMDK sparse image:
	 * sector 0: VMDK sparse header (64 sectors max, 16-sector grain, 2 GT entries -> 2 GD entries)
	 * sector 1: embedded descriptor
	 * sector 2: secondary GD (entry 0 -> sector 4, entry 1 -> 0 sparse)
	 * sector 3: primary GD   (entry 0 -> sector 4, entry 1 -> 0 sparse)
	 * sector 4: grain table  (grain 0 -> sector 6, grain 1 -> 0 sparse)
	 * sector 6..21: grain 0 data (16 sectors = 8192 bytes)
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	vmdk_test_extent_file_build_vmdk_header(
	 image_data );

	if( memory_copy(
	     &( image_data[ 512 ] ),
	     "# Disk DescriptorFile\n",
	     22 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 2 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 3 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 4 ] ),
	 6 );
	if( memory_set(
	     &( image_data[ 512 * 6 ] ),
	     0x42,
	     16 ) == NULL )
	{
		goto on_error;
	}

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->grain_size = 16 * 512;

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_file_header_file_io_handle and read_descriptor_data_file_io_handle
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
	          image_data,
	          sizeof( image_data ),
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

	result = libvmdk_extent_file_read_file_header_file_io_handle(
	          extent_file,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          descriptor_buffer,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases for read_file_header_file_io_handle & read_descriptor_data
	 */
	result = libvmdk_extent_file_read_file_header_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          NULL,
	          file_io_handle,
	          descriptor_buffer,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          NULL,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          descriptor_buffer,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	/* Test pool-based functions: read_file_header, read_grain_directories,
	 * grain_group_is_sparse_at_offset, get_grain_group_at_offset,
	 * seek_segment_offset, read_segment_data
	 */
	result = vmdk_test_extent_file_open_file_io_pool(
	          &file_io_pool,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Group 0 (offset 0) is non-sparse, Group 1 (offset 2*16*512 = 16384) is sparse
	 */
	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          extent_file,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          extent_file,
	          16384,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_get_grain_group_at_offset(
	          extent_file,
	          file_io_pool,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &grains_list,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grains_list",
	 grains_list );

	/* Test seek_segment_offset & read_segment_data
	 */
	seek_offset = libvmdk_extent_file_seek_segment_offset(
	               NULL,
	               file_io_pool,
	               0,
	               0,
	               512 * 6,
	               &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (int64_t) ( 512 * 6 ) );

	read_count = libvmdk_extent_file_read_segment_data(
	              NULL,
	              file_io_pool,
	              0,
	              0,
	              segment_buffer,
	              16,
	              0,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "segment_buffer[ 0 ]",
	 segment_buffer[ 0 ],
	 (uint8_t) 0x42 );

	/* Error cases for pool-based functions
	 */
	result = libvmdk_extent_file_read_file_header(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	result = libvmdk_extent_file_read_grain_directories(
	          NULL,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_grain_directory(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_backup_grain_directory(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          NULL,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_get_grain_group_at_offset(
	          NULL,
	          file_io_pool,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &grains_list,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	seek_offset = libvmdk_extent_file_seek_segment_offset(
	               NULL,
	               NULL,
	               0,
	               0,
	               0,
	               &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_extent_file_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              segment_buffer,
	              16,
	              0,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	libvmdk_extent_file_free(
	 &extent_file,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests additional extent_file paths including COWD, primary-first directories,
 * header validation errors and element data callbacks
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_additional_cases(
     void )
{
	uint8_t cowd_image[ 512 * 24 ];
	uint8_t vmdk_image[ 512 * 24 ];
	uint8_t header_data[ 2048 ];

	cowd_sparse_file_header_t *cowd_header    = NULL;
	libbfio_handle_t *file_io_handle          = NULL;
	libbfio_pool_t *file_io_pool              = NULL;
	libcerror_error_t *error                  = NULL;
	libfcache_cache_t *cache                  = NULL;
	libfdata_list_t *extent_files_list        = NULL;
	libvmdk_extent_file_t *cached_extent_file = NULL;
	libvmdk_extent_file_t *extent_file        = NULL;
	libvmdk_io_handle_t *io_handle            = NULL;
	vmdk_sparse_file_header_t *vmdk_header    = NULL;
	void *memcpy_result                       = NULL;
	void *memset_result                       = NULL;
	int element_index                         = 0;
	int result                                = 0;

	/* Initialize IO handle
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->grain_size = 512 * 16;

	/* Test COWD sparse file header and primary grain directory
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

	/* Grain directory at sector 4 points to grain table at sector 5
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( cowd_image[ 512 * 4 ] ),
	 5 );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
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
	          cowd_image,
	          sizeof( cowd_image ),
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

	result = libvmdk_extent_file_read_file_header_file_io_handle(
	          extent_file,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvmdk_extent_file_read_element_data on COWD image
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &extent_files_list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libvmdk_extent_file_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_append_element(
	          extent_files_list,
	          &element_index,
	          0,
	          0,
	          sizeof( cowd_image ),
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_get_element_value_by_index(
	          extent_files_list,
	          (intptr_t *) file_io_pool,
	          (libfdata_cache_t *) cache,
	          0,
	          (intptr_t **) &cached_extent_file,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "cached_extent_file",
	 cached_extent_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libfdata_list_free(
	 &extent_files_list,
	 NULL );

	/* Test libvmdk_extent_file_read_element_data error cases
	 */
	result = libvmdk_extent_file_read_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          sizeof( cowd_image ),
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvmdk_extent_file_read_grain_group_element_data error cases
	 */
	result = libvmdk_extent_file_read_grain_group_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          512 * 5,
	          512,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_grain_group_element_data(
	          extent_file,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          512 * 5,
	          0,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_grain_group_element_data(
	          extent_file,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          512 * 5,
	          512,
	          LIBVMDK_RANGE_FLAG_IS_SPARSE,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test VMDK sparse file with primary-first grain directory + secondary backup
	 */
	memset_result = memory_set(
	                 vmdk_image,
	                 0,
	                 sizeof( vmdk_image ) );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	vmdk_header = (vmdk_sparse_file_header_t *) vmdk_image;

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
	 (uint64_t) 32 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 2 );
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

	byte_stream_copy_from_uint32_little_endian(
	 &( vmdk_image[ 512 * 2 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( vmdk_image[ 512 * 3 ] ),
	 4 );

	libvmdk_extent_file_free(
	 &extent_file,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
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
	          vmdk_image,
	          sizeof( vmdk_image ),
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

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test grain directories error cases: missing primary / secondary offsets
	 */
	extent_file->primary_grain_directory_offset = 0;

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_file->primary_grain_directory_offset = -1;

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_file->flags                            |= LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY;
	extent_file->secondary_grain_directory_offset  = 0;

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	extent_file->secondary_grain_directory_offset = -1;

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test header validation bounds (overflows, invalid EOL, bad compression, bad grain_size)
	 */
	memcpy_result = memory_copy(
	                 header_data,
	                 vmdk_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	vmdk_header = (vmdk_sparse_file_header_t *) header_data;

	/* Overflow maximum_data_number_of_sectors
	 */
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->maximum_data_number_of_sectors,
	 (uint64_t) UINT64_MAX );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          header_data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Overflow descriptor_number_of_sectors
	 */
	memcpy_result = memory_copy(
	                 header_data,
	                 vmdk_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->descriptor_number_of_sectors,
	 (uint64_t) UINT64_MAX );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          header_data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Overflow grain_table_size
	 */
	memcpy_result = memory_copy(
	                 header_data,
	                 vmdk_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->grain_number_of_sectors,
	 (uint64_t) 1ULL << 52 );
	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 512 );
	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->maximum_data_number_of_sectors,
	 (uint64_t) 1ULL << 52 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          header_data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* number_of_grain_table_entries > maximum_data_number_of_sectors gets clamped
	 */
	memcpy_result = memory_copy(
	                 header_data,
	                 vmdk_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 vmdk_header->number_of_grain_table_entries,
	 512 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          header_data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* primary_grain_directory_sector_number == -1 with deflate succeeds
	 */
	memcpy_result = memory_copy(
	                 header_data,
	                 vmdk_image,
	                 512 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint64_little_endian(
	 vmdk_header->primary_grain_directory_sector_number,
	 (uint64_t) UINT64_MAX );
	byte_stream_copy_from_uint16_little_endian(
	 vmdk_header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_DEFLATE );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          header_data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	libfcache_cache_free(
	 &cache,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libvmdk_extent_file_free(
	 &extent_file,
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
	if( extent_files_list != NULL )
	{
		libfdata_list_free(
		 &extent_files_list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Builds a VMDK sparse file header
 */
void vmdk_test_extent_file_build_header(
      uint8_t *data,
      uint64_t maximum_data_number_of_sectors,
      uint64_t descriptor_sector_number,
      uint64_t secondary_grain_directory_sector_number,
      uint32_t number_of_grain_table_entries )
{
	vmdk_sparse_file_header_t *header = (vmdk_sparse_file_header_t *) data;

	memory_set(
	 data,
	 0,
	 512 );

	memory_copy(
	 header->signature,
	 "KDMV",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 header->maximum_data_number_of_sectors,
	 maximum_data_number_of_sectors );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 header->descriptor_sector_number,
	 descriptor_sector_number );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 number_of_grain_table_entries );
	byte_stream_copy_from_uint64_little_endian(
	 header->secondary_grain_directory_sector_number,
	 secondary_grain_directory_sector_number );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) 1 );

	header->single_end_of_line_character        = (uint8_t) '\n';
	header->non_end_of_line_character           = (uint8_t) ' ';
	header->first_double_end_of_line_character  = (uint8_t) '\r';
	header->second_double_end_of_line_character = (uint8_t) '\n';
}

/* Tests the read functions of the extent file with values out of bounds and cut data
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_error_cases(
     void )
{
	uint8_t data[ 2048 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libbfio_handle_t *pool_io_handle   = NULL;
	libbfio_pool_t *file_io_pool       = NULL;
	libcerror_error_t *error           = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	const char *signature              = NULL;
	size_t data_sizes[ 4 ]             = { 2, 2048, 16, 2048 };
	int result                         = 0;
	int test_number                    = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvmdk_extent_file_read_file_header_file_io_handle with:
	 * cut signature, unsupported signature, cut header and unsupported header values
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		memory_set(
		 data,
		 0,
		 2048 );

		signature = "KDMV";

		if( test_number == 1 )
		{
			signature = "ABCD";
		}
		memory_copy(
		 data,
		 signature,
		 4 );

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
		          data_sizes[ test_number ],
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

		result = libvmdk_extent_file_read_file_header_file_io_handle(
		          extent_file,
		          file_io_handle,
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

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Initialize a file IO pool with 1 entry of 2048 bytes
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &pool_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          pool_io_handle,
	          data,
	          2048,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          pool_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pool_io_handle = NULL;

	/* Test libvmdk_extent_file_read_file_header with an invalid file IO pool entry
	 */
	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          1,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test header values that are out of bounds: descriptor offset, secondary grain directory
	 * offset, number of grain table entries, descriptor sector number and number of grain directory entries
	 */
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		vmdk_test_extent_file_build_header(
		 data,
		 ( test_number == 4 ) ? (uint64_t) 0x800000000ULL : 64,
		 ( test_number == 0 ) ? (uint64_t) UINT64_MAX : ( ( test_number == 3 ) ? (uint64_t) INT64_MAX : 0 ),
		 ( test_number == 1 ) ? (uint64_t) INT64_MAX : 0,
		 ( test_number == 2 ) ? (uint32_t) 0x80000000UL : ( ( test_number == 4 ) ? 1 : 512 ) );

		result = libvmdk_extent_file_read_file_header_data(
		          extent_file,
		          data,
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
	}
	/* Test a maximum data size that is not a multiple of the grain size
	 */
	vmdk_test_extent_file_build_header(
	 data,
	 65,
	 0,
	 0,
	 512 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The number of grain table entries is reduced to that of the data: 5 grains in 1 grain table
	 */
	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "extent_file->number_of_grain_table_entries",
	 extent_file->number_of_grain_table_entries,
	 (uint32_t) 5 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "extent_file->number_of_grain_directory_entries",
	 extent_file->number_of_grain_directory_entries,
	 (uint32_t) 1 );

	/* Test libvmdk_extent_file_read_descriptor_data_file_io_handle with a descriptor size
	 * that exceeds the maximum and one that exceeds the file size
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
	          data,
	          16,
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

	extent_file->descriptor_offset = 0;
	extent_file->descriptor_size   = 512;

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          data,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvmdk_extent_file_read_grain_directory and read_backup_grain_directory with:
	 * a grain directory size of 0, an invalid file IO pool entry and a cut grain directory
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		extent_file->grain_directory_size              = ( test_number == 0 ) ? 0 : 512;
		extent_file->number_of_grain_directory_entries = 1;

		result = libvmdk_extent_file_read_grain_directory(
		          extent_file,
		          file_io_pool,
		          ( test_number == 1 ) ? 1 : 0,
		          ( test_number == 2 ) ? 2040 : 0,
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

		result = libvmdk_extent_file_read_backup_grain_directory(
		          extent_file,
		          file_io_pool,
		          ( test_number == 1 ) ? 1 : 0,
		          ( test_number == 2 ) ? 2040 : 0,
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
	/* Test libvmdk_extent_file_read_grain_directories with a grain directory that cannot be read,
	 * first with and then without the secondary grain directory flag
	 */
	extent_file->file_type            = LIBVMDK_FILE_TYPE_VMDK_SPARSE_DATA;
	extent_file->grain_directory_size = 0;

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		extent_file->flags                            = ( test_number == 0 ) ? LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY : 0;
		extent_file->primary_grain_directory_offset   = 512;
		extent_file->secondary_grain_directory_offset = 512;

		result = libvmdk_extent_file_read_grain_directories(
		          extent_file,
		          file_io_pool,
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
	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_free(
	          &extent_file,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( pool_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pool_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests the extent file functions with grain directories, grain groups and headers that cannot be read
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_invalid_grain_data(
     void )
{
	uint8_t data[ 2048 ];

	libbfio_handle_t *pool_io_handle   = NULL;
	libbfio_pool_t *file_io_pool       = NULL;
	libcerror_error_t *error           = NULL;
	libfdata_list_t *grain_groups_list = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	off64_t grain_group_data_offset    = 0;
	int grain_group_index              = 0;
	int result                         = 0;
	int test_number                    = 0;

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a block that is not empty at every alignment
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		memory_set(
		 data,
		 0,
		 2048 );

		data[ test_number ] = 1;

		result = libvmdk_extent_file_check_for_empty_block(
		          &( data[ test_number ] ),
		          64,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	memory_set(
	 data,
	 0,
	 2048 );

	memory_copy(
	 data,
	 "KDMV",
	 4 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &pool_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          pool_io_handle,
	          data,
	          2048,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          pool_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pool_io_handle = NULL;

	/* Test libvmdk_extent_file_read_file_header with unsupported header values
	 */
	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvmdk_extent_file_read_element_data with a header that cannot be read
	 */
	result = libvmdk_extent_file_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          2048,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvmdk_extent_file_read_element_data with a stream optimized extent that refers
	 * to a footer that cannot be read
	 */
	vmdk_test_extent_file_build_header(
	 data,
	 64,
	 0,
	 0,
	 512 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (vmdk_sparse_file_header_t *) data )->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION );
	byte_stream_copy_from_uint16_little_endian(
	 ( (vmdk_sparse_file_header_t *) data )->compression_method,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 ( (vmdk_sparse_file_header_t *) data )->primary_grain_directory_sector_number,
	 (uint64_t) UINT64_MAX );

	result = libvmdk_extent_file_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          2048,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test a backup grain directory with more entries than the grain groups list
	 */
	extent_file->grain_size                        = 8192;
	extent_file->maximum_data_size                 = 32768;
	extent_file->number_of_grain_table_entries     = 512;
	extent_file->number_of_grain_directory_entries = 1;
	extent_file->grain_directory_size              = 512;

	result = libvmdk_extent_file_read_backup_grain_directory(
	          extent_file,
	          file_io_pool,
	          0,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VMDK_TEST_MEMORY )

	vmdk_test_malloc_attempts_before_fail = 0;

	result = libvmdk_extent_file_read_backup_grain_directory(
	          extent_file,
	          file_io_pool,
	          0,
	          512,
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
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test a grain directory of which the maximum data size is not a multiple of the grain size
	 */
	extent_file->maximum_data_size = 10000;

	result = libvmdk_extent_file_read_grain_directory(
	          extent_file,
	          file_io_pool,
	          0,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvmdk_extent_file_grain_group_is_sparse_at_offset with an offset beyond the grain groups
	 */
	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          extent_file,
	          (off64_t) 0x10000000UL,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test the backup grain directory that is beyond the end of the data, after reading
	 * the primary and secondary grain directory
	 */
	extent_file->file_type         = LIBVMDK_FILE_TYPE_VMDK_SPARSE_DATA;
	extent_file->maximum_data_size = 32768;

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		extent_file->flags                            = ( test_number == 0 ) ? LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY : 0;
		extent_file->primary_grain_directory_offset   = ( test_number == 0 ) ? 4096 : 512;
		extent_file->secondary_grain_directory_offset = ( test_number == 0 ) ? 512 : 4096;

		result = libvmdk_extent_file_read_grain_directories(
		          extent_file,
		          file_io_pool,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* Test libvmdk_extent_file_read_grain_group_element_data with: a missing extent file,
	 * grain groups list or IO handle and an invalid file IO pool entry
	 */
	grain_groups_list = extent_file->grain_groups_list;

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		if( test_number == 1 )
		{
			extent_file->grain_groups_list = NULL;
		}
		else if( test_number == 2 )
		{
			extent_file->io_handle = NULL;
		}
		result = libvmdk_extent_file_read_grain_group_element_data(
		          ( test_number == 0 ) ? NULL : extent_file,
		          file_io_pool,
		          NULL,
		          NULL,
		          1,
		          0,
		          2048,
		          0,
		          0,
		          &error );

		extent_file->grain_groups_list = grain_groups_list;
		extent_file->io_handle         = io_handle;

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
#if defined( HAVE_VMDK_TEST_RWLOCK )

	/* Test libvmdk_extent_file_free with the lock of one of the caches or lists failing to destroy
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		if( extent_file == NULL )
		{
			result = libvmdk_extent_file_initialize(
			          &extent_file,
			          io_handle,
			          &error );

			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		vmdk_test_pthread_rwlock_destroy_attempts_before_fail = test_number;

		result = libvmdk_extent_file_free(
		          &extent_file,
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
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 16 );

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

	result = libvmdk_extent_file_free(
	          &extent_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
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
	if( pool_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pool_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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
	 "libvmdk_extent_file_initialize",
	 vmdk_test_extent_file_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_free",
	 vmdk_test_extent_file_free );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_check_for_empty_block",
	 vmdk_test_extent_file_check_for_empty_block );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_file_header_data",
	 vmdk_test_extent_file_read_file_header_data );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_sparse_image",
	 vmdk_test_extent_file_read_sparse_image );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_additional_cases",
	 vmdk_test_extent_file_read_additional_cases );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_error_cases",
	 vmdk_test_extent_file_read_error_cases );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_invalid_grain_data",
	 vmdk_test_extent_file_read_invalid_grain_data );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

