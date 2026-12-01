
#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[20];
};

int main() {
    struct Contact contacts[100];
    int count = 0, choice, found;
    char searchName[50];

    do {
        printf("\n===== CONTACT MANAGEMENT =====\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if(count < 100) {
                    printf("Enter Name: ");
                    scanf(" %49[^\n]", contacts[count].name);

                    printf("Enter Phone Number: ");
                    scanf(" %19s", contacts[count].phone);

                    count++;
                    printf("Contact Saved Successfully!\n");
                } else {
                    printf("Contact List is Full!\n");
                }
                break;

            case 2:
                printf("\n===== CONTACT LIST =====\n");

                for(int i = 0; i < count; i++) {
                    printf("\nName: %s", contacts[i].name);
                    printf("\nPhone: %s\n", contacts[i].phone);
                }
                break;

            case 3:
                printf("Enter Name to Search: ");
                scanf(" %49[^\n]", searchName);

                found = 0;

                for(int i = 0; i < count; i++) {
                    if(strcmp(contacts[i].name, searchName) == 0) {
                        printf("Contact Found!\n");
                        printf("Name: %s\n", contacts[i].name);
                        printf("Phone: %s\n", contacts[i].phone);
                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Contact Not Found!\n");
                break;

            case 4:
                printf("Exiting Contact Management System...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
