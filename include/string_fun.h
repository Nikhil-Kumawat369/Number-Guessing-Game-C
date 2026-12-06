#ifndef STRING_FUN_H
#define STRING_FUN_H

// This function clears the input buffer of "stdin".
void clear_input_buffer(void);

// This function removes the '\n' character form any string.
// It takes the memory address of the very first byte of that string.
void remove_nextline_char_from_string (char *ptr);

#endif