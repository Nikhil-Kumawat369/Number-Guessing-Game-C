#ifndef GAME_H
#define GAME_H

// This function generates a random number in a range & returns it
// It takes the range as an parameter
int generate_random_integer (int min, int max);

// This function handles the classic mode game play
void classic_mode_game_play (char *name, int highscore, int min, int max);

// This function handles the custom mode game play
void custom_mode_game_play (char *name, int min, int max);

// This function launches the game
// It takes the game mode as an input & initiate's that game mode game play
void launch_game (int game_mode, char *name, int highscore, int min, int max);

#endif