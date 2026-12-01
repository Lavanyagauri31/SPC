
#include <stdio.h>

struct Product {
    int id;
    char name[30];
    float price;
};

int main() {
    struct Product p[5] = {
        {1, "Rice", 60},
        {2, "Sugar", 45},
        {3, "Milk", 30},
        {4, "Oil", 150},
        {5, "Bread", 40}
    };

    int choice, quantity;
    float subtotal = 0;
    float discount, gst, finalBill;
    int totalItems = 0;

    FILE *fp;

    do {
        printf("\n===== SUPERMARKET BILLING =====\n");

        printf("\nPRODUCT MENU\n");

        for(int i = 0; i < 5; i++) {
            printf("%d. %s - Rs. %.2f\n",
                   p[i].id, p[i].name, p[i].price);
        }

        printf("6. Generate Bill\n");
        printf("7. Exit\n");

        printf("Enter Product ID: ");
        scanf("%d", &choice);

        if(choice >= 1 && choice <= 5) {
            printf("Enter Quantity: ");
            scanf("%d", &quantity);

            if(quantity <= 0) {
                printf("Invalid Quantity!\n");
                continue;
            }

            subtotal += p[choice - 1].price * quantity;
            totalItems += quantity;

            printf("Product Added Successfully!\n");
        }
        else if(choice == 6) {
            if(totalItems == 0) {
                printf("No Products Selected!\n");
                continue;
            }

            discount = subtotal * 0.05;
            gst = (subtotal - discount) * 0.05;
            finalBill = subtotal - discount + gst;

            printf("\n===== FINAL BILL =====\n");
            printf("Total Items: %d\n", totalItems);
            printf("Subtotal: Rs. %.2f\n", subtotal);
            printf("Discount (5%%): Rs. %.2f\n", discount);
            printf("GST (5%%): Rs. %.2f\n", gst);
            printf("Final Amount: Rs. %.2f\n", finalBill);

            fp = fopen("supermarket.txt", "a");

            if(fp != NULL) {
                fprintf(fp, "Subtotal: %.2f\n", subtotal);
                fprintf(fp, "Discount: %.2f\n", discount);
                fprintf(fp, "GST: %.2f\n", gst);
                fprintf(fp, "Final Bill: %.2f\n\n", finalBill);

                fclose(fp);
                printf("Bill Saved Successfully!\n");
            } else {
                printf("Unable to Save Bill!\n");
            }

            subtotal = 0;
            totalItems = 0;
        }
        else if(choice == 7) {
            printf("Thank You for Shopping!\n");
        }
        else {
            printf("Invalid Product ID!\n");
        }

    } while(choice != 7);

    return 0;
}
