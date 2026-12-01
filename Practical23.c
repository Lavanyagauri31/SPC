
#include <stdio.h>

#define SEATS 10

struct Passenger {
    int seatNo;
    char name[50];
    int booked;
};

void initialize(struct Passenger p[]) {
    for(int i = 0; i < SEATS; i++) {
        p[i].seatNo = i + 1;
        p[i].booked = 0;
    }
}

void saveData(struct Passenger p[]) {
    FILE *fp = fopen("bus.dat", "wb");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    fwrite(p, sizeof(struct Passenger), SEATS, fp);
    fclose(fp);
}

void loadData(struct Passenger p[]) {
    FILE *fp = fopen("bus.dat", "rb");

    if(fp == NULL) {
        initialize(p);
        return;
    }

    if(fread(p, sizeof(struct Passenger), SEATS, fp) != SEATS)
        initialize(p);

    fclose(fp);
}

void displaySeats(struct Passenger p[]) {
    printf("\n===== BUS SEAT STATUS =====\n");

    for(int i = 0; i < SEATS; i++) {
        printf("Seat %d: %s\n",
               p[i].seatNo,
               p[i].booked ? "Booked" : "Available");
    }
}

void bookSeat(struct Passenger p[]) {
    int seat;

    printf("Enter Seat Number (1-10): ");
    scanf("%d", &seat);

    if(seat < 1 || seat > SEATS) {
        printf("Invalid Seat Number!\n");
        return;
    }

    if(p[seat - 1].booked) {
        printf("Seat Already Booked!\n");
        return;
    }

    printf("Enter Passenger Name: ");
    scanf(" %49[^\n]", p[seat - 1].name);

    p[seat - 1].booked = 1;

    saveData(p);

    printf("Ticket Booked Successfully!\n");
}

void cancelSeat(struct Passenger p[]) {
    int seat;

    printf("Enter Seat Number: ");
    scanf("%d", &seat);

    if(seat < 1 || seat > SEATS) {
        printf("Invalid Seat Number!\n");
        return;
    }

    if(!p[seat - 1].booked) {
        printf("Seat Not Booked!\n");
        return;
    }

    p[seat - 1].booked = 0;
    p[seat - 1].name[0] = '\0';

    saveData(p);

    printf("Ticket Cancelled Successfully!\n");
}

void displayPassengers(struct Passenger p[]) {
    printf("\n===== PASSENGER DETAILS =====\n");

    for(int i = 0; i < SEATS; i++) {
        if(p[i].booked) {
            printf("Seat Number: %d\n", p[i].seatNo);
            printf("Passenger Name: %s\n", p[i].name);
        }
    }
}

int main() {
    struct Passenger p[SEATS];
    int choice;

    loadData(p);

    do {
        printf("\n===== BUS RESERVATION SYSTEM =====\n");
        printf("1. Display Seats\n");
        printf("2. Book Seat\n");
        printf("3. Cancel Seat\n");
        printf("4. Display Passengers\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: displaySeats(p); break;
            case 2: bookSeat(p); break;
            case 3: cancelSeat(p); break;
            case 4: displayPassengers(p); break;
            case 5: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
