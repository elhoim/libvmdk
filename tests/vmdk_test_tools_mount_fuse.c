/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/mount_file_entry.h"
#include "../vmdktools/mount_file_system.h"
#include "../vmdktools/mount_fuse.h"
#include "../vmdktools/mount_handle.h"

/* The names of the members of mount_fuse_stat_t
 */
#if defined( __APPLE__ ) && defined( FUSE_DARWIN_ENABLE_EXTENSIONS ) && FUSE_DARWIN_ENABLE_EXTENSIONS == 1
#define VMDK_TEST_STAT_SIZE	size
#define VMDK_TEST_STAT_MODE	mode
#define VMDK_TEST_STAT_NLINK	nlink
#define VMDK_TEST_STAT_ATIME	atimespec.tv_sec
#define VMDK_TEST_STAT_CTIME	ctimespec.tv_sec
#define VMDK_TEST_STAT_MTIME	mtimespec.tv_sec
#else
#define VMDK_TEST_STAT_SIZE	st_size
#define VMDK_TEST_STAT_MODE	st_mode
#define VMDK_TEST_STAT_NLINK	st_nlink
#define VMDK_TEST_STAT_ATIME	st_atime
#define VMDK_TEST_STAT_CTIME	st_ctime
#define VMDK_TEST_STAT_MTIME	st_mtime
#endif

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *vmdkmount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

/* The values of the directory entries passed to the filler function
 */
typedef struct vmdk_test_tools_mount_fuse_directory vmdk_test_tools_mount_fuse_directory_t;

struct vmdk_test_tools_mount_fuse_directory
{
	/* The number of entries
	 */
	int number_of_entries;

	/* The index of the entry for which the filler function fails
	 */
	int fail_entry_index;

	/* The names
	 */
	char names[ 4 ][ 16 ];

	/* The sizes
	 */
	uint64_t sizes[ 4 ];

	/* The file modes
	 */
	uint32_t file_modes[ 4 ];
};

/* Directory entry filler function
 * Returns 0 if successful or 1 if not
 */
#if defined( HAVE_LIBFUSE3 )
static int vmdk_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset VMDK_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags VMDK_TEST_ATTRIBUTE_UNUSED )
#else
static int vmdk_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset VMDK_TEST_ATTRIBUTE_UNUSED )
#endif
{
	vmdk_test_tools_mount_fuse_directory_t *directory = NULL;
	size_t name_length                                = 0;
	int entry_index                                   = 0;

	VMDK_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	VMDK_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	directory   = (vmdk_test_tools_mount_fuse_directory_t *) buffer;
	entry_index = directory->number_of_entries;

	if( ( entry_index == directory->fail_entry_index )
	 || ( entry_index >= 4 ) )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length > 15 )
	{
		name_length = 15;
	}
	narrow_string_copy(
	 directory->names[ entry_index ],
	 name,
	 name_length );

	directory->names[ entry_index ][ name_length ] = 0;
	directory->sizes[ entry_index ]       = (uint64_t) stat_info->VMDK_TEST_STAT_SIZE;
	directory->file_modes[ entry_index ]  = (uint32_t) stat_info->VMDK_TEST_STAT_MODE;

	directory->number_of_entries += 1;

	return( 0 );
}

/* Calls mount_fuse_getattr, which has an additional argument with libfuse 3
 */
#if defined( HAVE_LIBFUSE3 )
#define VMDK_TEST_MOUNT_FUSE_GETATTR( path, info ) \
	mount_fuse_getattr( path, info, NULL )
#else
#define VMDK_TEST_MOUNT_FUSE_GETATTR( path, info ) \
	mount_fuse_getattr( path, info )
#endif

/* Calls mount_fuse_readdir with the filler function, which has an additional argument with libfuse 3
 */
#if defined( HAVE_LIBFUSE3 )
#define VMDK_TEST_MOUNT_FUSE_READDIR( path, directory, info ) \
	mount_fuse_readdir( path, (void *) directory, &vmdk_test_tools_mount_fuse_filler, 0, info, (enum fuse_readdir_flags) 0 )
#else
#define VMDK_TEST_MOUNT_FUSE_READDIR( path, directory, info ) \
	mount_fuse_readdir( path, (void *) directory, &vmdk_test_tools_mount_fuse_filler, 0, info )
#endif

/* Writes a test fixture file
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_mount_fuse_write_file(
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

/* Removes the test fixture files
 */
static void vmdk_test_tools_mount_fuse_remove_files(
             void )
{
	remove(
	 "vmdk_test_mf.vmdk" );
	remove(
	 "vmdk_test_mf_data.vmdk" );
}

/* Opens the mount handle used by the mount_fuse functions
 * The image consists of a single flat extent of 8 sectors
 * Returns 1 if successful or 0 if not
 */
static int vmdk_test_tools_mount_fuse_open_mount_handle(
            void )
{
	uint8_t extent_data[ 4096 ];
	system_character_t *filenames[ 1 ];

	const char *descriptor   =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_mf_data.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"\n"
		"ddb.virtualHWVersion = \"9\"\n";
	libcerror_error_t *error = NULL;
	size_t data_offset       = 0;
	int result               = 0;

	for( data_offset = 0;
	     data_offset < 4096;
	     data_offset++ )
	{
		extent_data[ data_offset ] = (uint8_t) ( data_offset % 251 );
	}
	result = vmdk_test_tools_mount_fuse_write_file(
	          "vmdk_test_mf_data.vmdk",
	          extent_data,
	          4096 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_mount_fuse_write_file(
	          "vmdk_test_mf.vmdk",
	          (const uint8_t *) descriptor,
	          narrow_string_length(
	           descriptor ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &vmdkmount_mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          vmdkmount_mount_handle,
	          _SYSTEM_STRING( "/vmdk" ),
	          6,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = _SYSTEM_STRING( "vmdk_test_mf.vmdk" );

	result = mount_handle_open(
	          vmdkmount_mount_handle,
	          filenames,
	          1,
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
	return( 0 );
}

/* Creates a file entry of a handle that is not open
 * Returns 1 if successful or 0 if not
 */
static int vmdk_test_tools_mount_fuse_open_file_entry(
            mount_file_entry_t **file_entry,
            libvmdk_handle_t **handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libvmdk_handle_initialize(
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          file_entry,
	          vmdkmount_mount_handle->file_system,
	          _SYSTEM_STRING( "vmdk2" ),
	          5,
	          *handle,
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
	return( 0 );
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          4096,
	          0x8124,
	          INT64_C( 1000000005 ),
	          INT64_C( 2000000006 ),
	          INT64_C( 3000000007 ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.VMDK_TEST_STAT_SIZE,
	 (int64_t) 4096 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.VMDK_TEST_STAT_MODE,
	 (uint32_t) 0x8124 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.VMDK_TEST_STAT_NLINK,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.VMDK_TEST_STAT_ATIME,
	 (int64_t) 1 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.VMDK_TEST_STAT_CTIME,
	 (int64_t) 2 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.VMDK_TEST_STAT_MTIME,
	 (int64_t) 3 );

#if defined( STAT_HAVE_NSEC )
	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime_nsec",
	 (int64_t) stat_info.st_atime_nsec,
	 (int64_t) 5 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime_nsec",
	 (int64_t) stat_info.st_ctime_nsec,
	 (int64_t) 6 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime_nsec",
	 (int64_t) stat_info.st_mtime_nsec,
	 (int64_t) 7 );
#endif

	/* A directory has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.VMDK_TEST_STAT_NLINK,
	 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) INT64_MAX + 1,
	          0,
	          0,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_filldir(
     void )
{
	vmdk_test_tools_mount_fuse_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error       = NULL;
	libvmdk_handle_t *handle       = NULL;
	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = vmdk_test_tools_mount_fuse_open_mount_handle();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_set(
	 &directory,
	 0,
	 sizeof( vmdk_test_tools_mount_fuse_directory_t ) );

	directory.fail_entry_index = -1;

	/* Test regular cases
	 */
	result = mount_fuse_filldir(
	          (void *) &directory,
	          &vmdk_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 (uint32_t) 0 );

	/* Test error cases
	 */
	result = mount_fuse_filldir(
	          (void *) &directory,
	          NULL,
	          "..",
	          &stat_info,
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

	/* Test with the filler function failing
	 */
	directory.fail_entry_index = 1;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &vmdk_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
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

	directory.fail_entry_index = -1;

#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	vmdk_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &vmdk_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	if( vmdk_test_memset_attempts_before_fail != -1 )
	{
		vmdk_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test with a file entry of which the size cannot be retrieved
	 */
	result = vmdk_test_tools_mount_fuse_open_file_entry(
	          &file_entry,
	          &handle );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &vmdk_test_tools_mount_fuse_filler,
	          "vmdk2",
	          &stat_info,
	          file_entry,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_handle_free(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a file entry of which the access time cannot be retrieved
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          vmdkmount_mount_handle->file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry->file_system = NULL;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &vmdk_test_tools_mount_fuse_filler,
	          ".",
	          &stat_info,
	          file_entry,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	/* Clean up
	 */
	mount_fuse_destroy(
	 NULL );

	VMDK_TEST_ASSERT_IS_NULL(
	 "vmdkmount_mount_handle",
	 vmdkmount_mount_handle );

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
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_open_read_release(
     void )
{
	char buffer[ 512 ];
	struct fuse_file_info file_info;

	int result = 0;

	/* Initialize test
	 */
	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = vmdk_test_tools_mount_fuse_open_mount_handle();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_info.flags = O_RDONLY;

	/* Test open error cases
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vmdk1",
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vmdk2",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	file_info.flags = O_RDONLY;

	/* Test read without file entry
	 */
	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          512,
	          0,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test open
	 */
	result = mount_fuse_open(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_open(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test read
	 */
	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          512,
	          1024,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 512 );

	/* The byte at offset 1024 is 1024 % 251
	 */
	VMDK_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) (uint8_t) buffer[ 0 ],
	 20 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 511 ]",
	 (int) (uint8_t) buffer[ 511 ],
	 29 );

	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          512,
	          4000,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 96 );

	/* Test read error cases
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          512,
	          0,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          512,
	          0,
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vmdk1",
	          buffer,
	          512,
	          -1,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vmdk1",
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Release without file entry is allowed
	 */
	result = mount_fuse_release(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	mount_fuse_destroy(
	 NULL );

	VMDK_TEST_ASSERT_IS_NULL(
	 "vmdkmount_mount_handle",
	 vmdkmount_mount_handle );

	/* Destroy without mount handle is allowed
	 */
	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	mount_fuse_release(
	 "/vmdk1",
	 &file_info );

	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_opendir_readdir_releasedir(
     void )
{
	vmdk_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;

	int fail_entry_index = 0;
	int result           = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int test_number      = 0;
#endif

	/* Initialize test
	 */
	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = vmdk_test_tools_mount_fuse_open_mount_handle();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_set(
	 &directory,
	 0,
	 sizeof( vmdk_test_tools_mount_fuse_directory_t ) );

	directory.fail_entry_index = -1;

	/* Test opendir error cases
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test readdir without file entry
	 */
	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/",
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test opendir
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test readdir
	 */
	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/",
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          ".",
	          2 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 1 ],
	          "..",
	          3 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 2 ],
	          "vmdk1",
	          6 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "directory.file_modes[ 0 ]",
	 directory.file_modes[ 0 ],
	 (uint32_t) ( S_IFDIR | 0555 ) );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "directory.sizes[ 2 ]",
	 directory.sizes[ 2 ],
	 (uint64_t) 4096 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "directory.file_modes[ 2 ]",
	 directory.file_modes[ 2 ],
	 (uint32_t) ( S_IFREG | 0444 ) );

	/* Test readdir error cases
	 */
	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          NULL,
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/",
	          &directory,
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test readdir with the filler function failing on each of the entries
	 */
	for( fail_entry_index = 0;
	     fail_entry_index < 3;
	     fail_entry_index++ )
	{
		directory.number_of_entries = 0;
		directory.fail_entry_index  = fail_entry_index;

		result = VMDK_TEST_MOUNT_FUSE_READDIR(
		          "/",
		          &directory,
		          &file_info );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 fail_entry_index );
	}
	directory.fail_entry_index = -1;

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test readdir with malloc failing
	 * The first allocation is that of the stat info, for which the error code is taken from errno
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		directory.number_of_entries = 0;
		errno                       = ENOMEM;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = VMDK_TEST_MOUNT_FUSE_READDIR(
		          "/",
		          &directory,
		          &file_info );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result != 0 )
		{
			VMDK_TEST_ASSERT_LESS_THAN_INT(
			 "directory.number_of_entries",
			 directory.number_of_entries,
			 3 );
		}
		if( test_number == 0 )
		{
			VMDK_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test readdir of a file entry that has a parent
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/vmdk1",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.number_of_entries = 0;

	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/vmdk1",
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "directory.file_modes[ 1 ]",
	 directory.file_modes[ 1 ],
	 (uint32_t) ( S_IFDIR | 0555 ) );

	directory.number_of_entries = 0;
	directory.fail_entry_index  = 1;

	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/vmdk1",
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	directory.fail_entry_index = -1;

#if defined( HAVE_VMDK_TEST_MEMORY )

	/* Test readdir with the creation of the parent file entry failing
	 */
	for( test_number = 1;
	     test_number < 8;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		vmdk_test_malloc_attempts_before_fail = test_number;

		result = VMDK_TEST_MOUNT_FUSE_READDIR(
		          "/vmdk1",
		          &directory,
		          &file_info );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result != 0 )
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	mount_fuse_releasedir(
	 "/",
	 &file_info );

	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	libvmdk_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = vmdk_test_tools_mount_fuse_open_mount_handle();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.VMDK_TEST_STAT_MODE,
	 (uint32_t) ( S_IFDIR | 0555 ) );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.VMDK_TEST_STAT_NLINK,
	 2 );

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/vmdk1",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.VMDK_TEST_STAT_MODE,
	 (uint32_t) ( S_IFREG | 0444 ) );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.VMDK_TEST_STAT_SIZE,
	 (int64_t) 4096 );

	/* Test error cases
	 */
	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          NULL,
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/",
	          NULL );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/vmdk2",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/bogus",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* An empty path is an error in mount_handle_get_file_entry_by_path
	 */
	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_VMDK_TEST_MEMORY )

	vmdk_test_malloc_attempts_before_fail = 0;

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/vmdk1",
	          &stat_info );

	if( vmdk_test_malloc_attempts_before_fail != -1 )
	{
		vmdk_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
#if defined( OPTIMIZATION_DISABLED )

	errno                                 = ENOMEM;
	vmdk_test_memset_attempts_before_fail = 0;

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/vmdk1",
	          &stat_info );

	if( vmdk_test_memset_attempts_before_fail != -1 )
	{
		vmdk_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VMDK_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Test with a handle that is not open, of which the size cannot be retrieved
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_handle(
	          vmdkmount_mount_handle->file_system,
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The mount handle frees the handle
	 */
	handle = NULL;

	result = VMDK_TEST_MOUNT_FUSE_GETATTR(
	          "/vmdk2",
	          &stat_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Clean up
	 */
	mount_fuse_destroy(
	 NULL );

	/* Closing the handle that was never opened fails, hence destroy does not free the mount handle
	 */
	if( vmdkmount_mount_handle != NULL )
	{
		result = mount_handle_free(
		          &vmdkmount_mount_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the mount_fuse_readdir function with a handle that is not open
 * and with a handles array that is missing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_mount_fuse_readdir_error_cases(
     void )
{
	vmdk_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;

	libcdata_array_t *handles_array = NULL;
	libcerror_error_t *error        = NULL;
	libvmdk_handle_t *handle        = NULL;
	int result                      = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = vmdk_test_tools_mount_fuse_open_mount_handle();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_set(
	 &directory,
	 0,
	 sizeof( vmdk_test_tools_mount_fuse_directory_t ) );

	directory.fail_entry_index = -1;

	/* Add a handle that is not open, of which the size cannot be retrieved
	 */
	result = libvmdk_handle_initialize(
	          &handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_handle(
	          vmdkmount_mount_handle->file_system,
	          handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The mount handle frees the handle
	 */
	handle = NULL;

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The directory entry of the handle that is not open cannot be set
	 */
	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/",
	          &directory,
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	/* Test readdir with the number of sub file entries failing to be retrieved
	 */
	handles_array                                      = vmdkmount_mount_handle->file_system->handles_array;
	vmdkmount_mount_handle->file_system->handles_array = NULL;
	directory.number_of_entries                        = 0;

	result = VMDK_TEST_MOUNT_FUSE_READDIR(
	          "/",
	          &directory,
	          &file_info );

	vmdkmount_mount_handle->file_system->handles_array = handles_array;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Closing the handle that was never opened fails, hence destroy does not free the mount handle
	 */
	if( vmdkmount_mount_handle != NULL )
	{
		result = mount_handle_free(
		          &vmdkmount_mount_handle,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libvmdk_handle_free(
		 &handle,
		 NULL );
	}
	mount_fuse_releasedir(
	 "/",
	 &file_info );

	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	VMDK_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 vmdk_test_tools_mount_fuse_set_stat_info );

	VMDK_TEST_RUN(
	 "mount_fuse_filldir",
	 vmdk_test_tools_mount_fuse_filldir );

	VMDK_TEST_RUN(
	 "mount_fuse_open_read_release",
	 vmdk_test_tools_mount_fuse_open_read_release );

	VMDK_TEST_RUN(
	 "mount_fuse_opendir_readdir_releasedir",
	 vmdk_test_tools_mount_fuse_opendir_readdir_releasedir );

	VMDK_TEST_RUN(
	 "mount_fuse_getattr",
	 vmdk_test_tools_mount_fuse_getattr );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "mount_fuse_readdir_error_cases",
	 vmdk_test_tools_mount_fuse_readdir_error_cases );

#endif

	vmdk_test_tools_mount_fuse_remove_files();

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	vmdk_test_tools_mount_fuse_remove_files();

	return( EXIT_FAILURE );

#endif
}

