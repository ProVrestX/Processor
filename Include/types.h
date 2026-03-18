#ifndef TYPES
#define TYPES

#include <stdlib.h>
#include "defines.h"

typedef double Stack_element;
typedef int Ram_element;

typedef enum {
    NO_CONDITION = 0,
    EQUAL = 1,
    LESS = 2,
    GREATER = 4,
    LESS_OR_EQUAL = 3,
    GREATER_OR_EQUAL = 5,
    NOT = 6,
    NOT_EQUAL = 7
} Jmp_type;

typedef enum {
    CHAR = 0,
    INT = 1,
    DOUBLE = 2,
    STK_EL = 3
} Type_element;

typedef enum {
    HLT = 0,
    PUSH = 1,
    ADD = 2,
    SUB = 3,
    MUL = 4,
    DIV = 5,
    OUT = 6,
    IN = 7,
    POW = 8,
    SQRT = 9,
    DUMP = 10,
    POP = 11,
    JMP = 12,
    JMPIF = 13,
    CALL = 14,
    RET = 15,
    PUTS = 16,
    MARK = 31
} Cmd;

typedef struct Command {
    Cmd command :5;
    unsigned int stk :1;
    unsigned int reg :1;
    unsigned int ram :1;
} Command;

typedef union Command_byte {
    Command cmd;
    unsigned char byte;
} Command_byte;

typedef enum Type_protect {
    LEFT_DATA = -2,
    LEFT_STRUCT = -1,
    ALL_RIGHT = 0,
    RIGHT_STRUCT = 1,
    RIGHT_DATA = 2,
    HASH = 3
} Type_protect;

typedef struct Info {
    char* name;
    char* file;
    int line;
} Info;

typedef struct Stack_struct {
    int left_protect;
    void* data;
    size_t size_element;
    size_t size;
    size_t compacity;
    ON_DEBUG(Info info);
    unsigned long long hash;
    int right_protect;
} Stack_struct;

typedef struct Ram {
    Ram_element* data;
    size_t size;
} Ram;

typedef struct Marks {
    char **name;
    int *ip;
    size_t size;
    size_t compacity;
} Marks;

typedef struct Spu {
    Stack_struct stack;
    Stack_struct call_stk;
    char **code;
    int ip;
    int* regs;
    Ram* ram;
    ON_DEBUG(Info info);
} Spu;

#endif