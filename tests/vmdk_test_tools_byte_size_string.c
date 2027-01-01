/*
 * Tools byte_size_string functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libc.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int compare_result       = 0;
	int result               = 0;

	/* Test regular cases with mebibyte units
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          0,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compare_result = system_string_compare(
	                  byte_size_string,
	                  _SYSTEM_STRING( "0 B" ),
	                  3 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1024 + 999,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1024 + 1023,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 10 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 2 * 1024 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1ULL << 40,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1ULL << 50,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1ULL << 60,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases with megabyte units
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2500,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 10000000ULL * 10000000ULL,
	          100,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 100000000ULL * 100000000ULL,
	          100,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1000000000ULL * 1000000000ULL,
	          100,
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

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	result = byte_size_string_create(
	          byte_size_string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2 * 1024 * 1024 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2.500 MB" ),
	          8,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2500000 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 GiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 TiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 PiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 EiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "100" ),
	          3,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 100 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 KiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 ZiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 YiB" ),
	          5,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1.5678 MiB" ),
	          10,
	          &size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1m" ),
	          2,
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
	result = byte_size_string_convert(
	          NULL,
	          5,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "100 X" ),
	          5,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_VMDK_TEST_LIBC )

/* Tests the byte_size_string functions with localeconv failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_byte_size_string_locale_failures(
     void )
{
	system_character_t byte_size_string[ 16 ] = { '1', '.', '5', ' ', 'K', 'i', 'B', 0 };

	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	vmdk_test_localeconv_attempts_before_fail = 0;

	result = byte_size_string_create(
	          byte_size_string,
	          16,
	          1536,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	vmdk_test_localeconv_attempts_before_fail = 0;

	result = byte_size_string_convert(
	          byte_size_string,
	          8,
	          &value_64bit,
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

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vmdk_test_localeconv_attempts_before_fail = -1;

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
	 "byte_size_string_create",
	 vmdk_test_tools_byte_size_string_create );

	VMDK_TEST_RUN(
	 "byte_size_string_convert",
	 vmdk_test_tools_byte_size_string_convert );

#if defined( HAVE_VMDK_TEST_LIBC )

	VMDK_TEST_RUN(
	 "byte_size_string_locale_failures",
	 vmdk_test_tools_byte_size_string_locale_failures );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
