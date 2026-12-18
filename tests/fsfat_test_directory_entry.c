/*
 * Library directory_entry type test program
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

#include "fsfat_test_functions.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_libuna.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_directory_entry.h"
#include "../libfsfat/libfsfat_libcdata.h"

/* Short name directory entry: "testdir1" (flags 0x08 lowercase base)
 */
uint8_t fsfat_test_directory_entry_data1[ 32 ] = {
	0x54, 0x45, 0x53, 0x54, 0x44, 0x49, 0x52, 0x31, 0x20, 0x20, 0x20, 0x10, 0x08, 0x82, 0x59, 0xa2,
	0xc9, 0x52, 0xc9, 0x52, 0x00, 0x00, 0x5a, 0xa2, 0xc9, 0x52, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Short name file entry with extension: "test.txt" (flags 0x18 lowercase base + ext, FAT32 cluster 0x00010002, size 16)
 */
uint8_t fsfat_test_directory_entry_short_file[ 32 ] = {
	0x54, 0x45, 0x53, 0x54, 0x20, 0x20, 0x20, 0x20, 0x54, 0x58, 0x54, 0x20, 0x18, 0x00, 0x00, 0x00,
	0x21, 0x00, 0x21, 0x00, 0x01, 0x00, 0x00, 0x00, 0x21, 0x00, 0x02, 0x00, 0x10, 0x00, 0x00, 0x00 };

/* VFAT long file name entry: "emptyfile"
 */
uint8_t fsfat_test_directory_entry_vfat_lfn[ 32 ] = {
	0x41, 0x65, 0x00, 0x6d, 0x00, 0x70, 0x00, 0x74, 0x00, 0x79, 0x00, 0x0f, 0x00, 0xc9, 0x66, 0x00,
	0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff };

/* Unallocated entry (0xe5)
 */
uint8_t fsfat_test_directory_entry_unallocated[ 32 ] = {
	0xe5, 0x45, 0x53, 0x54, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Terminator entry (all zeros)
 */
uint8_t fsfat_test_directory_entry_terminator[ 32 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* exFAT volume label: "EXFATVOL" (8 chars)
 */
uint8_t fsfat_test_directory_entry_exfat_label[ 32 ] = {
	0x83, 0x08, 0x45, 0x00, 0x58, 0x00, 0x46, 0x00, 0x41, 0x00, 0x54, 0x00, 0x56, 0x00, 0x4f, 0x00,
	0x4c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* exFAT file entry (0x85)
 */
uint8_t fsfat_test_directory_entry_exfat_file[ 32 ] = {
	0x85, 0x02, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x21, 0x00, 0x00, 0x00, 0x21, 0x00,
	0x00, 0x00, 0x21, 0x00, 0x05, 0x06, 0x80, 0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* exFAT data stream entry (0xc0)
 */
uint8_t fsfat_test_directory_entry_exfat_stream[ 32 ] = {
	0xc0, 0x03, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* exFAT file entry name (0xc1): "test.bin"
 */
uint8_t fsfat_test_directory_entry_exfat_name[ 32 ] = {
	0xc1, 0x00, 0x74, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74, 0x00, 0x2e, 0x00, 0x62, 0x00, 0x69, 0x00,
	0x6e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the libfsfat_directory_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_directory_entry_initialize(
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

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_entry_initialize(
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

	directory_entry = (libfsfat_directory_entry_t *) 0x12345678UL;

	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	directory_entry = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsfat_directory_entry_initialize with malloc failing
		 */
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsfat_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
		/* Test libfsfat_directory_entry_initialize with memset failing
		 */
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsfat_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_directory_entry_free(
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

/* Tests the libfsfat_directory_entry_clone function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_clone(
     void )
{
	libcerror_error_t *error                                = NULL;
	libfsfat_directory_entry_t *destination_directory_entry = NULL;
	libfsfat_directory_entry_t *source_directory_entry      = NULL;
	int result                                              = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 2;
	int test_number                                         = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests                         = 2;
#endif
#endif

	/* Initialize test
	 */
	result = libfsfat_directory_entry_initialize(
	          &source_directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          source_directory_entry,
	          fsfat_test_directory_entry_data1,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (clone triggers get_name when name == NULL)
	 */
	result = libfsfat_directory_entry_clone(
	          &destination_directory_entry,
	          source_directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "destination_directory_entry",
	 destination_directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_directory_entry_free(
	          &destination_directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test clone of NULL source
	 */
	result = libfsfat_directory_entry_clone(
	          &destination_directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "destination_directory_entry",
	 destination_directory_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_directory_entry_clone(
	          NULL,
	          source_directory_entry,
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

	destination_directory_entry = (libfsfat_directory_entry_t *) 0x12345678UL;

	result = libfsfat_directory_entry_clone(
	          &destination_directory_entry,
	          source_directory_entry,
	          &error );

	destination_directory_entry = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_directory_entry_clone(
		          &destination_directory_entry,
		          source_directory_entry,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( destination_directory_entry != NULL )
			{
				libfsfat_directory_entry_free(
				 &destination_directory_entry,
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
			 "destination_directory_entry",
			 destination_directory_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		fsfat_test_memcpy_attempts_before_fail = test_number;

		result = libfsfat_directory_entry_clone(
		          &destination_directory_entry,
		          source_directory_entry,
		          &error );

		if( fsfat_test_memcpy_attempts_before_fail != -1 )
		{
			fsfat_test_memcpy_attempts_before_fail = -1;

			if( destination_directory_entry != NULL )
			{
				libfsfat_directory_entry_free(
				 &destination_directory_entry,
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
			 "destination_directory_entry",
			 destination_directory_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsfat_directory_entry_free(
	          &source_directory_entry,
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
	if( destination_directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &destination_directory_entry,
		 NULL );
	}
	if( source_directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &source_directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_read_data(
     void )
{
	uint8_t exfat_entry_data[ 32 ];

	libcerror_error_t *error                    = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfsfat_directory_entry_initialize(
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

	/* Test FAT-12 short name entry
	 */
	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_data1,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_SHORT_NAME );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test FAT-32 short name entry with upper cluster bits
	 */
	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_short_file,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->data_start_cluster",
	 directory_entry->data_start_cluster,
	 (uint32_t) 0x00010002UL );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->data_size",
	 directory_entry->data_size,
	 (uint64_t) 16 );

	/* Test VFAT long name entry
	 */
	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_vfat_lfn,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_VFAT_LONG_NAME );

	/* Test unallocated entry
	 */
	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_unallocated,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_UNALLOCATED );

	/* Test terminator entry
	 */
	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_terminator,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_TERMINATOR );

	/* Test exFAT terminator, bitmap, upcase, volume label, file entry, data stream, name, unknown
	 */
	if( memory_set(
	     exfat_entry_data,
	     0,
	     32 ) == NULL )
	{
		goto on_error;
	}

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          exfat_entry_data,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	exfat_entry_data[ 0 ] = 0x81;

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          exfat_entry_data,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_ALLOCATION_BITMAP );

	exfat_entry_data[ 0 ] = 0x82;

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          exfat_entry_data,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_UPCASE_TABLE );

	exfat_entry_data[ 0 ] = 0xff;

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          exfat_entry_data,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_UNKNOWN );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_label,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_VOLUME_LABEL );

	/* Test exFAT volume label with name_size > 11 (error case)
	 */
	exfat_entry_data[ 0 ] = 0x83;
	exfat_entry_data[ 1 ] = 12;

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          exfat_entry_data,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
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

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_file,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_FILE_ENTRY );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_stream,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_DATA_STREAM );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_name,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->entry_type",
	 directory_entry->entry_type,
	 LIBFSFAT_DIRECTORY_ENTRY_TYPE_EXFAT_FILE_ENTRY_NAME );

	/* Test error cases
	 */
	result = libfsfat_directory_entry_read_data(
	          NULL,
	          fsfat_test_directory_entry_data1,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          NULL,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_data1,
	          0,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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
	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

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
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_directory_entry_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfsfat_directory_entry_initialize(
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

	/* Initialize file IO handle
	 */
	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_directory_entry_data1,
	          32,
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

	/* Test regular cases
	 */
	result = libfsfat_directory_entry_read_file_io_handle(
	          directory_entry,
	          file_io_handle,
	          0,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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
	result = libfsfat_directory_entry_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	result = libfsfat_directory_entry_read_file_io_handle(
	          directory_entry,
	          NULL,
	          0,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	result = libfsfat_directory_entry_read_file_io_handle(
	          directory_entry,
	          file_io_handle,
	          -1,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	/* Clean up file IO handle
	 */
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

	/* Test data too small
	 */
	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_directory_entry_data1,
	          8,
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

	result = libfsfat_directory_entry_read_file_io_handle(
	          directory_entry,
	          file_io_handle,
	          0,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12,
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

	/* Clean up
	 */
	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the directory entry getter functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_getters(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	uint64_t data_size                          = 0;
	uint64_t fat_timestamp                      = 0;
	uint64_t identifier                         = 0;
	uint64_t valid_data_size                    = 0;
	uint32_t data_start_cluster                 = 0;
	uint16_t file_attribute_flags               = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_short_file,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry->identifier      = 512;
	directory_entry->valid_data_size = 12;

	/* Test regular getters
	 */
	result = libfsfat_directory_entry_get_identifier(
	          directory_entry,
	          &identifier,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 512 );

	result = libfsfat_directory_entry_get_access_time(
	          directory_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_creation_time(
	          directory_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_modification_time(
	          directory_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_file_attribute_flags(
	          directory_entry,
	          &file_attribute_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT16(
	 "file_attribute_flags",
	 file_attribute_flags,
	 (uint16_t) 0x20 );

	result = libfsfat_directory_entry_get_data_start_cluster(
	          directory_entry,
	          &data_start_cluster,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "data_start_cluster",
	 data_start_cluster,
	 (uint32_t) 0x00010002UL );

	result = libfsfat_directory_entry_get_data_size(
	          directory_entry,
	          &data_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 16 );

	result = libfsfat_directory_entry_get_valid_data_size(
	          directory_entry,
	          &valid_data_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "valid_data_size",
	 valid_data_size,
	 (uint64_t) 12 );

	/* Test error cases
	 */
	result = libfsfat_directory_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_identifier(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_access_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_access_time(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_creation_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_creation_time(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_modification_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_modification_time(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_file_attribute_flags(
	          NULL,
	          &file_attribute_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_file_attribute_flags(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_data_start_cluster(
	          NULL,
	          &data_start_cluster,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_data_start_cluster(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_data_size(
	          NULL,
	          &data_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_data_size(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_valid_data_size(
	          NULL,
	          &valid_data_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_valid_data_size(
	          directory_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the directory entry name and comparison functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_directory_entry_names(
     void )
{
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];
	uint16_t utf16_expected_short[ 9 ]          = { 't', 'e', 's', 't', '.', 't', 'x', 't', 0 };
	uint16_t utf16_expected_exfat[ 9 ]          = { 't', 'e', 's', 't', '.', 'b', 'i', 'n', 0 };

	libcdata_array_t *name_entries_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_directory_entry_t *name_entry      = NULL;
	size_t utf8_string_size                     = 0;
	size_t utf16_string_size                    = 0;
	int entry_index                             = 0;
	int result                                  = 0;

	/* Test short name with extension (lowercase base + extension)
	 */
	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_short_file,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_utf8_name_size(
	          directory_entry,
	          &utf8_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	result = libfsfat_directory_entry_get_utf8_name(
	          directory_entry,
	          utf8_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "test.txt",
	  9 ),
	 0 );

	result = libfsfat_directory_entry_compare_with_utf8_string(
	          directory_entry,
	          (const uint8_t *) "TEST.TXT",
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	result = libfsfat_directory_entry_get_utf16_name_size(
	          directory_entry,
	          &utf16_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	result = libfsfat_directory_entry_get_utf16_name(
	          directory_entry,
	          utf16_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_compare_with_utf16_string(
	          directory_entry,
	          utf16_expected_short,
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	/* Test error cases on name functions
	 */
	result = libfsfat_directory_entry_get_name(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_name(
	          directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf8_name(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf8_name(
	          directory_entry,
	          utf8_string,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_compare_with_utf8_string(
	          NULL,
	          (const uint8_t *) "test.txt",
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_compare_with_utf8_string(
	          directory_entry,
	          NULL,
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf16_name(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_utf16_name(
	          directory_entry,
	          utf16_string,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_compare_with_utf16_string(
	          NULL,
	          utf16_expected_short,
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_compare_with_utf16_string(
	          directory_entry,
	          NULL,
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exFAT volume label (Unicode)
	 */
	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_label,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_utf8_name_size(
	          directory_entry,
	          &utf8_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	result = libfsfat_directory_entry_get_utf8_name(
	          directory_entry,
	          utf8_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "EXFATVOL",
	  9 ),
	 0 );

	result = libfsfat_directory_entry_get_utf16_name_size(
	          directory_entry,
	          &utf16_string_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	result = libfsfat_directory_entry_get_utf16_name(
	          directory_entry,
	          utf16_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exFAT file entry with name_entries_array
	 */
	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          directory_entry,
	          fsfat_test_directory_entry_exfat_file,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &( directory_entry->name_entries_array ),
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_initialize(
	          &name_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          name_entry,
	          fsfat_test_directory_entry_exfat_name,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          directory_entry->name_entries_array,
	          &entry_index,
	          (intptr_t *) name_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_compare_with_utf16_string(
	          directory_entry,
	          utf16_expected_exfat,
	          8,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	/* Error cases for exfat name helper
	 */
	result = libfsfat_directory_entry_get_name_from_exfat_file_name_entries(
	          NULL,
	          directory_entry->name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_name_from_exfat_file_name_entries(
	          directory_entry,
	          directory_entry->name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_free(
	          &name_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test VFAT long file name entries helper
	 */
	result = libfsfat_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &name_entries_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Empty array error case
	 */
	result = libfsfat_directory_entry_get_name_from_vfat_long_file_name_entries(
	          directory_entry,
	          name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_name_from_exfat_file_name_entries(
	          directory_entry,
	          name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_initialize(
	          &name_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_read_data(
	          name_entry,
	          fsfat_test_directory_entry_vfat_lfn,
	          32,
	          LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          name_entries_array,
	          &entry_index,
	          (intptr_t *) name_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	name_entry = NULL;

	result = libfsfat_directory_entry_get_name_from_vfat_long_file_name_entries(
	          directory_entry,
	          name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_get_utf8_name(
	          directory_entry,
	          utf8_string,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "emptyfile",
	  10 ),
	 0 );

	/* Error cases for vfat helper
	 */
	result = libfsfat_directory_entry_get_name_from_vfat_long_file_name_entries(
	          NULL,
	          name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_directory_entry_get_name_from_vfat_long_file_name_entries(
	          directory_entry,
	          name_entries_array,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &name_entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_directory_entry_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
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
	if( name_entries_array != NULL )
	{
		libcdata_array_free(
		 &name_entries_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_directory_entry_free,
		 NULL );
	}
	if( name_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &name_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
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

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_initialize",
	 fsfat_test_directory_entry_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_free",
	 fsfat_test_directory_entry_free );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_clone",
	 fsfat_test_directory_entry_clone );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_read_data",
	 fsfat_test_directory_entry_read_data );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_read_file_io_handle",
	 fsfat_test_directory_entry_read_file_io_handle );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_getters",
	 fsfat_test_directory_entry_getters );

	FSFAT_TEST_RUN(
	 "libfsfat_directory_entry_names",
	 fsfat_test_directory_entry_names );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
