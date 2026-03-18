#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "tools.h"
#include "cdtor.h"
#include "push_pop.h"

int stack_push(Stack_struct* stack_struct, void *number) {
    
    if(stack_struct->size < 0 || stack_struct->size >= stack_struct->compacity) return 1;

    // *(stack_struct->data + stack_struct->size) = number;
    memcpy(GET_STK_ELEM(stack_struct, stack_struct->size), number, stack_struct->size_element);
    
    stack_struct->size++;

    change_compacity(stack_struct);
    get_hash(stack_struct, 1);

    return 0;
}

int stack_pop(Stack_struct* stack_struct, void* number, Type_element type_num, int pop) {
    if(stack_struct->size <= 0) return 1;

    switch(type_num) {

        POP_ELEM_WITH_TYPE(CHAR, char);
        POP_ELEM_WITH_TYPE(INT, int);
        POP_ELEM_WITH_TYPE(DOUBLE, double);
        POP_ELEM_WITH_TYPE(STK_EL, Stack_element);

        default:
            end_programm(NULL, "Unknown type elem", 1);
            break;
    }
    
    if(pop) {
        // *(stack_struct->data + stack_struct->size - 1) = 0;
        memset(GET_STK_ELEM(stack_struct, (stack_struct->size - 1)), 0, stack_struct->size_element);
        stack_struct->size--;
    }

    change_compacity(stack_struct);
    get_hash(stack_struct, pop);        

    return 0;
}

int change_compacity(Stack_struct* stack_struct){
    
    if(stack_struct->size == 0 && stack_struct->compacity > MIN_STACK_LEN) {

        if( STACK_CTOR(stack_struct, MIN_STACK_LEN) ) return 1;
    }
    
    else if(stack_struct->size >= stack_struct->compacity) {

        if( STACK_CTOR(stack_struct, stack_struct->compacity * 2) ) return 1;
    }

    else if(stack_struct->compacity > MIN_STACK_LEN && stack_struct->compacity / stack_struct->size >= 4) {

        if( STACK_CTOR(stack_struct, stack_struct->compacity / 2) ) return 1;
    }

    return 0;
}