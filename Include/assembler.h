#ifndef ASSEMBLER
#define ASSEMBLER

#include "types.h"

int assembler(char*, char*);
Cmd get_cmd(char *cmd);
void check_code_arg(Command *cmd, char *mass_in, char ***code);
int add_mark(Marks *marks, char *mark, int ip, int is_jmp);
void check_jmp_type(Command_byte *cmd_byte, char *mass);
void create_mark_for_jmp(char ***code, size_t code_0, char ***mass_in, Marks *marks_jmp);

#endif