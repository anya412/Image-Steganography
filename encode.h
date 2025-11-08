/***********************************************************************
 *  File name   : encode.h
 *  Description : Header file for Steganography Encoding Module.
 *                Defines data structures, constants, and function
 *                prototypes required for encoding a secret file into
 *                a BMP image.
 *
 *                Responsibilities:
 *                - Validate input arguments
 *                - Open and verify source and output files
 *                - Check image capacity
 *                - Encode secret file data and metadata
 *                - Write stego image output
 *
 *                Structures:
 *                - EncodeInfo
 *
 *                Functions:
 *                - check_operation_type()
 *                - read_and_validate_encode_args()
 *                - do_encoding()
 *                - open_files()
 *                - check_capacity()
 *                - get_image_size_for_bmp()
 *                - get_file_size()
 *                - copy_bmp_header()
 *                - encode_magic_string()
 *                - encode_secret_file_extn()
 *                - encode_secret_file_ext_size()
 *                - encode_secret_file_size()
 *                - encode_secret_file_data()
 *                - encode_data_to_image()
 *                - encode_byte_to_lsb()
 *                - encode_int_to_lsb()
 *                - copy_remaining_img_data()
 *
 ***********************************************************************/

#ifndef ENCODE_H
#define ENCODE_H

#include "types.h"   // Contains user-defined types

/*----------------------------------------------------------------------
 *  Constants
 *--------------------------------------------------------------------*/
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE  (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX     4

/*----------------------------------------------------------------------
 *  Structure: EncodeInfo
 *  Description:
 *      Holds all file pointers, metadata, and buffers required
 *      for encoding a secret file into a BMP image.
 *--------------------------------------------------------------------*/
typedef struct _EncodeInfo
{
    /* Source Image Information */
    char *src_image_fname;
    FILE *fptr_src_image;
    uint image_capacity;
    // uint bits_per_pixel;   // Reserved for future use
    // char image_data[MAX_IMAGE_BUF_SIZE];   // Reserved for direct buffer encoding

    /* Secret File Information */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

    /* Stego Image Information */
    char *stego_image_fname;
    FILE *fptr_stego_image;

} EncodeInfo;

/*----------------------------------------------------------------------
 *  Function Prototypes
 *--------------------------------------------------------------------*/

/* Determine the operation type (Encode / Decode / Unsupported) */
OperationType check_operation_type(char *argv[]);

/* Validate and extract encoding arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

/* Perform the overall encoding process */
Status do_encoding(EncodeInfo *encInfo);

/* Open all required files for encoding */
Status open_files(EncodeInfo *encInfo);

/* Verify image capacity for secret file embedding */
Status check_capacity(EncodeInfo *encInfo);

/* Retrieve image size from BMP header */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size in bytes */
uint get_file_size(FILE *fptr);

/* Copy BMP header from source to stego image */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Encode a predefined magic string for identification */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

/* Encode secret file extension size */
Status encode_secret_file_ext_size(int file_size, EncodeInfo *encInfo,
                                   FILE *fptr_src_image, FILE *fptr_stego_image);

/* Encode total secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo,
                               FILE *fptr_src_image, FILE *fptr_stego_image);

/* Encode actual secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo);

/* Encode a given data buffer into image LSBs */
Status encode_data_to_image(char *data, int size,
                            FILE *fptr_src_image, FILE *fptr_stego_image);

/* Encode one byte into the least significant bits of image data */
Status encode_byte_to_lsb(char data, char *image_buffer);

/* Encode integer data (e.g., file size) into image LSBs */
Status encode_int_to_lsb(int data, char *image_buffer);

/* Copy remaining image data after encoding is completed */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
