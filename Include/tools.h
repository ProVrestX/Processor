#ifndef TOOLS
#define TOOLS

#include "types.h"
#include <defines.h>

// int get_words(char***, char*);
int end_programm(Spu *spu, const char* exit_text, int ext_code);
int check_arg(int, char**, char*);
int dump(Spu*);
u_int64_t get_hash(Stack_struct*, int);
int compare_str(char*, const char*);
int compare_num(double, double);
int increase_mass(void*, int, int);
void* increase_mass_gl(void* mass, int size, int new_len);
int check_marks(char *mark, Marks marks);
int get_len(char* str);
void print_mass(void* mass, int type, int len);
int get_string(char *str_out, char *str_in);


#endif