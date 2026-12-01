
#include <stdio.h>

#define TOTAL_SEATS 10

int seats[TOTAL_SEATS] = {0};

void displaySeats() {
    printf("\n===== SEAT STATUS =====\n");

    for(int i = 0; i < TOTAL_SEATS; i++) {
        printf("Seat %d: %s\n", i + 1,
               seats[i] == 0 ? "Available" : "Booked");
    }
}

void bookSeat() {
    int seat;

    printf("Enter seat number (1-10): ");
    scanf("%d", &seat);

    if(seat < 1 || seat > TOTAL_SEATS) {
        printf("Invalid Seat Number!\n");
    }
    else if(seats[seat - 1] == 1) {
        printf("Seat Already Booked!\n");
    }
    else {
        seats[seat - 1] = 1;
        printf("Ticket Booked Successfully!\n");
    }
}

void cancelSeat() {
    int seat;

    printf("Enter seat number to cancel: ");
    scanf("%d", &seat);

    if(seat < 1 || seat > TOTAL_SEATS) {
        printf("Invalid Seat Number!\n");
    }
    else if(seats[seat - 1] == 0) {
        printf("Seat is Not Booked!\n");
    }
    else {
        seats[seat - 1] = 0;
        printf("Booking Cancelled Successfully!\n");
    }
}

int main() {
    int choice;

    do {
        printf("\n===== RAILWAY RESERVATION =====\n");
        printf("1. Display Seats\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displaySeats();
                break;

            case 2:
                bookSeat();
                break;

            case 3:
                cancelSeat();
                break;

            case 4:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
