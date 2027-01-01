/*
 * Tools verification_handle type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_function_hooks.h"
#include "odraw_test_getopt.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/log_handle.h"
#include "../odrawtools/storage_media_buffer.h"
#include "../odrawtools/verification_handle.h"

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )
#include "../libodraw/libodraw_handle.h"
#endif

/* Tests the verification_handle_initialize and verification_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	verification_handle_t *verification_handle = NULL;
	int result                                 = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 10;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases with calculate_md5 == 1 and calculate_md5 == 0
	 */
	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "verification_handle",
	 verification_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_initialize(
	          &verification_handle,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = verification_handle_initialize(
	          NULL,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	verification_handle = (verification_handle_t *) 0x12345678UL;

	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	verification_handle = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_free(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		odraw_test_memset_attempts_before_fail = test_number;

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests verification_handle options, hashes, and verification workflow
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_workflow(
     const system_character_t *source )
{
	uint8_t sample_data[ 64 ];

	FILE *output_stream                        = NULL;
	libcerror_error_t *error                   = NULL;
	log_handle_t *log_handle                   = NULL;
	storage_media_buffer_t *buffer             = NULL;
	verification_handle_t *verification_handle = NULL;
	void *memset_result                        = NULL;
	ssize_t process_count                      = 0;
	int result                                 = 0;

	memset_result = memory_set(
	                 sample_data,
	                 0x42,
	                 64 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test NULL handle error paths
	 */
	result = verification_handle_signal_abort(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "missing.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_prepare_read_buffer(
	                 NULL,
	                 NULL,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_read_buffer(
	                 NULL,
	                 NULL,
	                 64,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_initialize_integrity_hash(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_update_integrity_hash(
	          NULL,
	          sample_data,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_verify_input(
	          NULL,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_set_process_buffer_size(
	          NULL,
	          _SYSTEM_STRING( "65536" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_set_additional_digest_types(
	          NULL,
	          _SYSTEM_STRING( "sha1" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_hash_values_fprint(
	          NULL,
	          stdout,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Initialize handle and test setters, digest hashes, and fprint
	 */
	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "odraw_test_tools_verification_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	verification_handle->notify_stream = output_stream;

	result = verification_handle_set_process_buffer_size(
	          verification_handle,
	          _SYSTEM_STRING( "65536" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_set_process_buffer_size(
	          verification_handle,
	          _SYSTEM_STRING( "invalid_size" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise every digest type alias
	 */
	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "sha1,SHA1,sha-1,sha_1,SHA-1,SHA_1,sha256,SHA256,sha-256,sha_256,SHA-256,SHA_256,unknown" ),
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Exercise prepare_read_buffer and read_buffer NULL buffer errors
	 */
	process_count = verification_handle_prepare_read_buffer(
	                 verification_handle,
	                 NULL,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_read_buffer(
	                 verification_handle,
	                 NULL,
	                 64,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = storage_media_buffer_initialize(
	          &buffer,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	buffer->raw_buffer_data_size = 64;

	process_count = verification_handle_prepare_read_buffer(
	                 verification_handle,
	                 buffer,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) 64 );

	result = storage_media_buffer_free(
	          &buffer,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise MD5 + SHA1 + SHA256 integrity hash lifecycle directly
	 */
	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          NULL,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_hash_values_fprint(
	          verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_hash_values_fprint(
	          verification_handle,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test update/finalize error cases when contexts are not initialized
	 */
	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          16,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ODRAW_TEST_MEMORY )
	/* Test malloc failures in initialize_integrity_hash (MD5, SHA1, SHA256)
	 */
	odraw_test_malloc_attempts_before_fail = 0;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	odraw_test_malloc_attempts_before_fail = 1;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	odraw_test_malloc_attempts_before_fail = 2;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* Test malloc failures in set_additional_digest_types
	 */
	odraw_test_malloc_attempts_before_fail = 0;

	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "sha1,sha256" ),
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	/* Test open_input with missing file and close when not open
	 */
	result = verification_handle_open_input(
	          verification_handle,
	          _SYSTEM_STRING( "nonexistent_odraw_verify_test.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test full verify_input with real specimen, log_handle, status printing, and abort
	 */
	if( source != NULL )
	{
		result = log_handle_initialize(
		          &log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = log_handle_open(
		          log_handle,
		          _SYSTEM_STRING( "odraw_test_tools_verification_hash.log" ),
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_open_input(
		          verification_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_verify_input(
		          verification_handle,
		          1,
		          log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_close(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Test abort path during verify_input
		 */
		result = verification_handle_open_input(
		          verification_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_signal_abort(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		verification_handle->process_buffer_size = 2048;

		result = verification_handle_verify_input(
		          verification_handle,
		          1,
		          NULL,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_close(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = log_handle_close(
		          log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = log_handle_free(
		          &log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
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
	if( buffer != NULL )
	{
		storage_media_buffer_free(
		 &buffer,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	return( 0 );
}

/* Creates a 4096 byte data file of 0-byte values and a CUE file that refers to it
 * Returns 1 if successful or 0 if not
 */
static int odraw_test_tools_verification_handle_create_image(
            void )
{
	uint8_t data[ 4096 ];

	const char *cue     = "FILE \"odraw_test_verification.bin\" BINARY\n"
	                      "  TRACK 01 MODE1/2048\n"
	                      "    INDEX 01 00:00:00\n";
	FILE *file_stream   = NULL;
	size_t write_count  = 0;

	if( memory_set(
	     data,
	     0,
	     4096 ) == NULL )
	{
		return( 0 );
	}
	file_stream = file_stream_open(
	               "odraw_test_verification.bin",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = (size_t) file_stream_write(
	                        file_stream,
	                        data,
	                        4096 );

	if( ( file_stream_close(
	       file_stream ) != 0 )
	 || ( write_count != 4096 ) )
	{
		return( 0 );
	}
	file_stream = file_stream_open(
	               "odraw_test_verification.cue",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = (size_t) file_stream_write(
	                        file_stream,
	                        cue,
	                        narrow_string_length(
	                         cue ) );

	if( ( file_stream_close(
	       file_stream ) != 0 )
	 || ( write_count != narrow_string_length(
	                      cue ) ) )
	{
		return( 0 );
	}
	return( 1 );
}

/* Creates a verification handle with all digest types and an opened input
 * Returns 1 if successful or -1 on error
 */
static int odraw_test_tools_verification_handle_open_image(
            verification_handle_t **verification_handle,
            FILE *output_stream,
            libcerror_error_t **error )
{
	if( verification_handle_initialize(
	     verification_handle,
	     1,
	     error ) != 1 )
	{
		return( -1 );
	}
	( *verification_handle )->notify_stream = output_stream;

	if( ( verification_handle_set_additional_digest_types(
	       *verification_handle,
	       _SYSTEM_STRING( "sha1,sha256" ),
	       error ) == -1 )
	 || ( verification_handle_open_input(
	       *verification_handle,
	       _SYSTEM_STRING( "odraw_test_verification.cue" ),
	       error ) != 1 ) )
	{
		verification_handle_free(
		 verification_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Checks the calculated digest hashes of the created image
 * Returns 1 if they match or 0 if not
 */
static int odraw_test_tools_verification_handle_check_hashes(
            verification_handle_t *verification_handle )
{
	if( system_string_compare(
	     verification_handle->calculated_md5_hash_string,
	     _SYSTEM_STRING( "620f0b67a91f7f74151bc5be745b7110" ),
	     33 ) != 0 )
	{
		return( 0 );
	}
	if( system_string_compare(
	     verification_handle->calculated_sha1_hash_string,
	     _SYSTEM_STRING( "1ceaf73df40e531df3bfb26b4fb7cd95fb7bff1d" ),
	     41 ) != 0 )
	{
		return( 0 );
	}
	if( system_string_compare(
	     verification_handle->calculated_sha256_hash_string,
	     _SYSTEM_STRING( "ad7facb2586fc6e966c004d7d1d16b024f5805ff7cb47c7a85dabd8b48892ca7" ),
	     65 ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the verification_handle_verify_input function on a created image
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_verify_input(
     void )
{
	FILE *output_stream                        = NULL;
	libcerror_error_t *error                   = NULL;
	log_handle_t *log_handle                   = NULL;
	system_character_t *hash_string            = NULL;
	verification_handle_t *verification_handle = NULL;
	int result                                 = 0;

#if defined( ODRAW_TEST_FUNCTION_HOOKS )
	int update_index                           = 0;
#endif
#if defined( HAVE_ODRAW_TEST_MEMORY )
	int test_number                            = 0;
#endif

	result = odraw_test_tools_verification_handle_create_image();

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "odraw_test_tools_verification_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case with status information and a log handle
	 */
	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "odraw_test_tools_verification_hash.log" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_verify_input(
	          verification_handle,
	          1,
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = odraw_test_tools_verification_handle_check_hashes(
	          verification_handle );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unexpected end of data, the input is at the end of the media
	 */
	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test process buffer size smaller than the media
	 */
	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	verification_handle->process_buffer_size = 1000;

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_tools_verification_handle_check_hashes(
	          verification_handle );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test abort after the first buffer
	 */
	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	verification_handle->process_buffer_size = 2048;
	verification_handle->abort               = 1;

	result = verification_handle_verify_input(
	          verification_handle,
	          1,
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "verification_handle->last_offset_read",
	 (int64_t) verification_handle->last_offset_read,
	 (int64_t) 2048 );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	verification_handle->process_buffer_size = (size_t) SSIZE_MAX + 1;

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	verification_handle->process_buffer_size = 0;

	/* Missing calculated hash string
	 */
	hash_string                                     = verification_handle->calculated_md5_hash_string;
	verification_handle->calculated_md5_hash_string = NULL;

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	verification_handle->calculated_md5_hash_string = hash_string;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Log handle without a log stream
	 */
	result = log_handle_close(
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

	/* Read failure, the offset is before the start of the media
	 */
	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libodraw_internal_handle_t *) verification_handle->input_handle )->current_offset = -1;

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	/* Test malloc failures, a failure inside the digest implementation
	 * can be ignored by it, in which case the hashes must still match
	 */
	for( test_number = 0;
	     test_number < 24;
	     test_number++ )
	{
		result = odraw_test_tools_verification_handle_open_image(
		          &verification_handle,
		          output_stream,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		odraw_test_malloc_attempts_before_fail = test_number;

		result = verification_handle_verify_input(
		          verification_handle,
		          0,
		          NULL,
		          &error );

		odraw_test_malloc_attempts_before_fail = -1;

		if( result == 1 )
		{
			result = odraw_test_tools_verification_handle_check_hashes(
			          verification_handle );

			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = verification_handle_free(
		          &verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

#if defined( ODRAW_TEST_FUNCTION_HOOKS )

	/* Test an update failure of each of the MD5, SHA1 and SHA256 digest hashes
	 */
	for( update_index = 0;
	     update_index < 3;
	     update_index++ )
	{
		result = odraw_test_tools_verification_handle_open_image(
		          &verification_handle,
		          output_stream,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		odraw_test_evp_digest_update_attempts_before_fail = update_index;

		result = verification_handle_verify_input(
		          verification_handle,
		          0,
		          NULL,
		          &error );

		/* The counter is not used if OpenSSL EVP is not used
		 */
		if( odraw_test_evp_digest_update_attempts_before_fail != -1 )
		{
			odraw_test_evp_digest_update_attempts_before_fail = -1;
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = verification_handle_free(
		          &verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( ODRAW_TEST_FUNCTION_HOOKS ) */

	/* Test without a notification stream, the hash values cannot be printed
	 */
	result = odraw_test_tools_verification_handle_open_image(
	          &verification_handle,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "odraw_test_verification.cue" );
	remove(
	 "odraw_test_verification.bin" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "odraw_test_verification.cue" );
	remove(
	 "odraw_test_verification.bin" );

	return( 0 );
}

/* Tests the error paths of the verification_handle functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_errors(
     void )
{
	libcerror_error_t *error                   = NULL;
	verification_handle_t *verification_handle = NULL;
	libodraw_handle_t *input_handle            = NULL;
	system_character_t *hash_string            = NULL;
	libhmac_sha1_context_t *sha1_context       = NULL;
	libhmac_sha256_context_t *sha256_context   = NULL;
	int result                                 = 0;
	uint8_t data[ 16 ]                         = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int test_number                            = 0;
#endif

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )
	libbfio_pool_t *file_io_pool               = NULL;
	libodraw_io_handle_t *io_handle            = NULL;
#endif

	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal abort
	 */
	result = verification_handle_signal_abort(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "verification_handle->abort",
	 verification_handle->abort,
	 1 );

	verification_handle->abort = 0;

	/* Test open input with a TOC file that does not exist and close when not open
	 */
	result = verification_handle_open_input(
	          verification_handle,
	          _SYSTEM_STRING( "odraw_test_verification_missing.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open input with a data file that does not exist
	 */
	result = odraw_test_tools_verification_handle_create_image();

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "odraw_test_verification.bin" );

	result = verification_handle_open_input(
	          verification_handle,
	          _SYSTEM_STRING( "odraw_test_verification.cue" ),
	          &error );

	remove(
	 "odraw_test_verification.cue" );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test update and finalize integrity hash(es) with missing values
	 */
	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "sha1,sha256" ),
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing SHA1 context, MD5 is finalized before SHA1 fails
	 */
	sha1_context                      = verification_handle->sha1_context;
	verification_handle->sha1_context = NULL;

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          data,
	          16,
	          &error );

	verification_handle->sha1_context = sha1_context;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	verification_handle->sha1_context = NULL;

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	verification_handle->sha1_context  = sha1_context;
	verification_handle->calculate_md5 = 0;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing calculated SHA1 hash string
	 */
	hash_string                                      = verification_handle->calculated_sha1_hash_string;
	verification_handle->calculated_sha1_hash_string = NULL;

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	verification_handle->calculated_sha1_hash_string = hash_string;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing SHA256 context, SHA1 is finalized before SHA256 fails
	 */
	sha256_context                      = verification_handle->sha256_context;
	verification_handle->sha256_context = NULL;

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          data,
	          16,
	          &error );

	verification_handle->sha256_context = sha256_context;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	verification_handle->sha256_context = NULL;

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	verification_handle->sha256_context = sha256_context;
	verification_handle->calculate_sha1 = 0;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing calculated SHA256 hash string
	 */
	hash_string                                        = verification_handle->calculated_sha256_hash_string;
	verification_handle->calculated_sha256_hash_string = NULL;

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	verification_handle->calculated_sha256_hash_string = hash_string;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	verification_handle->calculate_md5  = 1;
	verification_handle->calculate_sha1 = 1;

	/* Test verify input with an input handle that is not available
	 */
	input_handle                      = verification_handle->input_handle;
	verification_handle->input_handle = NULL;

	result = verification_handle_verify_input(
	          verification_handle,
	          0,
	          NULL,
	          &error );

	verification_handle->input_handle = input_handle;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	/* Test malloc failures in verification_handle_initialize,
	 * including that of the MD5 hash string
	 */
	for( test_number = 0;
	     test_number < 24;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = verification_handle_free(
			          &verification_handle,
			          &error );

			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ODRAW_TEST_ASSERT_IS_NULL(
			 "verification_handle",
			 verification_handle );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test an empty additional digest types string
	 */
	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a process buffer size that exceeds the maximum
	 */
	result = verification_handle_set_process_buffer_size(
	          verification_handle,
	          _SYSTEM_STRING( "8 EiB" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "verification_handle->process_buffer_size",
	 verification_handle->process_buffer_size,
	 (size_t) 0 );

	/* Test missing input handle
	 */
	input_handle                      = verification_handle->input_handle;
	verification_handle->input_handle = NULL;

	result = verification_handle_open_input(
	          verification_handle,
	          _SYSTEM_STRING( "missing.cue" ),
	          &error );

	verification_handle->input_handle = input_handle;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	/* Test malloc failures in set_additional_digest_types
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = verification_handle_set_additional_digest_types(
		          verification_handle,
		          _SYSTEM_STRING( "sha1,sha256" ),
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = verification_handle_free(
		          &verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

	/* Test signal abort with an input handle that cannot be aborted
	 */
	io_handle = ( (libodraw_internal_handle_t *) verification_handle->input_handle )->io_handle;

	( (libodraw_internal_handle_t *) verification_handle->input_handle )->io_handle = NULL;

	result = verification_handle_signal_abort(
	          verification_handle,
	          &error );

	( (libodraw_internal_handle_t *) verification_handle->input_handle )->io_handle = io_handle;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "verification_handle->abort",
	 verification_handle->abort,
	 0 );

	libcerror_error_free(
	 &error );

	/* Test free with an input handle that cannot be freed
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libodraw_internal_handle_t *) verification_handle->input_handle )->data_file_io_pool = file_io_pool;

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "verification_handle",
	 verification_handle );

	libcerror_error_free(
	 &error );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#else
	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
#endif
	remove(
	 "odraw_test_verification.cue" );
	remove(
	 "odraw_test_verification.bin" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = odraw_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	ODRAW_TEST_RUN(
	 "verification_handle_initialize",
	 odraw_test_tools_verification_handle_initialize );

	ODRAW_TEST_RUN(
	 "verification_handle_errors",
	 odraw_test_tools_verification_handle_errors );

	ODRAW_TEST_RUN(
	 "verification_handle_verify_input",
	 odraw_test_tools_verification_handle_verify_input );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	ODRAW_TEST_RUN_WITH_ARGS(
	 "verification_handle_workflow",
	 odraw_test_tools_verification_handle_workflow,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
