#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "types.h"
#include "tools.h"
#include "push_pop.h"
#include "processor.h"
#include "open_file.h"
#include "cdtor.h"

// processor
int processor(Spu *spu, char* name_file) {

    PRINTF(" Processor start\n");
    if(spu == NULL) return 1;

    int len = 0;
    spu->code = (char**)read_file(CHAR, &len, 1, name_file);
    // print_mass(code, 0, len);

    int do_stat = 0;

    while(spu->ip < len){

        do_stat = do_command(spu);

        if(do_stat == 1) return 4;    
        else if(do_stat == -1) break;
        else if(do_stat == -1) break;

    }

    // free(code);
    create_file(spu->stack.data, DOUBLE, spu->stack.size, 0, (char*)"files/programm_out.txt");
  
    return 0;
}

int do_command(Spu *spu) {
    // Cmd command = HLT;

    // if(spu->code[spu->ip][0] == 'M')  command = MARK;
    Command_byte cmd_byte = {};
    cmd_byte.byte = (unsigned char)strtol(spu->code[spu->ip++], NULL, 16);
    Command cmd = cmd_byte.cmd; 

    // printf("comm: %d", command);

    char** code = spu->code; 
    int *regs = spu->regs;
    Stack_struct* stack_struct = &spu->stack;

    int err = 0;
    int arg = 0;
    double num1 = 0, num2 = 0, res = 0;

    PRINTF("prog: %02X\n", cmd.command);
    
    switch(cmd.command) {

        case HLT:
            // create_file(stack_struct->data, 2, stack_struct->size, 0, (char*)"files/programm_out.txt");
            // end_programm(spu, "End programm", 0);
            return -1;

        case PUSH:
            res = get_arg_push(spu, cmd);
            PUSH(res)  
            break;

        case ADD:
            GET_2NUM
            res = num1 + num2;
            PUSH(res)
            break;

        case SUB:
            GET_2NUM
            res = num1 - num2;
            PUSH(res)
            break;

        case MUL:
            GET_2NUM
            res = num1 * num2;
            PUSH(res)
            break;

        case DIV:
            GET_2NUM
            if(num2 < 0.000001) end_programm(spu, "Division by 0\n", 1);
            res = num1 / num2;
            PUSH(res)
            break;

        case OUT:
            stack_pop(stack_struct, &num1, STK_EL, 0);
            printf(" print: %lf\n", num1);
            break;

        case IN:
            PRINTF("Enter num: ");
            scanf("%lf", &num1);
            PRINTF("num = %lf\n", num1);
            PUSH(num1)
            break;

        case POW:
            GET_2NUM
            res = pow(num1, num2);
            PUSH(res)
            break;

        case SQRT:
            GET_1NUM
            if(num1 < -0.0001) end_programm(spu, "Sqrt of negative number", 1);
            res = sqrt(num1);
            PUSH(res)
            break;
            
        case DUMP:
            dump(spu);
            break;

        case POP: {
            int *addr = get_arg_pop(spu, cmd);
            GET_1NUM
            if(addr) *addr = (int)num1;
            break;
        }

        case JMP: {
            GET_2NUM
            stack_push(stack_struct, &num2);
            stack_push(stack_struct, &num1);

            if(code[spu->ip][0] == '-') {
                PRINTF("No jump from %d, pos < 0\n", spu->ip);
                spu->ip++;
            }

            else {
                int ip1 = strtol(code[spu->ip], NULL, 16);

                do_jmp(spu, cmd_byte, (int)num1, (int)num2, ip1);

                if(spu->ip != ip1) 
                    spu->ip++;
            }

            break;
        }

        case CALL: {
            int call_ip = spu->ip + 1;
            stack_push(&spu->call_stk, &call_ip);

            if(code[spu->ip][0] == '-') {
                PRINTF("No call from %d, pos < 0\n", spu->ip);
                spu->ip++;
            }

            else {
                PRINTF("Call to %d from %d\n", (int)strtol(code[spu->ip], NULL, 16), spu->ip);
                spu->ip = strtol(code[spu->ip], NULL, 16);
            }

            break;
        }

        case RET: {
            int ret_ip = 0; 
            stack_pop(&spu->call_stk, &ret_ip, INT, 1);

            if(ret_ip < 0)
                end_programm(spu, "Return to ip < 0\n", 1);
            
            else {
                PRINTF("Return from %d to %d\n", spu->ip, ret_ip);
                spu->ip = ret_ip;
            }

            break;
        }

        case PUTS: {
            int len_str = get_len(code[spu->ip]);
            char symbol[3] = "";
            printf("> ");
            for(int i = 0; i < len_str - 1; i += 2) {
                sprintf(symbol, "%c%c", code[spu->ip][i], code[spu->ip][i + 1]);
                printf("%c", (char)strtol(symbol, NULL, 16));
            }
            printf("\n");
            spu->ip++;

            break;
        }

        default: 
            end_programm(spu, "Unknown command", 1);
            break;
    }

    if(err) return 1;
    return 0;
}

int get_arg_push(Spu *spu, Command cmd){

    char **code = spu->code;
    int *regs = spu->regs;
    int result = 0;

    PRINTF(" Push type: %d, num: ", cmd.stk + cmd.reg * 2 + cmd.ram * 4);

    if(cmd.stk) result += atoi(code[spu->ip++]);
    if(cmd.reg) result += regs[atoi(code[spu->ip++]) - 1];
    if(cmd.ram) result = spu->ram->data[result - 1];

    PRINTF("%d\n", result);
    return result;
}

int* get_arg_pop(Spu *spu, Command cmd){

    char **code = spu->code;
    int *regs = spu->regs;
    double num1 = 0;

    PRINTF(" Pop type: %d, addr: ", cmd.stk + cmd.reg * 2 + cmd.ram * 4);

    if(cmd.stk + cmd.reg + cmd.ram == 0) {
        PRINTF("\n");
        return NULL;
    }

    // int *result = (arg & 4)? spu->ram->data: spu->regs;
    int *result = NULL;
    int ip_add = 0;

    if (cmd.stk) ip_add += atoi(code[spu->ip++]);
    if(cmd.reg) ip_add += (cmd.ram)? regs[atoi(code[spu->ip++]) - 1] : atoi(code[spu->ip++]);

    stack_pop(&spu->stack, &num1, STK_EL, 0);
    PRINTF("%d, num: %d\n", ip_add, (int)num1);

    if (cmd.ram) {

        if(spu->ram->size < ip_add) end_programm(spu, "Ip ram > size ram", 1);

        result = spu->ram->data;
    }
    else result = spu->regs;
    // if(arg & 4) result = spu->ram[result];

    return result + ip_add - 1;
}

void do_jmp(Spu *spu, Command_byte cmd_byte, int num1, int num2, int ip1) {

    PRINTF(" Num1: %d, num2: %d\n", num1, num2);

    switch((Jmp_type)(cmd_byte.byte >> 5)) {

        DO_CONDITIONAL_JMP(NOT_EQUAL, !=);
        DO_CONDITIONAL_JMP(NOT, !=);
        DO_CONDITIONAL_JMP(EQUAL, ==);
        DO_CONDITIONAL_JMP(LESS, <);
        DO_CONDITIONAL_JMP(GREATER, >);
        DO_CONDITIONAL_JMP(LESS_OR_EQUAL, <=);
        DO_CONDITIONAL_JMP(GREATER_OR_EQUAL, >=);

        default:
            printf(" Type jmp: -\n");
            PRINTF(" Jump to %d from %d\n", ip1, spu->ip);
            spu->ip = ip1;
            break;
    }
}