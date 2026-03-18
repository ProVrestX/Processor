#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "types.h"
#include "tools.h"
#include "defines.h"
#include "open_file.h"
#include "disasembling.h"

void disassembling(char* name_file_in, char* name_file_out) {

    int len = 0;

    char** mass_in = (char**)read_file(CHAR, &len, 1, name_file_in);

    FILE *file_out = fopen(name_file_out, "w");

    Command cmd = {};

    for(int ip = 0; ip < len; ip) {

        cmd = get_command(mass_in[ip++]);
        // printf("ip: %d, cmd: %d, %d, %d, %d\n", ip - 1, cmd.command, cmd.stk, cmd.reg, cmd.ram);

        switch(cmd.command) {

            ADD_COMMAND_TO_FILE(HLT, "hlt");
            ADD_COMMAND_TO_FILE(ADD, "add");
            ADD_COMMAND_TO_FILE(SUB, "sub");
            ADD_COMMAND_TO_FILE(MUL, "mul");
            ADD_COMMAND_TO_FILE(DIV, "div");
            ADD_COMMAND_TO_FILE(OUT, "out");
            ADD_COMMAND_TO_FILE(IN, "in");
            ADD_COMMAND_TO_FILE(POW, "pow");
            ADD_COMMAND_TO_FILE(SQRT, "sqrt");
            ADD_COMMAND_TO_FILE(DUMP, "dump");
            ADD_COMMAND_TO_FILE(RET, "ret");

            case PUSH:
                fprintf(file_out, "push ");

                add_arg(mass_in, &ip, cmd, file_out);

                break;

            case POP:
                fprintf(file_out, "pop ");

                add_arg(mass_in, &ip, cmd, file_out);
                
                break;

            case JMP:
                fprintf(file_out, "j");

                add_jmp_type(cmd, file_out);

                fprintf(file_out, "%d\n", (int)strtol(mass_in[ip++], NULL, 16));
                break;
            
            case CALL:
                fprintf(file_out, "call ");

                fprintf(file_out, "%d\n", (int)strtol(mass_in[ip++], NULL, 16));
                break;

            case PUTS:
                fprintf(file_out, "puts \"");
                // printf("%s\n", mass_in[ip]);

                for(int pos = 0; mass_in[ip][pos] != 0; pos += 2) {
                    // printf("%d %d\n", mass_in[ip][pos] - '0', mass_in[ip][pos + 1] - '0');
                    fprintf(file_out, "%c", (mass_in[ip][pos] - '0') * 16 + (mass_in[ip][pos + 1] - '0'));
                }

                fprintf(file_out, "\"\n");
                ip++;
                
                break;

            default:
                break;
        }
    }

    fclose(file_out);
    free(mass_in);
}

Command get_command(char *cmd_in) {
    Command_byte cmd = {};
    cmd.byte = strtol(cmd_in, NULL, 16);
    return cmd.cmd;
}

void add_arg(char **mass_in, int *ip, Command cmd, FILE *file_out) {

    if(cmd.ram) {
        fprintf(file_out, "[");
    }

    if(cmd.reg && cmd.stk) {
        fprintf(file_out, "%cx+", (int)strtol(mass_in[*ip + 1], NULL, 16) + 'a' - 1);
        fprintf(file_out, "%d", atoi(mass_in[*ip]));
        (*ip)+=2;
    }

    else if(cmd.reg) {
        fprintf(file_out, "%cx", (int)strtol(mass_in[(*ip)++], NULL, 16) + 'a' - 1);
    }

    else if(cmd.stk) {
        fprintf(file_out, "%d", atoi(mass_in[(*ip)++]));
    }

    if(cmd.ram) {
        fprintf(file_out, "]");
    }

    fprintf(file_out, "\n");
    return;
}

void add_jmp_type(Command cmd, FILE *file_out) {

    Command_byte cmd_byte;
    cmd_byte.cmd = cmd;

    switch((Jmp_type)(cmd_byte.byte >> 5)) {

        ADD_JMP_TYPE(NOT_EQUAL, "ne");
        ADD_JMP_TYPE(EQUAL, "e");
        ADD_JMP_TYPE(LESS, "l");
        ADD_JMP_TYPE(LESS_OR_EQUAL, "le");
        ADD_JMP_TYPE(GREATER, "g");
        ADD_JMP_TYPE(GREATER_OR_EQUAL, "ge");
        ADD_JMP_TYPE(NO_CONDITION, "mp");

    }

    return;
}