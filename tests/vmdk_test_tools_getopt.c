/*
 * Tools getopt functions test program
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

#include "vmdk_test_macros.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/vmdktools_getopt.h"

/* The test options used by the tests
 */
static const vmdktools_option_t vmdk_test_tools_getopt_options[] =
{
	{ 'o', "offset", "Specify the volume offset in bytes" },
	{ 'X', "extended_options", "Extended options to pass to sub system" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source VMDK file" },
	{ 'v', NULL, NULL }
};

/* Tests the vmdktools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          5,
	          options_string,
	          16 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VMDK_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 5 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "o:X:h" ),
	                  5 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vmdktools_getopt_get_options_string(
	          NULL,
	          5,
	          options_string,
	          16 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          5,
	          NULL,
	          16 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          5,
	          options_string,
	          0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          5,
	          options_string,
	          1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vmdktools_getopt_get_options_string(
	          vmdk_test_tools_getopt_options,
	          5,
	          options_string,
	          5 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vmdktools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 */
	vmdktools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vmdktools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vmdktools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	vmdktools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	vmdktools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	vmdktools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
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

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	VMDK_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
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

/* Tests the vmdktools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	vmdktools_getopt_usage_fprint(
	 NULL,
	 "vmdktest",
	 "Test description",
	 vmdk_test_tools_getopt_options,
	 5 );

	vmdktools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 vmdk_test_tools_getopt_options,
	 5 );

	vmdktools_getopt_usage_fprint(
	 stdout,
	 "vmdktest",
	 "Test description",
	 NULL,
	 5 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vmdktools_getopt_usage_fprint(
	 file_stream,
	 "vmdktest",
	 "Test description",
	 vmdk_test_tools_getopt_options,
	 5 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vmdk_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	VMDK_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 read_count );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 read_count );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 read_count );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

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

/* Tests the vmdktools_getopt_usage_fprint function with option names that do not fit on a line
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_getopt_usage_fprint_long_names(
     void )
{
	char line[ 256 ];

	vmdktools_option_t options[ 3 ] = {
		{ 'a', "an_option_argument_name_that_is_so_long_that_it_cannot_fit_on_the_usage_line", "help" },
		{ 'b', NULL, "help" },
		{ 0, "a_fixed_argument_name_that_is_so_long_that_it_cannot_fit_on_the_same_usage_line", "help" }
	};
	FILE *file_stream          = NULL;
	int first_option_index     = 0;
	int number_of_usage_lines  = 0;

	/* Without the first option the fixed argument name is longer than the line before it
	 */
	for( first_option_index = 0;
	     first_option_index < 2;
	     first_option_index++ )
	{
		number_of_usage_lines = 0;

		file_stream = file_stream_open(
		               "vmdk_test_tools_getopt.log",
		               FILE_STREAM_OPEN_WRITE );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		vmdktools_getopt_usage_fprint(
		 file_stream,
		 "program",
		 "Description.",
		 &( options[ first_option_index ] ),
		 3 - first_option_index );

		if( file_stream_close(
		     file_stream ) != 0 )
		{
			file_stream = NULL;

			goto on_error;
		}
		file_stream = file_stream_open(
		               "vmdk_test_tools_getopt.log",
		               FILE_STREAM_OPEN_READ );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		/* The usage starts at the line with "Usage:" and ends at an empty line
		 */
		while( fgets(
		        line,
		        256,
		        file_stream ) != NULL )
		{
			if( narrow_string_compare(
			     line,
			     "Usage:",
			     6 ) == 0 )
			{
				number_of_usage_lines = 1;
			}
			else if( number_of_usage_lines > 0 )
			{
				if( ( line[ 0 ] == '\n' )
				 || ( line[ 0 ] == '\r' ) )
				{
					break;
				}
				number_of_usage_lines++;
			}
		}
		VMDK_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_usage_lines",
		 number_of_usage_lines,
		 2 - first_option_index );

		file_stream_close(
		 file_stream );

		file_stream = NULL;

		remove(
		 "vmdk_test_tools_getopt.log" );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "vmdk_test_tools_getopt.log" );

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
	 "vmdktools_getopt_get_options_string",
	 vmdk_test_tools_getopt_get_options_string );

	VMDK_TEST_RUN(
	 "vmdktools_getopt_wrapped_fprint",
	 vmdk_test_tools_getopt_wrapped_fprint );

	VMDK_TEST_RUN(
	 "vmdktools_getopt_usage_fprint",
	 vmdk_test_tools_getopt_usage_fprint );

	VMDK_TEST_RUN(
	 "vmdktools_getopt_usage_fprint_long_names",
	 vmdk_test_tools_getopt_usage_fprint_long_names );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
