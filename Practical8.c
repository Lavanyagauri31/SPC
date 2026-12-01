
#include <stdio.h>

int main() {
    int birthYear, currentYear, age;

    printf("Enter your birth year: ");
    scanf("%d", &birthYear);

    printf("Enter current year: ");
    scanf("%d", &currentYear);

    if(birthYear > 0 && currentYear >= birthYear) {
        age = currentYear - birthYear;

        printf("\nYour approximate age is %d years", age);
    }
    else {
        printf("\nInvalid year entered!");
    }

    return 0;
}
