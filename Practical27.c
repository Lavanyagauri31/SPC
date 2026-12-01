


#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    char className[20];
    float marks;
};

void addStudent() {
    struct Student s, temp;
    int found = 0;

    FILE *fp = fopen("school.dat", "ab+");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    rewind(fp);

    while(fread(&temp, sizeof(temp), 1, fp) == 1) {
        if(temp.roll == s.roll)
            found = 1;
    }

    if(s.roll <= 0 || found) {
        printf("Invalid or Duplicate Roll Number!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Class: ");
    scanf(" %19[^\n]", s.className);

    printf("Enter Percentage: ");
    scanf("%f", &s.marks);

    if(s.marks < 0 || s.marks > 100) {
        printf("Invalid Percentage!\n");
        fclose(fp);
        return;
    }

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student Added Successfully!\n");
}

void displayStudents() {
    struct Student s;
    FILE *fp = fopen("school.dat", "rb");

    if(fp == NULL) {
        printf("No Records Found!\n");
        return;
    }

    while(fread(&s, sizeof(s), 1, fp) == 1) {
        printf("\nRoll Number: %d\n", s.roll);
        printf("Name: %s\n", s.name);
        printf("Class: %s\n", s.className);
        printf("Percentage: %.2f%%\n", s.marks);
    }

    fclose(fp);
}

void searchStudent() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("school.dat", "rb");

    if(fp == NULL) {
        printf("No Records Found!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while(fread(&s, sizeof(s), 1, fp) == 1) {
        if(s.roll == roll) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", s.name);
            printf("Class: %s\n", s.className);
            printf("Percentage: %.2f%%\n", s.marks);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student Not Found!\n");

    fclose(fp);
}

void updateStudent() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("school.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if(fp == NULL || temp == NULL) {
        printf("File Error!\n");
        if(fp != NULL) fclose(fp);
        if(temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while(fread(&s, sizeof(s), 1, fp) == 1) {
        if(s.roll == roll) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New Class: ");
            scanf(" %19[^\n]", s.className);

            printf("Enter New Percentage: ");
            scanf("%f", &s.marks);

            if(s.marks >= 0 && s.marks <= 100)
                found = 1;
            else
                printf("Invalid Percentage!\n");
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(remove("school.dat") != 0 ||
       rename("temp.dat", "school.dat") != 0) {
        printf("Unable to Replace Record File!\n");
        return;
    }

    if(found)
        printf("Student Updated Successfully!\n");
    else
        printf("Student Not Found or Invalid Details!\n");
}

void deleteStudent() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("school.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if(fp == NULL || temp == NULL) {
        printf("File Error!\n");
        if(fp != NULL) fclose(fp);
        if(temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    while(fread(&s, sizeof(s), 1, fp) == 1) {
        if(s.roll == roll)
            found = 1;
        else
            fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(remove("school.dat") != 0 ||
       rename("temp.dat", "school.dat") != 0) {
        printf("Unable to Replace Record File!\n");
        return;
    }

    if(found)
        printf("Student Deleted Successfully!\n");
    else
        printf("Student Not Found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== SCHOOL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Exiting School System!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 6);

    return 0;
}
