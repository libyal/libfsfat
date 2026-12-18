/*
 * Library file_entry type test program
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

#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_file_entry.h"
#include "../libfsfat/libfsfat_file_system.h"
#include "../libfsfat/libfsfat_io_handle.h"

/* Tests the libfsfat_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_file_entry_free(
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

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Builds a synthetic 4096-byte FAT-16 file system image for file_entry tests
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_file_entry_build_image(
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
	/* FAT-16 allocation table at 0x0200:
	 * cluster 2 -> 0xffff (SUBDIR)
	 * cluster 3 -> 5 (hello.txt fragmented across clusters 3 and 5)
	 * cluster 4 -> 0xffff (inner.txt)
	 * cluster 5 -> 0xffff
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
	 * Entry 0 (0x0400): "HELLO   TXT" (flags 0x18 -> "hello.txt", cluster 3, size 600)
	 */
	entry = &( image_data[ 0x0400 ] );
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

	/* Entry 1 (0x0420): "SUBDIR     " (directory, cluster 2)
	 */
	entry = &( image_data[ 0x0420 ] );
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

	/* Cluster 2 (0x0600): SUBDIR containing "INNER   TXT" (cluster 4, size 10)
	 */
	entry = &( image_data[ 0x0600 ] );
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

	/* Cluster 3 (0x0800): 512 bytes 'A'
	 */
	if( memory_set(
	     &( image_data[ 0x0800 ] ),
	     'A',
	     512 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 4 (0x0a00): "INNER_DATA"
	 */
	if( memory_copy(
	     &( image_data[ 0x0a00 ] ),
	     "INNER_DATA",
	     10 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 5 (0x0c00): 88 bytes 'B'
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

/* Tests libfsfat_file_entry_initialize error and memory failure paths
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_entry_initialize(
     void )
{
	uint8_t image_data[ 4096 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfsfat_file_entry_t *file_entry   = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int result                          = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 4;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	fsfat_test_file_entry_build_image(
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

	/* Test regular initialize (root directory)
	 */
	result = libfsfat_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          file_system,
	          0,
	          NULL,
	          file_system->root_directory,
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

	/* Test error cases
	 */
	result = libfsfat_file_entry_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          file_system,
	          0,
	          NULL,
	          file_system->root_directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (libfsfat_file_entry_t *) 0x12345678UL;

	result = libfsfat_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          file_system,
	          0,
	          NULL,
	          file_system->root_directory,
	          &error );

	file_entry = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_initialize(
	          &file_entry,
	          NULL,
	          file_io_handle,
	          file_system,
	          0,
	          NULL,
	          file_system->root_directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          file_io_handle,
		          file_system,
		          0,
		          NULL,
		          file_system->root_directory,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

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
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          file_io_handle,
		          file_system,
		          0,
		          NULL,
		          file_system->root_directory,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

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
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Clean up
	 */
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

/* Tests all libfsfat_file_entry public API functions on root dir, subdir, and data file
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_entry_operations(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t read_buffer[ 640 ];
	uint8_t utf8_name[ 64 ];
	uint16_t utf16_name[ 64 ];
	uint16_t utf16_subdir[ 7 ]             = { 'S', 'U', 'B', 'D', 'I', 'R', 0 };
	uint16_t utf16_missing[ 8 ]            = { 'M', 'I', 'S', 'S', 'I', 'N', 'G', 0 };

	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libfsfat_file_entry_t *data_file_entry = NULL;
	libfsfat_file_entry_t *inner_entry     = NULL;
	libfsfat_file_entry_t *root_entry      = NULL;
	libfsfat_file_entry_t *subdir_entry    = NULL;
	libfsfat_file_system_t *file_system    = NULL;
	libfsfat_io_handle_t *io_handle        = NULL;
	size64_t extent_size                   = 0;
	size64_t file_size                     = 0;
	off64_t extent_offset                  = 0;
	off64_t offset                         = 0;
	size_t name_size                       = 0;
	ssize_t read_count                     = 0;
	uint64_t fat_timestamp                 = 0;
	uint64_t identifier                    = 0;
	uint32_t extent_flags                  = 0;
	uint16_t file_attribute_flags          = 0;
	int number_of_extents                  = 0;
	int number_of_sub_entries              = 0;
	int result                             = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	int test_number                        = 0;
#endif

	fsfat_test_file_entry_build_image(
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

	result = libfsfat_file_system_get_root_directory(
	          file_system,
	          file_io_handle,
	          &root_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root directory properties (no directory_entry -> times/names return 0)
	 */
	result = libfsfat_file_entry_get_identifier(
	          root_entry,
	          &identifier,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 0 );

	result = libfsfat_file_entry_get_access_time(
	          root_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_creation_time(
	          root_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_modification_time(
	          root_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_file_attribute_flags(
	          root_entry,
	          &file_attribute_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_utf8_name_size(
	          root_entry,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_utf8_name(
	          root_entry,
	          utf8_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_utf16_name_size(
	          root_entry,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_utf16_name(
	          root_entry,
	          utf16_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading/seeking/get_offset on root directory (missing directory entry -> -1)
	 */
	read_count = libfsfat_file_entry_read_buffer(
	              root_entry,
	              read_buffer,
	              16,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsfat_file_entry_read_buffer_at_offset(
	              root_entry,
	              read_buffer,
	              16,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsfat_file_entry_seek_offset(
	          root_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_offset(
	          root_entry,
	          &offset,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_size(
	          root_entry,
	          &file_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "file_size",
	 file_size,
	 (size64_t) 0 );

	/* Test sub file entries of root directory
	 */
	result = libfsfat_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 2 );

	result = libfsfat_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &data_file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "data_file_entry",
	 data_file_entry );

	result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "SUBDIR",
	          6,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "subdir_entry",
	 subdir_entry );

	/* Test lazy subdirectory loading & UTF-16 lookup
	 */
	result = libfsfat_file_entry_get_number_of_sub_file_entries(
	          subdir_entry,
	          &number_of_sub_entries,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 1 );

	result = libfsfat_file_entry_get_sub_file_entry_by_index(
	          subdir_entry,
	          0,
	          &inner_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &inner_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_subdir,
	          6,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test sub file entry not found (UTF-8 and UTF-16)
	 */
	result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "MISSING",
	          7,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_missing,
	          7,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular data file properties, reading, seeking, and extents
	 */
	result = libfsfat_file_entry_get_identifier(
	          data_file_entry,
	          &identifier,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 0x0400 );

	result = libfsfat_file_entry_get_access_time(
	          data_file_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_get_creation_time(
	          data_file_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_get_modification_time(
	          data_file_entry,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_get_file_attribute_flags(
	          data_file_entry,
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

	result = libfsfat_file_entry_get_utf8_name_size(
	          data_file_entry,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 10 );

	result = libfsfat_file_entry_get_utf8_name(
	          data_file_entry,
	          utf8_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_name,
	  "hello.txt",
	  10 ),
	 0 );

	result = libfsfat_file_entry_get_utf16_name_size(
	          data_file_entry,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 10 );

	result = libfsfat_file_entry_get_utf16_name(
	          data_file_entry,
	          utf16_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_get_number_of_sub_file_entries(
	          data_file_entry,
	          &number_of_sub_entries,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

	result = libfsfat_file_entry_get_size(
	          data_file_entry,
	          &file_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "file_size",
	 file_size,
	 (size64_t) 600 );

	/* Test extents (2 fragmented clusters: cluster 3 at 0x0800 and cluster 5 at 0x0c00)
	 */
	result = libfsfat_file_entry_get_number_of_extents(
	          data_file_entry,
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

	result = libfsfat_file_entry_get_extent_by_index(
	          data_file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "extent_offset",
	 extent_offset,
	 (off64_t) 0x0800 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "extent_size",
	 extent_size,
	 (size64_t) 512 );

	/* Test read_buffer across fragmented extent boundary
	 */
	read_count = libfsfat_file_entry_read_buffer(
	              data_file_entry,
	              read_buffer,
	              600,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 600 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'A' );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 512 ]",
	 read_buffer[ 512 ],
	 (uint8_t) 'B' );

	/* Test seek_offset (SEEK_SET, SEEK_CUR, SEEK_END) and get_offset
	 */
	offset = libfsfat_file_entry_seek_offset(
	          data_file_entry,
	          500,
	          SEEK_SET,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 500 );

	result = libfsfat_file_entry_get_offset(
	          data_file_entry,
	          &offset,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 500 );

	offset = libfsfat_file_entry_seek_offset(
	          data_file_entry,
	          12,
	          SEEK_CUR,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 512 );

	offset = libfsfat_file_entry_seek_offset(
	          data_file_entry,
	          -10,
	          SEEK_END,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 590 );

	/* Test read_buffer_at_offset
	 */
	read_count = libfsfat_file_entry_read_buffer_at_offset(
	              data_file_entry,
	              read_buffer,
	              16,
	              508,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 3 ]",
	 read_buffer[ 3 ],
	 (uint8_t) 'A' );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 4 ]",
	 read_buffer[ 4 ],
	 (uint8_t) 'B' );

	/* Test NULL / error cases across public API
	 */
	result = libfsfat_file_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_identifier(
	          data_file_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_access_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_creation_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_modification_time(
	          NULL,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_file_attribute_flags(
	          NULL,
	          &file_attribute_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_file_attribute_flags(
	          data_file_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_utf8_name_size(
	          NULL,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_utf8_name(
	          NULL,
	          utf8_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_utf16_name_size(
	          NULL,
	          &name_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_utf16_name(
	          NULL,
	          utf16_name,
	          64,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (const uint8_t *) "SUBDIR",
	          6,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_subdir,
	          6,
	          &subdir_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsfat_file_entry_read_buffer(
	              NULL,
	              read_buffer,
	              16,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsfat_file_entry_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              16,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsfat_file_entry_read_buffer_at_offset(
	              data_file_entry,
	              read_buffer,
	              16,
	              -1,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsfat_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsfat_file_entry_seek_offset(
	          data_file_entry,
	          0,
	          -1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_offset(
	          data_file_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_size(
	          NULL,
	          &file_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_size(
	          data_file_entry,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_entry_get_extent_by_index(
	          data_file_entry,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test libfsfat_file_entry_get_identifier with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_identifier(
	          data_file_entry,
	          &identifier,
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
	/* Test libfsfat_file_entry_get_access_time with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_access_time(
	          data_file_entry,
	          &fat_timestamp,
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
	/* Test libfsfat_file_entry_get_creation_time with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_creation_time(
	          data_file_entry,
	          &fat_timestamp,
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
	/* Test libfsfat_file_entry_get_modification_time with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_modification_time(
	          data_file_entry,
	          &fat_timestamp,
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
	/* Test libfsfat_file_entry_get_file_attribute_flags with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_file_attribute_flags(
	          data_file_entry,
	          &file_attribute_flags,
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
	/* Test libfsfat_file_entry_get_utf8_name_size with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf8_name_size(
	          data_file_entry,
	          &name_size,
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
	/* Test libfsfat_file_entry_get_utf8_name with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf8_name(
	          data_file_entry,
	          utf8_name,
	          64,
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
	/* Test libfsfat_file_entry_get_utf16_name_size with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf16_name_size(
	          data_file_entry,
	          &name_size,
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
	/* Test libfsfat_file_entry_get_utf16_name with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf16_name(
	          data_file_entry,
	          utf16_name,
	          64,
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
	/* Test libfsfat_file_entry_get_number_of_sub_file_entries with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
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
	/* Test libfsfat_file_entry_get_sub_file_entry_by_index with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &inner_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( inner_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &inner_entry,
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
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_get_sub_file_entry_by_utf8_name with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "SUBDIR",
	          6,
	          &inner_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( inner_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &inner_entry,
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
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_get_sub_file_entry_by_utf16_name with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_subdir,
	          6,
	          &inner_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( inner_entry != NULL )
		{
			libfsfat_file_entry_free(
			 &inner_entry,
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
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_read_buffer with pthread_rwlock_wrlock failing
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libfsfat_file_entry_read_buffer(
	              data_file_entry,
	              read_buffer,
	              10,
	              &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_read_buffer_at_offset with pthread_rwlock_wrlock failing
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libfsfat_file_entry_read_buffer_at_offset(
	              data_file_entry,
	              read_buffer,
	              10,
	              0,
	              &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_seek_offset with pthread_rwlock_wrlock failing
	 */
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libfsfat_file_entry_seek_offset(
	          data_file_entry,
	          0,
	          SEEK_SET,
	          &error );

	if( fsfat_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsfat_file_entry_get_offset with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_offset(
	          data_file_entry,
	          &offset,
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
	/* Test libfsfat_file_entry_get_size with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_size(
	          data_file_entry,
	          &file_size,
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
	/* Test libfsfat_file_entry_get_number_of_extents with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_number_of_extents(
	          data_file_entry,
	          &number_of_extents,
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
	/* Test libfsfat_file_entry_get_extent_by_index with pthread_rwlock_rdlock failing
	 */
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_extent_by_index(
	          data_file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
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

	/* Test pthread_rwlock_unlock failing in simple read-locked getters
	 */
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_identifier(
	          data_file_entry,
	          &identifier,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_access_time(
	          data_file_entry,
	          &fat_timestamp,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_creation_time(
	          data_file_entry,
	          &fat_timestamp,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_modification_time(
	          data_file_entry,
	          &fat_timestamp,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_file_attribute_flags(
	          data_file_entry,
	          &file_attribute_flags,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf8_name_size(
	          data_file_entry,
	          &name_size,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf8_name(
	          data_file_entry,
	          utf8_name,
	          64,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf16_name_size(
	          data_file_entry,
	          &name_size,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_utf16_name(
	          data_file_entry,
	          utf16_name,
	          64,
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
	fsfat_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libfsfat_file_entry_get_size(
	          data_file_entry,
	          &file_size,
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
	/* Test pthread_rwlock_unlock failing in multi-lock functions
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_number_of_sub_file_entries(
		          root_entry,
		          &number_of_sub_entries,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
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
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_sub_file_entry_by_index(
		          root_entry,
		          0,
		          &inner_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( inner_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &inner_entry,
				 NULL );
			}
			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
		          root_entry,
		          (uint8_t *) "SUBDIR",
		          6,
		          &inner_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( inner_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &inner_entry,
				 NULL );
			}
			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
		          root_entry,
		          utf16_subdir,
		          6,
		          &inner_entry,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			if( inner_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &inner_entry,
				 NULL );
			}
			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "inner_entry",
		 inner_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		offset = libfsfat_file_entry_seek_offset(
		          data_file_entry,
		          0,
		          SEEK_SET,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		read_count = libfsfat_file_entry_read_buffer(
		              data_file_entry,
		              read_buffer,
		              10,
		              &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		read_count = libfsfat_file_entry_read_buffer_at_offset(
		              data_file_entry,
		              read_buffer,
		              10,
		              0,
		              &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_offset(
		          data_file_entry,
		          &offset,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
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
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_number_of_extents(
		          data_file_entry,
		          &number_of_extents,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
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
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

		result = libfsfat_file_entry_get_extent_by_index(
		          data_file_entry,
		          0,
		          &extent_offset,
		          &extent_size,
		          &extent_flags,
		          &error );

		if( fsfat_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_unlock_attempts_before_fail = -1;

			break;
		}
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

	/* Test libfsfat_file_entry_free with pthread_rwlock_destroy failing in libcthreads_read_write_lock_free
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsfat_file_entry_free(
	          &data_file_entry,
	          &error );

	if( fsfat_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "data_file_entry",
		 data_file_entry );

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
		 "data_file_entry",
		 data_file_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#else
	result = libfsfat_file_entry_free(
	          &data_file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	/* Clean up
	 */
	result = libfsfat_file_entry_free(
	          &root_entry,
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
	if( inner_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &inner_entry,
		 NULL );
	}
	if( subdir_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &subdir_entry,
		 NULL );
	}
	if( data_file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &data_file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &root_entry,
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
	 "libfsfat_file_entry_initialize",
	 fsfat_test_file_entry_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	FSFAT_TEST_RUN(
	 "libfsfat_file_entry_free",
	 fsfat_test_file_entry_free );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	FSFAT_TEST_RUN(
	 "libfsfat_file_entry_operations",
	 fsfat_test_file_entry_operations );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
