#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "file_io.h"

// This function generates a random number in a range & returns it
// It takes the range as an parameter
int generate_random_integer (int min, int max) {

    int random_int;

    // setting current time as a seed for randomness
    srand(time(0));
    random_int = rand();

    random_int = min + (random_int % (max - min + 1));

    return random_int;

}

// This function handles the classic mode game play
void classic_mode_game_play (char *name, int highscore, int min, int max) {

    int mystery_number = generate_random_integer(min, max); // This save's the number which the player will guess
    int player_guess; // This will save the player's guessed number

    int attempts = 0; // This save's the current attempt

    printf("\n------------------------------------------------------------\n");
    printf("LOCK ENGAGED. Range: [1 - 100].\n");
    printf("The vault is waiting, %s. Make your first move.\n", name);
    printf("------------------------------------------------------------\n");

    do{
        attempts++;

        game_start:
        printf("\n[Attempt #%d] Enter your guess: ", attempts);
        scanf("%d", &player_guess);

        // checking if the users guess is valid or not (can't fo out of range)
        if(player_guess < 1 || player_guess > 100) {

            printf("[!] OUT OF BOUNDS: %d is outside the lock range [%d - %d].\n", player_guess, min, max);
            printf("    Stay inside the boundaries and try again.\n");

            goto game_start;

        }

        // Checking if the player guessed high or low
        if(player_guess > mystery_number) {

            printf("[+] TOO HIGH: %d overshoots the lock. Aim LOWER.\n", player_guess);

        }else if(player_guess < mystery_number) {

            printf("[-] TOO LOW : %d falls short of the lock. Aim HIGHER.\n", player_guess);

        }

    }while(player_guess != mystery_number);

    // Handling the victory

    // Victory msg
    printf("\n============================================================\n");
    printf("               VAULT UNLOCKED // ACCESS GRANTED             \n");
    printf("============================================================\n");
    printf("Target Code   : %d\n", mystery_number);
    printf("Agent         : %s\n", name);
    printf("Total Attempts: %d\n", attempts);
    printf("------------------------------------------------------------\n");

    if(highscore == -1) { // Scenario A: First-Ever Record

        printf("STATUS: INAUGURAL RECORD SET!\n");
        printf("The vault was unclaimed, %s -- your %d-guess run is now\n", name, attempts);
        printf("etched as the first official benchmark.\n");
        printf("------------------------------------------------------------\n");

        // saving the highscore
        save_highscore(attempts);

    }else if(attempts < highscore) { // Scenario B: New All-Time Record 

        printf("STATUS: NEW ALL-TIME RECORD!\n");
        printf("You shattered the previous record of %d guesses.\n", highscore);
        printf("The vault belongs to %s now.\n", name);
        printf("------------------------------------------------------------\n");

        // saving the highscore
        save_highscore(attempts);

    }else if(attempts == highscore) { // Scenario C: Tied Standing Record

        printf("STATUS: RECORD MATCHED (%d guesses).\n", highscore);
        printf("Dead even with the standing benchmark, %s -- one fewer\n", name);
        printf("guess next time claims the crown outright.\n");
        printf("------------------------------------------------------------\n");

    }else { // Scenario D: Standard Win (attempts > best_score)

        printf("STATUS: VAULT CRACKED.\n");
        printf("Standing Record: %d guesses (missed by %d).\n", highscore, attempts - highscore);
        printf("Solid crack, %s -- tighten your logic to take the top spot.\n", name);
        printf("------------------------------------------------------------\n");

    }

}

// This function handles the custom mode game play
void custom_mode_game_play (char *name, int min, int max) {

    int mystery_number = generate_random_integer(min, max); // This save's the number which the player will guess
    int player_guess; // This will save the player's guessed number

    int attempts = 0; // This save's the current attempt

    printf("\n------------------------------------------------------------\n");
    printf("CUSTOM LOCK ENGAGED. Range: [%d - %d].\n", min, max);
    printf("Boundaries calibrated, %s. Start cracking.\n", name);
    printf("------------------------------------------------------------\n");

    do{
        attempts++;

        game_start:
        printf("\n[Attempt #%d] Enter your guess: ", attempts);
        scanf("%d", &player_guess);

        // checking if the users guess is valid or not (can't fo out of range)
        if(player_guess < min || player_guess > max) {

            printf("[!] OUT OF BOUNDS: %d is outside the lock range [%d - %d].\n", player_guess, min, max);
            printf("    Stay inside the boundaries and try again.\n");

            goto game_start;

        }

        // Checking if the player guessed high or low
        if(player_guess > mystery_number) {

            printf("[+] TOO HIGH: %d overshoots the lock. Aim LOWER.\n", player_guess);

        }else if(player_guess < mystery_number) {

            printf("[-] TOO LOW : %d falls short of the lock. Aim HIGHER.\n", player_guess);

        }

    }while(player_guess != mystery_number);

    // Handling the victory

    printf("\n============================================================\n");
    printf("                CUSTOM LOCK CRACKED // SANDBOX              \n");
    printf("============================================================\n");
    printf("Target Code   : %d (Range: %d to %d)\n", mystery_number, min, max);
    printf("Agent         : %s\n", name);
    printf("Total Attempts: %d\n", attempts);
    printf("------------------------------------------------------------\n");
    printf("Clean execution, %s. Unranked sandbox run complete.\n", name);
    printf("The lock has been cleared. See you soon!!.\n");
    printf("------------------------------------------------------------\n");

}

// This function launches the game
// It takes the game mode as an input & initiate's that game mode game play
void launch_game (int game_mode, char *name, int highscore, int min, int max) {

    switch(game_mode) {
        
        case 1: // User select's classic game mode

        classic_mode_game_play(name, highscore, min, max);

        break;

        case 2: // User select's custom game mode

        custom_mode_game_play(name, min, max);

        break;

        default:

        printf("Invalid game mode.\n");
        
        break;

    }

}