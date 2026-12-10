#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "common.h"

/* Validate decoding arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    (void)decInfo;

    if (argv[2] == NULL)
    {
        return e_failure;
    }

    char *extn = strrchr(argv[2], '.');

    if (extn == NULL || strcmp(extn, ".bmp") != 0)
    {
        return e_failure;
    }

    return e_success;
}

/* Open encoded image */
Status open_decode_files(DecodeInfo *decInfo, char *argv[])
{
    decInfo->fptr_stego_image = fopen(argv[2], "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    /* Skip BMP header */
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
        return e_failure;
    }

    return e_success;
}

/* Decode one byte from image LSB */
Status decode_byte_from_lsb(char *data, char *secret_byte)
{
    unsigned char result = 0;

    for (int i = 0; i < 8; i++)
    {
        result = (result << 1) | ((unsigned char)data[i] & 1);
    }

    *secret_byte = (char)result;

    return e_success;
}
/* Decode 32-bit size from image LSB */
Status decode_size_from_lsb(char *data, uint *size)
{
    uint result = 0;

    for (int i = 0; i < 32; i++)
    {
        result = (result << 1) | ((unsigned char)data[i] & 1);
    }

    *size = result;

    return e_success;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[strlen(MAGIC_STRING) + 1];
    char image_data[8];

    for (int i = 0; i < (int)strlen(MAGIC_STRING); i++)
    {
        if (fread(image_data, 1, 8,
                  decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        if (decode_byte_from_lsb(image_data,
                                 &magic_string[i]) == e_failure)
        {
            return e_failure;
        }
    }

    magic_string[strlen(MAGIC_STRING)] = '\0';

    if (strcmp(magic_string, MAGIC_STRING) == 0)
    {
        printf("Magic string matched successfully\n");
        return e_success;
    }

    printf("Magic string not matched\n");

    return e_failure;
}

/* Decode extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_data[32];

    if (fread(image_data, 1, 32,
              decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    printf("Reading extension size bits...\n");

    if (decode_size_from_lsb(image_data, &decInfo->size_extn) == e_failure)
    {
        return e_failure;
    }

    printf("Decoded extension size = %u\n", decInfo->size_extn);

    if (decInfo->size_extn == 0 ||
        decInfo->size_extn >= sizeof(decInfo->extn_secret_file))
    {
        printf("Invalid extension size\n");
        return e_failure;
    }

    printf("Extension size: %u\n", decInfo->size_extn);

    return e_success;
}

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_data[8];

    for (uint i = 0; i < decInfo->size_extn; i++)
    {
        if (fread(image_data, 1, 8,
                  decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        if (decode_byte_from_lsb(image_data,
                                 &decInfo->extn_secret_file[i]) == e_failure)
        {
            return e_failure;
        }
    }

    decInfo->extn_secret_file[decInfo->size_extn] = '\0';

    printf("Secret file extension: %s\n",
           decInfo->extn_secret_file);

    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_data[32];

    if (fread(image_data, 1, 32,
              decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    if (decode_size_from_lsb(image_data,
                             &decInfo->size_secret_file) == e_failure)
    {
        return e_failure;
    }

    printf("Secret file size: %u bytes\n",
           decInfo->size_secret_file);

    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_data[8];
    char secret_byte;

    for (uint i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(image_data, 1, 8,
                  decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        if (decode_byte_from_lsb(image_data,
                                 &secret_byte) == e_failure)
        {
            return e_failure;
        }

        if (fwrite(&secret_byte, 1, 1,
                   decInfo->fptr_output) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}

/* Complete decoding process */
Status do_decoding(DecodeInfo *decInfo)
{
    if (decode_magic_string(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn_size(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    char output_filename[100];

    int written = snprintf(output_filename, sizeof(output_filename), "output%s", decInfo->extn_secret_file);

    if (written < 0 || (size_t)written >= sizeof(output_filename))
    {
        return e_failure;
    }

    // Open output file
    decInfo->fptr_output = fopen(output_filename, "wb");

    if (decInfo->fptr_output == NULL)
    {
        perror("Unable to open output file");
        return e_failure;
    }

    printf("Output file opened successfully\n");

    // Decode secret file data
    Status status = decode_secret_file_data(decInfo);

    // Close output file
    if (fclose(decInfo->fptr_output) != 0)
    {
        status = e_failure;
    }

    decInfo->fptr_output = NULL;

    if (status == e_failure)
        return e_failure;

    printf("\nDecoding completed successfully!\n");
    printf("Output file: %s\n", output_filename);

    return e_success;
}