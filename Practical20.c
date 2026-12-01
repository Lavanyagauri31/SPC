
#include <stdio.h>

#define ROOMS 10

struct Room {
    int roomNo;
    char customer[50];
    int booked;
};

void initializeRooms(struct Room r[]) {
    for(int i = 0; i < ROOMS; i++) {
        r[i].roomNo = i + 1;
        r[i].booked = 0;
    }
}

void saveRooms(struct Room r[]) {
    FILE *fp = fopen("hotel.dat", "wb");

    if(fp == NULL) {
        printf("Unable to Save Data!\n");
        return;
    }

    fwrite(r, sizeof(struct Room), ROOMS, fp);
    fclose(fp);
}

void loadRooms(struct Room r[]) {
    FILE *fp = fopen("hotel.dat", "rb");

    if(fp == NULL) {
        initializeRooms(r);
        return;
    }

    if(fread(r, sizeof(struct Room), ROOMS, fp) != ROOMS)
        initializeRooms(r);

    fclose(fp);
}

void displayRooms(struct Room r[]) {
    printf("\n===== ROOM STATUS =====\n");

    for(int i = 0; i < ROOMS; i++) {
        printf("Room %d: %s\n",
               r[i].roomNo,
               r[i].booked ? "Booked" : "Available");
    }
}

void bookRoom(struct Room r[]) {
    int room;

    printf("Enter Room Number (1-10): ");
    scanf("%d", &room);

    if(room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if(r[room - 1].booked) {
        printf("Room Already Booked!\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", r[room - 1].customer);

    r[room - 1].booked = 1;

    saveRooms(r);

    printf("Room Booked Successfully!\n");
}

void cancelBooking(struct Room r[]) {
    int room;

    printf("Enter Room Number: ");
    scanf("%d", &room);

    if(room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if(!r[room - 1].booked) {
        printf("Room Is Not Booked!\n");
        return;
    }

    r[room - 1].booked = 0;
    r[room - 1].customer[0] = '\0';

    saveRooms(r);

    printf("Booking Cancelled Successfully!\n");
}

void displayBookings(struct Room r[]) {
    printf("\n===== BOOKING DETAILS =====\n");

    for(int i = 0; i < ROOMS; i++) {
        if(r[i].booked) {
            printf("Room Number: %d\n", r[i].roomNo);
            printf("Customer Name: %s\n", r[i].customer);
        }
    }
}

int main() {
    struct Room rooms[ROOMS];
    int choice;

    loadRooms(rooms);

    do {
        printf("\n===== HOTEL MANAGEMENT =====\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Cancel Booking\n");
        printf("4. Display Bookings\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: displayRooms(rooms); break;
            case 2: bookRoom(rooms); break;
            case 3: cancelBooking(rooms); break;
            case 4: displayBookings(rooms); break;
            case 5: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
