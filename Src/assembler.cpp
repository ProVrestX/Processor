#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "types.h"
#include "tools.h"
#include "push_pop.h"
#include "assembler.h"
#include "open_file.h"
#include "cdtor.h"

#define STATE err = 

#define CHECK_STATE(text) if(err) end_programm(stack_struct, text);

//assembler
int assembler(char* name_file_in, char* name_file_out) {

    PRINTF(" Assembling start\n");

    int len = 0;

    char** mass_in = (char**)read_file(CHAR, &len, 0, name_file_in);
    size_t mass_in_0 = (size_t)(mass_in);

    char** code = (char**)calloc(len * 2, sizeof(char*));
    size_t code_0 = (size_t)code;

    for(int ip = 0; ip < len * 2; ip++) 
        code[ip] = (char*)calloc(8, sizeof(char));
    // for(int i = 0; i < len; i++) printf("%s ", mass_in[i]); printf("\n");
    
    
    Command cmd = {};
    char word_in[256];
    int cnt_arg = 0;

    Marks marks = {};
    Marks marks_jmp = {};
    marks_ctor(&marks, MIN_MARKS_LEN);
    marks_ctor(&marks_jmp, MIN_MARKS_LEN);

    for(int ip = 0; (size_t)mass_in - mass_in_0 < len * sizeof(size_t); ) {

        cmd = {};
        cmd.command = get_cmd(*(mass_in++));
        // printf("ip= %ld\tcmd: %d\n", (size_t)mass_in - mass_in_0, cmd.command);

        if(cmd.command == MARK) {
            
            add_mark(&marks, *(mass_in - 1), (int)((size_t)code - code_0) / sizeof(size_t), 0);
        }

        else {

            switch(cmd.command) {

                case PUSH: 
                    check_code_arg(&cmd, *(mass_in++), &code); 
                    break;

                case POP: 
                    check_code_arg(&cmd, *(mass_in++), &code); 
                    if(cmd.ram + cmd.reg + cmd.stk == 0) *(mass_in--);

                    break;

                case JMP: 
                    sprintf(*(code++), "%02X", cmd.command);

                    create_mark_for_jmp(&code, code_0, &mass_in, &marks_jmp);

                    break;

                case CALL:
                    sprintf(*(code++), "%02X", cmd.command);

                    create_mark_for_jmp(&code, code_0, &mass_in, &marks_jmp);

                    break;

                case JMPIF: {
                    Command_byte cmd_byte = {JMP};
                    check_jmp_type(&cmd_byte, *(mass_in - 1) + 1);

                    sprintf(*(code++), "%02X", cmd_byte.byte);

                    create_mark_for_jmp(&code, code_0, &mass_in, &marks_jmp);

                    break;
                }

                case PUTS: 
                    sprintf(*(code++), "%02X", cmd.command);
                    get_string(*(code++), *(mass_in++));
                    break;

                default: 
                    sprintf(*(code++), "0%X", cmd.command);
                    break;
            }
        }
    }

    int len_code = ((size_t)code - code_0) / sizeof(size_t);

    // print_mass(marks.name, 0, marks.size);
    // print_mass(marks.ip, 1, marks.size);
    // print_mass(marks_jmp.name, 0, marks_jmp.size);
    // print_mass(marks_jmp.ip, 1, marks_jmp.size);

    for(int i = 0; i < marks_jmp.size; i++) {

        int ip_mark = check_marks(marks_jmp.name[i], marks);
        if(ip_mark < 0) end_programm(NULL, "Mark no found", 1);
        printf("ip mark: %d\n", ip_mark);

        sprintf(*(char**)(code_0 + marks_jmp.ip[i] * sizeof(size_t)), "%X", marks.ip[ip_mark]);
    }

    create_file((char**)code_0, CHAR, len_code, 1, name_file_out); 

    free(marks.name);
    free(marks.ip);
    free((char**)mass_in_0);
    free((char**)code_0);

    PRINTF(" Assembling success\n");
    return 0;
}

Cmd get_cmd(char *cmd) {
    // printf("cmd: %s\n", cmd);
    const int cnt_command = 17;
    const char* commands[cnt_command] = \
        {"hlt", "push", "add", "sub", "mul", "div", "out", "in", "pow", "sqrt", "dump", "pop", "jmp", "jmp", "call", "ret", "puts"};

    for(int comm_chk = 0; comm_chk < cnt_command; comm_chk++) 
        if(compare_str(cmd, commands[comm_chk]) == 1) return (Cmd)comm_chk;

    if((cmd + get_len(cmd) - 1) == strchr(cmd, ':'))
        return MARK;
    
    if(cmd[0] == 'j') {
        return JMPIF;
    }

    end_programm(NULL, "Unknown command", 1);
    return HLT;
}

void check_code_arg(Command *cmd, char *mass_in, char ***code) { 

    // printf("%s\n", mass_in);
    char* pos_plus = NULL;
    Command_byte cmd_byte = {};

    if(*mass_in == '[') {
        if(mass_in[get_len(mass_in) - 1] == ']')
            cmd->ram = 1;
        mass_in++;
    }

    if((pos_plus = strchr(mass_in, '+')) != NULL) {
        
        cmd->reg = 1;
        cmd->stk = 1;

        cmd_byte = {*cmd};
        sprintf(*((*code)++), "%02X", cmd_byte.byte);

        sprintf(*((*code)++), "%d", atoi(pos_plus + 1));

        sprintf(*((*code)++), "%02d", *mass_in - 'a' + 1);
    }

    else if(isdigit(*mass_in) || *mass_in == '-') {
        
        cmd->stk = 1;

        cmd_byte = {*cmd};
        sprintf(*((*code)++), "%02X", cmd_byte.byte);

        sprintf(*((*code)++), "%d", atoi(mass_in));
    }

    else if(mass_in[1] == 'x') {

        cmd->reg = 1;

        cmd_byte = {*cmd};
        sprintf(*((*code)++), "%02X", cmd_byte.byte);

        sprintf(*((*code)++), "%02d", *mass_in - 'a' + 1);
    }

    else {
        cmd_byte = {*cmd};
        sprintf(*((*code)++), "%02X", cmd_byte.byte);
        // printf("byte: %d\n", cmd_byte.byte);
    }
    // printf("cmd_byte: %d, %d, %d, %d\n", cmd->ram, cmd->reg, cmd->stk, (int)cmd->command);
}

int add_mark(Marks *marks, char *mark, int ip, int is_jmp) {

    strcpy(marks->name[marks->size], mark);

    if(is_jmp == 0){
        if(marks->name[marks->size][get_len(marks->name[marks->size]) - 1] != ':') return 1;

        marks->name[marks->size][get_len(marks->name[marks->size]) - 1] = '\0';
    }

    marks->ip[marks->size++] = ip;

    if(marks->size == marks->compacity) marks_ctor(marks, marks->compacity * 2);

    return 0;
}

void check_jmp_type(Command_byte *cmd_byte, char *mass) {
    // printf("%s\n", mass);
    for(int pos = 0; mass[pos] != 0; pos++) {
        switch(mass[pos]) {

            ADD_TYPE_TO_JMP('n', NOT);
            ADD_TYPE_TO_JMP('e', EQUAL);
            ADD_TYPE_TO_JMP('l', LESS);
            ADD_TYPE_TO_JMP('g', GREATER);

            default:
                end_programm(NULL, "jmp no defined", 1);
                break;
        }
    }
    return;
}

void create_mark_for_jmp(char ***code, size_t code_0, char ***mass_in, Marks *marks_jmp) {

    if(isalpha(***mass_in)) {
        add_mark(marks_jmp, *((*mass_in)++), (int)((size_t)(*code) - code_0) / sizeof(size_t), 1);
        (*code)++;
    }

    else 
        sprintf(*((*code)++), "%s", *((*mass_in)++)); 
    
    return;
}
