/***********************************************************************
 *  File name   : encode.c
 *  Description : Implements encoding procedures for Steganography Project.
 *                Validates command-line arguments, opens and verifies files,
 *                checks encoding capacity, and embeds a secret file into a
 *                BMP image using LSB substitution.
 *
 *                Major Operations:
 *                - Validate inputs
 *                - Open required files
 *                - Copy BMP header
 *                - Encode metadata and secret data
 *                - Save encoded (stego) image
 *
 *                Functions:
 *                - check_operation_type()
 *                - read_and_validate_encode_args()
 *                - do_encoding()
 *                - get_image_size_for_bmp()
 *                - open_files()
 *                - check_capacity()
 *                - get_file_size()
 *                - copy_bmp_header()
 *                - encode_magic_string()
 *                - encode_data_to_image()
 *                - encode_byte_to_lsb()
 *                - encode_secret_file_ext_size()
 *                - encode_int_to_lsb()
 *                - encode_secret_file_extn()
 *                - encode_secret_file_size()
 *                - encode_secret_file_data()
 *                - copy_remaining_img_data()
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/*----------------------------------------------------------------------
 *  Determine operation type (Encode / Decode / Unsupported)
 *--------------------------------------------------------------------*/
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

/*----------------------------------------------------------------------
 *  Validate and extract encoding arguments
 *--------------------------------------------------------------------*/
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    int len;

    // Validate source image
    len = strlen(argv[2]);
    if (strcmp(argv[2] + (len - 4), ".bmp") != 0)
    {
        fprintf(stderr, "Encoding: ./a.out <.bmp file> <.txt file> [output file]\n");
        fprintf(stderr, "INFO: Source image must be a .bmp file\n");
        return e_failure;
    }
    encInfo->src_image_fname = malloc((len + 1) * sizeof(char));
    strcpy(encInfo->src_image_fname, argv[2]);

    // Validate secret file
    len = strlen(argv[3]);
    const char *valid_extns[] = {".bmp", ".txt", ".c", ".h", ".sh"};
    int valid = 0;
    for (int i = 0; i < 5; i++)
    {
        if (strstr(argv[3], valid_extns[i]) != NULL)
        {
            strcpy(encInfo->extn_secret_file, valid_extns[i]);
            valid = 1;
            break;
        }
    }

    if (!valid)
    {
        fprintf(stderr, "Encoding: ./a.out <.bmp file> <.txt file> [output file]\n");
        fprintf(stderr, "INFO: Secret file extension must be valid (.txt/.bmp/.c/.h/.sh)\n");
        return e_failure;
    }

    encInfo->secret_fname = malloc((len + 1) * sizeof(char));
    strcpy(encInfo->secret_fname, argv[3]);

    // Validate or assign stego image name
    if (argv[4] == NULL)
    {
        fprintf(stdout, "INFO: Output File not mentioned. Creating stego.bmp as default\n");
        encInfo->stego_image_fname = malloc(strlen("stego.bmp") + 1);
        strcpy(encInfo->stego_image_fname, "stego.bmp");
    }
    else
    {
        len = strlen(argv[4]);
        if (len < 4 || strcmp(argv[4] + (len - 4), ".bmp") != 0)
        {
            fprintf(stderr, "INFO: Output stego image must be a .bmp file\n");
            return e_failure;
        }
        encInfo->stego_image_fname = malloc((len + 1) * sizeof(char));
        strcpy(encInfo->stego_image_fname, argv[4]);
        fprintf(stdout, "INFO: %s is the encrypted output file\n", encInfo->stego_image_fname);
    }

    fprintf(stdout, "INFO: All validations for encoding part are correct!\n");
    return e_success;
}

/*----------------------------------------------------------------------
 *  Perform encoding process
 *--------------------------------------------------------------------*/
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_success)
    {
        printf("INFO: ## Encoding Procedure Started ##\n");

        if (check_capacity(encInfo) == e_success)
        {
            printf("INFO: Copying Image Header\n");

            if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                printf("INFO: Encoding Magic String Signature\n");

                if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    printf("INFO: Encoding %s extension size\n", encInfo->secret_fname);

                    if (encode_secret_file_ext_size(strlen(encInfo->extn_secret_file),
                                                   encInfo,
                                                   encInfo->fptr_src_image,
                                                   encInfo->fptr_stego_image) == e_success)
                    {
                        printf("INFO: Encoding %s extension\n", encInfo->secret_fname);

                        if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            printf("INFO: Encoding %s file size\n", encInfo->secret_fname);

                            if (encode_secret_file_size(encInfo->size_secret_file,
                                                        encInfo,
                                                        encInfo->fptr_src_image,
                                                        encInfo->fptr_stego_image) == e_success)
                            {
                                printf("INFO: Encoding %s file contents\n", encInfo->secret_fname);

                                if (encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("INFO: Copying the remaining left over data\n");

                                    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                                                encInfo->fptr_stego_image) == e_success)
                                    {
                                        printf("INFO: ## Encoding Done Successfully ##\n");
                                        return e_success;
                                    }
                                }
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
 *  Retrieve image size from BMP header
 *--------------------------------------------------------------------*/
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);

    printf("width = %u\n", width);
    printf("height = %u\n", height);

    return width * height * 3;
}

/*----------------------------------------------------------------------
 *  Open required files
 *--------------------------------------------------------------------*/
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }

    printf("INFO: Opened %s\n", encInfo->src_image_fname);
    printf("INFO: Opened %s\n", encInfo->secret_fname);
    printf("INFO: Opened %s\n", encInfo->stego_image_fname);

    return e_success;
}

/*----------------------------------------------------------------------
 *  Check encoding capacity
 *--------------------------------------------------------------------*/
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->size_secret_file == 0)
    {
        printf("INFO: Secret file is empty\n");
        return e_failure;
    }

    printf("INFO: Secret file is not empty\n");

    uint required_size = 54 + (strlen(MAGIC_STRING) + 4
                              + strlen(encInfo->extn_secret_file) + 4
                              + encInfo->size_secret_file) * 8;

    if (encInfo->image_capacity > required_size)
    {
        printf("INFO: %s has the capacity to handle %s\n",
               encInfo->src_image_fname, encInfo->secret_fname);
        return e_success;
    }

    printf("INFO: %s does not have the capacity to handle %s\n",
           encInfo->src_image_fname, encInfo->secret_fname);
    return e_failure;
}

/*----------------------------------------------------------------------
 *  Retrieve file size
 *--------------------------------------------------------------------*/
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

/*----------------------------------------------------------------------
 *  Copy BMP file header
 *--------------------------------------------------------------------*/
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    rewind(fptr_src_image);

    if (fread(buffer, 54, 1, fptr_src_image) == 1)
    {
        if (fwrite(buffer, 54, 1, fptr_dest_image) == 1)
        {
            printf("INFO: Done\n");
            return e_success;
        }
        fprintf(stderr, "ERROR: Failed to write BMP header to destination\n");
        return e_failure;
    }

    fprintf(stderr, "ERROR: Failed to read BMP header from source\n");
    return e_failure;
}

/*----------------------------------------------------------------------
 *  Encode magic string
 *--------------------------------------------------------------------*/
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if (encode_data_to_image(MAGIC_STRING, 2,
                             encInfo->fptr_src_image,
                             encInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Done\n");
        return e_success;
    }

    printf("INFO: Failed to encode magic string signature\n");
    return e_failure;
}

/*----------------------------------------------------------------------
 *  Encode data to image
 *--------------------------------------------------------------------*/
Status encode_data_to_image(char *data, int size,
                            FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(buffer, 1, 8, fptr_src_image) != 8)
        {
            fprintf(stderr, "ERROR: Failed to read 8 bytes from source image\n");
            return e_failure;
        }

        if (encode_byte_to_lsb(data[i], buffer) == e_success)
        {
            if (fwrite(buffer, 1, 8, fptr_stego_image) != 8)
                return e_failure;
        }
    }

    return e_success;
}

/*----------------------------------------------------------------------
 *  Encode one byte into LSB
 *--------------------------------------------------------------------*/
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0, bit = 7; i < 8; i++, bit--)
    {
        image_buffer[i] &= ~1;
        image_buffer[i] |= ((data >> bit) & 1);
    }

    return e_success;
}

/*----------------------------------------------------------------------
 *  Encode secret file extension size
 *--------------------------------------------------------------------*/
Status encode_secret_file_ext_size(int file_size, EncodeInfo *encInfo,
                                   FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[32];
    fread(buffer, 32, 1, fptr_src_image);

    if (encode_int_to_lsb(file_size, buffer) == e_success)
    {
        if (fwrite(buffer, 32, 1, fptr_stego_image) == 1)
        {
            printf("INFO: Done\n");
            return e_success;
        }
        printf("INFO: Failed to encode extension size\n");
        return e_failure;
    }

    return e_failure;
}

/*----------------------------------------------------------------------
 *  Encode integer into image LSBs
 *--------------------------------------------------------------------*/
Status encode_int_to_lsb(int data, char *image_buffer)
{
    for (int i = 31; i >= 0; i--)
    {
        image_buffer[31 - i] &= 0xFE;
        image_buffer[31 - i] |= ((data >> i) & 1);
    }

    return e_success;
}

/*----------------------------------------------------------------------
 *  Encode secret file extension
 *--------------------------------------------------------------------*/
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char *extn_copy = malloc(strlen(file_extn) + 1);
    strcpy(extn_copy, file_extn);

    if (encode_data_to_image(extn_copy, strlen(encInfo->extn_secret_file),
                             encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        free(extn_copy);
        printf("INFO: Done\n");
        return e_success;
    }

    free(extn_copy);
    printf("INFO: Failed to encode file extension\n");
    return e_failure;
}

/*----------------------------------------------------------------------
 *  Encode secret file size
 *--------------------------------------------------------------------*/
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo,
                               FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[32];
    fread(buffer, 32, 1, fptr_src_image);

    if (encode_int_to_lsb(file_size, buffer) == e_success)
    {
        if (fwrite(buffer, 32, 1, fptr_stego_image) == 1)
            return e_success;
    }

    return e_failure;
}

/*----------------------------------------------------------------------
 *  Encode secret file data
 *--------------------------------------------------------------------*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;

    for (long i = 0; i < encInfo->size_secret_file; i++)
    {
        if (fread(&ch, 1, 1, encInfo->fptr_secret) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read byte %ld from secret file\n", i);
            return e_failure;
        }

        if (encode_data_to_image(&ch, 1,
                                 encInfo->fptr_src_image,
                                 encInfo->fptr_stego_image) != e_success)
        {
            fprintf(stderr, "ERROR: Encoding failed at byte %ld\n", i);
            return e_failure;
        }
    }

    return e_success;
}

/*----------------------------------------------------------------------
 *  Copy remaining image data to stego image
 *--------------------------------------------------------------------*/
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
            return e_failure;
    }

    return e_success;
}
