
#include <stdio.h>
#include <string.h>

struct Expense {
    int id;
    char date[20];
    char category[50];
    float amount;
    char description[100];
};

void addExpense() {
    struct Expense e;

    FILE *fp = fopen("expenses.dat", "ab");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Expense ID: ");
    scanf("%d", &e.id);

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%19s", e.date);

    printf("Enter Category: ");
    scanf(" %49[^\n]", e.category);

    printf("Enter Amount: ");
    scanf("%f", &e.amount);

    printf("Enter Description: ");
    scanf(" %99[^\n]", e.description);

    if(e.id <= 0 || e.amount <= 0) {
        printf("Invalid Expense Details!\n");
        fclose(fp);
        return;
    }

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);

    printf("Expense Added Successfully!\n");
}

void displayExpenses() {
    struct Expense e;

    FILE *fp = fopen("expenses.dat", "rb");

    if(fp == NULL) {
        printf("No Expense Records Found!\n");
        return;
    }

    printf("\n===== ALL EXPENSES =====\n");

    while(fread(&e, sizeof(e), 1, fp) == 1) {
        printf("\nExpense ID: %d\n", e.id);
        printf("Date: %s\n", e.date);
        printf("Category: %s\n", e.category);
        printf("Amount: Rs. %.2f\n", e.amount);
        printf("Description: %s\n", e.description);
    }

    fclose(fp);
}

void totalExpenses() {
    struct Expense e;
    float total = 0;

    FILE *fp = fopen("expenses.dat", "rb");

    if(fp == NULL) {
        printf("No Expense Records Found!\n");
        return;
    }

    while(fread(&e, sizeof(e), 1, fp) == 1) {
        total += e.amount;
    }

    printf("\nTotal Expenses = Rs. %.2f\n", total);

    fclose(fp);
}

void searchExpense() {
    struct Expense e;
    char category[50];
    int found = 0;

    FILE *fp = fopen("expenses.dat", "rb");

    if(fp == NULL) {
        printf("No Expense Records Found!\n");
        return;
    }

    printf("Enter Category to Search: ");
    scanf(" %49[^\n]", category);

    while(fread(&e, sizeof(e), 1, fp) == 1) {
        if(strcmp(e.category, category) == 0) {
            printf("\nExpense Found!\n");
            printf("Date: %s\n", e.date);
            printf("Category: %s\n", e.category);
            printf("Amount: Rs. %.2f\n", e.amount);
            printf("Description: %s\n", e.description);

            found = 1;
        }
    }

    if(!found)
        printf("No Expenses Found in This Category!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== PERSONAL EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Search Expense by Category\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addExpense(); break;
            case 2: displayExpenses(); break;
            case 3: totalExpenses(); break;
            case 4: searchExpense(); break;
            case 5: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
