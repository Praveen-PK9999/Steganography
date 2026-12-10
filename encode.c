#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    if(fseek(fptr_image, 18, SEEK_SET) != 0)
    {
        perror("fseek");
        return e_failure;
    }

    // Read the width (an int)
    if(fread(&width, sizeof(int), 1, fptr_image) != 1)
    {
        return e_failure;
    }
    printf("width = %u\n", width);

    // Read the height (an int)
    if(fread(&height, sizeof(int), 1, fptr_image) != 1)
    {
        return e_failure;
    }
    printf("height = %u\n", height);


    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    if(fseek(fptr, 0, SEEK_END) != 0)
    {
        perror("fseek");
        return e_failure;
    }
    long size = ftell(fptr); // Get the file size
    if(size < 0)
    {
        return e_failure;
    }
    rewind(fptr); // Move file pointer to start of file
    // return secret file size
    return size;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // step 1 -> check argv[2] is having .bmp or not
    // yes -> store the file name into encInfo -> src_image_fname = argv[2]
    // no -> return e_failure

    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    // step 2 -> check argv[3] is having extension or not
    // yes -> store the file name into encInfo -> secret_fname = argv[3]
    // no -> return e_failure

    char *extn = strrchr(argv[3], '.');

    if (extn != NULL && strcmp(extn, ".txt") == 0)
    {
        encInfo->secret_fname = argv[3];

        // Store secret file extension
        strcpy(encInfo->extn_secret_file, extn);
    }
    else
    {
        return e_failure;
    }

    // Debugging
    printf("Secret file extension = %s\n",
           encInfo->extn_secret_file);

    printf("Extension length = %zu\n",
           strlen(encInfo->extn_secret_file));

    // step 3 -> check argv[4] is NULL or not
    // yes -> check argv[4] is having .bmp or not
    // yes -> store file name
    // no -> return e_failure

    if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }

    // no -> store default name

    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    // Magic                 = 2 × 8 = 16
    // Extension size        = 4 × 8 = 32
    // Extension             = 4 × 8 = 32
    // Secret size           = 4 × 8 = 32
    // Secret data           = 9 × 8 = 72

    //step 1 -> encInfo -> image_capacity = call get_image_size_for_bmp(encoInfo -> fptr_src_image)
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    //step 2 -> encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret)
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    //step 3 -> check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)
                //t -> return e_success;
                //f -> return e_failure
    if (encInfo->image_capacity >= (16 + 32 + (strlen(encInfo->extn_secret_file) * 8) + 32 + (encInfo->size_secret_file * 8)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
   
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    // step 1 -> rewind source file pointer
    rewind(fptr_src_image);
    // declare one character buffer of size 54
    char buffer[54];

    // step 2 -> read 54 bytes from source file fread()
    if (fread(buffer, 1, 54, fptr_src_image) != 54)
    {
        return e_failure;
    }

    // step 3 -> write 54 bytes to dest file fwrite()
    if (fwrite(buffer, 1, 54, fptr_dest_image) != 54)
    {
        return e_failure;
    }

    return e_success;

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];

    //step 1 -> read 8 bytes from source file
    
    //step 2 -> call encode_byte_to_lsb(magic_string[i], buffer)

    //step 3 -> write the buffer into dest file

    // repeat this for strlen(magic_string) times from step 1
    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }
        encode_byte_to_lsb(magic_string[i], buffer);
        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];

    printf("\nEncoding extension size = %d\n", size);

    if (fread(buffer, 1, 32, encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    if (encode_size_to_lsb(size, buffer) == e_failure)
    {
        return e_failure;
    }

    printf("Encoded extension bits: ");

    for (int i = 0; i < 32; i++)
    {
        printf("%d", buffer[i] & 1);
    }

    printf("\n");

    if (fwrite(buffer, 1, 32, encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];

    //step 1 -> read 8 bytes from source file

    //step 2 -> call encode_byte_to_lsb(file_extn[i], buffer)

    //step 3 -> write the buffer into dest file
   
    // repeat this for strlen(file_extn) times from step 1
    for (size_t i = 0; i < strlen(file_extn); i++)
    {
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }
        encode_byte_to_lsb(file_extn[i], buffer);
        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];

    //step 1 -> read 32 bytes from source file
    if (fread(buffer, 1, 32, encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    //step 2 -> call encode_size_to_lsb(file_size, buffer)
    if(encode_size_to_lsb(file_size, buffer) == e_failure)
    {
        return e_failure;
    }

    //step 3 -> write the buffer into dest file
    if (fwrite(buffer, 1, 32, encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // Move pointer to beginning of secret file
    rewind(encInfo->fptr_secret);

    // Check secret file size
    if (encInfo->size_secret_file < 0)
    {
        return e_failure;
    }

    // Step 1 -> Read secret data from file
    size_t bytes_read = fread(encInfo->secret_data, 1,
                              (size_t)encInfo->size_secret_file,
                              encInfo->fptr_secret);

    if (bytes_read != (size_t)encInfo->size_secret_file)
    {
        return e_failure;
    }

    char buffer[8];

    // Step 2 -> Read 8 bytes from source image
    // Step 3 -> Encode secret data into image buffer
    // Step 4 -> Write encoded buffer into destination image

    for (size_t i = 0; i < (size_t)encInfo->size_secret_file; i++)
    {
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        if (encode_byte_to_lsb(encInfo->secret_data[i], buffer) == e_failure)
        {
            return e_failure;
        }

        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[1024];
    size_t bytes_read;

    while((bytes_read = fread(buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        size_t bytes_written = fwrite(buffer, 1, bytes_read, fptr_dest);

        if(bytes_written != bytes_read)
        {
            return e_failure;
        }
    }

    if(ferror(fptr_src))
    {
        return e_failure;
    }

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    // Repeat for 8 bits

    // Extract LSB from data

    // Clear LSB of image byte

    // Put data bit into image LSB

    // Shift data right
    for (int i = 0; i < 8; i++)
    {
        char data_bit = (data >> (7 - i)) & 1;

        image_buffer[i] &= 0xFE;

        image_buffer[i] |= data_bit;
    }
    return e_success;


}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    // write logic to encode the int
    for(int i = 0; i < 32; i++)
    {
        char data_bit = (size >> (31 - i)) & 1;

        imageBuffer[i] &= 0xFE;

        imageBuffer[i] |= data_bit;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    // Step 1: Open files
    if(open_files(encInfo) == e_failure)
    {
        printf("Error in opening files\n");
        return e_failure;
    }

    printf("\nFiles opened successfully\n");

    // Step 2: Check capacity
    if(check_capacity(encInfo) == e_failure)
    {
        printf("Error in checking capacity\n");
        goto failure;
    }

    printf("Capacity checked successfully\n");

    // Step 3: Copy BMP header
    if(copy_bmp_header(encInfo->fptr_src_image,
                       encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error in copying BMP header\n");
        goto failure;
    }

    printf("\nAfter BMP header:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 4: Encode magic string
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Error in encoding magic string\n");
        goto failure;
    }

    printf("\nAfter magic string:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    printf("Secret file extension = %s\n",
       encInfo->extn_secret_file);

    printf("Extension length = %zu\n",
       strlen(encInfo->extn_secret_file));

    // Step 5: Encode extension size
    if(encode_secret_file_extn_size(
        strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("Error in encoding extension size\n");
        goto failure;
    }

    printf("\nAfter extension size:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 6: Encode extension
    if(encode_secret_file_extn(
        encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Error in encoding extension\n");
        goto failure;
    }

    printf("\nAfter extension:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 7: Encode secret file size
    if(encode_secret_file_size(
        encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Error in encoding secret file size\n");
        goto failure;
    }

    printf("\nAfter secret size:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 8: Encode secret file data
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error in encoding secret file data\n");
        goto failure;
    }

    printf("\nAfter secret data:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 9: Copy remaining image data
    if(copy_remaining_img_data(encInfo->fptr_src_image,
                               encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error in copying remaining image data\n");
        goto failure;
    }

    printf("\nAfter remaining image data:\n");
    printf("Source      = %ld\n", ftell(encInfo->fptr_src_image));
    printf("Destination = %ld\n", ftell(encInfo->fptr_stego_image));

    // Step 10: Flush destination file
    if(fflush(encInfo->fptr_stego_image) != 0)
    {
        printf("Error in flushing destination file\n");
        goto failure;
    }

    // Step 11: Close files
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    printf("\nEncoding completed successfully!\n");

    return e_success;

failure:

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_failure;
}