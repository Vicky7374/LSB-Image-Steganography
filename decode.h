#ifndef DECODE_H
#define DECODE_H
#include "types.h"

typedef struct decode_
{
   // FILE *srcimg_ptr;
   char magicstring_[2];
}DECODE;

Status do_decode(char **);
char read_byte_string(char ch,char *buffer);
int read_byte_int(int ch,char *buffer);

#endif
