#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

/* Function Definitions */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    return width * height * 3;
}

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

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    int size_src_image = get_image_size_for_bmp(encInfo->fptr_src_image);

    fseek(encInfo->fptr_secret, 0, SEEK_END);
    long size_secret_file = ftell(encInfo->fptr_secret); // Changed to long to match struct
    encInfo->size_secret_file = size_secret_file;
    
    // Rewind so it is ready for reading later
    rewind(encInfo->fptr_secret);

    int data_size = strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + size_secret_file;

    if(data_size * 8 < size_src_image)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

int check_extension_fun(char *argv[])
{
    if(argv[2] == NULL)
    {
        printf("\nSECRET FILE NAME NOT PRESENT\n");
        exit(FAILURE);
    }
    int len = strlen(argv[2]);
    if(len < 3)
    {
        printf("\nINVALID SECRET FILE NAME\n");
        exit(FAILURE);
    }
    if(!(argv[2][len-2] == '.' || argv[2][len-3] == '.' || argv[2][len-4] == '.' || argv[2][len-5] == '.' ))
    {
        printf("\nINVALID SECRET FILE NAME\n");
        exit(FAILURE);
    }
    return 1;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(check_extension_fun(argv))
    {
        int len = strlen(argv[2]);
        int flag = 0, k = 0;
        //encInfo->secret_fname = malloc(len * sizeof(char) + 1);
        encInfo->secret_fname =argv[2];
        //strcpy(encInfo->secret_fname, argv[2]);
        
        for(int i = 0; i < len; i++)
        {
            if(argv[2][i] == '.' || flag == 1)
            {
                // Ensure we don't overflow the MAX_FILE_SUFFIX buffer defined in encode.h
                //if (k < MAX_FILE_SUFFIX - 1) { 
                    encInfo->extn_secret_file[k] = argv[2][i];
                    k++;
               // }
                flag = 1;
            }
        }
        //  Add null terminator
        encInfo->extn_secret_file[k] = '\0';
    }

    if(argv[3] != NULL && strstr(argv[3], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[3];
    }
    else
    {
        printf("NOT CORRECT SOURCE FILE NAME\n");
        return e_failure;
    }

    if(argv[4] != NULL)
    { 
        if(strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("ERROR : NOT CORRECT FORMAT FILE NAME\n");
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);
    char arr[54];
    fread(arr, 54, 1, fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);
    return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(magic_string, strlen(magic_string), encInfo);
    return e_success;
}

Status encode_size_extn(EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image(strlen(encInfo->extn_secret_file), arr);
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    encode_string_to_image(file_extn, strlen(file_extn), encInfo);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image(encInfo->size_secret_file, arr);
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char str[encInfo->size_secret_file + 1];  // why i am not understanding
    rewind(encInfo->fptr_secret);
    fread(str, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    
    encode_string_to_image(str, encInfo->size_secret_file, encInfo);

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf("OPEN FILE IS COMPLETED\n");
    }
    else
    {
        printf("FILE OPENING FAILURE\n");
        return e_failure;
    }

    if(check_capacity(encInfo) == e_success)
    {
        printf("Capacity Checking Success\n");
    }
    else
    {
        printf("Capacity Checking Failure\n");
        return e_failure;
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("Copy header completed\n");
    }
    else return e_failure;

    if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
    {
        printf("Magic String encode done\n");
    }
    else return e_failure;

    if(encode_size_extn(encInfo) == e_success)
    {
        printf("Size of secret file extension encode done\n");
    }
    else return e_failure;

    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
    {
        printf("Secret file extension encode done\n");
    }
    else return e_failure;

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
    {
        printf("Secret File Size encode done\n");
    }
    else return e_failure;

    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf("Secret data encode done\n");
    }
    else return e_failure;

    copy_remaining_img_data(encInfo);
    close_all_the_files(encInfo);
    
    return e_success;
}

void copy_remaining_img_data(EncodeInfo *encInfo)
{
    char buffer[1000];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), encInfo->fptr_src_image)) > 0) {
        fwrite(buffer, 1, bytes_read, encInfo->fptr_stego_image);
    }
}

void encode_string_to_image(char *str, int size, EncodeInfo *encInfo)
{
    char arr[8];
    for(int i = 0; i < size ; i++)
    {
        fread(arr, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(str[i], arr);
        fwrite(arr, 8, 1, encInfo->fptr_stego_image);
    }
}

void encode_byte_to_lsb(char ch, char *arr)
{
    for(int i = 0; i < 8; i++)
    {
        //Extract bit safely and apply it to the LSB
        arr[i] = (arr[i] & (~1)) | ((ch >> i) & 1);
    }
}

void encode_int_to_image(int size, char *arr)
{
    for(int i = 0; i < 32; i++)
    {
        //Shift the 32-bit integer, extract the 1st bit, and safely mask it into the char array
        arr[i] = (arr[i] & (~1)) | ((size >> i) & 1);
    }
}

void close_all_the_files(EncodeInfo *encInfo)
{
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_stego_image);
}
