/***********************************************************************
 *  File name   : decode.c
 *  Description : Implements decoding procedures for the Steganography Project.
 *                Extracts hidden data from a stego BMP image and reconstructs
 *                the original secret file by decoding LSB-encoded information.
 *
 *                Major Operations:
 *                - Validate decode arguments
 *                - Open and read stego BMP
 *                - Decode magic string, metadata, and contents
 *                - Write recovered secret file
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/*----------------------------------------------------------------------
 *  Validate and extract decoding arguments
 *--------------------------------------------------------------------*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    int len1 = strlen(argv[2]);

    // Validate input stego image file (.bmp)
    if (len1 < 4 || strcmp(argv[2] + len1 - 4, ".bmp") != 0)
    {
        fprintf(stderr, "Decoding: ./a.out <.bmp file> [output file name without extension]\n");
        fprintf(stderr, "INFO: Stego image must have '.bmp' extension\n");
        return e_failure;
    }

    decInfo->stego_image_fname = malloc(len1 + 1);
    strcpy(decInfo->stego_image_fname, argv[2]);

    // If output file name is not provided, assign default name
    if (argv[3] == NULL)
    {
        decInfo->secret_fname = malloc(strlen("Secret_decode") + 1);
        strcpy(decInfo->secret_fname, "Secret_decode");
        printf("INFO: Created default file for storing decoded message\n");
        return e_success;
    }

    // Validate provided output file name (no invalid characters)
    int len2 = strlen(argv[3]);
    const char invalid_symbols[] = {'*', ':', '.', '?'};

    for (int i = 0; i < 4; i++)
    {
        if (strchr(argv[3], invalid_symbols[i]) != NULL)
        {
            fprintf(stderr, "Decoding: ./a.out <.bmp file> [output file name without extension]\n");
            fprintf(stderr, "INFO: File name must not contain '%c'\n", invalid_symbols[i]);
            return e_failure;
        }
    }

    decInfo->secret_fname = malloc(len2 + 1);
    strcpy(decInfo->secret_fname, argv[3]);
    return e_success;
}

/*----------------------------------------------------------------------
 *  Perform decoding process
 *--------------------------------------------------------------------*/
Status do_decoding(DecodeInfo *decInfo)
{
    printf("INFO: ## Decoding Procedure Started ##\n");

    if (open_img_file(decInfo) == e_success)
    {
        if (skip_bmp_header(decInfo) == e_success)
        {
            printf("INFO: Decoding Magic String Signature\n");

            if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)
            {
                printf("INFO: Decoding encoded file extension size\n");

                if (decode_secret_file_extn_size(decInfo) == e_success)
                {
                    printf("INFO: Decoding encoded file extension\n");

                    if (decode_secret_file_extn(decInfo) == e_success)
                    {
                        printf("INFO: Decoding the size of encoded data\n");

                        if (decode_secret_file_data_size(decInfo) == e_success)
                        {
                            printf("INFO: Decoding the contents of encoded data\n");

                            if (decode_secret_file_data(decInfo) == e_success)
                            {
                                printf("INFO: ## Decoding Done Successfully ##\n");
                                return e_success;
                            }
                        }
                    }
                }
            }
        }
    }

    return e_failure;
}

/*----------------------------------------------------------------------
 *  Open stego BMP image
 *--------------------------------------------------------------------*/
Status open_img_file(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    printf("INFO: Opened %s successfully\n", decInfo->stego_image_fname);
    return e_success;
}

/*----------------------------------------------------------------------
 *  Skip BMP header (54 bytes)
 *--------------------------------------------------------------------*/
Status skip_bmp_header(DecodeInfo *decInfo)
{
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
        return e_failure;

    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode and verify magic string
 *--------------------------------------------------------------------*/
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    int len = strlen(MAGIC_STRING);
    char buffer[8];
    decInfo->magic_string = malloc(len + 1);

    for (int i = 0; i < len; i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read 8 bytes for magic string\n");
            return e_failure;
        }

        if (decode_bytes_from_lsb(&decInfo->magic_string[i], buffer, decInfo) != e_success)
            return e_failure;
    }

    decInfo->magic_string[len] = '\0';

    // Compare decoded magic string with original signature
    if (strcmp(decInfo->magic_string, MAGIC_STRING) != 0)
    {
        fprintf(stderr, "INFO: No hidden message found in stego image\n");
        return e_failure;
    }

    printf("INFO: Done\n");
    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode bytes from LSBs
 *--------------------------------------------------------------------*/
Status decode_bytes_from_lsb(char *data, char *image_buffer, DecodeInfo *decInfo)
{
    *data = 0;
    for (int i = 0; i < 8; i++)
        *data = (*data << 1) | (image_buffer[i] & 1);

    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode secret file extension size
 *--------------------------------------------------------------------*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        fprintf(stderr, "ERROR: Failed to fetch 32 bytes for extension size\n");
        return e_failure;
    }

    if (decode_int_from_lsb(&decInfo->extn_size, buffer) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to decode integer from LSB\n");
        return e_failure;
    }

    printf("INFO: Done\n");
    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode integer from image LSBs
 *--------------------------------------------------------------------*/
Status decode_int_from_lsb(int *data, char *buffer)
{
    *data = 0;
    for (int i = 0; i < 32; i++)
        *data = (*data << 1) | (buffer[i] & 1);

    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode secret file extension
 *--------------------------------------------------------------------*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < decInfo->extn_size; i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read 8 bytes for extension\n");
            return e_failure;
        }

        if (decode_bytes_from_lsb(&decInfo->extn_secret_file[i], buffer, decInfo) != e_success)
        {
            fprintf(stderr, "ERROR: Failed to decode file extension\n");
            return e_failure;
        }
    }

    decInfo->extn_secret_file[decInfo->extn_size] = '\0';

    // Extend secret filename with decoded extension
    int new_len = strlen(decInfo->secret_fname) + strlen(decInfo->extn_secret_file) + 1;
    decInfo->secret_fname = realloc(decInfo->secret_fname, new_len);

    if (decInfo->secret_fname == NULL)
    {
        fprintf(stderr, "ERROR: Memory reallocation failed for secret_fname\n");
        return e_failure;
    }

    strcat(decInfo->secret_fname, decInfo->extn_secret_file);
    printf("INFO: Done\n");
    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode secret file data size
 *--------------------------------------------------------------------*/
Status decode_secret_file_data_size(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        fprintf(stderr, "ERROR: Failed to fetch 32 bytes for file size\n");
        return e_failure;
    }

    if (decode_int_from_lsb(&decInfo->size_secret_file, buffer) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to decode integer from LSB for file size\n");
        return e_failure;
    }

    printf("INFO: Done\n");
    return e_success;
}

/*----------------------------------------------------------------------
 *  Decode secret file contents
 *--------------------------------------------------------------------*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    if (decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to create output file %s\n", decInfo->secret_fname);
        return e_failure;
    }

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed reading data at byte %d\n", i);
            return e_failure;
        }

        if (decode_bytes_from_lsb(&ch, buffer, decInfo) != e_success)
        {
            fprintf(stderr, "ERROR: Decoding failed at byte %d\n", i);
            return e_failure;
        }

        if (fwrite(&ch, 1, 1, decInfo->fptr_secret) != 1)
        {
            fprintf(stderr, "ERROR: Writing decoded data failed at byte %d\n", i);
            return e_failure;
        }
    }

    printf("INFO: Done\n");
    return e_success;
}
