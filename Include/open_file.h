#ifndef OPEN_FILE
#define OPEN_FILE

void* read_file(Type_element type, int* len, int header, char* name_file);
int create_file(void* mass_in, Type_element type, int len, int header, char* name_file);
void create_file_header(FILE*, int);

#endif