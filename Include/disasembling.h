#ifndef DISASSEMBLING
#define DISASSEMBLING

#include <stdio.h>
#include "types.h"

void disassembling(char* name_file_in, char* name_file_out);
Command get_command(char *cmd_in);
void add_arg(char **mass_in, int *ip, Command cmd, FILE *file_out);
void add_jmp_type(Command cmd, FILE *file_out);

#endif