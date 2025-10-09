//Student grade calculator

//#includes
#include <stdio.h>
#include <string.h>


//defines
#define NAME_LENGHT 30
#define MAX_SUBJECTS 10
#define SUBJECT_LENGHT 50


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


/*Ask user for amount of subjects to calculate, let's assume that we will not calculate more than
 10 subjects, that's why we defined "MAX_SUBJECTS 10"
 */
int subjectNum(void) {
    int num;

    do {
        printf("How many subjects do you want to calculate grades for? (1-10) ");
        if (scanf("%d", &num) != 1) {
            printf("Invalid input. Please enter a number!\n");

            while (getchar() != '\n')
            num = 0;
        }

        else if (num < 1 || num > MAX_SUBJECTS) {
            printf("Number must be between 1 and 10!\n");
            while (getchar() != '\n');
        }
        else {
            while (getchar() != '\n'); //little fix
        }

    } while (num < 1 || num > MAX_SUBJECTS);

    return num;
}


//Function to ask user for the names of the subjects and scores
void Subjects_Scores(int count, char subjectNames[][SUBJECT_LENGHT], int scores[]) {
    int i = 0;

    //count will be the value we get from subjectNum function
    while (i < count) {
        printf("Enter subject %d name: ", i + 1);
        fgets(subjectNames[i], SUBJECT_LENGHT, stdin);

        /*Here we get the lenght of the subject name and in the end remove
          trailing newline we get from fgets
        */
        size_t len = strlen(subjectNames[i]);
        if (len > 0 && subjectNames[i][len - 1] == '\n') {
            subjectNames[i][len - 1] = '\0';
        }

        /*Now we need to make sure that user will not enter only space or leave it empty
          We use here basically same logic like in the "userName" function
        */
        int j;
        for (j = 0; subjectNames[i][j] != '\0'; j++) {
            if (subjectNames[i][j] != ' ') {
                break;
            }
        }

        /*We use here "continue" so that we will not go to score input
         and try to enter subject again
        */
        if (subjectNames[i][j] == '\0') {
            printf("This is invalid input. Name of the subject can not be empty!\n");
            continue;
        }

        //Score
        printf("Enter your score for %s (0-100): ", subjectNames[i]);

        while (scanf("%d", &scores[i]) != 1 || scores[i] < 0 || scores[i] > 100) {
            printf("Invalid input! Score should be between 0-100: ");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');

        i++;
    }
}


//Let's make function that will calculate the average score (this is quite easy to make)
float Average_Score(int scores[], int count) {

    float total = 0;

    for (int i = 0; i < count; i++) {
        total += scores[i];
    }

    float average = total / count;

    return average;
}


/*Make function that will convert scores to grades, we use basic if else here to keep it easy :)
 (We will use this function inside Average_Grade function)
*/
int Convert(int score) {
    int grade = 0;

    if (score >= 90) {
        grade = 5;
    }
    else if (score >= 80) {
        grade = 4;
    }
    else if (score >= 70) {
        grade = 3;
    }
    else if (score >= 60) {
        grade = 2;
    }
    else if (score >= 50) {
        grade = 1;
    }
    else {
        grade = 0;
    }

    return grade;
}


/*We will use now this function to convert average scores to grades that
 we actually will need for this project. Using same logic as the Average_score function
*/
float Average_Grade(int scores[], int count) {
    float total = 0;

    for (int i = 0; i < count; i++) {
        int grade = Convert(scores[i]);
        total += grade;
    }

    float average = total / count;

    return average;
}


/*I thought that if we want the results table to be clean we can make function that makes lines
 instead of counting them manually, and we will use it in function "Results" :)
*/
void print_lines(int length) {
    for (int i = 0; i < length; i++) {
        printf("-");
    }
    printf("\n");
}


/*If we want to make function print_lines to work we need to modify the printf to fprintf
 and add the file pointer also
*/
void print_lines_file(FILE *file, int lenght) {
    for (int i = 0; i < lenght; i++) {
        fprintf(file, "-");
    }
    fprintf(file, "\n");
}


//And now we just make function that will print our everything in table
void Results(char *studentName, int subjects, char subjectNames[][SUBJECT_LENGHT], int scores[]) {
    int lines = 75;

    //Here we have student name
    print_lines(lines);
    printf("Student: %s\n", studentName);
    print_lines(lines);
    printf("%-50s %10s %10s\n", "Subject", "Score", "Grade");
    print_lines(lines);

    //Scores for each subject
    for (int i = 0; i < subjects; i++) {
        int grade = Convert(scores[i]);
        printf("%-50s %9d%% %9d\n", subjectNames[i], scores[i], grade);
    }

    //Average grade
    print_lines(lines);
    float average_grade = Average_Grade(scores, subjects);
    printf("Average Grade: %.2f\n", average_grade);
    print_lines(lines);
}


/*Now comes the final part, we will print everything also in file, we will use basically same
 fucntion as "Results", but now we make every printf to fprintf and add path parameter to
 function so we can choose next time what file we want to open. I make this for the purpose
 that teacher can check that code will work :)
*/
void Results_file(char *path, char *studentName, int subjects, char subjectNames[][SUBJECT_LENGHT], int scores[]) {
    //At the start we open file, and then in the end we will close it
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Failed to open the file %s\n", path);
        return;
    }

    int lines = 75;

    print_lines_file(file, lines);
    fprintf(file, "Student: %s\n", studentName);
    print_lines_file(file, lines);
    fprintf(file, "%-50s %10s %10s\n", "Subject", "Score", "Grade");
    print_lines_file(file, lines);

    for (int i = 0; i < subjects; i++) {
        int grade = Convert(scores[i]);
        fprintf(file, "%-50s %9d%% %9d\n", subjectNames[i], scores[i], grade);
    }

    print_lines_file(file, lines);
    float average_grade = Average_Grade(scores, subjects);
    fprintf(file, "Average Grade: %.2f\n", average_grade);
    print_lines_file(file, lines);

    //Close the file
    fclose(file);
}


//Our main program where everything happens
int main() {
    char studentName[NAME_LENGHT];
    char subjectNames[MAX_SUBJECTS][SUBJECT_LENGHT];
    int scores[MAX_SUBJECTS];

    /*Just a cool way to print my author name it the project with
     ASCII art :) */
    author();
    printf("Welcome to the Student Grade Calculator!\n");

    //Ask user for username
    userName(studentName, NAME_LENGHT);

    //Ask user for amount of subjects to calculate and ask user for the names of the subjects and scores
    int subjects = subjectNum();
    Subjects_Scores(subjects, subjectNames, scores);

    //Results, and also results to the file (we can change path to what we want)
    Results(studentName, subjects, subjectNames, scores);
    Results_file("C:\\Users\\nikit\\CLionProjects\\C_project\\test.txt", studentName, subjects, subjectNames, scores);
    return 0;
}


/*So this is my project "Studen calculator", hopefully the logic isn't that hard. For every
 functionality made own function so it would be easier to read the whole code. Tried to keep
 code clean and spaces between functions. Used #define instead of global variables
*/