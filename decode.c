#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

char read_byte_string(char ch,char *buffer)
{
     for(int i=7;i>=0;i--)
    {
        buffer[i]=(buffer[i]&(1));
        ch=ch|buffer[i];
        if(i>=1){
            ch=ch<<1;
        }
    }
    return ch;
}
int read_byte_int(int ch,char *buffer)
{
    for(int i=31;i>=0;i--)
    {
        buffer[i]=(buffer[i]&(1));
        ch=ch|buffer[i];
        if(i>=1){
            ch=ch<<1;
        }
    }
    return ch;
}
Status do_decode(char *argv[])
{
    FILE *fp=fopen(argv[2],"r");
    fseek(fp,54,SEEK_SET);
    char magicstring_[2]={0};

    //reading magic string
    for(int i=0;i<2;i++)
    {
        char buffer[8];
        fread(buffer,1,8,fp);
        magicstring_[i]=read_byte_string(magicstring_[i],buffer);
    }
   
    printf("%c",magicstring_[0]);
    printf("%c",magicstring_[1]);
    
    //reading extension size
    char ext_buffer[32];
    int extension_size=0;
    fread(ext_buffer,32,1,fp);
    extension_size=read_byte_int(extension_size,ext_buffer);
    printf("%d",extension_size);
    
    //Reading extension data
    char extension_data[extension_size];
    for(int i=0;i<extension_size;i++)
    {
        extension_data[i]=0;
        char buffer[8];
        fread(buffer,1,8,fp);
        extension_data[i]=read_byte_string(extension_data[i],buffer);
    }

    char decoded_file_name[]="decoded_secret_file"; //keeping standard file name
    char new[strlen(decoded_file_name)+extension_size+1];
    int k=0;
    for(int i=0;i<strlen(decoded_file_name);i++)
    {
        new[k]=decoded_file_name[i];
        k++;
    }
    for(int i=0;i<extension_size;i++)
    {
        new[k]=extension_data[i];
        k++;
    }
    new[k]='\0';
    FILE *fpt=fopen(new,"w");
    
    
    for(int i=0;i<extension_size;i++)
    {
        printf("%c",extension_data[i]);
    }
    
    char data_buffer[32];
    int data_size=0;
    fread(data_buffer,32,1,fp);
    data_size=read_byte_int(data_size,data_buffer);
    printf("%d",data_size);
    

    char secret_data[data_size];
    for(int i=0;i<data_size;i++)
    {
        secret_data[i]=0;
        char buffer[8];
        fread(buffer,8,1,fp);
        secret_data[i]=read_byte_string(secret_data[i],buffer);
    }
    for(int i=0;i<data_size;i++)
    {
        printf("%c",secret_data[i]);
    }
    fwrite(secret_data,data_size,1,fpt);
    fclose(fpt);
    fclose(fp);
    return e_success;

}