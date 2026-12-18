/*
 * Library volume type test program
 *
 * Copyright (C) 2021-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_functions.h"
#include "fsfat_test_getopt.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_rwlock.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_volume.h"

#if !defined( LIBFSFAT_HAVE_BFIO )

LIBFSFAT_EXTERN \
int libfsfat_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSFAT_EXTERN \
int libfsfat_volume_open_file_io_handle(
     libfsfat_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsfat_error_t **error );

#endif /* !defined( LIBFSFAT_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsfat_test_volume generate verbose output
#define FSFAT_TEST_VOLUME_VERBOSE
 */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_volume_open_source(
     libfsfat_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsfat_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfsfat_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libfsfat_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfsfat_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_volume_close_source(
     libfsfat_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fsfat_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfsfat_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfsfat_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsfat_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsfat_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_initialize(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = (libfsfat_volume_t *) 0x12345678UL;

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = NULL;

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsfat_volume_initialize with malloc failing
		 */
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_volume_initialize(
		          &volume,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsfat_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfsfat_volume_initialize with memset failing
		 */
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_volume_initialize(
		          &volume,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsfat_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_free(
     void )
{
	libcerror_error_t *error  = NULL;
	int result                = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	libfsfat_volume_t *volume = NULL;
#endif

	/* Test error cases
	 */
	result = libfsfat_volume_free(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Initialize test
	 */
	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfsfat_volume_free with pthread_rwlock_destroy failing in libcthreads_read_write_lock_free
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsfat_volume_free(
	          &volume,
	          &error );

	if( fsfat_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
#endif
	return( 0 );
}

/* Tests the libfsfat_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsfat_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsfat_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsfat_volume_open(
	          volume,
	          narrow_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_open(
	          NULL,
	          narrow_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          narrow_source,
	          -1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsfat_volume_open(
	          volume,
	          narrow_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsfat_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsfat_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsfat_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsfat_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsfat_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsfat_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsfat_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_volume_close(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsfat_volume_open and libfsfat_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libfsfat_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsfat_volume_open_wide(
	          volume,
	          source,
	          LIBFSFAT_OPEN_READ,
	          &error );
#else
	result = libfsfat_volume_open(
	          volume,
	          source,
	          LIBFSFAT_OPEN_READ,
	          &error );
#endif

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_close(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsfat_volume_open_wide(
	          volume,
	          source,
	          LIBFSFAT_OPEN_READ,
	          &error );
#else
	result = libfsfat_volume_open(
	          volume,
	          source,
	          LIBFSFAT_OPEN_READ,
	          &error );
#endif

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_close(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_signal_abort(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_signal_abort(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_signal_abort(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsfat_volume_get_utf8_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_utf8_label_size(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf8_label_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_get_utf8_label_size(
	          volume,
	          &utf8_label_size,
	          &error );

	FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_utf8_label_size(
	          NULL,
	          &utf8_label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf8_label_size(
	          volume,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_utf8_label_size with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf8_label_size(
	          volume,
	          &utf8_label_size,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_utf8_label_size with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf8_label_size(
	          volume,
	          &utf8_label_size,
	          &error );

	if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_utf8_label function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_utf8_label(
     libfsfat_volume_t *volume )
{
	uint8_t utf8_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_utf8_label(
	          NULL,
	          utf8_label,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf8_label(
	          volume,
	          NULL,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_utf8_label with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          512,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_utf8_label with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          512,
	          &error );

	if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_utf16_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_utf16_label_size(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf16_label_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_get_utf16_label_size(
	          volume,
	          &utf16_label_size,
	          &error );

	FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_utf16_label_size(
	          NULL,
	          &utf16_label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf16_label_size(
	          volume,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_utf16_label_size with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf16_label_size(
	          volume,
	          &utf16_label_size,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_utf16_label_size with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf16_label_size(
	          volume,
	          &utf16_label_size,
	          &error );

	if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_utf16_label function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_utf16_label(
     libfsfat_volume_t *volume )
{
	uint16_t utf16_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_utf16_label(
	          NULL,
	          utf16_label,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf16_label(
	          volume,
	          NULL,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_utf16_label with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          512,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_utf16_label with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          512,
	          &error );

	if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_file_system_format function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_file_system_format(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error   = NULL;
	uint8_t file_system_format = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libfsfat_volume_get_file_system_format(
	          volume,
	          &file_system_format,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_file_system_format(
	          NULL,
	          &file_system_format,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_system_format(
	          volume,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_file_system_format with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_file_system_format(
	          volume,
	          &file_system_format,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_file_system_format with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_file_system_format(
	          volume,
	          &file_system_format,
	          &error );

	if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_root_directory(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error              = NULL;
	libfsfat_file_entry_t *root_directory = NULL;
	int result                            = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	int test_number                       = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "root_directory",
	 root_directory );

	result = libfsfat_file_entry_free(
	          &root_directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_root_directory(
	          NULL,
	          &root_directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_root_directory(
	          volume,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_root_directory with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		if( root_directory != NULL )
		{
			libfsfat_file_entry_free(
			 &root_directory,
			 NULL );
		}
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "root_directory",
		 root_directory );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_root_directory with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_get_root_directory(
		          volume,
		          &root_directory,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( root_directory != NULL )
			{
				libfsfat_file_entry_free(
				 &root_directory,
				 NULL );
			}
			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "root_directory",
			 root_directory );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_file_entry_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_file_entry_by_identifier(
     libfsfat_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfsfat_file_entry_t *file_entry = NULL;
	int result                        = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	int test_number                   = 0;
#endif

	/* Test regular cases (root directory identifier 0)
	 */
	result = libfsfat_volume_get_file_entry_by_identifier(
	          volume,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases: *file_entry already set
	 */
	result = libfsfat_volume_get_file_entry_by_identifier(
	          volume,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_file_entry_by_identifier(
	          NULL,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_entry_by_identifier(
	          volume,
	          0,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_identifier with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_file_entry_by_identifier(
	          volume,
	          0,
	          &file_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_identifier with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_get_file_entry_by_identifier(
		          volume,
		          0,
		          &file_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &file_entry,
				 NULL );
			}
			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_file_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_file_entry_by_utf8_path(
     libfsfat_volume_t *volume )
{
	uint8_t nonexistent_path[ 29 ] = {
		'\\', 'n', 'o', 'n', 'e', 'x', 'i', 's', 't', 'e', 'n', 't', '_', 'f', 's', 'f',
		'a', 't', '_', 't', 'e', 's', 't', '_', 'e', 'n', 't', 'r', 'y' };
	uint8_t root_path[ 1 ] = { '\\' };

	libcerror_error_t *error          = NULL;
	libfsfat_file_entry_t *file_entry = NULL;
	int result                        = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: *file_entry already set
	 */
	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          nonexistent_path,
	          29,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_utf8_path with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_utf8_path with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_get_file_entry_by_utf8_path(
		          volume,
		          root_path,
		          1,
		          &file_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &file_entry,
				 NULL );
			}
			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_volume_get_file_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_get_file_entry_by_utf16_path(
     libfsfat_volume_t *volume )
{
	uint16_t nonexistent_path[ 5 ] = { '\\', 'n', 'o', 'p', 'e' };
	uint16_t root_path[ 1 ]        = { '\\' };

	libcerror_error_t *error          = NULL;
	libfsfat_file_entry_t *file_entry = NULL;
	int result                        = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: *file_entry already set
	 */
	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          nonexistent_path,
	          5,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_utf16_path with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_get_file_entry_by_utf16_path with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_get_file_entry_by_utf16_path(
		          volume,
		          root_path,
		          1,
		          &file_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &file_entry,
				 NULL );
			}
			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Builds a minimal synthetic FAT-12 volume image in memory
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_volume_build_fat12_image(
     uint8_t *image_data,
     size_t image_size )
{
	if( memory_set(
	     image_data,
	     0,
	     image_size ) == NULL )
	{
		return( -1 );
	}
	/* Sector 0 (offset 0): FAT-12 boot record
	 * 512 bytes/sector, 1 sector/cluster, 1 reserved sector, 1 FAT (1 sector),
	 * 16 root directory entries (1 sector at offset 1024), 8 total sectors.
	 * Data cluster 2 starts at offset 1536.
	 */
	image_data[ 0 ]   = 0xeb;
	image_data[ 1 ]   = 0x3c;
	image_data[ 2 ]   = 0x90;
	if( memory_copy(
	     &( image_data[ 3 ] ),
	     "MSDOS5.0",
	     8 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 11 ] ),
	 512 );
	image_data[ 13 ]  = 1;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 14 ] ),
	 1 );
	image_data[ 16 ]  = 1;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 17 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 19 ] ),
	 8 );
	image_data[ 21 ]  = 0xf8;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 22 ] ),
	 1 );
	image_data[ 38 ]  = 0x29;
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 39 ] ),
	 0x12345678UL );
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	/* Sector 1 (offset 512): FAT-12 allocation table
	 * Clusters 0, 1 reserved; cluster 2 = 0xfff (EOF)
	 */
	image_data[ 512 ] = 0xf8;
	image_data[ 513 ] = 0xff;
	image_data[ 514 ] = 0xff;
	image_data[ 515 ] = 0xff;
	image_data[ 516 ] = 0x0f;

	/* Sector 2 (offset 1024): Root directory
	 * Entry 0 (offset 1024): Volume label "TESTVOL"
	 */
	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "TESTVOL    ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	/* Entry 1 (offset 1056): File "HELLO.TXT", cluster 2, size 5
	 */
	if( memory_copy(
	     &( image_data[ 1056 ] ),
	     "HELLO   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1056 + 11 ] = 0x20;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 26 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1056 + 28 ] ),
	 5 );

	/* Sector 3 (offset 1536): Cluster 2 file data
	 */
	if( memory_copy(
	     &( image_data[ 1536 ] ),
	     "Hello",
	     5 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests opening synthetic in-memory FAT-12 and exFAT volumes and error paths
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_volume_open_memory(
     void )
{
	uint8_t exfat_data[ 4096 ];
	uint8_t fat12_data[ 4096 ];
	uint8_t file_utf8_path[ 10 ]  = { '\\', 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T' };
	uint16_t file_utf16_path[ 10 ] = { '\\', 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T' };

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsfat_file_entry_t *file_entry = NULL;
	libfsfat_volume_t *volume         = NULL;
	uint8_t file_system_format        = 0;
	int result                        = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	int test_number                   = 0;
#endif

	fsfat_test_volume_build_fat12_image(
	 fat12_data,
	 4096 );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfsfat_volume_open error cases
	 */
	result = libfsfat_volume_open(
	          NULL,
	          "nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          "nonexistent_fsfat_test_volume.raw",
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          "nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_ACCESS_FLAG_WRITE,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open(
	          volume,
	          "nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	/* Test libfsfat_volume_open_wide error cases
	 */
	result = libfsfat_volume_open_wide(
	          NULL,
	          L"nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          L"nonexistent_fsfat_test_volume.raw",
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          L"nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_ACCESS_FLAG_WRITE,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_wide(
	          volume,
	          L"nonexistent_fsfat_test_volume.raw",
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test libfsfat_volume_open_file_io_handle with unopened handle (FAT-12)
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          fat12_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_ACCESS_FLAG_WRITE,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening again when already open
	 */
	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_get_file_system_format(
	          volume,
	          &file_system_format,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "file_system_format",
	 file_system_format,
	 LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test file lookup by identifier, UTF-8 path, and UTF-16 path
	 */
	result = libfsfat_volume_get_file_entry_by_identifier(
	          volume,
	          1056,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          file_utf8_path,
	          10,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          file_utf16_path,
	          10,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Close FAT-12 volume (auto-closes file_io_handle)
	 */
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_volume_close with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsfat_volume_close(
	          volume,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_close with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_close(
		          volume,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			/* Re-open for next unlock fail iteration
			 */
			result = libfsfat_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBFSFAT_OPEN_READ,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
#else
	result = libfsfat_volume_close(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

	/* Test libfsfat_volume_open_file_io_handle with pthread_rwlock_wrlock failing
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = test_number;

		result = libfsfat_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSFAT_OPEN_READ,
		          &error );

		if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfsfat_volume_close(
			          volume,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libfsfat_volume_open_file_io_handle with pthread_rwlock_unlock failing
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSFAT_OPEN_READ,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfsfat_volume_close(
			          volume,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			break;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */
#else
	result = libfsfat_volume_close(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test synthetic exFAT volume (root_directory_size == 0 path)
	 */
	if( memory_set(
	     exfat_data,
	     0,
	     4096 ) == NULL )
	{
		goto on_error;
	}
	exfat_data[ 0 ]   = 0xeb;
	exfat_data[ 1 ]   = 0x76;
	exfat_data[ 2 ]   = 0x90;
	if( memory_copy(
	     &( exfat_data[ 3 ] ),
	     "EXFAT   ",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( exfat_data[ 72 ] ),
	 (uint64_t) 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 80 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 84 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 88 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 92 ] ),
	 6 );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 96 ] ),
	 2 );
	exfat_data[ 108 ] = 9;
	exfat_data[ 109 ] = 0;
	exfat_data[ 110 ] = 1;
	exfat_data[ 510 ] = 0x55;
	exfat_data[ 511 ] = 0xaa;

	/* Sector 1 (offset 512): exFAT allocation table (cluster 2 = EOF 0xffffffff)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 512 ] ),
	 0xfffffff8UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 516 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( exfat_data[ 520 ] ),
	 0xffffffffUL );

	/* Sector 2 (offset 1024): exFAT root directory (volume label "EXVOL")
	 */
	exfat_data[ 1024 ]     = 0x83;
	exfat_data[ 1024 + 1 ] = 5;
	byte_stream_copy_from_uint16_little_endian(
	 &( exfat_data[ 1024 + 2 ] ),
	 'E' );
	byte_stream_copy_from_uint16_little_endian(
	 &( exfat_data[ 1024 + 4 ] ),
	 'X' );
	byte_stream_copy_from_uint16_little_endian(
	 &( exfat_data[ 1024 + 6 ] ),
	 'V' );
	byte_stream_copy_from_uint16_little_endian(
	 &( exfat_data[ 1024 + 8 ] ),
	 'O' );
	byte_stream_copy_from_uint16_little_endian(
	 &( exfat_data[ 1024 + 10 ] ),
	 'L' );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          exfat_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_get_file_system_format(
	          volume,
	          &file_system_format,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "file_system_format",
	 file_system_format,
	 LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Free while still open to exercise auto-close in libfsfat_volume_free
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open with invalid boot record
	 */
	exfat_data[ 510 ] = 0x00;

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          exfat_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	uint8_t memory_volume_data[ 4096 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsfat_volume_t *volume         = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int result                        = 0;

	while( ( option = fsfat_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsfat_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSFAT_TEST_VOLUME_VERBOSE )
	libfsfat_notify_set_verbose(
	 1 );
	libfsfat_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSFAT_TEST_RUN(
	 "libfsfat_volume_initialize",
	 fsfat_test_volume_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_volume_free",
	 fsfat_test_volume_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsfat_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSFAT_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		FSFAT_TEST_RUN(
		 "libfsfat_volume_close",
		 fsfat_test_volume_close );

		FSFAT_TEST_RUN(
		 "libfsfat_volume_open_memory",
		 fsfat_test_volume_open_memory );

		fsfat_test_volume_build_fat12_image(
		 memory_volume_data,
		 4096 );

		result = fsfat_test_open_file_io_handle(
		          &file_io_handle,
		          memory_volume_data,
		          4096,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( source != NULL )
	 && ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_open",
		 fsfat_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_open_wide",
		 fsfat_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_open_file_io_handle",
		 fsfat_test_volume_open_file_io_handle,
		 source );

		FSFAT_TEST_RUN(
		 "libfsfat_volume_close",
		 fsfat_test_volume_close );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_open_close",
		 fsfat_test_volume_open_close,
		 source );
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fsfat_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_signal_abort",
		 fsfat_test_volume_signal_abort,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_file_system_format",
		 fsfat_test_volume_get_file_system_format,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_utf8_label_size",
		 fsfat_test_volume_get_utf8_label_size,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_utf8_label",
		 fsfat_test_volume_get_utf8_label,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_utf16_label_size",
		 fsfat_test_volume_get_utf16_label_size,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_utf16_label",
		 fsfat_test_volume_get_utf16_label,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_root_directory",
		 fsfat_test_volume_get_root_directory,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_file_entry_by_identifier",
		 fsfat_test_volume_get_file_entry_by_identifier,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_file_entry_by_utf8_path",
		 fsfat_test_volume_get_file_entry_by_utf8_path,
		 volume );

		FSFAT_TEST_RUN_WITH_ARGS(
		 "libfsfat_volume_get_file_entry_by_utf16_path",
		 fsfat_test_volume_get_file_entry_by_utf16_path,
		 volume );

		/* Clean up
		 */
		result = fsfat_test_volume_close_source(
		          &volume,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		if( source == NULL )
		{
			result = fsfat_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

