#include <stdio.h>
#include "file_io.h"

// This function returns the highscore in int form
// If the file is missing || if the file is present but empty, then it returns -1
int fetch_highscore (void) {

    int highscore;

    FILE *fptr;

    fptr = fopen("High_Score.txt", "r");

    // Checking if the file exists or not
    if(fptr == NULL) {

        return -1;
        
    }

    // Checking if the file is empty or not
    fseek(fptr, 0, SEEK_END);
    long int internal_pointer_position = ftell(fptr);

    if(internal_pointer_position == 0) {
        // Freeing the memory & setting the pointer to NULL for safety
        fclose(fptr);
        fptr = NULL;

        return -1;

    }else { // If the file is not empty then bringing the internal pointer back to 0

        rewind(fptr);

    }

    // If the function execution reaches so far, then it means all is fine.
    // So fetching the highscore
    fscanf(fptr, "%d", &highscore);

    // Freeing the memory & setting the pointer to NULL for safety
    fclose(fptr);
    fptr = NULL;

    return highscore;

}

// This function takes the highscore as an input & saves in the highscore file
// This function  also wipes out all the old data in that file
void save_highscore (int highscore) {

    FILE *fptr;

    fptr = fopen("High_Score.txt", "w");

    if(fptr == NULL) {

        printf("\n[!] STORAGE ERROR: Unable to access High_Score.txt.\n");
        printf("    Your High Score could not be saved to local disk.\n\n");

        return;

    }

    fprintf(fptr, "%d", highscore);

    // Freeing the memory & setting the pointer to NULL for safety
    fclose(fptr);
    fptr = NULL;

}

// This function deletes the users data (highscore file)
// This function returns 0 if the file existed & deleted successfully
// This function returns non-zero if the file didn't existed or failed to delete
int delete_highscore_file (void) {

    return remove("High_Score.txt");

}