
#include <stdio.h>
#include <string.h>

#define MAX 50

struct Passenger {
    int ticketNo;
    int seatNo;
    char name[50];
    char source[30];
    char destination[30];
};

void bookTicket() {
    struct Passenger p, temp;
    int found = 0;

    FILE *fp = fopen("railway.dat", "ab+");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Ticket Number: ");
    scanf("%d", &p.ticketNo);

    rewind(fp);

    while(fread(&temp, sizeof(temp), 1, fp) == 1) {
        if(temp.ticketNo == p.ticketNo)
            found = 1;
    }

    if(p.ticketNo <= 0 || found) {
        printf("Invalid or Existing Ticket Number!\n");
        fclose(fp);
        return;
    }

    printf("Enter Passenger Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Source: ");
    scanf(" %29[^\n]", p.source);

    printf("Enter Destination: ");
    scanf(" %29[^\n]", p.destination);

    printf("Enter Seat Number (1-50): ");
    scanf("%d", &p.seatNo);

    if(p.seatNo < 1 || p.seatNo > MAX) {
        printf("Invalid Seat Number!\n");
        fclose(fp);
        return;
    }

    rewind(fp);

    while(fread(&temp, sizeof(temp), 1, fp) == 1) {
        if(temp.seatNo == p.seatNo) {
            printf("Seat Already Booked!\n");
            fclose(fp);
            return;
        }
    }

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Railway Ticket Booked Successfully!\n");
}

void displayTickets() {
    struct Passenger p;

    FILE *fp = fopen("railway.dat", "rb");

    if(fp == NULL) {
        printf("No Reservations Found!\n");
        return;
    }

    printf("\n===== RAILWAY RESERVATIONS =====\n");

    while(fread(&p, sizeof(p), 1, fp) == 1) {
        printf("\nTicket Number: %d\n", p.ticketNo);
        printf("Passenger: %s\n", p.name);
        printf("Seat Number: %d\n", p.seatNo);
        printf("Source: %s\n", p.source);
        printf("Destination: %s\n", p.destination);
    }

    fclose(fp);
}

void searchTicket() {
    struct Passenger p;
    int ticket, found = 0;

    FILE *fp = fopen("railway.dat", "rb");

    if(fp == NULL) {
        printf("No Reservations Found!\n");
        return;
    }

    printf("Enter Ticket Number: ");
    scanf("%d", &ticket);

    while(fread(&p, sizeof(p), 1, fp) == 1) {
        if(p.ticketNo == ticket) {
            printf("\nTicket Found!\n");
            printf("Passenger: %s\n", p.name);
            printf("Seat: %d\n", p.seatNo);
            printf("Route: %s to %s\n",
                   p.source, p.destination);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Ticket Not Found!\n");

    fclose(fp);
}

void cancelTicket() {
    struct Passenger p;
    int ticket, found = 0;

    FILE *fp = fopen("railway.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if(fp == NULL || temp == NULL) {
        printf("File Error!\n");
        if(fp != NULL) fclose(fp);
        if(temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Ticket Number to Cancel: ");
    scanf("%d", &ticket);

    while(fread(&p, sizeof(p), 1, fp) == 1) {
        if(p.ticketNo == ticket)
            found = 1;
        else
            fwrite(&p, sizeof(p), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(remove("railway.dat") != 0 ||
       rename("temp.dat", "railway.dat") != 0) {
        printf("Unable to Update Reservation File!\n");
        return;
    }

    if(found)
        printf("Ticket Cancelled Successfully!\n");
    else
        printf("Ticket Not Found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== RAILWAY RESERVATION SYSTEM =====\n");
        printf("1. Book Ticket\n");
        printf("2. Display Tickets\n");
        printf("3. Search Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: bookTicket(); break;
            case 2: displayTickets(); break;
            case 3: searchTicket(); break;
            case 4: cancelTicket(); break;
            case 5: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
