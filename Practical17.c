
#include <stdio.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
    char doctor[50];
};

struct Patient p[100];
int count = 0;

void addPatient() {
    if(count >= 100) {
        printf("Patient Storage Full!\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &p[count].id);

    for(int i = 0; i < count; i++) {
        if(p[i].id == p[count].id) {
            printf("Patient ID Already Exists!\n");
            return;
        }
    }

    printf("Enter Patient Name: ");
    scanf(" %49[^\n]", p[count].name);

    printf("Enter Age: ");
    scanf("%d", &p[count].age);

    printf("Enter Disease: ");
    scanf(" %49[^\n]", p[count].disease);

    printf("Enter Doctor Name: ");
    scanf(" %49[^\n]", p[count].doctor);

    count++;

    printf("Patient Added Successfully!\n");
}

void displayPatients() {
    if(count == 0) {
        printf("No Patient Records Found!\n");
        return;
    }

    for(int i = 0; i < count; i++) {
        printf("\nPatient ID: %d\n", p[i].id);
        printf("Name: %s\n", p[i].name);
        printf("Age: %d\n", p[i].age);
        printf("Disease: %s\n", p[i].disease);
        printf("Doctor: %s\n", p[i].doctor);
    }
}

void searchPatient() {
    int id, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(p[i].id == id) {
            printf("\nPatient Found!\n");
            printf("Name: %s\n", p[i].name);
            printf("Disease: %s\n", p[i].disease);
            printf("Doctor: %s\n", p[i].doctor);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Patient Not Found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== HOSPITAL MANAGEMENT =====\n");
        printf("1. Add Patient\n");
        printf("2. Display Patients\n");
        printf("3. Search Patient\n");
        printf("4. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: printf("Exiting System...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
