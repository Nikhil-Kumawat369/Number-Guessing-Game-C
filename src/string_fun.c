#include <stdio.h>
#include <string.h>
#include "string_fun.h"

void clear_input_buffer (void) {

    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);

}

void remove_nextline_char_from_string (char *ptr) {

    ptr[strcspn(ptr, "\n")] = '\0';

}