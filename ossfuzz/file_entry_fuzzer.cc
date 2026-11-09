/*
 * OSS-Fuzz target for libfsfat file_entry type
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
	uint8_t buffer[ 512 ];
	uint8_t utf8_name[ 512 ];
	uint16_t utf16_name[ 512 ];
	uint16_t utf16_string[ 2 ];

	libbfio_handle_t *file_io_handle         = NULL;
	libfsfat_file_entry_t *file_entry        = NULL;
	libfsfat_file_entry_t *root_directory    = NULL;
	libfsfat_volume_t *volume                = NULL;
	uint64_t identifier                     = 0;
	uint64_t fat_timestamp                  = 0;
	uint32_t extent_flags                   = 0;
	uint16_t file_attribute_flags           = 0;
	size64_t file_entry_size                 = 0;
	size_t utf8_name_size                    = 0;
	size_t utf16_name_size                   = 0;
	off64_t extent_offset                   = 0;
	off64_t read_offset                     = 0;
	int number_of_sub_file_entries           = 0;
	int number_of_extents                    = 0;
	int sub_file_entry_index                 = 0;
	int read_iterator                        = 0;
	int result                               = 0;

	utf16_string[ 0 ] = (uint16_t) '.';
	utf16_string[ 1 ] = (uint16_t) '.';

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
	if( libfsfat_volume_get_root_directory(
	     volume,
	     &root_directory,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_volume;
	}
	if( libfsfat_file_entry_get_identifier(
	     root_directory,
	     &identifier,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_access_time(
	     root_directory,
	     &fat_timestamp,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_creation_time(
	     root_directory,
	     &fat_timestamp,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_modification_time(
	     root_directory,
	     &fat_timestamp,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_file_attribute_flags(
	     root_directory,
	     &file_attribute_flags,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_utf8_name_size(
	     root_directory,
	     &utf8_name_size,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( utf8_name_size > 0 )
	{
		if( libfsfat_file_entry_get_utf8_name(
		     root_directory,
		     utf8_name,
		     512,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
	if( libfsfat_file_entry_get_utf16_name_size(
	     root_directory,
	     &utf16_name_size,
	     NULL ) == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( utf16_name_size > 0 )
	{
		if( libfsfat_file_entry_get_utf16_name(
		     root_directory,
		     utf16_name,
		     512,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
	if( libfsfat_file_entry_get_size(
	     root_directory,
	     &file_entry_size,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( libfsfat_file_entry_get_number_of_extents(
	     root_directory,
	     &number_of_extents,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( number_of_extents > 0 )
	{
		if( libfsfat_file_entry_get_extent_by_index(
		     root_directory,
		     0,
		     &extent_offset,
		     &file_entry_size,
		     &extent_flags,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
	if( libfsfat_file_entry_get_number_of_sub_file_entries(
	     root_directory,
	     &number_of_sub_file_entries,
	     NULL ) != 1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	for( sub_file_entry_index = 0;
	     ( sub_file_entry_index < number_of_sub_file_entries )
	 && ( sub_file_entry_index < 8 );
	     sub_file_entry_index++ )
	{
		/* Limit the number of sub file entries to read
		 */
		if( libfsfat_file_entry_get_sub_file_entry_by_index(
		     root_directory,
		     sub_file_entry_index,
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_identifier(
		     file_entry,
		     &identifier,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_access_time(
		     file_entry,
		     &fat_timestamp,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_creation_time(
		     file_entry,
		     &fat_timestamp,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_modification_time(
		     file_entry,
		     &fat_timestamp,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_file_attribute_flags(
		     file_entry,
		     &file_attribute_flags,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_utf8_name_size(
		     file_entry,
		     &utf8_name_size,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( utf8_name_size > 0 )
		{
			if( libfsfat_file_entry_get_utf8_name(
			     file_entry,
			     utf8_name,
			     512,
			     NULL ) == -1 )
			{
				goto on_error_libfsfat_file_entry;
			}
		}
		if( libfsfat_file_entry_get_utf16_name_size(
		     file_entry,
		     &utf16_name_size,
		     NULL ) == -1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( utf16_name_size > 0 )
		{
			if( libfsfat_file_entry_get_utf16_name(
			     file_entry,
			     utf16_name,
			     512,
			     NULL ) == -1 )
			{
				goto on_error_libfsfat_file_entry;
			}
		}
		if( libfsfat_file_entry_get_size(
		     file_entry,
		     &file_entry_size,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( libfsfat_file_entry_get_number_of_extents(
		     file_entry,
		     &number_of_extents,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_file_entry;
		}
		if( number_of_extents > 0 )
		{
			if( libfsfat_file_entry_get_extent_by_index(
			     file_entry,
			     0,
			     &extent_offset,
			     &file_entry_size,
			     &extent_flags,
			     NULL ) != 1 )
			{
				goto on_error_libfsfat_file_entry;
			}
		}
		if( file_entry_size > 0 )
		{
			if( libfsfat_file_entry_read_buffer(
			     file_entry,
			     buffer,
			     512,
			     NULL ) == -1 )
			{
				goto on_error_libfsfat_file_entry;
			}
			for( read_iterator = 0;
			     read_iterator < 128;
			     read_iterator++ )
			{
				if( (off64_t) read_offset >= (off64_t) file_entry_size )
				{
					break;
				}
				if( libfsfat_file_entry_read_buffer_at_offset(
				     file_entry,
				     buffer,
				     497,
				     (off64_t) read_offset,
				     NULL ) == -1 )
				{
					goto on_error_libfsfat_file_entry;
				}
				read_offset += 497;
			}
			if( libfsfat_file_entry_seek_offset(
			     file_entry,
			     0,
			     SEEK_SET,
			     NULL ) == -1 )
			{
				goto on_error_libfsfat_file_entry;
			}
			if( libfsfat_file_entry_get_offset(
			     file_entry,
			     &read_offset,
			     NULL ) == -1 )
			{
				goto on_error_libfsfat_file_entry;
			}
		}
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
	result = libfsfat_file_entry_get_sub_file_entry_by_utf8_name(
	          root_directory,
	          (const uint8_t *) "..",
	          2,
	          &file_entry,
	          NULL );

	if( result == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( result == 1 )
	{
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
	result = libfsfat_file_entry_get_sub_file_entry_by_utf16_name(
	          root_directory,
	          utf16_string,
	          2,
	          &file_entry,
	          NULL );

	if( result == -1 )
	{
		goto on_error_libfsfat_root_directory;
	}
	if( result == 1 )
	{
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
on_error_libfsfat_file_entry:
	if( file_entry != NULL )
	{
		if( libfsfat_file_entry_free(
		     &file_entry,
		     NULL ) != 1 )
		{
			goto on_error_libfsfat_root_directory;
		}
	}
on_error_libfsfat_root_directory:
	if( libfsfat_file_entry_free(
	     &root_directory,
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
