/*
 * Cluster block data functions test program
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
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_cluster_block_data.h"

uint8_t fsfat_test_cluster_block_data_data1[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

uint8_t fsfat_test_cluster_block_data_data2[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the libfsfat_cluster_block_data_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_cluster_block_data_read_segment_data(
     void )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	off64_t seek_offset              = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test invalid segment data
	 */
	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              NULL,
	              16,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test segment data size that exceeds the maximum
	 */
	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid file IO handle
	 */
	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              16,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize file IO handle
	 */
	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_cluster_block_data_data1,
	          16,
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

	/* Test reading the full amount of segment data
	 */
	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              16,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          fsfat_test_cluster_block_data_data2,
	          fsfat_test_cluster_block_data_data1,
	          16 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading a partial amount of segment data
	 * after resetting the file IO handle offset
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               0,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              8,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          fsfat_test_cluster_block_data_data2,
	          fsfat_test_cluster_block_data_data1,
	          8 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading at the end of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               16,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 16 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              4,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading beyond the end of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               20,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 20 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              4,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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
	return( 0 );
}

/* Tests the libfsfat_cluster_block_data_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_cluster_block_data_seek_segment_offset(
     void )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	off64_t seek_offset              = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test invalid segment offset
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               NULL,
	               0,
	               0,
	               -1,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               NULL,
	               0,
	               0,
	               0,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize file IO handle
	 */
	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fsfat_test_cluster_block_data_data1,
	          16,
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

	/* Test seeking to the start of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               0,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test seeking to the middle of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               8,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 8 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading at the end of the file IO handle
	 * after seeking to the end of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               16,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 16 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              4,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading beyond the end of the file IO handle
	 * after seeking beyond the end of the file IO handle
	 */
	seek_offset = libfsfat_cluster_block_data_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               20,
	               &error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (off64_t) 20 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsfat_cluster_block_data_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              fsfat_test_cluster_block_data_data2,
	              4,
	              0,
	              0,
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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
	 "libfsfat_cluster_block_data_read_segment_data",
	 fsfat_test_cluster_block_data_read_segment_data );

	FSFAT_TEST_RUN(
	 "libfsfat_cluster_block_data_seek_segment_offset",
	 fsfat_test_cluster_block_data_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
