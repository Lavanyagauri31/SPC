
#include <stdio.h>

int main() {
    char questions[5][100] = {
        "Which language is known as the mother of programming?",
        "Who developed C language?",
        "Which symbol ends a C statement?",
        "Which function is used for output?",
        "Which header file is used for printf()?"
    };

    char options[5][4][50] = {
        {"A. C", "B. Python", "C. Java", "D. HTML"},
        {"A. Dennis Ritchie", "B. James Gosling",
         "C. Bjarne Stroustrup", "D. Guido van Rossum"},
        {"A. :", "B. ;", "C. ,", "D. ."},
        {"A. scanf()", "B. main()", "C. printf()", "D. get()"},
        {"A. stdio.h", "B. math.h", "C. string.h", "D. conio.h"}
    };

    char answers[5] = {'A', 'A', 'B', 'C', 'A'};
    char userAnswer;
    int score = 0;

    printf("===== QUIZ GAME =====\n");

    for(int i = 0; i < 5; i++) {
        printf("\nQ%d. %s\n", i + 1, questions[i]);

        for(int j = 0; j < 4; j++) {
            printf("%s\n", options[i][j]);
        }

        printf("Enter your answer (A/B/C/D): ");
        scanf(" %c", &userAnswer);

        if(userAnswer >= 'a' && userAnswer <= 'z')
            userAnswer -= 32;

        if(userAnswer == answers[i]) {
            printf("Correct Answer!\n");
            score++;
        } else {
            printf("Wrong Answer! Correct answer: %c\n",
                   answers[i]);
        }
    }

    printf("\n===== QUIZ RESULT =====\n");
    printf("Your Score: %d/5\n", score);
    printf("Percentage: %.2f%%\n", score * 20.0);

    return 0;
}
