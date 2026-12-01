
#include <stdio.h>

int main() {
    float temp, result;
    int choice;

    printf("===== TEMPERATURE CONVERTER =====\n");
    printf("1. Celsius to Fahrenheit\n");
    printf("2. Fahrenheit to Celsius\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("Enter temperature: ");
    scanf("%f", &temp);

    switch(choice) {
        case 1:
            result = (temp * 9 / 5) + 32;
            printf("Fahrenheit = %.2f F", result);
            break;

        case 2:
            result = (temp - 32) * 5 / 9;
            printf("Celsius = %.2f C", result);
            break;

        default:
            printf("Invalid Choice!");
    }

    return 0;
}
