#ifndef PROCESSOR
#define PROCESSOR

#include <stdio.h>
#include "types.h"

#define CHECK if(!err) err=

#define GET_1NUM CHECK stack_pop(stack_struct, &num1, STK_EL, 1);

#define GET_2NUM CHECK stack_pop(stack_struct, &num1, STK_EL, 1); \
                       stack_pop(stack_struct, &num2, STK_EL, 1);

#define PUSH(num) CHECK stack_push(stack_struct, &num);



int processor(Spu*, char*);

// int do_command(Command, char**, int*, Stack_struct*);
int do_command(Spu *spu) ;
int get_arg_push(Spu *spu, Command cmd);
int* get_arg_pop(Spu *spu, Command cmd);
void do_jmp(Spu *spu, Command_byte cmd_byte, int num1, int num2, int ip1);

#endif