
#include <stdio.h>

struct Account {
    int accountNo;
    char name[50];
    float balance;
};

int main() {
    struct Account accounts[100];
    int count = 0, choice, number, found;
    float amount;

    do {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Display Accounts\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Search Account\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                if(count >= 100) {
                    printf("Account Storage Full!\n");
                    break;
                }

                printf("Enter Account Number: ");
                scanf("%d", &number);

                found = 0;

                for(int i = 0; i < count; i++) {
                    if(accounts[i].accountNo == number) {
                        found = 1;
                        break;
                    }
                }

                if(found) {
                    printf("Account Number Already Exists!\n");
                    break;
                }

                accounts[count].accountNo = number;

                printf("Enter Account Holder Name: ");
                scanf(" %49[^\n]", accounts[count].name);

                printf("Enter Initial Balance: ");
                scanf("%f", &accounts[count].balance);

                if(accounts[count].balance < 0) {
                    printf("Invalid Balance!\n");
                    break;
                }

                count++;

                printf("Account Created Successfully!\n");
                break;

            case 2:
                printf("\n===== ACCOUNT DETAILS =====\n");

                for(int i = 0; i < count; i++) {
                    printf("\nAccount Number: %d",
                           accounts[i].accountNo);

                    printf("\nAccount Holder: %s",
                           accounts[i].name);

                    printf("\nBalance: %.2f\n",
                           accounts[i].balance);
                }

                if(count == 0)
                    printf("No Accounts Available!\n");

                break;

            case 3:
                printf("Enter Account Number: ");
                scanf("%d", &number);

                found = 0;

                for(int i = 0; i < count; i++) {
                    if(accounts[i].accountNo == number) {
                        printf("Enter Deposit Amount: ");
                        scanf("%f", &amount);

                        if(amount > 0) {
                            accounts[i].balance += amount;
                            printf("Deposit Successful!\n");
                            printf("New Balance: %.2f\n",
                                   accounts[i].balance);
                        } else {
                            printf("Invalid Amount!\n");
                        }

                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Account Not Found!\n");

                break;

            case 4:
                printf("Enter Account Number: ");
                scanf("%d", &number);

                found = 0;

                for(int i = 0; i < count; i++) {
                    if(accounts[i].accountNo == number) {
                        printf("Enter Withdrawal Amount: ");
                        scanf("%f", &amount);

                        if(amount > 0 &&
                           amount <= accounts[i].balance) {

                            accounts[i].balance -= amount;

                            printf("Withdrawal Successful!\n");
                            printf("Remaining Balance: %.2f\n",
                                   accounts[i].balance);
                        } else {
                            printf("Invalid Amount or Insufficient Balance!\n");
                        }

                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Account Not Found!\n");

                break;

            case 5:
                printf("Enter Account Number: ");
                scanf("%d", &number);

                found = 0;

                for(int i = 0; i < count; i++) {
                    if(accounts[i].accountNo == number) {
                        printf("\nAccount Found!\n");
                        printf("Account Number: %d\n",
                               accounts[i].accountNo);
                        printf("Account Holder: %s\n",
                               accounts[i].name);
                        printf("Balance: %.2f\n",
                               accounts[i].balance);

                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Account Not Found!\n");

                break;

            case 6:
                printf("Thank You for Using Bank System!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 6);

    return 0;
}

