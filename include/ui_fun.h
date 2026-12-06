#ifndef UI_FUN_H
#define UI_FUN_H

// This function print's the intro for the game & also save's the users choices, validate's it & returns it safely
int intro (int best_score);

// This function does a briefing on classic mode if user selects it.
// This function takes the current best score, so it could print it.
// This function returns the memory address where the name of the user is saved.
char *classic_mode_briefing (int best_score);

// This function does a briefing on custom mode if user selects it.
// This function ask's for the range & saves it on the memory location you pass as an argument.
// This function returns the memory address where the name of the user is saved.
char *custom_mode_briefing (int *min, int *max);

// This function prints the system settings & performs the action accordingly
void system_settings_briefing ();

// If user choses to exit the game, then this function provides a safe exit.
void exit_mode_briefing ();

// This is the main function, it forms the entire main menu which user will interact with, before the game begins.
// It also return all the configs as well.
void main_menu (int best_score, char *name_ptr, int *choice, int *min, int *max);

#endif