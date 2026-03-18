#ifndef DEFINES
#define DEFINES

#define DEBUG

#ifdef DEBUG
    #define ON_DEBUG(code) code
    #define NO_DEBUG(code) 

    #define PRINT

    #ifdef PRINT
        #define PRINTF printf
    #else
        #define PRINTF 
    #endif
#else
    #define PRINTF 
    #define ON_DEBUG(code)
    #define NO_DEBUG(code) code
#endif

#define STACK_CTOR(stack_struct, size) \
    stack_ctor(stack_struct, size, #stack_struct, __FILE__, __LINE__)

#define SPU_CTOR(spu) \
    spu_ctor(spu, #spu, __FILE__, __LINE__)

#define IS_NULL < 0.000001

#define MIN_STACK_LEN 8
#define MIN_RAM_LEN 16
#define MIN_MARKS_LEN 8

#define ADD_TYPE_TO_JMP(case_if, type_jmp) \
    case case_if: \
        cmd_byte->byte |= (unsigned char)(type_jmp << 5); \
        break;
    
#define DO_CONDITIONAL_JMP(case_if, compare) \
    case case_if: \
        PRINTF(" Type jmp: %s\n", #compare); \
        if(num1 compare num2) { \
            PRINTF(" Jump to %d from %d\n", ip1, spu->ip); \
            spu->ip = ip1; \
        } \
        else \
            PRINTF("No jump from %d to %d\n", spu->ip, ip1); \
        break;

#define ADD_COMMAND_TO_FILE(case_if, cmd) \
    case case_if: \
        fprintf(file_out, "%s\n", cmd); \
        break;

#define ADD_JMP_TYPE(case_if, type_jmp) \
    case case_if: \
        fprintf(file_out, "%s ", type_jmp); \
        break;

#define GET_STK_ELEM(stk, ip) \
    stk->data + ip * stk->size_element

#define POP_ELEM_WITH_TYPE(case_if, type_elem) \
    case case_if: \
        *(type_elem*)number = *(type_elem*)(GET_STK_ELEM(stack_struct, (stack_struct->size - 1))); \
        break;


#endif