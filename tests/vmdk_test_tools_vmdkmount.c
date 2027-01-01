/*
 * Tools vmdkmount test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vmdk_test_libc.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_rwlock.h"
#include "vmdk_test_unused.h"

#include "../vmdktools/mount_handle.h"

/* The main function of the tool is only tested with libfuse 3, of which the functions
 * used by the tool are replaced by the tests, so that nothing is mounted
 */
#if defined( HAVE_LIBFUSE3 )

#include "../vmdktools/mount_fuse.h"

/* The mount handle of the tool
 */
extern mount_handle_t *vmdkmount_mount_handle;

/* The libfuse functions that can be made to fail
 */
enum VMDK_TEST_FUSE_FUNCTIONS
{
	VMDK_TEST_FUSE_FUNCTION_NONE		= 0,
	VMDK_TEST_FUSE_FUNCTION_OPT_ADD_ARG	= 1,
	VMDK_TEST_FUSE_FUNCTION_NEW		= 2,
	VMDK_TEST_FUSE_FUNCTION_MOUNT		= 3,
	VMDK_TEST_FUSE_FUNCTION_DAEMONIZE	= 4,
	VMDK_TEST_FUSE_FUNCTION_LOOP		= 5
};

static int vmdk_test_fuse_failing_function = VMDK_TEST_FUSE_FUNCTION_NONE;
static int vmdk_test_fuse_opt_add_arg_attempts_before_fail = 0;
static int vmdk_test_fuse_number_of_daemonize_calls        = 0;
static int vmdk_test_fuse_number_of_loop_calls             = 0;
static char vmdk_test_fuse_arguments_string[ 64 ];
static struct fuse_operations vmdk_test_fuse_operations;

#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
static int vmdk_test_fuse_memset_should_fail = 0;
#endif

/* Closes the handles of the mount handle, so that they do not remain open after the test
 */
static void vmdk_test_fuse_close_mount_handle(
             void )
{
	if( vmdkmount_mount_handle != NULL )
	{
		mount_handle_close(
		 vmdkmount_mount_handle,
		 NULL );
	}
}

/* Replacement of fuse_opt_add_arg
 */
static int vmdk_test_fuse_opt_add_arg(
            struct fuse_args *args VMDK_TEST_ATTRIBUTE_UNUSED,
            const char *argument )
{
	size_t argument_length = 0;
	size_t string_length   = 0;

	VMDK_TEST_UNREFERENCED_PARAMETER( args )

	if( vmdk_test_fuse_failing_function == VMDK_TEST_FUSE_FUNCTION_OPT_ADD_ARG )
	{
		if( vmdk_test_fuse_opt_add_arg_attempts_before_fail == 0 )
		{
			vmdk_test_fuse_close_mount_handle();

			return( -1 );
		}
		vmdk_test_fuse_opt_add_arg_attempts_before_fail--;
	}
	/* Keep the arguments as a string of which the values are separated by a comma
	 */
	string_length   = narrow_string_length(
	                   vmdk_test_fuse_arguments_string );
	argument_length = narrow_string_length(
	                   argument );

	if( ( string_length + argument_length + 2 ) <= 64 )
	{
		memory_copy(
		 &( vmdk_test_fuse_arguments_string[ string_length ] ),
		 argument,
		 argument_length );

		vmdk_test_fuse_arguments_string[ string_length + argument_length ]     = ',';
		vmdk_test_fuse_arguments_string[ string_length + argument_length + 1 ] = 0;
	}
#if defined( HAVE_VMDK_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	/* The next call of memset after the last argument clears the fuse operations
	 */
	if( ( vmdk_test_fuse_memset_should_fail != 0 )
	 && ( argument_length == 2 )
	 && ( narrow_string_compare(
	       argument,
	       "ro",
	       2 ) == 0 ) )
	{
		vmdk_test_fuse_close_mount_handle();

		vmdk_test_memset_attempts_before_fail = 0;
	}
#endif
	return( 0 );
}

/* Replacement of fuse_opt_free_args
 */
static void vmdk_test_fuse_opt_free_args(
             struct fuse_args *args VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( args )
}

/* Replacement of fuse_new
 */
static struct fuse *vmdk_test_fuse_new(
                     struct fuse_args *args VMDK_TEST_ATTRIBUTE_UNUSED,
                     const struct fuse_operations *operations,
                     size_t operations_size,
                     void *private_data VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( args )
	VMDK_TEST_UNREFERENCED_PARAMETER( private_data )

	if( ( vmdk_test_fuse_failing_function == VMDK_TEST_FUSE_FUNCTION_NEW )
	 || ( operations_size != sizeof( struct fuse_operations ) ) )
	{
		vmdk_test_fuse_close_mount_handle();

		return( NULL );
	}
	vmdk_test_fuse_operations = *operations;

	return( (struct fuse *) &vmdk_test_fuse_operations );
}

/* Replacement of fuse_mount
 */
static int vmdk_test_fuse_mount(
            struct fuse *fuse_handle VMDK_TEST_ATTRIBUTE_UNUSED,
            const char *mount_point VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( fuse_handle )
	VMDK_TEST_UNREFERENCED_PARAMETER( mount_point )

	if( vmdk_test_fuse_failing_function == VMDK_TEST_FUSE_FUNCTION_MOUNT )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_daemonize
 */
static int vmdk_test_fuse_daemonize(
            int foreground VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( foreground )

	vmdk_test_fuse_number_of_daemonize_calls++;

	if( vmdk_test_fuse_failing_function == VMDK_TEST_FUSE_FUNCTION_DAEMONIZE )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_loop
 */
static int vmdk_test_fuse_loop(
            struct fuse *fuse_handle VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	vmdk_test_fuse_number_of_loop_calls++;

	if( vmdk_test_fuse_failing_function == VMDK_TEST_FUSE_FUNCTION_LOOP )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_unmount
 */
static void vmdk_test_fuse_unmount(
             struct fuse *fuse_handle VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( fuse_handle )
}

/* Replacement of fuse_destroy, which calls the destroy operation like libfuse does
 */
static void vmdk_test_fuse_destroy(
             struct fuse *fuse_handle VMDK_TEST_ATTRIBUTE_UNUSED )
{
	VMDK_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	if( vmdk_test_fuse_operations.destroy != NULL )
	{
		vmdk_test_fuse_operations.destroy(
		 NULL );
	}
}

/* Use the replacements instead of the libfuse functions, some of which can be macros or inline functions
 */
#undef fuse_opt_add_arg
#define fuse_opt_add_arg   vmdk_test_fuse_opt_add_arg
#undef fuse_opt_free_args
#define fuse_opt_free_args vmdk_test_fuse_opt_free_args
#undef fuse_new
#define fuse_new           vmdk_test_fuse_new
#undef fuse_mount
#define fuse_mount         vmdk_test_fuse_mount
#undef fuse_daemonize
#define fuse_daemonize     vmdk_test_fuse_daemonize
#undef fuse_loop
#define fuse_loop          vmdk_test_fuse_loop
#undef fuse_unmount
#define fuse_unmount       vmdk_test_fuse_unmount
#undef fuse_destroy
#define fuse_destroy       vmdk_test_fuse_destroy

/* The tool is included, so that its main function can be called by the tests
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define wmain	vmdk_test_tools_vmdkmount_main
#else
#define main	vmdk_test_tools_vmdkmount_main
#endif

#include "../vmdktools/vmdkmount.c"

#undef main
#undef wmain

/* Writes a test fixture file
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_vmdkmount_write_file(
            const char *filename,
            const char *string )
{
	FILE *file_stream  = NULL;
	size_t string_size = 0;
	size_t write_count = 0;

	string_size = narrow_string_length(
	               string );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               string,
	               string_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != string_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Calls the main function of the tool with the arguments
 * The list of arguments is terminated by NULL
 * Returns the exit status of the tool
 */
static int vmdk_test_tools_vmdkmount_run(
            const char * const *arguments )
{
	system_character_t *argument_values[ 8 ];

	int argument_count = 0;

	while( ( argument_count < 7 )
	    && ( arguments[ argument_count ] != NULL ) )
	{
		argument_values[ argument_count ] = (system_character_t *) arguments[ argument_count ];

		argument_count++;
	}
	argument_values[ argument_count ] = NULL;

	vmdk_test_fuse_arguments_string[ 0 ]     = 0;
	vmdk_test_fuse_number_of_daemonize_calls = 0;
	vmdk_test_fuse_number_of_loop_calls      = 0;

	memory_set(
	 &vmdk_test_fuse_operations,
	 0,
	 sizeof( struct fuse_operations ) );

	/* Restart the parsing of the options
	 */
#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	return( vmdk_test_tools_vmdkmount_main(
	         argument_count,
	         argument_values ) );
}

/* Writes the descriptor and extent data files
 * Returns 1 if successful or -1 on error
 */
static int vmdk_test_tools_vmdkmount_write_files(
            void )
{
	char extent_data[ 4097 ];

	const char *descriptor        =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"CID=12345678\n"
		"parentCID=ffffffff\n"
		"createType=\"twoGbMaxExtentFlat\"\n"
		"\n"
		"# Extent description\n"
		"RW 8 FLAT \"vmdk_test_vm-flat.vmdk\" 0\n"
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
		"RW 8 FLAT \"vmdk_test_vm-flat.vmdk\" 0\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n";

	memory_set(
	 extent_data,
	 'x',
	 4096 );

	extent_data[ 4096 ] = 0;

	if( ( vmdk_test_tools_vmdkmount_write_file(
	       "vmdk_test_vm.vmdk",
	       descriptor ) != 1 )
	 || ( vmdk_test_tools_vmdkmount_write_file(
	       "vmdk_test_vm_custom.vmdk",
	       custom_descriptor ) != 1 )
	 || ( vmdk_test_tools_vmdkmount_write_file(
	       "vmdk_test_vm-flat.vmdk",
	       extent_data ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Removes the test fixture files
 */
static void vmdk_test_tools_vmdkmount_remove_files(
             void )
{
	remove(
	 "vmdk_test_vm.vmdk" );
	remove(
	 "vmdk_test_vm_custom.vmdk" );
	remove(
	 "vmdk_test_vm-flat.vmdk" );
}

/* Determines if a line of the file to which stderr is redirected starts with a message
 * Returns 1 if found, 0 if not or -1 on error
 */
static int vmdk_test_tools_vmdkmount_has_message(
            const char *message )
{
	char line[ 512 ];

	FILE *file_stream = NULL;
	int result        = 0;

	fflush(
	 stderr );

	file_stream = file_stream_open(
	               "vmdk_test_tools_vmdkmount.log",
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	while( fgets(
	        line,
	        512,
	        file_stream ) != NULL )
	{
		if( narrow_string_compare(
		     line,
		     message,
		     narrow_string_length(
		      message ) ) == 0 )
		{
			result = 1;
		}
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Tests the main function of vmdkmount
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkmount_run_main(
     void )
{
	const char *help_arguments[]      = { "vmdkmount", "-h", NULL };
	const char *version_arguments[]   = { "vmdkmount", "-V", NULL };
	const char *option_arguments[]    = { "vmdkmount", "-Z", NULL };
	const char *empty_arguments[]     = { "vmdkmount", NULL };
	const char *source_arguments[]    = { "vmdkmount", "vmdk_test_vm.vmdk", NULL };
	const char *custom_arguments[]    = { "vmdkmount", "vmdk_test_vm_custom.vmdk", "mount_point", NULL };
	const char *missing_arguments[]   = { "vmdkmount", "vmdk_test_vm_missing.vmdk", "mount_point", NULL };
	const char *mount_arguments[]     = { "vmdkmount", "vmdk_test_vm.vmdk", "mount_point", NULL };
	const char *verbose_arguments[]   = { "vmdkmount", "-v", "vmdk_test_vm.vmdk", "mount_point", NULL };
	const char *extended_arguments[]  = { "vmdkmount", "-X", "ro", "vmdk_test_vm.vmdk", "mount_point", NULL };
	int expected_number_of_loop_calls = 0;
	int failing_function              = 0;
	int result                        = 0;
	int test_number                   = 0;

	result = vmdk_test_tools_vmdkmount_write_files();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = vmdk_test_tools_vmdkmount_run(
	          help_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vmdk_test_tools_vmdkmount_run(
	          version_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	/* Without the verbose option the tool daemonizes
	 */
	result = vmdk_test_tools_vmdkmount_run(
	          mount_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "vmdk_test_fuse_number_of_daemonize_calls",
	 vmdk_test_fuse_number_of_daemonize_calls,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "vmdk_test_fuse_number_of_loop_calls",
	 vmdk_test_fuse_number_of_loop_calls,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "vmdkmount_mount_handle",
	 vmdkmount_mount_handle );

	result = ( vmdk_test_fuse_operations.open == &mount_fuse_open )
	      && ( vmdk_test_fuse_operations.read == &mount_fuse_read )
	      && ( vmdk_test_fuse_operations.release == &mount_fuse_release )
	      && ( vmdk_test_fuse_operations.opendir == &mount_fuse_opendir )
	      && ( vmdk_test_fuse_operations.readdir == &mount_fuse_readdir )
	      && ( vmdk_test_fuse_operations.releasedir == &mount_fuse_releasedir )
	      && ( vmdk_test_fuse_operations.getattr == &mount_fuse_getattr );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_vmdkmount_run(
	          verbose_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "vmdk_test_fuse_number_of_daemonize_calls",
	 vmdk_test_fuse_number_of_daemonize_calls,
	 0 );

	libvmdk_notify_set_verbose(
	 0 );

	/* The extended options are passed to libfuse
	 */
	result = vmdk_test_tools_vmdkmount_run(
	          extended_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = narrow_string_compare(
	          vmdk_test_fuse_arguments_string,
	          ",-o,ro,",
	          8 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = vmdk_test_tools_vmdkmount_run(
	          option_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkmount_run(
	          empty_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkmount_has_message(
	          "Missing source image(s)." );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_vmdkmount_run(
	          source_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkmount_has_message(
	          "Missing mount point." );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_vmdkmount_run(
	          custom_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkmount_has_message(
	          "Unsupported disk type." );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vmdk_test_tools_vmdkmount_run(
	          missing_arguments );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vmdk_test_tools_vmdkmount_has_message(
	          "Unable to open source images(s)." );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with each of the libfuse functions failing
	 */
	for( failing_function = VMDK_TEST_FUSE_FUNCTION_NEW;
	     failing_function <= VMDK_TEST_FUSE_FUNCTION_LOOP;
	     failing_function++ )
	{
		vmdk_test_fuse_failing_function = failing_function;

		result = vmdk_test_tools_vmdkmount_run(
		          mount_arguments );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		/* The loop is only run when the functions before it were successful
		 */
		expected_number_of_loop_calls = 0;

		if( failing_function == VMDK_TEST_FUSE_FUNCTION_LOOP )
		{
			expected_number_of_loop_calls = 1;
		}
		VMDK_TEST_ASSERT_EQUAL_INT(
		 "vmdk_test_fuse_number_of_loop_calls",
		 vmdk_test_fuse_number_of_loop_calls,
		 expected_number_of_loop_calls );

		VMDK_TEST_ASSERT_IS_NULL(
		 "vmdkmount_mount_handle",
		 vmdkmount_mount_handle );
	}
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		vmdk_test_fuse_failing_function                 = VMDK_TEST_FUSE_FUNCTION_OPT_ADD_ARG;
		vmdk_test_fuse_opt_add_arg_attempts_before_fail = test_number;

		result = vmdk_test_tools_vmdkmount_run(
		          extended_arguments );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "vmdk_test_fuse_number_of_loop_calls",
		 vmdk_test_fuse_number_of_loop_calls,
		 0 );
	}
	vmdk_test_fuse_failing_function = VMDK_TEST_FUSE_FUNCTION_NONE;

#if defined( HAVE_VMDK_TEST_LIBC )

	/* Test with setvbuf of stdout and stderr failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vmdk_test_setvbuf_attempts_before_fail = test_number;

		result = vmdk_test_tools_vmdkmount_run(
		          mount_arguments );

		vmdk_test_setvbuf_attempts_before_fail = -1;

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
#endif /* defined( HAVE_VMDK_TEST_LIBC ) */

	vmdk_test_tools_vmdkmount_remove_files();

	return( 1 );

on_error:
	vmdk_test_fuse_failing_function = VMDK_TEST_FUSE_FUNCTION_NONE;

	vmdk_test_tools_vmdkmount_remove_files();

	return( 0 );
}

/* Tests the main function of vmdkmount with the memory functions failing
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkmount_run_main_memory_failures(
     void )
{
#if defined( HAVE_VMDK_TEST_MEMORY )
	const char *mount_arguments[]    = { "vmdkmount", "vmdk_test_vm.vmdk", "mount_point", NULL };
	int number_of_failures           = 0;
	int result                       = 0;
	int test_number                  = 0;

#if defined( OPTIMIZATION_DISABLED )
	const char *extended_arguments[] = { "vmdkmount", "-X", "ro", "vmdk_test_vm.vmdk", "mount_point", NULL };
#endif

	result = vmdk_test_tools_vmdkmount_write_files();

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 512;
	     test_number++ )
	{
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = vmdk_test_tools_vmdkmount_run(
		          mount_arguments );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			break;
		}
		/* Some allocations, such as those of error messages, are optional
		 */
		if( result == EXIT_FAILURE )
		{
			number_of_failures++;
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );
		}
		VMDK_TEST_ASSERT_IS_NULL(
		 "vmdkmount_mount_handle",
		 vmdkmount_mount_handle );
	}
	VMDK_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 512 );

	/* When malloc cannot be intercepted, such as with valgrind, no failures occur
	 */
	if( test_number > 0 )
	{
		VMDK_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_failures",
		 number_of_failures,
		 0 );
	}
#if defined( OPTIMIZATION_DISABLED )

	/* Test with memset of the fuse operations failing
	 */
	vmdk_test_fuse_memset_should_fail = 1;

	result = vmdk_test_tools_vmdkmount_run(
	          extended_arguments );

	vmdk_test_fuse_memset_should_fail     = 0;
	vmdk_test_memset_attempts_before_fail = -1;

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	vmdk_test_tools_vmdkmount_remove_files();

	return( 1 );

on_error:
	vmdk_test_tools_vmdkmount_remove_files();

	return( 0 );
#else
	return( 1 );
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */
}

/* Tests the signal handler of vmdkmount
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_tools_vmdkmount_signal_handler(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

	/* Without mount handle only the abort value is set, note that the handler closes stdin
	 */
	vmdkmount_abort = 0;

	vmdkmount_signal_handler(
	 0 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "vmdkmount_abort",
	 vmdkmount_abort,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing stdin a second time fails
	 */
	vmdkmount_mount_handle = mount_handle;

	vmdkmount_signal_handler(
	 0 );

	/* Test with the mount handle failing to signal abort
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;

	vmdkmount_signal_handler(
	 0 );

	mount_handle->file_system = file_system;
	vmdkmount_mount_handle    = NULL;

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
	vmdkmount_mount_handle = NULL;

	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE3 ) */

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

#if defined( HAVE_LIBFUSE3 )

	/* The tool writes to stdout and stderr, which the test suite requires to be empty
	 */
	if( freopen(
	     "vmdk_test_tools_vmdkmount.log",
	     "w",
	     stderr ) == NULL )
	{
		return( EXIT_FAILURE );
	}
	if( freopen(
	     "vmdk_test_tools_vmdkmount_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( EXIT_FAILURE );
	}

	VMDK_TEST_RUN(
	 "vmdkmount_main",
	 vmdk_test_tools_vmdkmount_run_main );

	VMDK_TEST_RUN(
	 "vmdkmount_main_memory_failures",
	 vmdk_test_tools_vmdkmount_run_main_memory_failures );

	/* This test closes stdin, hence it is run last
	 */
	VMDK_TEST_RUN(
	 "vmdkmount_signal_handler",
	 vmdk_test_tools_vmdkmount_signal_handler );

#endif /* defined( HAVE_LIBFUSE3 ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE3 )

on_error:
	return( EXIT_FAILURE );

#endif
}

