#pragma GCC diagnostic ignored "-Wpointer-arith"
#pragma GCC diagnostic ignored "-Wwrite-strings"

#include <stdio.h>
#include <stdlib.h>

#include "types.h"
#include "tools.h"
#include "cdtor.h"
#include "push_pop.h"
#include "assembler.h"
#include "protect.h"
#include "processor.h"
#include "disasembling.h"

#define STATE err = 
#define CHECK_STATE(text) if(err > 0) end_programm(&spu, (text), 1);

#define SET_INFO(str) spu.info.line = (int)__LINE__;\
                 spu.info.file = (char*)__FILE__;\
                 spu.info.name = (char*)#str;


int main(int argc, char* argv[]) {

    Ram ram = {};
    Spu spu = {.ram = &ram};
    SPU_CTOR(&spu);    

    char* name_file = (char*)malloc(32 * sizeof(char));
    char* name_file_remake = (char*)"files/file_remake.txt";
    int err = 0;

    // printf("%d, %s\n", check_arg(argc, argv, &stack_struct), argv[1]);
    STATE check_arg(argc, argv, name_file);
    CHECK_STATE("./processor.x <name_file>") 
    printf("File input: %s\n", name_file);

    STATE assembler(name_file, name_file_remake);
    CHECK_STATE("Remake file failed") 
    printf("File remake: %s\n", name_file_remake);

    // STATE STACK_CTOR(spu.stack, MIN_STACK_LEN);
    // CHECK_STATE("Init failed") 

    // dump(&stack_struct);

    STATE processor(&spu, name_file_remake);
    CHECK_STATE("Do programm failed"); 

    // dump(&spu);

    dtor(&spu);

    disassembling("files/file_remake.txt", "files/file_disassembling.txt");

    printf("\nFinish\n");
    return 0;
}




