
#include <stdio.h>

struct Question {
    char question[150];
    char options[4][80];
    char answer;
};

int main() {
    struct Question q[5] = {
        {
            "Who developed C language?",
            {"A. Dennis Ritchie", "B. James Gosling",
             "C. Guido van Rossum", "D. Charles Babbage"},
            'A'
        },
        {
            "Which function is used for output?",
            {"A. scanf()", "B. printf()",
             "C. gets()", "D. puts()"},
            'B'
        },
        {
            "Which symbol ends a C statement?",
            {"A. :", "B. ,", "C. ;", "D. ."},
            'C'
        },
        {
            "Which loop executes at least once?",
            {"A. for", "B. while",
             "C. do-while", "D. None"},
            'C'
        },
        {
            "Which header file is used for printf()?",
            {"A. stdio.h", "B. math.h",
             "C. string.h", "D. stdlib.h"},
            'A'
        }
    };

    char name[50], roll[20], choice;
    int score = 0;

    printf("===== ONLINE EXAMINATION SYSTEM =====\n");

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", name);

    printf("Enter Roll Number: ");
    scanf("%19s", roll);

    printf("\nWelcome, %s!\n", name);
    printf("Total Questions: 5\n");
    printf("Each Question Carries 1 Mark\n");

    for(int i = 0; i < 5; i++) {
        printf("\nQ%d. %s\n", i + 1, q[i].question);

        for(int j = 0; j < 4; j++) {
            printf("%s\n", q[i].options[j]);
        }

        printf("Enter Answer (A/B/C/D): ");
        scanf(" %c", &choice);

        if(choice >= 'a' && choice <= 'z')
            choice -= 32;

        if(choice == q[i].answer) {
            printf("Correct Answer!\n");
            score++;
        } else {
            printf("Wrong Answer!\n");
        }
    }

    printf("\n===== EXAM RESULT =====\n");
    printf("Student: %s\n", name);
    printf("Roll Number: %s\n", roll);
    printf("Score: %d/5\n", score);
    printf("Percentage: %.2f%%\n", score * 20.0);

    if(score >= 3)
        printf("Result: PASS\n");
    else
        printf("Result: FAIL\n");

    FILE *fp = fopen("exam_results.txt", "a");

    if(fp != NULL) {
        fprintf(fp, "%s %s %d/5 %.2f%%\n",
                name, roll, score, score * 20.0);
        fclose(fp);
        printf("Result Saved Successfully!\n");
    } else {
        printf("Unable to Save Result!\n");
    }

    return 0;
}
