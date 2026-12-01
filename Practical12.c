
#include <stdio.h>

float calculateSalary(float basic) {
    float hra, da, pf, net;

    hra = basic * 0.20;
    da = basic * 0.10;
    pf = basic * 0.12;

    net = basic + hra + da - pf;

    return net;
}

int main() {
    char name[50];
    float basic, net;

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", name);

    printf("Enter Basic Salary: ");
    scanf("%f", &basic);

    if(basic < 0) {
        printf("Invalid Salary!");
        return 0;
    }

    net = calculateSalary(basic);

    printf("\n===== SALARY DETAILS =====\n");
    printf("Employee: %s\n", name);
    printf("Basic Salary: %.2f\n", basic);
    printf("HRA: %.2f\n", basic * 0.20);
    printf("DA: %.2f\n", basic * 0.10);
    printf("PF: %.2f\n", basic * 0.12);
    printf("Net Salary: %.2f\n", net);

    return 0;
}

