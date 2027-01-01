/*
 * Library debug functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_functions.h"
#include "vmdk_test_libbfio.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_debug.h"
#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_libuna.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libvmdk_debug_print_vmdk_flags function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_print_vmdk_flags(
     void )
{
	libvmdk_debug_print_vmdk_flags(
	 0 );

	libvmdk_debug_print_vmdk_flags(
	 LIBVMDK_FLAG_NEW_LINE_DETECTION_VALID
	 | LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY
	 | LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION
	 | LIBVMDK_FLAG_HAS_DATA_MARKERS );

	return( 1 );
}

/* Tests the libvmdk_debug_get_compression_method_description function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_get_compression_method_description(
     void )
{
	const char *description = NULL;

	description = libvmdk_debug_get_compression_method_description(
	               LIBVMDK_COMPRESSION_METHOD_NONE );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "None" );

	description = libvmdk_debug_get_compression_method_description(
	               LIBVMDK_COMPRESSION_METHOD_DEFLATE );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Deflate" );

	description = libvmdk_debug_get_compression_method_description(
	               0xffff );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "UNKNOWN" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvmdk_debug_get_marker_description function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_get_marker_description(
     void )
{
	const char *description = NULL;

	description = libvmdk_debug_get_marker_description(
	               LIBVMDK_MARKER_END_OF_STREAM );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "End of stream" );

	description = libvmdk_debug_get_marker_description(
	               LIBVMDK_MARKER_GRAIN_TABLE );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Grain table" );

	description = libvmdk_debug_get_marker_description(
	               LIBVMDK_MARKER_GRAIN_DIRECTORY );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Grain directory" );

	description = libvmdk_debug_get_marker_description(
	               LIBVMDK_MARKER_FOOTER );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Footer" );

	description = libvmdk_debug_get_marker_description(
	               0xffff );

	VMDK_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "UNKNOWN" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvmdk_debug_print_string_value function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_print_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 't', 'e', 's', 't', 'v', 'm', 'd', 'k' };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_debug_print_string_value(
	          "vmdk_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_debug_print_string_value(
	          "vmdk_test_debug_print_string_value",
	          "name",
	          NULL,
	          0,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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
	result = libvmdk_debug_print_string_value(
	          "vmdk_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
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

#if defined( HAVE_VMDK_TEST_MEMORY )

	vmdk_test_malloc_attempts_before_fail = 0;

	result = libvmdk_debug_print_string_value(
	          "vmdk_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_debug_print_utf8_string_value function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_print_utf8_string_value(
     void )
{
	uint8_t utf8_stream[ 8 ] = { 't', 'e', 's', 't', 'v', 'm', 'd', 'k' };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvmdk_debug_print_utf8_string_value(
	          "vmdk_test_debug_print_utf8_string_value",
	          "name",
	          utf8_stream,
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_debug_print_utf8_string_value(
	          "vmdk_test_debug_print_utf8_string_value",
	          "name",
	          NULL,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VMDK_TEST_MEMORY )

	vmdk_test_malloc_attempts_before_fail = 0;

	result = libvmdk_debug_print_utf8_string_value(
	          "vmdk_test_debug_print_utf8_string_value",
	          "name",
	          utf8_stream,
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

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = vmdk_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	/* Test regular case
	 */
	result = libvmdk_debug_print_read_offsets(
	          file_io_handle,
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
	result = libvmdk_debug_print_read_offsets(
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

	result = vmdk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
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
#if defined( HAVE_DEBUG_OUTPUT )

	VMDK_TEST_RUN(
	 "libvmdk_debug_print_vmdk_flags",
	 vmdk_test_debug_print_vmdk_flags );

	VMDK_TEST_RUN(
	 "libvmdk_debug_get_compression_method_description",
	 vmdk_test_debug_get_compression_method_description );

	VMDK_TEST_RUN(
	 "libvmdk_debug_get_marker_description",
	 vmdk_test_debug_get_marker_description );

	VMDK_TEST_RUN(
	 "libvmdk_debug_print_string_value",
	 vmdk_test_debug_print_string_value );

	VMDK_TEST_RUN(
	 "libvmdk_debug_print_utf8_string_value",
	 vmdk_test_debug_print_utf8_string_value );

	VMDK_TEST_RUN(
	 "libvmdk_debug_print_read_offsets",
	 vmdk_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */
}
