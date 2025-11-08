/***********************************************************************
 *  File name   : main.c
 *  Description : Entry point for the Steganography Project.
 *                Handles command-line arguments, determines operation 
 *                type (encode/decode), validates inputs, and triggers 
 *                corresponding processes.
 *
 *                Operations:
 *                1. Encoding  : ./a.out <.bmp file> <.txt file> [output file]
 *                2. Decoding  : ./a.out <.bmp file> [output file]
 *
 *                Functions:
 *                - main()
 *                - check_operation_type()
 *                - read_and_validate_encode_args()
 *                - read_and_validate_decode_args()
 *                - do_encoding()
 *                - do_decoding()
 *
 ***********************************************************************/

#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;      // Structure for encoding information
    DecodeInfo decInfo;      // Structure for decoding information

    // Validate minimum argument count
    if (argc > 2)
    {
        // Check operation type: Encode or Decode
        OperationType op_type = check_operation_type(argv);

        if (op_type == e_encode)
        {
            // Validate argument count for encoding
            if (argc >= 4 && argc <= 5)
            {
                // Validate and perform encoding
                if (read_and_validate_encode_args(argv, &encInfo) == e_success)
                {
                    do_encoding(&encInfo);
                }
                else
                {
                    fprintf(stderr, "INFO: Failure in performing encoding.\n");
                }
            }
            else
            {
                fprintf(stderr, "Usage:\n");
                fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
                fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");
            }
        }
        else if (op_type == e_decode)
        {
            // Validate argument count for decoding
            if (argc <= 4)
            {
                // Validate and perform decoding
                if (read_and_validate_decode_args(argv, &decInfo) == e_success)
                {
                    do_decoding(&decInfo);
                }
                else
                {
                    fprintf(stderr, "INFO: Failure in performing decoding.\n");
                }
            }
            else
            {
                fprintf(stderr, "Usage:\n");
                fprintf(stderr, "Encoding: ./a.out <.bmp file> <.txt file> [output file]\n");
                fprintf(stderr, "Decoding: ./a.out <.bmp file> [output file]\n");
            }
        }
        else if (op_type == e_unsupported)
        {
            // Unsupported operation type
            fprintf(stderr, "Usage:\n");
            fprintf(stderr, "Encoding: ./a.out <.bmp file> <.txt file> [output file]\n");
            fprintf(stderr, "Decoding: ./a.out <.bmp file> [output file]\n");
        }
    }
    else
    {
        // Display usage if insufficient arguments
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "Encoding: ./a.out <.bmp file> <.txt file> [output file]\n");
        fprintf(stderr, "Decoding: ./a.out <.bmp file> [output file]\n");
    }

    return 0;
}
