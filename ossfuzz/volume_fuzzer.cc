/*
 * OSS-Fuzz target for libfsfat volume type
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libfsfat.h"

#if !defined( LIBFSFAT_HAVE_BFIO )

/* Determines if a file contains an ext volume signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBFSFAT_EXTERN \
int libfsfat_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libfsfat_error_t **error );

/* Opens a volume using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBFSFAT_EXTERN \
int libfsfat_volume_open_file_io_handle(
     libfsfat_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsfat_error_t **error );

#endif /* !defined( LIBFSFAT_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t utf8_label[ 512 ];
	uint16_t utf16_label[ 512 ];
	uint16_t utf16_path[ 6 ];

	libbfio_handle_t *file_io_handle     = NULL;
	libfsfat_file_entry_t *file_entry    = NULL;
	libfsfat_volume_t *volume            = NULL;
	uint8_t file_system_format           = 0;
	size_t utf8_label_size               = 0;
	size_t utf16_label_size              = 0;
	int result                           = 0;

	/* Relative path with a leading separator (UTF-8: "\\..\\..")
	 */
	utf16_path[ 0 ] = (uint16_t) '\\';
	utf16_path[ 1 ] = (uint16_t) '.';
	utf16_path[ 2 ] = (uint16_t) '.';
	utf16_path[ 3 ] = (uint16_t) '\\';
	utf16_path[ 4 ] = (uint16_t) '.';
	utf16_path[ 5 ] = (uint16_t) '.';

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsfat_check_volume_signature_file_io_handle(
	     file_io_handle,
	     NULL ) == -1 )
	{
		goto on_error_libbfio;
	}
	if( libfsfat_volume_initialize(
	     &volume,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsfat_volume_open_file_io_handle(
	     volume,
	     file_io_handle,
	     LIBFSFAT_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_volume_get_file_system_format(
	     volume,
	     &file_system_format,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_volume_get_utf8_label_size(
	     volume,
	     &utf8_label_size,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( utf8_label_size > 0 )
	{
		if( libfsfat_volume_get_utf8_label(
		     volume,
		     utf8_label,
		     512,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_volume;
		}
	}
	if( libfsfat_volume_get_utf16_label_size(
	     volume,
	     &utf16_label_size,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( utf16_label_size > 0 )
	{
		if( libfsfat_volume_get_utf16_label(
		     volume,
		     utf16_label,
		     512,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_volume;
		}
	}
	if( libfsfat_volume_get_root_directory(
	     volume,
	     &file_entry,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_file_entry_free(
	     &file_entry,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_volume_get_file_entry_by_identifier(
	     volume,
	     0,
	     &file_entry,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_file_entry_free(
	     &file_entry,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	result = libfsfat_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "\\..\\..",
	          6,
	          &file_entry,
	          NULL );

	if( result == -1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( result == 1 )
	{
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_volume;
		}
	}
	result = libfsfat_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          6,
	          &file_entry,
	          NULL );

	if( result == -1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( result == 1 )
	{
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_volume;
		}
	}
	if( libfsfat_volume_signal_abort(
	     volume,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	libfsfat_volume_close(
	 volume,
	 NULL );

on_error_libfsfat_volume:
	libfsfat_volume_free(
	 &volume,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
