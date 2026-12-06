#include <stdio.h>
#include <stdlib.h>
#include "ui_fun.h"

int main (void) {

    int choice; // saves the users choice.
    int min, max; // saves users custom range.
    int best_score = 23; // saves the best score so far.

    char *name_ptr = malloc(50 * sizeof(char)); // saves the users name's memory address.

    if(name_ptr == NULL) {
        printf("Not enough memory in heap for saving user name :)");
        exit(1);
    }

    main_menu(best_score, name_ptr, &choice, &min, &max);

    free(name_ptr);

    return 0;
    
}