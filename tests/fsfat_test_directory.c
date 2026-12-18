/*
 * Library directory type test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_directory.h"
#include "../libfsfat/libfsfat_directory_entry.h"
#include "../libfsfat/libfsfat_libcdata.h"

/* Define to make fsfat_test_directory generate verbose output
#define FSFAT_TEST_DIRECTORY_VERBOSE
 */

uint8_t fsfat_test_directory_data1[ 416 ] = {
	0x54, 0x45, 0x53, 0x54, 0x56, 0x4f, 0x4c, 0x55, 0x4d, 0x45, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x67, 0xa1, 0xc9, 0x52, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x41, 0x65, 0x00, 0x6d, 0x00, 0x70, 0x00, 0x74, 0x00, 0x79, 0x00, 0x0f, 0x00, 0xc9, 0x66, 0x00,
	0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x45, 0x4d, 0x50, 0x54, 0x59, 0x46, 0x7e, 0x31, 0x20, 0x20, 0x20, 0x20, 0x00, 0x86, 0x67, 0xa1,
	0xc9, 0x52, 0xc9, 0x52, 0x00, 0x00, 0x68, 0xa1, 0xc9, 0x52, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x54, 0x45, 0x53, 0x54, 0x44, 0x49, 0x52, 0x31, 0x20, 0x20, 0x20, 0x10, 0x08, 0x86, 0x67, 0xa1,
	0xc9, 0x52, 0xc9, 0x52, 0x00, 0x00, 0x68, 0xa1, 0xc9, 0x52, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x44, 0x6f, 0x00, 0x6e, 0x00, 0x67, 0x00, 0x00, 0x00, 0xff, 0xff, 0x0f, 0x00, 0x93, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x03, 0x6d, 0x00, 0x65, 0x00, 0x2c, 0x00, 0x20, 0x00, 0x73, 0x00, 0x0f, 0x00, 0x93, 0x6f, 0x00,
	0x20, 0x00, 0x76, 0x00, 0x65, 0x00, 0x72, 0x00, 0x79, 0x00, 0x00, 0x00, 0x20, 0x00, 0x6c, 0x00,
	0x02, 0x20, 0x00, 0x6c, 0x00, 0x6f, 0x00, 0x6e, 0x00, 0x67, 0x00, 0x0f, 0x00, 0x93, 0x20, 0x00,
	0x66, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x20, 0x00, 0x00, 0x00, 0x6e, 0x00, 0x61, 0x00,
	0x01, 0x4d, 0x00, 0x79, 0x00, 0x20, 0x00, 0x6c, 0x00, 0x6f, 0x00, 0x0f, 0x00, 0x93, 0x6e, 0x00,
	0x67, 0x00, 0x2c, 0x00, 0x20, 0x00, 0x76, 0x00, 0x65, 0x00, 0x00, 0x00, 0x72, 0x00, 0x79, 0x00,
	0x4d, 0x59, 0x4c, 0x4f, 0x4e, 0x47, 0x7e, 0x31, 0x20, 0x20, 0x20, 0x20, 0x00, 0x8e, 0x67, 0xa1,
	0xc9, 0x52, 0xc9, 0x52, 0x00, 0x00, 0x68, 0xa1, 0xc9, 0x52, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x42, 0x20, 0x00, 0x49, 0x00, 0x6e, 0x00, 0x66, 0x00, 0x6f, 0x00, 0x0f, 0x00, 0x72, 0x72, 0x00,
	0x6d, 0x00, 0x61, 0x00, 0x74, 0x00, 0x69, 0x00, 0x6f, 0x00, 0x00, 0x00, 0x6e, 0x00, 0x00, 0x00,
	0x01, 0x53, 0x00, 0x79, 0x00, 0x73, 0x00, 0x74, 0x00, 0x65, 0x00, 0x0f, 0x00, 0x72, 0x6d, 0x00,
	0x20, 0x00, 0x56, 0x00, 0x6f, 0x00, 0x6c, 0x00, 0x75, 0x00, 0x00, 0x00, 0x6d, 0x00, 0x65, 0x00,
	0x53, 0x59, 0x53, 0x54, 0x45, 0x4d, 0x7e, 0x31, 0x20, 0x20, 0x20, 0x16, 0x00, 0xab, 0x67, 0xa1,
	0xc9, 0x52, 0xc9, 0x52, 0x00, 0x00, 0x68, 0xa1, 0xc9, 0x52, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Helper to create a populated directory with volume label and file entry
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_create_populated(
     libfsfat_directory_t **directory,
     libcerror_error_t **error )
{
	libfsfat_directory_entry_t *file_entry  = NULL;
	libfsfat_directory_entry_t *label_entry = NULL;
	int entry_index                         = 0;
	int result                              = 0;

	result = libfsfat_directory_initialize(
	          directory,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Read volume label entry from offset 0
	 */
	result = libfsfat_directory_entry_initialize(
	          &label_entry,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsfat_directory_entry_read_data(
	          label_entry,
	          fsfat_test_directory_data1,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	( *directory )->volume_label_entry = label_entry;

	if( libcdata_array_append_entry(
	     ( *directory )->entries_array,
	     &entry_index,
	     (intptr_t *) label_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	label_entry = NULL;

	/* Read testdir1 entry from offset 96
	 */
	result = libfsfat_directory_entry_initialize(
	          &file_entry,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsfat_directory_entry_read_data(
	          file_entry,
	          &( fsfat_test_directory_data1[ 96 ] ),
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	if( libcdata_array_append_entry(
	     ( *directory )->file_entries_array,
	     &entry_index,
	     (intptr_t *) file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcdata_array_append_entry(
	     ( *directory )->entries_array,
	     &entry_index,
	     (intptr_t *) file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	file_entry = NULL;

	return( 1 );

on_error:
	if( file_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &file_entry,
		 NULL );
	}
	if( label_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &label_entry,
		 NULL );
	}
	if( *directory != NULL )
	{
		libfsfat_directory_free(
		 directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	int result                      = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_directory_initialize(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory",
	 directory );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_initialize(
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

	directory = (libfsfat_directory_t *) 0x12345678UL;

	result = libfsfat_directory_initialize(
	          &directory,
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

	directory = NULL;

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsfat_directory_initialize with malloc failing
		 */
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_directory_initialize(
		          &directory,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( directory != NULL )
			{
				libfsfat_directory_free(
				 &directory,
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
			 "directory",
			 directory );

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
		/* Test libfsfat_directory_initialize with memset failing
		 */
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_directory_initialize(
		          &directory,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( directory != NULL )
			{
				libfsfat_directory_free(
				 &directory,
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
			 "directory",
			 directory );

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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_directory_free(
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

/* Tests the libfsfat_directory_get_number_of_file_entries function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_number_of_file_entries(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	int number_of_file_entries      = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory",
	 directory );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsfat_directory_get_number_of_file_entries(
	          directory,
	          &number_of_file_entries,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 number_of_file_entries,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_number_of_file_entries(
	          NULL,
	          &number_of_file_entries,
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

	result = libfsfat_directory_get_number_of_file_entries(
	          directory,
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

	/* Clean up
	 */
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_file_entry_by_index function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_file_entry_by_index(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsfat_directory_get_file_entry_by_index(
	          directory,
	          0,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_file_entry_by_index(
	          NULL,
	          0,
	          &directory_entry,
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

	result = libfsfat_directory_get_file_entry_by_index(
	          directory,
	          -1,
	          &directory_entry,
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

	result = libfsfat_directory_get_file_entry_by_index(
	          directory,
	          1,
	          &directory_entry,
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

	result = libfsfat_directory_get_file_entry_by_index(
	          directory,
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

	/* Clean up
	 */
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_file_entry_by_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_file_entry_by_utf8_name(
     void )
{
	uint8_t existing_name[ 9 ]                  = { 't', 'e', 's', 't', 'd', 'i', 'r', '1', 0 };
	uint8_t missing_name[ 8 ]                   = { 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };

	libcerror_error_t *error                    = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsfat_directory_get_file_entry_by_utf8_name(
	          directory,
	          existing_name,
	          8,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_get_file_entry_by_utf8_name(
	          directory,
	          missing_name,
	          7,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_file_entry_by_utf8_name(
	          NULL,
	          existing_name,
	          8,
	          &directory_entry,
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

	result = libfsfat_directory_get_file_entry_by_utf8_name(
	          directory,
	          NULL,
	          8,
	          &directory_entry,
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
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_file_entry_by_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_file_entry_by_utf16_name(
     void )
{
	uint16_t existing_name[ 9 ]                 = { 't', 'e', 's', 't', 'd', 'i', 'r', '1', 0 };
	uint16_t missing_name[ 8 ]                  = { 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };

	libcerror_error_t *error                    = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsfat_directory_get_file_entry_by_utf16_name(
	          directory,
	          existing_name,
	          8,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_get_file_entry_by_utf16_name(
	          directory,
	          missing_name,
	          7,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_file_entry_by_utf16_name(
	          NULL,
	          existing_name,
	          8,
	          &directory_entry,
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

	result = libfsfat_directory_get_file_entry_by_utf16_name(
	          directory,
	          NULL,
	          8,
	          &directory_entry,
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
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_utf8_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_utf8_volume_label_size(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	size_t utf8_string_size         = 0;
	int result                      = 0;

	/* Test with empty directory (no volume label)
	 */
	result = libfsfat_directory_initialize(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf8_volume_label_size(
	          directory,
	          &utf8_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with populated directory
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf8_volume_label_size(
	          directory,
	          &utf8_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 11 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_utf8_volume_label_size(
	          NULL,
	          &utf8_string_size,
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

	result = libfsfat_directory_get_utf8_volume_label_size(
	          directory,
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

	/* Clean up
	 */
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_utf8_volume_label function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_utf8_volume_label(
     void )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	int result                      = 0;

	/* Test with empty directory (no volume label)
	 */
	result = libfsfat_directory_initialize(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	utf8_string[ 0 ] = 'X';

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          utf8_string,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 0 ]",
	 utf8_string[ 0 ],
	 (uint8_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with populated directory
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          utf8_string,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "TESTVOLUME",
	  11 ),
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_utf8_volume_label(
	          NULL,
	          utf8_string,
	          32,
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

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          NULL,
	          32,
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

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          utf8_string,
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

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          utf8_string,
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

	result = libfsfat_directory_get_utf8_volume_label(
	          directory,
	          utf8_string,
	          2,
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
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_utf16_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_utf16_volume_label_size(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	size_t utf16_string_size        = 0;
	int result                      = 0;

	/* Test with empty directory (no volume label)
	 */
	result = libfsfat_directory_initialize(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf16_volume_label_size(
	          directory,
	          &utf16_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with populated directory
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf16_volume_label_size(
	          directory,
	          &utf16_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 11 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_utf16_volume_label_size(
	          NULL,
	          &utf16_string_size,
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

	result = libfsfat_directory_get_utf16_volume_label_size(
	          directory,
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

	/* Clean up
	 */
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_get_utf16_volume_label function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_get_utf16_volume_label(
     void )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error        = NULL;
	libfsfat_directory_t *directory = NULL;
	int result                      = 0;

	/* Test with empty directory (no volume label)
	 */
	result = libfsfat_directory_initialize(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	utf16_string[ 0 ] = 'X';

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          utf16_string,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with populated directory
	 */
	result = fsfat_test_directory_create_populated(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          utf16_string,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 'T' );

	FSFAT_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 10 ]",
	 utf16_string[ 10 ],
	 (uint16_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_get_utf16_volume_label(
	          NULL,
	          utf16_string,
	          32,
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

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          NULL,
	          32,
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

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          utf16_string,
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

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          utf16_string,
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

	result = libfsfat_directory_get_utf16_volume_label(
	          directory,
	          utf16_string,
	          2,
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
	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSFAT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSFAT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSFAT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSFAT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( argc )
	FSFAT_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSFAT_TEST_DIRECTORY_VERBOSE )
	libfsfat_notify_set_verbose(
	 1 );
	libfsfat_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	FSFAT_TEST_RUN(
	 "libfsfat_directory_initialize",
	 fsfat_test_directory_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_free",
	 fsfat_test_directory_free );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_number_of_file_entries",
	 fsfat_test_directory_get_number_of_file_entries );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_file_entry_by_index",
	 fsfat_test_directory_get_file_entry_by_index );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_file_entry_by_utf8_name",
	 fsfat_test_directory_get_file_entry_by_utf8_name );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_file_entry_by_utf16_name",
	 fsfat_test_directory_get_file_entry_by_utf16_name );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_utf8_volume_label_size",
	 fsfat_test_directory_get_utf8_volume_label_size );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_utf8_volume_label",
	 fsfat_test_directory_get_utf8_volume_label );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_utf16_volume_label_size",
	 fsfat_test_directory_get_utf16_volume_label_size );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_get_utf16_volume_label",
	 fsfat_test_directory_get_utf16_volume_label );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
