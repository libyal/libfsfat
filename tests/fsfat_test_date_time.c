/*
 * Date time functions test program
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

#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_date_time.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the libfsfat_date_time_get_timestamp function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_date_time_get_timestamp(
     void )
{
	libcerror_error_t *error  = NULL;
	uint64_t fat_timestamp    = 0;
	int result                = 0;

	/* Test invocation of function with an invalid fat_timestamp
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0000,
	          0x0000,
	          0x0000,
	          0x0000,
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

	/* Test 1980-01-01 00:00:00.000 that represents the epoch
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0000,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 0 );

	/* Test 1980-01-02 00:00:00.000
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0022,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 8640000 );

	/* Test 1980-02-01 00:00:00.000
	 * 1980 is a leap year
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0041,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 267840000 );

	/* Test 1980-03-01 00:00:00.000
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0061,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 518400000 );

	/* Test 2000-02-29 00:00:00.000
	 * 2000 is a leap year
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x285d,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 63624960000 );

	/* Test 2100-03-01 00:00:00.000
	 * 2100 is not a leap year
	 */
	result = libfsfat_date_time_get_timestamp(
	          0xf061,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 379200960000 );

	/* Test 2107-12-31 00:00:00.000 that represents the maximum supported date
	 */
	result = libfsfat_date_time_get_timestamp(
	          0xff9f,
	          0x0000,
	          0x0000,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 403920000000 );

	/* Test 1980-01-01 13:45:30.200
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0021,
	          0x6daf,
	          0x00c8,
	          0x0000,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 4953200 );

	/* Test 1980-01-01 12:00:00.000 with a valid UTC offset of +2 hours
	 * The UTC offset is stored as a signed number of 15 minute intervals
	 * in the low 7 bits with the most significant bit indicating it is valid
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0021,
	          0x6000,
	          0x0000,
	          0x0088,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 3600000 );

	/* Test 1980-01-01 12:00:00.000 with a valid UTC offset of -2 hours
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0021,
	          0x6000,
	          0x0000,
	          0x00f8,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 5040000 );

	/* Test 1980-01-01 12:00:00.000 with an invalid UTC offset
	 */
	result = libfsfat_date_time_get_timestamp(
	          0x0021,
	          0x6000,
	          0x0000,
	          0x0008,
	          &fat_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "fat_timestamp",
	 fat_timestamp,
	 (uint64_t) 4320000 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "libfsfat_date_time_get_timestamp",
	 fsfat_test_date_time_get_timestamp );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
