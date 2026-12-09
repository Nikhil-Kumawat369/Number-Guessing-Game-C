#include <stdio.h>
#include <stdlib.h>
#include "ui_fun.h"
#include "file_io.h"
#include "game.h"

int main (void) {

    int choice; // saves the users choice.
    int min = 1, max = 100; // saves users custom range. (Default Range: 1 - 100, Classic Mode)
    int high_score; // saves the best score so far.
    high_score = fetch_highscore();

    char *name_ptr = malloc(50 * sizeof(char)); // saves the users name's memory address.

    if(name_ptr == NULL) {
        printf("Not enough memory in heap for saving user name :)");
        exit(1);
    }

    *(name_ptr + 0) = '\0'; // Initializing the memory with an empty string, so if out "fgets" fun ever fail's because user entered "EOF" insted of any actual string

    main_menu(high_score, name_ptr, &choice, &min, &max);

    // Before starting the game, we must check user actually chose to play game (choice should be 1 or 2)
    if(choice != 1 && choice != 2) { // It mean's user didn't chose to play game.
        exit(0);
    }

    // Continuing the game

    // Since we have all the meta data now we will start the game
    launch_game(choice, name_ptr, high_score, min, max);

    // Freeing the memory reserved for the name
    free(name_ptr);

    return 0;
    
}