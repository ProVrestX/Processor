#ifndef CDTOR
#define CDTOR

#include "types.h"

int stack_ctor(Stack_struct*, size_t, const char*, const char*, int);
// int ram_ctor(Ram* ram, size_t size_ram, const char* name_ram, const char* file_ram, int line_ram);
int marks_ctor(Marks* marks, size_t size_marks);
int spu_ctor(Spu *spu, const char* name_spu, const char* file_spu, int line_spu);
void dtor(Spu *spu);

#endif