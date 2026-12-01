
#include <stdio.h>

int main() {
    int choice;
    float balance = 5000, amount;

    do {
        printf("\n===== ATM SIMULATION =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Available Balance: %.2f\n", balance);
                break;

            case 2:
                printf("Enter deposit amount: ");
                scanf("%f", &amount);

                if(amount > 0) {
                    balance += amount;
                    printf("Money Deposited Successfully!\n");
                } else {
                    printf("Invalid Amount!\n");
                }
                break;

            case 3:
                printf("Enter withdrawal amount: ");
                scanf("%f", &amount);

                if(amount > 0 && amount <= balance) {
                    balance -= amount;
                    printf("Please Collect Your Cash!\n");
                } else {
                    printf("Invalid Amount or Insufficient Balance!\n");
                }
                break;

            case 4:
                printf("Thank You for Using ATM!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
