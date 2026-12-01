
#include <stdio.h>

#define ROOMS 10

struct Hotel {
    int roomNo;
    char customer[50];
    int days;
    int booked;
};

struct Hotel rooms[ROOMS];

void initialize() {
    for(int i = 0; i < ROOMS; i++) {
        rooms[i].roomNo = i + 1;
        rooms[i].booked = 0;
        rooms[i].days = 0;
    }
}

void saveData() {
    FILE *fp = fopen("hotel_management.dat", "wb");

    if(fp == NULL) {
        printf("Unable to Save Data!\n");
        return;
    }

    fwrite(rooms, sizeof(struct Hotel), ROOMS, fp);
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("hotel_management.dat", "rb");

    if(fp == NULL) {
        initialize();
        return;
    }

    if(fread(rooms, sizeof(struct Hotel), ROOMS, fp) != ROOMS)
        initialize();

    fclose(fp);
}

void displayRooms() {
    printf("\n===== HOTEL ROOM STATUS =====\n");

    for(int i = 0; i < ROOMS; i++) {
        printf("Room %d: %s\n",
               rooms[i].roomNo,
               rooms[i].booked ? "Occupied" : "Available");
    }
}

void checkIn() {
    int room;

    printf("Enter Room Number (1-10): ");
    scanf("%d", &room);

    if(room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if(rooms[room - 1].booked) {
        printf("Room Already Occupied!\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", rooms[room - 1].customer);

    printf("Enter Number of Days: ");
    scanf("%d", &rooms[room - 1].days);

    if(rooms[room - 1].days <= 0) {
        printf("Invalid Number of Days!\n");
        return;
    }

    rooms[room - 1].booked = 1;

    saveData();

    printf("Check-In Successful!\n");
}

void checkOut() {
    int room;
    float bill;

    printf("Enter Room Number: ");
    scanf("%d", &room);

    if(room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if(!rooms[room - 1].booked) {
        printf("Room Is Already Available!\n");
        return;
    }

    bill = rooms[room - 1].days * 1500;

    printf("\n===== HOTEL BILL =====\n");
    printf("Customer: %s\n", rooms[room - 1].customer);
    printf("Room Number: %d\n", room);
    printf("Days Stayed: %d\n", rooms[room - 1].days);
    printf("Room Charge Per Day: Rs. 1500\n");
    printf("Total Bill: Rs. %.2f\n", bill);

    rooms[room - 1].booked = 0;
    rooms[room - 1].days = 0;
    rooms[room - 1].customer[0] = '\0';

    saveData();

    printf("Check-Out Successful!\n");
}

void displayCustomers() {
    printf("\n===== CUSTOMER DETAILS =====\n");

    int found = 0;

    for(int i = 0; i < ROOMS; i++) {
        if(rooms[i].booked) {
            printf("\nRoom: %d\n", rooms[i].roomNo);
            printf("Customer: %s\n", rooms[i].customer);
            printf("Days: %d\n", rooms[i].days);
            found = 1;
        }
    }

    if(!found)
        printf("No Customers Currently Staying!\n");
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n===== HOTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Display Rooms\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. Display Customers\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: displayRooms(); break;
            case 2: checkIn(); break;
            case 3: checkOut(); break;
            case 4: displayCustomers(); break;
            case 5: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
