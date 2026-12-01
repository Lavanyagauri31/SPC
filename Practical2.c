#include <stdio.h>

int main() {
    int marks[5], total = 0;
    float percentage;

    for(int i = 0; i < 5; i++) {
        printf("Enter marks of subject %d: ", i + 1);
        scanf("%d", &marks[i]);

        total += marks[i];
    }

    percentage = total / 5.0;

    printf("\nTotal Marks = %d", total);
    printf("\nPercentage = %.2f%%", percentage);

    if(percentage >= 40)
        printf("\nResult: PASS");
    else
        printf("\nResult: FAIL");

    return 0;
}
