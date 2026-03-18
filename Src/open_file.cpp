#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "tools.h"
#include "open_file.h"

void* read_file(Type_element type, int* len, int header, char* name_file) {

    FILE* file = fopen(name_file, "r");
    if(file == NULL) end_programm(NULL, "Can`t open file", 1);

    int pos = 0, len_mass = 8;

    if(header) {
        
        char* info_name = (char*)calloc(16, sizeof(char));
        char* info_ver= (char*)calloc(8, sizeof(char));

        fscanf(file, "NAME: %s\n", info_name);
        fscanf(file, "VERSION: %s\n", info_ver);
        fscanf(file, "LEN: %d\n", &len_mass);
        len_mass++;

        free(info_name);
        free(info_ver);
    }

    if(type == CHAR) {

        char *clear = (char*)calloc(32, sizeof(char));
        char** mass = (char**)calloc(len_mass, sizeof(char*));
        mass[0] = (char*)calloc(16, sizeof(char));

        fscanf(file, "%[ ;\r\n]", clear);

        // while(fscanf(file, "%[-+0-9a-zA-Z[]]", mass[pos]) > 0) {
        while(fscanf(file, "%[^ ;\r\n]", mass[pos]) > 0) {

            fscanf(file, "%[ ;\r\n]", clear);
            pos++;

            if(!header && pos == len_mass) {
                len_mass *= 2;
                mass = (char**)increase_mass_gl(mass, sizeof(*mass), len_mass);
                // increase_mass(&mass, 0, len_mass);
            }
            mass[pos] = (char*)calloc(16, sizeof(char));

        }

        *len = pos;

        free(clear);
        fclose(file);
        return (void*)mass;
    }

    else {

        int* mass = (int*)calloc(len_mass, sizeof(int));

        while(fscanf(file, "%d", &mass[pos++]) > 0){

            if(!header && pos == len_mass) {
                len_mass *= 2;
                mass = (int*)increase_mass_gl(mass, sizeof(*mass), len_mass);
                // increase_mass(&mass, 1, len_mass);
            }
        }

        *len = pos;

        fclose(file);
        return (void*)mass;
    }  
}

int create_file(void* mass_in, Type_element type, int len, int header, char* name_file) {

    FILE* file = fopen(name_file, "w");

    if(header) create_file_header(file, len);

    switch(type) {
        
        case CHAR:
            // printf("mass: %s\n", *(char**)mass_in);
            for(int pos = 0; pos < len; pos++){
                // printf("mass: %s\n", ((char**)mass_in)[pos]);
                fprintf(file, "%s ", ((char**)mass_in)[pos]);
            }
            break;

/*        case 1:

            for(int pos = 0; pos < len; pos++){

                if(is_comm) {
                    fprintf(file, "0%X ", ((int*)mass_in)[pos]);

                    if(((int*)mass_in)[pos] == 1 || ((int*)mass_in)[pos] >= 11 ) is_comm = 0;
                }

                else { 
                    fprintf(file, "%d ", ((int*)mass_in)[pos]); 
                    is_comm = 1;
                }
            }
            break;
*/
        case DOUBLE:

            for(int pos = 0; pos < len; pos++){
                fprintf(file, "%lf\n", ((double*)mass_in)[pos]);
            }
            break;
    }

    fclose(file);
    return 0;
}

void create_file_header(FILE* file, int len) {

    if(file == NULL) return ;

    fprintf(file, "NAME: %s\n", "Programm");
    fprintf(file, "VERSION: %d\n", 2);
    fprintf(file, "LEN: %d\n", len);

    return ;
}
