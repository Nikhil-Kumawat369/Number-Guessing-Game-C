#include <stdio.h>
#include "ui_fun.h"

int main (void) {

    int choice; // saves the users choice.
    char *name_ptr; // saves the users name's memory address.
    int min, max; // saves users custom range.
    int best_score = 23; // saves the best score so far.

    main_menu(best_score, &name_ptr, &choice, &min, &max);

    return 0;
    
}