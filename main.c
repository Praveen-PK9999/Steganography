#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // ./a.out -e <source_file> <secret_data_file> <optional>
{
    if(argc < 3)
    {
        printf("Insufficient arguments\n");
        return e_failure;
    }

    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
    // yes -> EncodeInfo encInfo;

    if(argv[1] != NULL && check_operation_type(argv[1]) == e_encode)
    {
        if(argc < 4)
        {
            printf("Insufficient arguments for encoding\n");
            return e_failure;
        }

        EncodeInfo encInfo = {0};

        // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
        // failure -> print error msg and stop

        if(read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Error in reading and validating encode arguments\n");
            return e_failure;
        }

        // success -> print success msg

        printf("Read and validate encode arguments done successfully\n");

        // check do_encoding(&encInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg and stop

        if(do_encoding(&encInfo) == e_failure)
        {
            printf("Error in encoding\n");
            return e_failure;
        }
        else
        {
            printf("Encoding done successfully\n");
            return e_success;
        }
    }

    //step 2 -> check check_operation_type(argv[1]) is returning e_decode or not
    // yes -> DecodeInfo decInfo;

    else if(argv[1] != NULL && check_operation_type(argv[1]) == e_decode)
    {
        DecodeInfo decInfo = {0};

        // check read_and_validate_decode_args(argv, &decInfo)

        if(read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Error in reading and validating decode arguments\n");
            return e_failure;
        }

        printf("Read and validate decode arguments done successfully\n");

        // check open_decode_files(&decInfo, argv)

        if(open_decode_files(&decInfo, argv) == e_failure)
        {
            printf("Error in opening decode files\n");
            return e_failure;
        }

        // check do_decoding(&decInfo)

        if(do_decoding(&decInfo) == e_failure)
        {
            printf("Error in decoding\n");

            fclose(decInfo.fptr_stego_image);
            return e_failure;
        }
        else
        {
            fclose(decInfo.fptr_stego_image);
            printf("Decoding done successfully\n");
            return e_success;
        }
    }

    else
    {
        printf("Invalid operation type\n");
        return e_failure;
    }
}

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
    // yes -> return e_encode

    if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }

    // step 2 -> check symbol is -d or not
    // yes -> return e_decode

    if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }

    // return e_unsupported

    return e_unsupported;
}