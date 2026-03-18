#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "types.h"
#include "tools.h"
#include "push_pop.h"
#include "cdtor.h"

int end_programm(Spu *spu, const char* exit_text, int ext_code) {
    printf("%s\n", exit_text);
    if(spu != NULL) dtor(spu);
    exit(ext_code);
}

int check_arg(int argc, char** argv, char* name_file) {
    if(argc == 1) memcpy(name_file, "files/file_in.txt", 18);
    else memcpy(name_file, *(argv + 1), 32);

    return 0;
}

int dump(Spu *spu) {

    Stack_struct *stack_struct = &spu->stack;
    Ram* ram = spu->ram;
    int size = 0;

    NO_DEBUG(printf("No DEBUG\n"));

    ON_DEBUG(
        printf("\nDump\n");
        printf(" Scu:\n");
        printf("Name: %s (%p)\nFile: %s\nLine: %d\n", spu->info.name, spu, spu->info.file, spu->info.line);

        printf("Regs:");
        for(int pos = 0; pos < 26; pos++){
            printf(" %d", spu->regs[pos]);
        }

        printf("\n\n Stack:\n");
        printf("Name: %s (%p)\nFile: %s\nLine: %d\n", stack_struct->info.name, stack_struct, stack_struct->info.file, stack_struct->info.line);
        printf("Size: %ld\nCompacity: %ld\n", stack_struct->size, stack_struct->compacity);
        printf("Hash: %llx\n", stack_struct->hash);

        size = stack_struct->size;

        printf(" Data: \n");

        for(int pos = 0; pos < size; pos++){
            printf("*[%d]: %lf\n", pos, *(Stack_element*)(GET_STK_ELEM(stack_struct, pos)));
        }

        printf("\n Ram:\n");
        printf("Size: %ld\n", ram->size);

        size = ram->size;
        int len_line = sqrt(MIN_RAM_LEN);

        printf(" Data: \n");

        for(int line = 0; line < size; line += len_line){
            printf("\t");
            for(int pos = 0; pos < len_line; pos++)
                printf(" %d", ram->data[line + pos]);
            printf("\r*[%d]:", line);
            printf("\n");
        }

        printf("End dump\n\n");
    );

    return 0;
}

u_int64_t get_hash(Stack_struct* stack_struct, int write) {

    if(stack_struct->size == 0) {

        if(write) stack_struct->hash = 0;
        return 0;
    }

    u_int64_t hash = 5381;

    for(int data_pos = 0; data_pos < stack_struct->size; data_pos++) {

        hash = ((hash << 5) + hash) + *(int*)(GET_STK_ELEM(stack_struct, data_pos));
    }

    if(write) stack_struct->hash = hash;

    return hash;
}

int compare_str(char* str1, const char* str2){

    if(str1 == NULL) return 0;

    for(int pos = 0; 1; pos++){

        if(str1[pos] != str2[pos]) return 0;
        if(str1[pos] == 0) return 1;
    }

}

int compare_num(double num1, double num2) {
    if((fabs(num1) - fabs(num2)) IS_NULL) return 1;
    return 0;
}

int increase_mass(void* mass, int type, int new_size){

    if(mass == NULL) return 1;
    // printf("Increase mass\n");
    
    if(type == 0) {
        // printf("char\n");
        *(char***)mass = (char**)realloc(*(char***)mass, new_size * sizeof(char*));
    }

    else if(type == 1) {
        // printf("int\n");
        *(int**)mass = (int*)realloc(*(int**)mass, new_size * sizeof(int));
    }

    if(mass == NULL) return 1;
    return 0;
}

void* increase_mass_gl(void* mass, int size, int new_len) {
    return realloc(mass, new_len * size);
}

int check_marks(char *mark, Marks marks) {

    for(int i = 0; i < marks.size; i++)
        if(compare_str(mark, marks.name[i]) == 1) return i;

    return -1;
}

int get_len(char* str) {
    int len = 0;

    while(*(str++) > ' ') 
        len++;
    
    return len;
}

void print_mass(void* mass, int type, int len) {

    if(type == 0){
        for(int pos = 0; pos < len; pos++) 
            printf("%s\n", ((char**)mass)[pos]);
    }

    else {
        for(int pos = 0; pos < len; pos++) 
            printf("%d\n", ((int*)mass)[pos]);
    }
}

int get_string(char *str_out, char *str_in) {

    if(*str_in != '"') return 0;

    str_in++;
    int len = 0;

    while(str_in[len] > 0) {
        if(str_in[len] == '"') break;
        len++;
    }

    for(int i = 0; i < len; i++) {
        sprintf(str_out, "%02X", str_in[i]);   
        str_out += 2;
    }       

    return 0;
}

/*
int get_words(char*** words_out, char* str){
    int cnt_word = 1;
    // char** words = *words_out;

    for(int i = 0; str[i] >= 32; i++) {
        if(str[i] == 32) {
            cnt_word++;
        }
    }
    printf("n: %d\n", cnt_word);
    
    *words_out = (char**)calloc(cnt_word, sizeof(char*));
    (*words_out)[0] = str;
    int pos_word = 1;

    for(int i = 0; str[i] >= 32; i++) {
        if(str[i] == 32) {
            str[i] = 0;
            if(str[i+1] >= 32) {
                // words[pos_word] = malloc(sizeof(char*));
                (*words_out)[pos_word] = str + i + 1;
                pos_word++;
            }
        }
    }
    
    return cnt_word;
}
*/