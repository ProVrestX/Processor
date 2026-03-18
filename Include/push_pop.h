#ifndef PUSH_POP
#define PUSH_POP

#include "types.h"

int stack_push(Stack_struct*, void*);
int stack_pop(Stack_struct* stack_struct, void* number, Type_element type_num, int pop);
int change_compacity(Stack_struct*);

#endif