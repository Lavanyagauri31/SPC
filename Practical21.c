
#include <stdio.h>

struct Customer {
    int id;
    char name[50];
    float units;
    float bill;
};

float calculateBill(float units) {
    float bill = 0;

    if(units <= 100) {
        bill = units * 2;
    }
    else if(units <= 200) {
        bill = (100 * 2) + (units - 100) * 3;
    }
    else {
        bill = (100 * 2) + (100 * 3)
               + (units - 200) * 5;
    }

    return bill + 50;
}

void generateBill() {
    struct Customer c;

    FILE *fp = fopen("electricity.dat", "ab");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Customer ID: ");
    scanf("%d", &c.id);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", c.name);

    printf("Enter Units Consumed: ");
    scanf("%f", &c.units);

    if(c.id <= 0 || c.units < 0) {
        printf("Invalid Details!\n");
        fclose(fp);
        return;
    }

    c.bill = calculateBill(c.units);

    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);

    printf("\n===== ELECTRICITY BILL =====\n");
    printf("Customer ID: %d\n", c.id);
    printf("Customer Name: %s\n", c.name);
    printf("Units Consumed: %.2f\n", c.units);
    printf("Fixed Charge: Rs. 50\n");
    printf("Total Bill: Rs. %.2f\n", c.bill);
}

void displayBills() {
    struct Customer c;

    FILE *fp = fopen("electricity.dat", "rb");

    if(fp == NULL) {
        printf("No Billing Records Found!\n");
        return;
    }

    printf("\n===== ALL BILL RECORDS =====\n");

    while(fread(&c, sizeof(c), 1, fp) == 1) {
        printf("\nID: %d\n", c.id);
        printf("Name: %s\n", c.name);
        printf("Units: %.2f\n", c.units);
        printf("Bill: Rs. %.2f\n", c.bill);
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== ELECTRICITY BILLING =====\n");
        printf("1. Generate Bill\n");
        printf("2. Display All Bills\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: generateBill(); break;
            case 2: displayBills(); break;
            case 3: printf("Exiting System...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 3);

    return 0;
}
