#ifndef FILE_IO_H
#define FILE_IO_H

// This function returns the highscore in int form
// If the file is missing || if the file is present but empty, then it returns -1
int fetch_highscore (void);

// This function takes the highscore as an input & saves in the highscore file
// This function  also wipes out all the old data in that file
void save_highscore (int highscore);

// This function deletes the users data (highscore file)
// This function returns 0 if the file existed & deleted successfully
// This function returns non-zero if the file didn't existed or failed to delete
int delete_highscore_file (void);

#endif