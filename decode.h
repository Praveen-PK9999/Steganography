#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

#define MAX_SECRET_EXTN_SIZE 5

typedef struct _DecodeInfo
{
    FILE *fptr_stego_image;
    FILE *fptr_output;

    char extn_secret_file[5];

    uint size_secret_file;
    uint size_extn;

} DecodeInfo;

/* Validate decoding arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open input and output files */
Status open_decode_files(DecodeInfo *decInfo, char *argv[]);

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode one byte from LSB */
Status decode_byte_from_lsb(char *data, char *secret_byte);

/* Decode 32-bit size from LSB */
Status decode_size_from_lsb(char *data, uint *size);

/* Perform complete decoding */
Status do_decoding(DecodeInfo *decInfo);

#endif