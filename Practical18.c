
#include <stdio.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

void addProduct() {
    struct Product p;
    FILE *fp = fopen("inventory.dat", "ab");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &p.id);

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    if(p.quantity < 0 || p.price < 0) {
        printf("Invalid Product Details!\n");
        fclose(fp);
        return;
    }

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Product Added Successfully!\n");
}

void displayProducts() {
    struct Product p;
    FILE *fp = fopen("inventory.dat", "rb");

    if(fp == NULL) {
        printf("No Inventory Found!\n");
        return;
    }

    printf("\n===== INVENTORY =====\n");

    while(fread(&p, sizeof(p), 1, fp) == 1) {
        printf("\nID: %d\n", p.id);
        printf("Name: %s\n", p.name);
        printf("Quantity: %d\n", p.quantity);
        printf("Price: %.2f\n", p.price);
    }

    fclose(fp);
}

void searchProduct() {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen("inventory.dat", "rb");

    if(fp == NULL) {
        printf("Inventory Not Found!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &id);

    while(fread(&p, sizeof(p), 1, fp) == 1) {
        if(p.id == id) {
            printf("\nProduct Found!\n");
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.quantity);
            printf("Price: %.2f\n", p.price);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Product Not Found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== INVENTORY MANAGEMENT =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
