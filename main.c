//Student grade calculator

//#includes
#include <stdio.h>
#include <string.h>

//defines
#define NAME_LENGHT 30


//Add author function
void author(void) {
    printf(" _   _ _ _    _ _           _____             \n");
    printf(" | \\ | (_) |  (_) |         / ____|            \n");
    printf(" |  \\| |_| | ___| |_ __ _  | (___   ___   ___  \n");
    printf(" | . ` | | |/ / | __/ _` |  \\___ \\ / _ \\ / _ \\ \n");
    printf(" | |\\  | |   <| | || (_| |  ____) | (_) | (_) |\n");
    printf(" |_|_\\_|_|_|\\_\\_|\\__\\__,_| |_____/ \\___/ \\___/ \n");
    printf(" |  __ \\         (_)         | |               \n");
    printf(" | |__) | __ ___  _  ___  ___| |_              \n");
    printf(" |  ___/ '__/ _ \\| |/ _ \\/ __| __|             \n");
    printf(" | |   | | | (_) | |  __/ (__| |_              \n");
    printf(" |_|   |_|  \\___/| |\\___|\\___|\\__|             \n");
    printf("                _/ |                           \n");
    printf("               |__/                            \n");
}

//Ask name from user and remove trailing newline
//https://www.geeksforgeeks.org/dsa/removing-trailing-newline-character-from-fgets-input/
void userName(char *name, int lenght) {
    printf("Please enter your name: ");
    fgets(name, lenght, stdin);

    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    /*THIS IS VERY IMPORTANT!
      this checks if even one character were found, then
      we know the user string isn't empty
    */
    int i;
    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] != ' ') {
            break;
        }
    }

    if (name[i] == 0) {
        printf("Invalid input. Input can not be empty! You need to enter your name!\n");
    }
}

//Our main program where everything happens
int main() {
    char studentName[NAME_LENGHT];

    /*Just a cool way to print my author name it the project with
     ASCII art :) */
    author();
    printf("Welcome to the Student Grade Calculator!\n");

    userName(studentName, NAME_LENGHT);

    return 0;
}