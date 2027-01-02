/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libc.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/vmdktools_output.h"

/* Tests the vmdktools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = vmdktools_output_initialize(
	          _IONBF,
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
	result = vmdktools_output_initialize(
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

/* Tests the vmdktools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	vmdktools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vmdktools_output_version_fprint and vmdktools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	vmdktools_output_version_fprint(
	 NULL,
	 "vmdktest" );

	vmdktools_output_version_fprint(
	 stdout,
	 NULL );

	vmdktools_output_version_detailed_fprint(
	 NULL,
	 "vmdktest" );

	vmdktools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_output_version_fprint(
	 file_stream,
	 "vmdktest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vmdktest",
	          8 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_output_version_detailed_fprint(
	 file_stream,
	 "vmdktest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vmdktest",
	          8 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

#if defined( HAVE_VMDK_TEST_LIBC )

/* Tests the vmdktools_output_initialize function with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_output_initialize_setvbuf_failures(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test setvbuf of stdout failing
	 */
	vmdk_test_setvbuf_attempts_before_fail = 0;

	result = vmdktools_output_initialize(
	          _IONBF,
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

	/* Test setvbuf of stderr failing
	 */
	vmdk_test_setvbuf_attempts_before_fail = 1;

	result = vmdktools_output_initialize(
	          _IONBF,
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
	vmdk_test_setvbuf_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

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
	 "vmdktools_output_initialize",
	 vmdk_test_tools_output_initialize );

	VMDK_TEST_RUN(
	 "vmdktools_output_copyright_fprint",
	 vmdk_test_tools_output_copyright_fprint );

	VMDK_TEST_RUN(
	 "vmdktools_output_version_fprint",
	 vmdk_test_tools_output_version_fprint );

#if defined( HAVE_VMDK_TEST_LIBC )

	VMDK_TEST_RUN(
	 "vmdktools_output_initialize_setvbuf_failures",
	 vmdk_test_tools_output_initialize_setvbuf_failures );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
