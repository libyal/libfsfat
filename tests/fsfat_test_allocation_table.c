/*
 * Library allocation_table type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_functions.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_allocation_table.h"
#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_io_handle.h"

uint8_t fsfat_test_allocation_table_fat12_data[ 9 ] = {
	0xf8, 0xff, 0xff, 0x03, 0x40, 0x00, 0xff, 0x0f, 0x00 };

uint8_t fsfat_test_allocation_table_fat16_data[ 12 ] = {
	0xf8, 0xff, 0xff, 0xff, 0x03, 0x00, 0x04, 0x00,
	0xff, 0xff, 0x00, 0x00 };

uint8_t fsfat_test_allocation_table_fat32_data[ 24 ] = {
	0xf8, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff, 0x0f,
	0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0x0f, 0x00, 0x00, 0x00, 0x00 };

uint8_t fsfat_test_allocation_table_exfat_data[ 24 ] = {
	0xf8, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the libfsfat_allocation_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_allocation_table_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfsfat_allocation_table_t *allocation_table = NULL;
	int result                                    = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 2;
	int number_of_memset_fail_tests               = 2;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
	          1024,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_free(
	          &allocation_table,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_allocation_table_initialize(
	          NULL,
	          1024,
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

	allocation_table = (libfsfat_allocation_table_t *) 0x12345678UL;

	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
	          1024,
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

	allocation_table = NULL;

	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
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

	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
	          (uint32_t) LIBFSFAT_MAXIMUM_NUMBER_OF_CLUSTERS_IN_FAT + 1,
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

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsfat_allocation_table_initialize with malloc failing
		 */
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_allocation_table_initialize(
		          &allocation_table,
		          1024,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( allocation_table != NULL )
			{
				libfsfat_allocation_table_free(
				 &allocation_table,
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
			 "allocation_table",
			 allocation_table );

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
		/* Test libfsfat_allocation_table_initialize with memset failing
		 */
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_allocation_table_initialize(
		          &allocation_table,
		          1024,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( allocation_table != NULL )
			{
				libfsfat_allocation_table_free(
				 &allocation_table,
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
			 "allocation_table",
			 allocation_table );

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
	if( allocation_table != NULL )
	{
		libfsfat_allocation_table_free(
		 &allocation_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_allocation_table_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_allocation_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_allocation_table_free(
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

/* Tests the libfsfat_allocation_table_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_allocation_table_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle                       = NULL;
	libcerror_error_t *error                               = NULL;
	libfsfat_allocation_table_t *allocation_table          = NULL;
	libfsfat_allocation_table_t *reversed_allocation_table = NULL;
	libfsfat_io_handle_t *io_handle                        = NULL;
	uint32_t cluster_number                                = 0;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
	          6,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_initialize(
	          &reversed_allocation_table,
	          6,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "reversed_allocation_table",
	 reversed_allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test FAT-12 regular case with multi-sector read and carry-over bytes
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12;
	io_handle->bytes_per_sector   = 4;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_allocation_table_fat12_data,
	          9,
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

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          reversed_allocation_table,
	          io_handle,
	          file_io_handle,
	          0,
	          9,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          2,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 3 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          3,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 4 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          4,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 0x0fff );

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

	/* Test FAT-16 regular case
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector   = 8;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_allocation_table_fat16_data,
	          12,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          reversed_allocation_table,
	          io_handle,
	          file_io_handle,
	          0,
	          12,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          2,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 3 );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          reversed_allocation_table,
	          3,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 2 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test FAT-32 regular case
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;
	io_handle->bytes_per_sector   = 16;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_allocation_table_fat32_data,
	          24,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          reversed_allocation_table,
	          io_handle,
	          file_io_handle,
	          0,
	          24,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          4,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 0x0fffffffUL );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test exFAT regular case (without reversed allocation table)
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
	io_handle->bytes_per_sector   = 16;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_allocation_table_exfat_data,
	          24,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          24,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          2,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 3 );

	/* Test error cases
	 */
	result = libfsfat_allocation_table_read_file_io_handle(
	          NULL,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          24,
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

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          NULL,
	          file_io_handle,
	          0,
	          24,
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

	io_handle->bytes_per_sector = 0;

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          24,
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

	io_handle->bytes_per_sector = 16;

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          io_handle,
	          NULL,
	          0,
	          24,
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

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          64,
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

#if defined( HAVE_FSFAT_TEST_MEMORY )

	/* Test libfsfat_allocation_table_read_file_io_handle with malloc failing
	 */
	fsfat_test_malloc_attempts_before_fail = 0;

	result = libfsfat_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          24,
	          &error );

	if( fsfat_test_malloc_attempts_before_fail != -1 )
	{
		fsfat_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Clean up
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

	result = libfsfat_allocation_table_free(
	          &reversed_allocation_table,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "reversed_allocation_table",
	 reversed_allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_allocation_table_free(
	          &allocation_table,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( reversed_allocation_table != NULL )
	{
		libfsfat_allocation_table_free(
		 &reversed_allocation_table,
		 NULL );
	}
	if( allocation_table != NULL )
	{
		libfsfat_allocation_table_free(
		 &allocation_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_allocation_table_get_cluster_number_by_index function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_allocation_table_get_cluster_number_by_index(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfsfat_allocation_table_t *allocation_table = NULL;
	uint32_t cluster_number                       = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libfsfat_allocation_table_initialize(
	          &allocation_table,
	          4,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	allocation_table->cluster_numbers[ 2 ] = 42;

	/* Test regular cases
	 */
	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          2,
	          &cluster_number,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_number",
	 cluster_number,
	 (uint32_t) 42 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          NULL,
	          2,
	          &cluster_number,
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

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          -1,
	          &cluster_number,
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

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          4,
	          &cluster_number,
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

	result = libfsfat_allocation_table_get_cluster_number_by_index(
	          allocation_table,
	          2,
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
	result = libfsfat_allocation_table_free(
	          &allocation_table,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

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
	if( allocation_table != NULL )
	{
		libfsfat_allocation_table_free(
		 &allocation_table,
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
	 "libfsfat_allocation_table_initialize",
	 fsfat_test_allocation_table_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_allocation_table_free",
	 fsfat_test_allocation_table_free );

	FSFAT_TEST_RUN(
	 "libfsfat_allocation_table_read_file_io_handle",
	 fsfat_test_allocation_table_read_file_io_handle );

	FSFAT_TEST_RUN(
	 "libfsfat_allocation_table_get_cluster_number_by_index",
	 fsfat_test_allocation_table_get_cluster_number_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
