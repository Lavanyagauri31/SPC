
#include <stdio.h>

int main() {
    float principal, rate, time, interest, total;

    printf("Enter Principal Amount: ");
    scanf("%f", &principal);

    printf("Enter Rate of Interest: ");
    scanf("%f", &rate);

    printf("Enter Time (in years): ");
    scanf("%f", &time);

    interest = (principal * rate * time) / 100;
    total = principal + interest;

    printf("\nSimple Interest = %.2f", interest);
    printf("\nTotal Amount = %.2f", total);

    return 0;
}
