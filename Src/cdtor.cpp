#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "tools.h"
#include "cdtor.h"
#include "protect.h"

int stack_ctor(Stack_struct* stack_struct, size_t size_stack, const char* name_stack, const char* file_stack, int line_stack) {

    NO_DEBUG(PRINTF("\n Init stack %ld\n", size_stack)); 
    ON_DEBUG(PRINTF("\n Init stack %ld [Stack: %s (%p), File: %s, Line: %d]\n", size_stack, name_stack, stack_struct, file_stack, line_stack)); 

    ON_DEBUG(stack_struct->info.name = (char*)name_stack);
    ON_DEBUG(stack_struct->info.file = (char*)file_stack);
    ON_DEBUG(stack_struct->info.line = line_stack);

    // dump(stack_struct);

    if(stack_struct->data) {
        stack_struct->data -= stack_struct->size_element;
        stack_struct->data = realloc(stack_struct->data, (size_stack + 2) * stack_struct->size_element);
    }

    else 
        stack_struct->data = malloc((size_stack + 2) * stack_struct->size_element);

    if(stack_struct->data == NULL) { printf("Err realloc\n"); return 1;}

    // printf("Size: %ld, %ld\n", sizeof(stack_struct->data), sizeof(stack_struct->data[0]));
    stack_struct->data += stack_struct->size_element;

    stack_struct->compacity = size_stack;

    // stack_struct->data[-1] = 0xAAAA;
    memset(GET_STK_ELEM(stack_struct, -1), 0xAAAA, stack_struct->size_element);
    memset(GET_STK_ELEM(stack_struct, stack_struct->size), 0, stack_struct->size_element);
    memset(GET_STK_ELEM(stack_struct, stack_struct->compacity), 0xFFFF, stack_struct->size_element);
    // stack_struct->data[stack_struct->size] = 0;
    // stack_struct->data[stack_struct->compacity] = 0xFFFF;
    // printf("%x %x\n", (int)stack_struct->data[-1], (int)stack_struct->data[stack_struct->compacity]);


    return 0;
}

/*
int ram_ctor(Ram* ram, size_t size_ram, const char* name_ram, const char* file_ram, int line_ram) {

    NO_DEBUG(PRINTF("\n Init ram %ld\n", size_ram)); 
    ON_DEBUG(PRINTF("\n Init ram %ld [Ram: %s (%p), File: %s, Line: %d]\n", size_ram, name_ram, ram, file_ram, line_ram)); 

    ON_DEBUG(ram->info.name = (char*)name_ram);
    ON_DEBUG(ram->info.file = (char*)file_ram);
    ON_DEBUG(ram->info.line = line_ram);

    ram->data = (Ram_element*)realloc(ram->data, size_ram * sizeof(Ram_element));
    if(ram->data == NULL) { printf("Err realloc\n"); return 1;}

    ram->compacity = size_ram;

    return 0;
}*/

int marks_ctor(Marks* marks, size_t size_marks) {

    marks->name = (char**)realloc(marks->name, size_marks * sizeof(char*));
    for(int i = marks->compacity; i < size_marks; i++) marks->name[i] = (char*)calloc(8, sizeof(char));

    marks->ip = (int*)realloc(marks->ip, size_marks * sizeof(int));
    
    if(marks->name == NULL) { printf("Err realloc\n"); return 1;}
    if(marks->ip == NULL) { printf("Err realloc\n"); return 1;}

    marks->compacity = size_marks;

    return 0;
}

int spu_ctor(Spu *spu, const char* name_spu, const char* file_spu, int line_spu) {

    ON_DEBUG(spu->info.name = (char*)name_spu);
    ON_DEBUG(spu->info.file = (char*)file_spu);
    ON_DEBUG(spu->info.line = line_spu);

    spu->stack = {};
    spu->stack.size_element = sizeof(Stack_element);
    STACK_CTOR(&spu->stack, MIN_STACK_LEN);

    spu->call_stk = {};
    spu->call_stk.size_element = sizeof(int);
    STACK_CTOR(&spu->call_stk, MIN_STACK_LEN);

    // *spu->ram = {};
    // RAM_CTOR(spu->ram, MIN_RAM_LEN);


    spu->ip = 0;
    spu->code = NULL;
    spu->ram->size = 16;
    spu->ram->data = (int*)calloc(spu->ram->size, sizeof(int));
    spu->regs = (int*)calloc(26, sizeof(int));

    return 0;
}

void dtor(Spu *spu) {
    PRINTF(" Dtor\n");

    if(GET_STK_ELEM((&(spu->call_stk)), -1)) free(GET_STK_ELEM((&(spu->stack)), -1));
    spu->stack.size = 0;
    spu->stack.compacity = 0;
    spu->stack.hash = 0;

    if(GET_STK_ELEM((&(spu->call_stk)), -1)) free(GET_STK_ELEM((&(spu->call_stk)), -1));
    spu->call_stk.size = 0;
    spu->call_stk.compacity = 0;    
    spu->call_stk.hash = 0;
    
    ON_DEBUG(spu->stack.info.name = NULL);
    ON_DEBUG(spu->stack.info.file = NULL);
    ON_DEBUG(spu->stack.info.line = 0);

    ON_DEBUG(spu->info.name = NULL);
    ON_DEBUG(spu->info.file = NULL);
    ON_DEBUG(spu->info.line = 0);

    spu->ip = 0;
    if(spu->code) free(spu->code);
    for(int i = 0; i < 26; i++) spu->regs[i] = 0; 

    if(spu->ram->data) free(spu->ram->data);
    spu->ram->size = 0;

    // dump(spu);
    return ;
}