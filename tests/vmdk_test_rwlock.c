/*
 * Read/write lock functions for testing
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VMDK_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VMDK_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VMDK_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vmdk_test_rwlock.h"

#if defined( HAVE_VMDK_TEST_RWLOCK )

#include <pthread.h>

static int (*vmdk_test_real_pthread_rwlock_init)(pthread_rwlock_t *, const pthread_rwlockattr_t *) = NULL;
int vmdk_test_pthread_rwlock_init_attempts_before_fail = -1;

/* Custom pthread_rwlock_init for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_init(
     pthread_rwlock_t *read_write_lock,
     const pthread_rwlockattr_t *attributes )
{
	int result = 0;

	if( vmdk_test_real_pthread_rwlock_init == NULL )
	{
		vmdk_test_real_pthread_rwlock_init = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_init" );

		if( vmdk_test_real_pthread_rwlock_init == NULL )
		{
			return( ENOSYS );
		}
	}
	if( vmdk_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		vmdk_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vmdk_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		vmdk_test_pthread_rwlock_init_attempts_before_fail--;
	}
	result = vmdk_test_real_pthread_rwlock_init(
	         read_write_lock,
	         attributes );

	return( result );
}

static int (*vmdk_test_real_pthread_rwlock_destroy)(pthread_rwlock_t *) = NULL;
int vmdk_test_pthread_rwlock_destroy_attempts_before_fail = -1;

/* Custom pthread_rwlock_destroy for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( vmdk_test_real_pthread_rwlock_destroy == NULL )
	{
		vmdk_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( vmdk_test_real_pthread_rwlock_destroy == NULL )
		{
			return( ENOSYS );
		}
	}
	if( vmdk_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		vmdk_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		/* Perform the operation, so that the resources of the lock are released
		 */
		vmdk_test_real_pthread_rwlock_destroy(
		 read_write_lock );

		return( EBUSY );
	}
	else if( vmdk_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		vmdk_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	result = vmdk_test_real_pthread_rwlock_destroy(
	         read_write_lock );

	return( result );
}

static int (*vmdk_test_real_pthread_rwlock_rdlock)(pthread_rwlock_t *) = NULL;
int vmdk_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( vmdk_test_real_pthread_rwlock_rdlock == NULL )
	{
		vmdk_test_real_pthread_rwlock_rdlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_rdlock" );

		if( vmdk_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( ENOSYS );
		}
	}
	if( vmdk_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		vmdk_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vmdk_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		vmdk_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	result = vmdk_test_real_pthread_rwlock_rdlock(
	         read_write_lock );

	return( result );
}

static int (*vmdk_test_real_pthread_rwlock_wrlock)(pthread_rwlock_t *) = NULL;
int vmdk_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( vmdk_test_real_pthread_rwlock_wrlock == NULL )
	{
		vmdk_test_real_pthread_rwlock_wrlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_wrlock" );

		if( vmdk_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( ENOSYS );
		}
	}
	if( vmdk_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		vmdk_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vmdk_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		vmdk_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	result = vmdk_test_real_pthread_rwlock_wrlock(
	         read_write_lock );

	return( result );
}

static int (*vmdk_test_real_pthread_rwlock_unlock)(pthread_rwlock_t *) = NULL;
int vmdk_test_pthread_rwlock_unlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_unlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( vmdk_test_real_pthread_rwlock_unlock == NULL )
	{
		vmdk_test_real_pthread_rwlock_unlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_unlock" );

		if( vmdk_test_real_pthread_rwlock_unlock == NULL )
		{
			return( ENOSYS );
		}
	}
	if( vmdk_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		vmdk_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		/* Perform the operation, so that the lock does not remain grabbed
		 */
		vmdk_test_real_pthread_rwlock_unlock(
		 read_write_lock );

		return( EBUSY );
	}
	else if( vmdk_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		vmdk_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	result = vmdk_test_real_pthread_rwlock_unlock(
	         read_write_lock );

	return( result );
}

#endif /* defined( HAVE_VMDK_TEST_RWLOCK ) */

