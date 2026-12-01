
#include <stdio.h>

struct Food {
    char name[30];
    float price;
};

int main() {
    struct Food menu[5] = {
        {"Pizza", 200},
        {"Burger", 100},
        {"Sandwich", 80},
        {"Pasta", 150},
        {"Cold Drink", 40}
    };

    int choice, quantity;
    float total = 0, gst, finalBill;
    int orderCount = 0;

    FILE *fp;

    do {
        printf("\n===== RESTAURANT MENU =====\n");

        for(int i = 0; i < 5; i++) {
            printf("%d. %s - Rs. %.2f\n",
                   i + 1, menu[i].name, menu[i].price);
        }

        printf("6. Generate Bill\n");
        printf("7. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        if(choice >= 1 && choice <= 5) {
            printf("Enter Quantity: ");
            scanf("%d", &quantity);

            if(quantity <= 0) {
                printf("Invalid Quantity!\n");
                continue;
            }

            total += menu[choice - 1].price * quantity;
            orderCount += quantity;

            printf("Item Added Successfully!\n");
        }
        else if(choice == 6) {
            if(orderCount == 0) {
                printf("No Items Ordered!\n");
                continue;
            }

            gst = total * 0.05;
            finalBill = total + gst;

            printf("\n===== RESTAURANT BILL =====\n");
            printf("Total Items: %d\n", orderCount);
            printf("Subtotal: Rs. %.2f\n", total);
            printf("GST (5%%): Rs. %.2f\n", gst);
            printf("Final Amount: Rs. %.2f\n", finalBill);

            fp = fopen("restaurant.txt", "a");

            if(fp != NULL) {
                fprintf(fp, "Subtotal: %.2f\n", total);
                fprintf(fp, "GST: %.2f\n", gst);
                fprintf(fp, "Final Bill: %.2f\n\n", finalBill);

                fclose(fp);
                printf("Bill Saved Successfully!\n");
            } else {
                printf("Unable to Save Bill!\n");
            }

            total = 0;
            orderCount = 0;
        }
        else if(choice == 7) {
            printf("Thank You for Visiting!\n");
        }
        else {
            printf("Invalid Choice!\n");
        }

    } while(choice != 7);

    return 0;
}
