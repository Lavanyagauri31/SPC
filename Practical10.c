
#include <stdio.h>

int main() {
    int n, marks[100], total = 0;
    float percentage;

    printf("Enter number of subjects: ");
    scanf("%d", &n);

    if(n <= 0 || n > 100) {
        printf("Invalid number of subjects!");
        return 0;
    }

    for(int i = 0; i < n; i++) {
        printf("Enter marks of subject %d: ", i + 1);
        scanf("%d", &marks[i]);

        if(marks[i] < 0 || marks[i] > 100) {
            printf("Invalid Marks!");
            return 0;
        }

        total += marks[i];
    }

    percentage = (float)total / n;

    printf("\n===== STUDENT RESULT =====\n");
    printf("Total Marks: %d\n", total);
    printf("Percentage: %.2f%%\n", percentage);

    if(percentage >= 90)
        printf("Grade: A+\n");
    else if(percentage >= 80)
        printf("Grade: A\n");
    else if(percentage >= 70)
        printf("Grade: B\n");
    else if(percentage >= 60)
        printf("Grade: C\n");
    else if(percentage >= 40)
        printf("Grade: D\n");
    else
        printf("Grade: FAIL\n");

    return 0;
}
