#include <stdio.h>
#include <stdlib.h>
#include "ui_fun.h"
#include "string_fun.h"
#include "file_io.h"

int intro (void) {

    int choice = -1;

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

        // User didn't entered an integer at the first place
        if(choice == -1) {

            printf("\n[!] SIGNAL CORRUPTED: Non-numeric input detected.\n");
            printf("    Protocol selection requires a number (1 - 4).\n");
            printf("------------------------------------------------------------\n");

            // Resetting the choice value to -1
            choice = -1;

            // Clearing the buffer before taking the next input
            clear_input_buffer();

            // Asking the user to select the option once again
            printf("Enter your choice again: ");
            scanf("%d", &choice);

        }else { // User did entered an integer but not in the legal range (1 - 4)

            printf("\n[!] ACCESS DENIED: \"%d\" is not a recognized protocol.\n", choice);
            printf("    Valid options: [1] Classic  [2] Custom  [3] Settings  [4] Exit\n");
            printf("------------------------------------------------------------\n");
            printf("Enter your choice again: ");
            scanf("%d", &choice);
            
        }
    }

    // returning the users choice
    return choice;

}

void classic_mode_briefing (int best_score, char *ptr) {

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
    
    // If the value of the best_score is -1 then it means there is no best score saved so far
    if(best_score != -1) {
        printf("Current Record to Beat: %d guesses\n", best_score);
    }else {
        printf("Current Record to Beat: UNCLAIMED. Set the first benchmark.\n");
    }
    
    printf("------------------------------------------------------------\n");

}

void custom_mode_briefing (int *min, int *max, char *ptr) {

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

    *min = -1; // Setting sentinel value
    *max = -1; // Setting sentinel value

    ask_range_min:
    printf("Set the MINIMUM number for the range: ");
    scanf("%d", min);

    if(*min == -1) { // Checking if the user even entered an integer or not on the first place

        printf("\n[!] SIGNAL CORRUPTED: Non-numeric input detected.\n");
        printf("    Enter valid whole numbers for your boundaries.\n\n");

        clear_input_buffer();

        *min = -1; // Re-Setting sentinel value

        goto ask_range_min;

    }else if(*min < 0) { // Checking if user entered an negative integer for min value

        printf("\n[!] INVALID BOUNDARY: Negative numbers are not allowed.\n");
        printf("    Lock boundaries must be 0 or higher. Recalibrate and try again.\n\n");

        *min = -1; // Re-Setting sentinel value

        goto ask_range_min;

    }

    ask_range_max:
    printf("Set the MAXIMUM number for the range: ");
    scanf("%d", max);

    if(*max == -1) { // Checking if the user even entered an integer or not on the first place

        printf("\n[!] SIGNAL CORRUPTED: Non-numeric input detected.\n");
        printf("    Enter valid whole numbers for your boundaries.\n\n");

        clear_input_buffer();

        *max = -1; // Re-Setting sentinel value

        goto ask_range_max;

    }else if(*max < 0) { // Checking if user entered an negative integer for min value

        printf("\n[!] INVALID BOUNDARY: Negative numbers are not allowed.\n");
        printf("    Lock boundaries must be 0 or higher. Recalibrate and try again.\n\n");

        *max = -1; // Re-Setting sentinel value

        goto ask_range_max;

    }

    // Checking for the validity of the range set by user.
    if(*min >= *max) {
        printf("\n[!] INVALID RANGE: Minimum (%d) must be less than Maximum (%d).\n", *min, *max);
        printf("    Recalibrate your boundaries and try again.\n\n");

        *min = -1; // Re-Setting sentinel value
        *max = -1; // Re-Setting sentinel value

        goto ask_range_min;
    }

}

void system_settings_briefing (void) {

    char choice = '\0'; // Setting a sentinel value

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
    clear_input_buffer();

    check_choices:
    if(choice == 'y' || choice == 'Y') { // Checking if user entered yes

        int delete_status; // It saves whether the file deletion was successfully done or file didn't existed at all 
        delete_status = delete_highscore_file();

        if(delete_status == 0) {
            printf("\n[SYSTEM] Local High Score wiped. The slate is clean.\n\n");
        }else {
            printf("\n[SYSTEM] No save file found. The slate was already clean.\n\n");
        }

        clear_input_buffer();
        
        // Terminating the game
        exit(0);

    }else if(choice == 'n' || choice == 'N') { // Checking if user entered no

        printf("\n[SYSTEM] Wipe aborted. Your record remains intact.\n\n");

        clear_input_buffer();

        // Terminating the game
        exit(0);

    }else if(choice == '\0') { // Input stream closed (EOF)

        printf("\n[!] SIGNAL LOST: Input stream closed (EOF).\n");
        printf("    No further commands can be read. Terminating session...\n\n");

        exit(0);

    }else {

        printf("\n[!] INVALID RESPONSE: \"%c\" is not recognized.\n", choice);
        printf("    Valid options: 'y' (erase data) or 'n' (keep data)\n");
        printf("------------------------------------------------------------\n");
        printf("Confirm wipe? Enter 'y' or 'n': ");

        choice = '\0'; // Re-Setting a sentinel value

        scanf(" %c", &choice);
        clear_input_buffer();

        goto check_choices;

    }

}

void exit_mode_briefing (void) {

    printf("\n============================================================\n");
    printf("The vault remains sealed. Until next time.\n");
    printf("============================================================\n\n");

    // Terminating the game
    exit(0);

}

void main_menu (int best_score, char *name_ptr, int *choice, int *min, int *max) {

    // Running Intro first
    *choice = intro();

    // Giving a brefing based on users choice.
    switch(*choice) {

        case 1:

        classic_mode_briefing(best_score, name_ptr);

        break;

        case 2:

        custom_mode_briefing(min, max, name_ptr);

        break;

        case 3: 

        system_settings_briefing();

        break;

        case 4:

        exit_mode_briefing();

        break;

    }

}