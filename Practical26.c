
#include <stdio.h>

struct Account {
    int accountNo;
    int pin;
    char name[50];
    float balance;
};

void createAccount() {
    struct Account a, temp;
    int found = 0;

    FILE *fp = fopen("bank.dat", "ab+");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &a.accountNo);

    rewind(fp);

    while(fread(&temp, sizeof(temp), 1, fp) == 1) {
        if(temp.accountNo == a.accountNo)
            found = 1;
    }

    if(found || a.accountNo <= 0) {
        printf("Invalid or Existing Account Number!\n");
        fclose(fp);
        return;
    }

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Create 4-Digit PIN: ");
    scanf("%d", &a.pin);

    if(a.pin < 1000 || a.pin > 9999) {
        printf("Invalid PIN!\n");
        fclose(fp);
        return;
    }

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if(a.balance < 0) {
        printf("Invalid Balance!\n");
        fclose(fp);
        return;
    }

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("Account Created Successfully!\n");
}

void accountLogin() {
    struct Account a;
    int number, pin, found = 0;
    int choice;
    float amount;

    FILE *fp;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL) {
        printf("No Account Records Found!\n");
        return;
    }

    while(fread(&a, sizeof(a), 1, fp) == 1) {
        if(a.accountNo == number && a.pin == pin) {
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Invalid Account Number or PIN!\n");
        fclose(fp);
        return;
    }

    do {
        printf("\n===== ACCOUNT MENU =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Account Details\n");
        printf("5. Logout\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Balance: Rs. %.2f\n", a.balance);
                break;

            case 2:
                printf("Enter Amount: ");
                scanf("%f", &amount);

                if(amount > 0) {
                    a.balance += amount;
                    printf("Deposit Successful!\n");
                } else {
                    printf("Invalid Amount!\n");
                    break;
                }
                break;

            case 3:
                printf("Enter Amount: ");
                scanf("%f", &amount);

                if(amount > 0 && amount <= a.balance) {
                    a.balance -= amount;
                    printf("Withdrawal Successful!\n");
                } else {
                    printf("Insufficient Balance or Invalid Amount!\n");
                    break;
                }
                break;

            case 4:
                printf("Account Number: %d\n", a.accountNo);
                printf("Account Holder: %s\n", a.name);
                printf("Balance: Rs. %.2f\n", a.balance);
                break;

            case 5:
                printf("Logged Out Successfully!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

        if(choice == 2 || choice == 3) {
            fseek(fp, -(long)sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);
            fflush(fp);
        }

    } while(choice != 5);

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== BANKING MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Login to Account\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: createAccount(); break;
            case 2: accountLogin(); break;
            case 3: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 3);

    return 0;
}
