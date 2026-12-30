#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include <string.h>

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
        return e_encode;
    else if(strcmp(argv[1],"-d")==0)
        return e_decode;
    else
        return e_unsupported;

}

int main(int argc , char *argv[])
{
    // FIX: Check if at least one argument is passed (argc >= 2)
    if (argc < 2) 
    {
        printf("ERROR: Argument missing.\n");
        printf("Usage:\n");
        printf("For Encoding: ./a.out -e <secret_file> <source_file> [output_file]\n");
        printf("For Decoding: ./a.out -d <encoded_file>\n");
        return 1;
    }
    OperationType res = check_operation_type(argv);

    if(res == e_encode)
    {

        // do_encode
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Encoding is selected and validated\n");
            if(do_encoding(&encInfo) == e_success)
            {
                printf("Encoding is completed");
            }
            else
            {
                printf("Encoding is failed");
            }
        }
        else
        {
            printf("Encoding validation is a failure");
        }
    }
    else if(res == e_decode)
    {
        //DECODE dec_info;
        if(do_decode(argv)==e_success)
        {
            printf("\nDecoding is completed");
        }else
        {
            printf("\nDecoding is Failed");
        }
    }
    else
    {
        printf("ERROR : INCORRECT ARGUMENT \n");// Print error
        //exit(0);
    }
}
