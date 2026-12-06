#include <stdio.h>
#include <stdlib.h>
#include "ui_fun.h"
#include "string_fun.h"

int intro (int best_score) {

    int choice;

    printf("\n============================================================\n");
    printf("                  THE NUMBER VAULT: LOCKED                  \n");
    printf("============================================================\n");
    printf("A secret number has been forged in the dark.\n");
    printf("No luck. No second chances. Only pure logic and instinct.\n");
    printf("Can you crack the code before your patience runs out?\n");
    printf("------------------------------------------------------------\n\n");

    printf("SELECT YOUR PROTOCOL:\n\n");

    printf("  [1] CLASSIC MODE (Single Player)\n");
    printf("      - Guess the hidden number between 1 and 100.\n");
    printf("      - Local High Score enabled: crack it in the FEWEST\n");
    printf("        guesses possible to claim the all-time record.\n\n");

    printf("  [2] CUSTOM MODE (Single Player)\n");
    printf("      - You write the rules. Set your own custom number\n");
    printf("        range and test your limits in an unranked run.\n\n");

    printf("  [3] SETTINGS\n");
    printf("      - Manage local save data and reset your High Score.\n\n");

    printf("  [4] EXIT\n");
    printf("      - Walk away and shut down the system immediately.\n\n");

    printf("------------------------------------------------------------\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Checking if the user selected option is valid or not.
    while(choice != 1 && choice !=2 && choice != 3 && choice != 4) {

        printf("\n[!] ACCESS DENIED: \"%d\" is not a recognized protocol.\n", choice);
        printf("    Valid options: [1] Classic  [2] Custom  [3] Settings  [4] Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice again: ");
        scanf("%d", &choice);

    }

    // returning the users choice
    return choice;

}

char *classic_mode_briefing (int best_score) {

    char *ptr = malloc(50 * sizeof(char));

    printf("\n============================================================\n");
    printf("               CLASSIC MODE // SINGLE PLAYER                \n");
    printf("============================================================\n");
    printf("Identify yourself before we begin.\nEnter your name: ");

    // Clearing the stdin buffer
    clear_input_buffer();

    fgets(ptr, 50, stdin);

    // Removing the '\n' character 
    remove_nextline_char_from_string(ptr);

    printf("\n------------------------------------------------------------\n");

    printf("Welcome, %s. The chamber is sealed.\n", ptr);
    printf("A secret number has been locked between 1 and 100.\n");
    printf("Crack it in the fewest guesses possible to carve your name\n");
    printf("into the local High Score record.\n");
    
    
    printf("Current Record to Beat: %d guesses\n", best_score);
    printf("------------------------------------------------------------\n");

    // Returns the memory address of the name.
    return ptr;

}

char *custom_mode_briefing (int *min, int *max) {

    char *ptr = malloc(50 * sizeof(char));

    printf("\n============================================================\n");
    printf("                CUSTOM MODE // SINGLE PLAYER                \n");
    printf("============================================================\n");
    printf("No fixed boundaries. No local records. Your own sandbox.\n");
    printf("------------------------------------------------------------\n");
    printf("Identify yourself before setting the rules.\nEnter your name: ");

    // Clearing the stdin buffer
    clear_input_buffer();

    fgets(ptr, 50, stdin);

    // Removing the '\n' character 
    remove_nextline_char_from_string(ptr);

    printf("\nWelcome, %s. Let's configure the lock.\n", ptr);

    ask_range:
    printf("Set the MINIMUM number for the range: ");
    scanf("%d", min);

    printf("Set the MAXIMUM number for the range: ");
    scanf("%d", max);

    // Checking for the validity of the range set by user.
    if(*min >= *max) {
        printf("\n[!] INVALID RANGE: Minimum (%d) must be less than Maximum (%d).\n", *min, *max);
        printf("    Recalibrate your boundaries and try again.\n\n");

        goto ask_range;
    }

    // Returns the memory address of the name.
    return ptr;

}

void system_settings_briefing () {

    char choice;

    printf("\n============================================================\n");
    printf("                     SYSTEM SETTINGS                        \n");
    printf("============================================================\n");
    printf("[!] DATA MANAGEMENT\n");
    printf("This action will permanently erase your locally saved\n");
    printf("Classic Mode High Score (fewest guesses record).\n");
    printf("Once wiped, the record cannot be recovered.\n");
    printf("------------------------------------------------------------\n");
    printf("Are you sure you want to erase all saved data? (y/n): ");
    scanf(" %c", &choice);

    check_choices:
    if(choice == 'y') {

        // runing a cleaning function here ...
        printf("\n[SYSTEM] Local High Score wiped. The slate is clean.\n\n");

        // Terminating the game
        exit(0);

    }else if(choice == 'n') {

        printf("\n[SYSTEM] Wipe aborted. Your record remains intact.\n\n");

        // Terminating the game
        exit(0);

    }else {

        printf("\n[!] INVALID RESPONSE: \"%c\" is not recognized.\n", choice);
        printf("    Valid options: 'y' (erase data) or 'n' (keep data)\n");
        printf("------------------------------------------------------------\n");
        printf("Confirm wipe? Enter 'y' or 'n': ");
        scanf(" %c", &choice);

        goto check_choices;

    }

}

void exit_mode_briefing () {

    printf("\n============================================================\n");
    printf("The vault remains sealed. Until next time.\n");
    printf("============================================================\n\n");

    // Terminating the game
    exit(0);

}

void main_menu (int best_score, char *name_ptr, int *choice, int *min, int *max) {

    // Running Intro first
    *choice = intro(best_score);

    // Giving a brefing based on users choice.
    switch(*choice) {

        case 1:

        *name_ptr = classic_mode_briefing(best_score);

        break;

        case 2:

        *name_ptr = custom_mode_briefing(min, max);

        break;

        case 3: 

        system_settings_briefing();

        break;

        case 4:

        exit_mode_briefing();

        break;

    }

}