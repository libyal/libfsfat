/*
 * Library file_system type test program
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
#include "fsfat_test_rwlock.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_block_descriptor.h"
#include "../libfsfat/libfsfat_block_tree.h"
#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_directory.h"
#include "../libfsfat/libfsfat_directory_entry.h"
#include "../libfsfat/libfsfat_extent.h"
#include "../libfsfat/libfsfat_file_entry.h"
#include "../libfsfat/libfsfat_file_system.h"
#include "../libfsfat/libfsfat_io_handle.h"
#include "../libfsfat/libfsfat_libcdata.h"
#include "../libfsfat/libfsfat_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Builds a synthetic 4096-byte FAT-16 file system image:
 *   0x0000: reserved sector
 *   0x0200: FAT-16 table (cluster 2=0xffff subdir, 3->5 fragmented file, 4=0xffff inner file, 5=0xffff)
 *   0x0400: root directory (volume label, unallocated, VFAT LFN "hello.txt", short "HELLO   TXT", short "SUBDIR")
 *   0x0600: cluster 2 (SUBDIR: ".", "..", "INNER   TXT" -> cluster 4, size 10)
 *   0x0800: cluster 3 (512 bytes 'A' - part 1 of hello.txt)
 *   0x0a00: cluster 4 ("INNER_DATA" - inner.txt)
 *   0x0c00: cluster 5 (88 bytes 'B' - part 2 of hello.txt)
 */
static int fsfat_test_file_system_build_fat16_image(
            uint8_t *image_data,
            size_t image_data_size )
{
	uint8_t *entry = NULL;

	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}
	/* FAT-16 allocation table at 0x0200
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0200 ] ),
	 0xfff8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0202 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0204 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0206 ] ),
	 5 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0208 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x020a ] ),
	 0xffff );

	/* Root directory at 0x0400
	 * Entry 0 (0x0400): Volume label "TESTVOLUME "
	 */
	entry = &( image_data[ 0x0400 ] );
	if( memory_copy(
	     entry,
	     "TESTVOLUME ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x08;

	/* Entry 1 (0x0420): Unallocated entry
	 */
	entry       = &( image_data[ 0x0420 ] );
	entry[ 0 ]  = 0xe5;

	/* Entry 2 (0x0440): VFAT LFN seq 0x41 -> "hello.txt"
	 */
	entry       = &( image_data[ 0x0440 ] );
	entry[ 0 ]  = 0x41;
	entry[ 1 ]  = 'h';
	entry[ 3 ]  = 'e';
	entry[ 5 ]  = 'l';
	entry[ 7 ]  = 'l';
	entry[ 9 ]  = 'o';
	entry[ 11 ] = 0x0f;
	entry[ 12 ] = 0x00;
	entry[ 13 ] = 0x00;
	entry[ 14 ] = '.';
	entry[ 16 ] = 't';
	entry[ 18 ] = 'x';
	entry[ 20 ] = 't';
	entry[ 22 ] = 0x00;
	entry[ 23 ] = 0x00;
	entry[ 24 ] = 0xff;
	entry[ 25 ] = 0xff;
	entry[ 26 ] = 0x00;
	entry[ 27 ] = 0x00;
	entry[ 28 ] = 0xff;
	entry[ 29 ] = 0xff;
	entry[ 30 ] = 0xff;
	entry[ 31 ] = 0xff;

	/* Entry 3 (0x0460): Short name "HELLO   TXT", cluster 3, size 600
	 */
	entry = &( image_data[ 0x0460 ] );
	if( memory_copy(
	     entry,
	     "HELLO   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x20;
	entry[ 12 ] = 0x18;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 16 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 18 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 24 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 28 ] ),
	 600 );

	/* Entry 4 (0x0480): Short name "SUBDIR     ", directory, cluster 2
	 */
	entry = &( image_data[ 0x0480 ] );
	if( memory_copy(
	     entry,
	     "SUBDIR     ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 2 );

	/* Cluster 2 at 0x0600: SUBDIR
	 * Entry 0: "."
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     ".          ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 2 );

	/* Entry 1: ".."
	 */
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;

	/* Entry 2 (0x0640): "INNER   TXT", cluster 4, size 10
	 */
	entry = &( image_data[ 0x0640 ] );
	if( memory_copy(
	     entry,
	     "INNER   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x20;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 28 ] ),
	 10 );

	/* Cluster 3 at 0x0800: 512 bytes of 'A'
	 */
	if( memory_set(
	     &( image_data[ 0x0800 ] ),
	     'A',
	     512 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 4 at 0x0a00: "INNER_DATA"
	 */
	if( memory_copy(
	     &( image_data[ 0x0a00 ] ),
	     "INNER_DATA",
	     10 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 5 at 0x0c00: 88 bytes of 'B'
	 */
	if( memory_set(
	     &( image_data[ 0x0c00 ] ),
	     'B',
	     88 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Builds a synthetic 4096-byte exFAT file system image:
 *   0x0200: exFAT allocation table
 *   0x0400: cluster 2 (root dir: bitmap, upcase, volume label "EXFATVOL", file "exfile.txt" -> cluster 3)
 *   0x0600: cluster 3 ("EXFAT_DATA!!")
 */
static int fsfat_test_file_system_build_exfat_image(
            uint8_t *image_data,
            size_t image_data_size )
{
	uint8_t *entry = NULL;

	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}

	/* exFAT allocation table at 0x0200
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 ] ),
	 0xfffffff8UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0204 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0208 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x020c ] ),
	 0xffffffffUL );

	/* Root directory at cluster 2 (0x0400)
	 * Entry 0 (0x0400): allocation bitmap (0x81)
	 */
	entry      = &( image_data[ 0x0400 ] );
	entry[ 0 ] = 0x81;

	/* Entry 1 (0x0420): upcase table (0x82)
	 */
	entry      = &( image_data[ 0x0420 ] );
	entry[ 0 ] = 0x82;

	/* Entry 2 (0x0440): volume label (0x83): "EXFATVOL"
	 */
	entry       = &( image_data[ 0x0440 ] );
	entry[ 0 ]  = 0x83;
	entry[ 1 ]  = 8;
	entry[ 2 ]  = 'E';
	entry[ 4 ]  = 'X';
	entry[ 6 ]  = 'F';
	entry[ 8 ]  = 'A';
	entry[ 10 ] = 'T';
	entry[ 12 ] = 'V';
	entry[ 14 ] = 'O';
	entry[ 16 ] = 'L';

	/* Entry 3 (0x0460): file entry (0x85)
	 */
	entry      = &( image_data[ 0x0460 ] );
	entry[ 0 ] = 0x85;
	entry[ 1 ] = 0x02;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 4 ] ),
	 0x0020 );

	/* Entry 4 (0x0480): data stream (0xc0), contiguous flag 0x03, cluster 3, size 12, valid 10
	 */
	entry      = &( image_data[ 0x0480 ] );
	entry[ 0 ] = 0xc0;
	entry[ 1 ] = 0x03;
	entry[ 3 ] = 10;
	byte_stream_copy_from_uint64_little_endian(
	 &( entry[ 8 ] ),
	 (uint64_t) 10 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 20 ] ),
	 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entry[ 24 ] ),
	 (uint64_t) 12 );

	/* Entry 5 (0x04a0): file entry name (0xc1): "exfile.txt"
	 */
	entry       = &( image_data[ 0x04a0 ] );
	entry[ 0 ]  = 0xc1;
	entry[ 2 ]  = 'e';
	entry[ 4 ]  = 'x';
	entry[ 6 ]  = 'f';
	entry[ 8 ]  = 'i';
	entry[ 10 ] = 'l';
	entry[ 12 ] = 'e';
	entry[ 14 ] = '.';
	entry[ 16 ] = 't';
	entry[ 18 ] = 'x';
	entry[ 20 ] = 't';

	/* Cluster 3 at 0x0600: "EXFAT_DATA!!"
	 */
	if( memory_copy(
	     &( image_data[ 0x0600 ] ),
	     "EXFAT_DATA!!",
	     12 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libfsfat_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int result                          = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 6;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Initialize test
	 */
	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_file_system_initialize(
	          NULL,
	          io_handle,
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

	file_system = (libfsfat_file_system_t *) 0x12345678UL;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	file_system = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_initialize(
	          &file_system,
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

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsfat_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsfat_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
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

/* Tests the libfsfat_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_free(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
#endif

	/* Test error cases
	 */
	result = libfsfat_file_system_free(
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

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfsfat_file_system_free with pthread_rwlock_destroy failing in libcthreads_read_write_lock_free
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	if( fsfat_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_system",
		 file_system );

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
		 "file_system",
		 file_system );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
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
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif
	return( 0 );
}

/* Tests the libfsfat_file_system_check_if_cluster_block_first_read function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_check_if_cluster_block_first_read(
     void )
{
	libcerror_error_t *error                  = NULL;
	libfsfat_block_tree_t *cluster_block_tree = NULL;
	libfsfat_file_system_t *file_system       = NULL;
	libfsfat_io_handle_t *io_handle           = NULL;
	int result                                = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_initialize(
	          &cluster_block_tree,
	          4096,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular first read
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          cluster_block_tree,
	          2,
	          1024,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test duplicate cluster read (loop detection)
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          cluster_block_tree,
	          2,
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

	/* Test error cases
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          NULL,
	          cluster_block_tree,
	          3,
	          1536,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          NULL,
	          3,
	          1536,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_block_tree_free(
	          &cluster_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( cluster_block_tree != NULL )
	{
		libfsfat_block_tree_free(
		 &cluster_block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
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

/* Tests FAT-16 file system operations end-to-end
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_fat16_operations(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t utf8_label[ 32 ];
	uint16_t utf16_label[ 32 ];
	uint16_t utf16_path_root[ 2 ]               = { '\\', 0 };
	uint16_t utf16_path_inner[ 18 ]             = { '\\', 'S', 'U', 'B', 'D', 'I', 'R', '\\', 'I', 'N', 'N', 'E', 'R', '.', 'T', 'X', 'T', 0 };
	uint16_t utf16_path_missing[ 9 ]            = { '\\', 'M', 'I', 'S', 'S', 'I', 'N', 'G', 0 };
	uint16_t utf16_path_empty_seg[ 4 ]          = { '\\', '\\', 'A', 0 };

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_extent_t *extent                   = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	size_t label_size                           = 0;
	int number_of_extents                       = 0;
	int result                                  = 0;

	fsfat_test_file_system_build_fat16_image(
	 image_data,
	 4096 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_allocation_table
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_allocation_table error cases (already set, NULL, missing io_handle)
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_allocation_table(
	          NULL,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_root_directory (by range, size > 0)
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases for read_root_directory
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_root_directory(
	          NULL,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test volume label getters
	 */
	result = libfsfat_file_system_get_utf8_volume_label_size(
	          file_system,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 11 );

	result = libfsfat_file_system_get_utf8_volume_label(
	          file_system,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_label,
	  "TESTVOLUME",
	  11 ),
	 0 );

	result = libfsfat_file_system_get_utf16_volume_label_size(
	          file_system,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 11 );

	result = libfsfat_file_system_get_utf16_volume_label(
	          file_system,
	          utf16_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Volume label error cases
	 */
	result = libfsfat_file_system_get_utf8_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf8_volume_label(
	          NULL,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf16_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf16_volume_label(
	          NULL,
	          utf16_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory (cache miss then cache hit)
	 */
	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory",
	 directory );

	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_directory(
	          NULL,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory_entry_by_identifier (FAT short name + backward VFAT LFN)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_directory_entry_by_identifier on terminator (returns 0), volume label (-1), unallocated (-1)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x04a0,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0400,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0420,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_root_directory
	 */
	result = libfsfat_file_system_get_root_directory(
	          file_system,
	          file_io_handle,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_root_directory(
	          NULL,
	          file_io_handle,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_identifier (0 = root, 0x0460 = hello.txt)
	 */
	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf8_path (root, nested file, missing, empty segment, error cases)
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\SUBDIR\\INNER.TXT",
	          17,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\MISSING",
	          8,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\\\A",
	          3,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          NULL,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf16_path
	 */
	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_root,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_inner,
	          17,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_missing,
	          8,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_empty_seg,
	          3,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          NULL,
	          file_io_handle,
	          utf16_path_root,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_root,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_data_stream on fragmented chain (cluster 3 -> cluster 5, size 600)
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	result = libcdata_array_get_number_of_entries(
	          data_extents_array,
	          &number_of_extents,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_empty(
	          data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_data_stream on contiguous chain (cluster 4 -> cluster 5, size 600)
	 */
	file_system->allocation_table->cluster_numbers[ 4 ] = 5;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          4,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          data_extents_array,
	          &number_of_extents,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          data_extents_array,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "extent->offset",
	 (int64_t) extent->offset,
	 (int64_t) 0x0a00 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "extent->size",
	 (uint64_t) extent->size,
	 (uint64_t) 1024 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases for get_data_stream
	 */
	result = libfsfat_file_system_get_data_stream(
	          NULL,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_UNKNOWN;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

	/* Clean up
	 */
	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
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

/* Tests exFAT file system operations (cluster root dir, contiguous data stream, entry by identifier)
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_exfat_operations(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t utf8_label[ 32 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	int result                                  = 0;

	fsfat_test_file_system_build_exfat_image(
	 image_data,
	 4096 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0400;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_root_directory by cluster (size == 0)
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0,
	          0,
	          2,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_utf8_volume_label(
	          file_system,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_label,
	  "EXFATVOL",
	  9 ),
	 0 );

	/* Test exFAT read_directory_entry_by_identifier (file entry + stream + name)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_entry_by_utf8_path on exFAT file
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\exfile.txt",
	          11,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_data_stream with exFAT contiguous flag 0x02
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          10,
	          0x03,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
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

/* Tests file_system error, corrupted directory, and edge-case paths
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_error_cases(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t invalid_utf8_path[ 3 ]        = { '\\', 0xff, 0x00 };
	uint16_t invalid_utf16_path[ 3 ]      = { '\\', 0xd800, 0 };

	libbfio_handle_t *file_io_handle      = NULL;
	libcdata_array_t *data_extents_array  = NULL;
	libcerror_error_t *error              = NULL;
	libfdata_stream_t *data_stream        = NULL;
	libfsfat_directory_t *directory       = NULL;
	libfsfat_file_entry_t *file_entry     = NULL;
	libfsfat_file_system_t *file_system   = NULL;
	libfsfat_io_handle_t *io_handle       = NULL;
	uint8_t *entry                        = NULL;
	int result                            = 0;

	/* Initialize test with FAT-16 image
	 */
	result = fsfat_test_file_system_build_fat16_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_allocation_table with out-of-range offset
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x2000,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read valid allocation table and root directory
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_directory error cases: NULL args, already-set directory, unsupported format
	 */
	result = libfsfat_file_system_read_directory(
	          NULL,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	directory = (libfsfat_directory_t *) 0x12345678UL;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	directory = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = 0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test FAT-12 and FAT-32 switch branches in read_directory
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

	/* Test read_directory with duplicate '.' entry
	 */
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     ".          ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory with duplicate '..' entry
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory with duplicate volume label entry
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     "VOL1       ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry[ 11 ] = 0x08;
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "VOL2       ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry[ 11 ] = 0x08;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory_by_range with duplicate '.', '..', volume label, and invalid offset/size
	 */
	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0600,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          -1,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          NULL,
	          file_io_handle,
	          0x0400,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	directory = (libfsfat_directory_t *) 0x12345678UL;

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          &directory,
	          &error );

	directory = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x2000,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory on failing cluster (2 has duplicate volume label)
	 */
	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_identifier with out-of-range offset
	 */
	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x2000,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf8_path / utf16_path with invalid Unicode
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          invalid_utf8_path,
	          2,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          invalid_utf16_path,
	          2,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_data_stream edge cases: NULL args, empty size, invalid format, segment_size > size
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          NULL,
	          3,
	          100,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          0,
	          NULL,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          0,
	          data_extents_array,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test empty file (size 0)
	 */
	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          0,
	          0,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test contiguous exFAT data stream where segment_size > size (size 100 < 512)
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          1,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exFAT read_directory corrupted entries: orphaned data_stream, duplicate data_stream, orphaned name
	 */
	if( memory_set(
	     &( image_data[ 0x0600 ] ),
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	image_data[ 0x0600 ] = 0xc0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	image_data[ 0x0600 ] = 0xc1;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	image_data[ 0x0600 ] = 0x85;
	image_data[ 0x0601 ] = 2;
	image_data[ 0x0620 ] = 0xc0;
	image_data[ 0x0640 ] = 0xc0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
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
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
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
	 "libfsfat_file_system_initialize",
	 fsfat_test_file_system_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_free",
	 fsfat_test_file_system_free );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_check_if_cluster_block_first_read",
	 fsfat_test_file_system_check_if_cluster_block_first_read );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_fat16_operations",
	 fsfat_test_file_system_fat16_operations );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_exfat_operations",
	 fsfat_test_file_system_exfat_operations );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_error_cases",
	 fsfat_test_file_system_error_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
