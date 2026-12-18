/*
 * Library block_tree_node type test program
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
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_block_descriptor.h"
#include "../libfsfat/libfsfat_block_tree_node.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the libfsfat_block_tree_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_block_tree_node_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsfat_block_tree_node_t *block_tree_node = NULL;
	int result                                  = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 2;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test block_tree_node initialization
	 */
	result = libfsfat_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_block_tree_node_initialize(
	          NULL,
	          0,
	          1024,
	          256,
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

	block_tree_node = (libfsfat_block_tree_node_t *) 0x12345678UL;

	result = libfsfat_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	block_tree_node = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_block_tree_node_initialize(
	          &block_tree_node,
	          -1,
	          1024,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          0,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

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
		/* Test libfsfat_block_tree_node_initialize with malloc failing
		 */
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = libfsfat_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libfsfat_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
		/* Test libfsfat_block_tree_node_initialize with memset failing
		 */
		fsfat_test_memset_attempts_before_fail = test_number;

		result = libfsfat_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libfsfat_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_block_tree_node_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_block_tree_node_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsfat_block_tree_node_free(
	          NULL,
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

/* Tests the libfsfat_block_tree_node_get_sub_node_at_offset and set_sub_node_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_block_tree_node_sub_node_at_offset(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfsfat_block_tree_node_t *branch_node         = NULL;
	libfsfat_block_tree_node_t *leaf_node           = NULL;
	libfsfat_block_tree_node_t *retrieved_sub_node  = NULL;
	libfsfat_block_tree_node_t *sub_node            = NULL;
	int result                                      = 0;

	/* Initialize branch node (size 1048576, leaf_value_size 256 -> sub_node_size 65536)
	 */
	result = libfsfat_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1048576,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "branch_node",
	 branch_node );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_node_initialize(
	          &sub_node,
	          0,
	          65536,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular set and get
	 */
	result = libfsfat_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          0,
	          sub_node,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	sub_node = NULL;

	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
	          &retrieved_sub_node,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_sub_node",
	 retrieved_sub_node );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for get_sub_node_at_offset
	 */
	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          NULL,
	          0,
	          &retrieved_sub_node,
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

	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          leaf_node,
	          0,
	          &retrieved_sub_node,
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

	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          -1,
	          &retrieved_sub_node,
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

	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          1048576,
	          &retrieved_sub_node,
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

	result = libfsfat_block_tree_node_get_sub_node_at_offset(
	          branch_node,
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

	/* Test error cases for set_sub_node_at_offset
	 */
	result = libfsfat_block_tree_node_set_sub_node_at_offset(
	          NULL,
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

	result = libfsfat_block_tree_node_set_sub_node_at_offset(
	          leaf_node,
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

	result = libfsfat_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          -1,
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

	result = libfsfat_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          1048576,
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
	result = libfsfat_block_tree_node_free(
	          &leaf_node,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_node_free(
	          &branch_node,
	          NULL,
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
	if( sub_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &sub_node,
		 NULL,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &leaf_node,
		 NULL,
		 NULL );
	}
	if( branch_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &branch_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_block_tree_node_get_leaf_value_at_offset and set_leaf_value_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_block_tree_node_leaf_value_at_offset(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfsfat_block_descriptor_t *block_descriptor   = NULL;
	libfsfat_block_descriptor_t *retrieved_value    = NULL;
	libfsfat_block_tree_node_t *branch_node         = NULL;
	libfsfat_block_tree_node_t *leaf_node           = NULL;
	off64_t block_offset                            = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libfsfat_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1048576,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular set and get
	 */
	result = libfsfat_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          256,
	          block_descriptor,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          300,
	          &retrieved_value,
	          &block_offset,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_value",
	 retrieved_value );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 44 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for get_leaf_value_at_offset
	 */
	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          NULL,
	          0,
	          &retrieved_value,
	          &block_offset,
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

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          branch_node,
	          0,
	          &retrieved_value,
	          &block_offset,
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

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          &retrieved_value,
	          &block_offset,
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

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          1024,
	          &retrieved_value,
	          &block_offset,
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

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          0,
	          &retrieved_value,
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

	result = libfsfat_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          0,
	          NULL,
	          &block_offset,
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

	/* Test error cases for set_leaf_value_at_offset
	 */
	result = libfsfat_block_tree_node_set_leaf_value_at_offset(
	          NULL,
	          0,
	          block_descriptor,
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

	result = libfsfat_block_tree_node_set_leaf_value_at_offset(
	          branch_node,
	          0,
	          block_descriptor,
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

	result = libfsfat_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          block_descriptor,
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

	result = libfsfat_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          1024,
	          block_descriptor,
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

	/* Clean up (leaf_node frees block_descriptor via callback)
	 */
	result = libfsfat_block_tree_node_free(
	          &leaf_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
	          &error );

	block_descriptor = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_node_free(
	          &branch_node,
	          NULL,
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
	if( leaf_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &leaf_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
		 NULL );

		block_descriptor = NULL;
	}
	if( block_descriptor != NULL )
	{
		libfsfat_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	if( branch_node != NULL )
	{
		libfsfat_block_tree_node_free(
		 &branch_node,
		 NULL,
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
	 "libfsfat_block_tree_node_initialize",
	 fsfat_test_block_tree_node_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_block_tree_node_free",
	 fsfat_test_block_tree_node_free );

	FSFAT_TEST_RUN(
	 "libfsfat_block_tree_node_sub_node_at_offset",
	 fsfat_test_block_tree_node_sub_node_at_offset );

	FSFAT_TEST_RUN(
	 "libfsfat_block_tree_node_leaf_value_at_offset",
	 fsfat_test_block_tree_node_leaf_value_at_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}

