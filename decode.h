/***********************************************************************
 *  File name   : decode.h
 *  Description : Header file for Steganography Decoding Module.
 *                Defines data structures, constants, and function
 *                prototypes required for extracting a hidden (secret)
 *                file from a stego BMP image.
 *
 *                Responsibilities:
 *                - Validate decode arguments
 *                - Open and read stego image
 *                - Decode magic string for verification
 *                - Extract file metadata and contents
 *                - Restore the secret file
 *
 *                Structures:
 *                - DecodeInfo
 *
 *                Functions:
 *                - read_and_validate_decode_args()
 *                - do_decoding()
 *                - open_img_file()
 *                - skip_bmp_header()
 *                - decode_magic_string()
 *                - decode_bytes_from_lsb()
 *                - decode_secret_file_extn_size()
 *                - decode_int_from_lsb()
 *                - decode_secret_file_extn()
 *                - decode_secret_file_data_size()
 *                - decode_secret_file_data()
 ***********************************************************************/

#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include "common.h"

/*----------------------------------------------------------------------
 *  Constants
 *--------------------------------------------------------------------*/
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE  (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX     4

/*----------------------------------------------------------------------
 *  Structure: DecodeInfo
 *  Description:
 *      Holds all file pointers, buffers, and metadata required
 *      for decoding a secret file embedded within a BMP stego image.
 *--------------------------------------------------------------------*/
typedef struct _DecodeInfo
{
    /* Secret File Information */
    char *secret_fname;
    FILE *fptr_secret;
    char *magic_string;
    char extn_secret_file[MAX_FILE_SUFFIX];
    int extn_size;
    int size_secret_file;

    /* Stego Image Information */
    char *stego_image_fname;
    FILE *fptr_stego_image;

} DecodeInfo;

/*----------------------------------------------------------------------
 *  Function Prototypes
 *--------------------------------------------------------------------*/

/* Validate and extract decoding arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the complete decoding process */
Status do_decoding(DecodeInfo *decInfo);

/* Open the encoded (stego) BMP image */
Status open_img_file(DecodeInfo *decInfo);

/* Skip BMP header before decoding begins */
Status skip_bmp_header(DecodeInfo *decInfo);

/* Decode and verify the embedded magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode bytes from the least significant bits of the image */
Status decode_bytes_from_lsb(char *data, char *buffer, DecodeInfo *decInfo);

/* Decode size of the secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode an integer value from image LSBs */
Status decode_int_from_lsb(int *data, char *buffer);

/* Decode the extension of the secret file */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode the size of the secret file */
Status decode_secret_file_data_size(DecodeInfo *decInfo);

/* Decode the actual contents of the secret file */
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif
