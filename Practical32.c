
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

struct Student {
    int roll;
    char name[50];
    char department[40];
    float marks;
};

struct Student students[MAX];
int count = 0;

void loadData() {
    FILE *fp = fopen("college.dat", "rb");

    if(fp == NULL)
        return;

    count = (int)fread(students, sizeof(struct Student), MAX, fp);

    fclose(fp);
}

void saveData() {
    FILE *fp = fopen("college.dat", "wb");

    if(fp == NULL) {
        printf("Unable to Save Data!\n");
        return;
    }

    fwrite(students, sizeof(struct Student), count, fp);
    fclose(fp);
}

char getGrade(float marks) {
    if(marks >= 90)
        return 'A';
    else if(marks >= 80)
        return 'B';
    else if(marks >= 70)
        return 'C';
    else if(marks >= 60)
        return 'D';
    else if(marks >= 40)
        return 'E';
    else
        return 'F';
}

void addStudent() {
    if(count >= MAX) {
        printf("College Database Full!\n");
        return;
    }

    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    for(int i = 0; i < count; i++) {
        if(students[i].roll == s.roll) {
            printf("Roll Number Already Exists!\n");
            return;
        }
    }

    if(s.roll <= 0) {
        printf("Invalid Roll Number!\n");
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Department: ");
    scanf(" %39[^\n]", s.department);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    if(s.marks < 0 || s.marks > 100) {
        printf("Invalid Marks!\n");
        return;
    }

    students[count] = s;
    count++;

    saveData();

    printf("Student Added Successfully!\n");
}

void displayStudents() {
    if(count == 0) {
        printf("No Student Records Found!\n");
        return;
    }

    printf("\n===== COLLEGE STUDENT RECORDS =====\n");

    for(int i = 0; i < count; i++) {
        printf("\nRoll Number: %d\n", students[i].roll);
        printf("Name: %s\n", students[i].name);
        printf("Department: %s\n", students[i].department);
        printf("Marks: %.2f\n", students[i].marks);
        printf("Grade: %c\n", getGrade(students[i].marks));
    }
}

void searchStudent() {
    int roll, found = 0;

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    for(int i = 0; i < count; i++) {
        if(students[i].roll == roll) {
            printf("\n===== STUDENT FOUND =====\n");
            printf("Name: %s\n", students[i].name);
            printf("Department: %s\n", students[i].department);
            printf("Marks: %.2f\n", students[i].marks);
            printf("Grade: %c\n", getGrade(students[i].marks));

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student Not Found!\n");
}

void updateStudent() {
    int roll, found = 0;

    printf("Enter Roll Number to Update: ");
    scanf("%d", &roll);

    for(int i = 0; i < count; i++) {
        if(students[i].roll == roll) {
            printf("Enter New Student Name: ");
            scanf(" %49[^\n]", students[i].name);

            printf("Enter New Department: ");
            scanf(" %39[^\n]", students[i].department);

            printf("Enter New Marks: ");
            scanf("%f", &students[i].marks);

            if(students[i].marks < 0 ||
               students[i].marks > 100) {
                printf("Invalid Marks!\n");
                return;
            }

            found = 1;
            saveData();

            printf("Student Updated Successfully!\n");
            break;
        }
    }

    if(!found)
        printf("Student Not Found!\n");
}

void deleteStudent() {
    int roll, found = 0;

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    for(int i = 0; i < count; i++) {
        if(students[i].roll == roll) {
            for(int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }

            count--;
            found = 1;

            saveData();

            printf("Student Deleted Successfully!\n");
            break;
        }
    }

    if(!found)
        printf("Student Not Found!\n");
}

int compareStudents(const void *a, const void *b) {
    const struct Student *x = a;
    const struct Student *y = b;

    return strcmp(x->name, y->name);
}

void sortStudents() {
    qsort(students, count, sizeof(struct Student),
          compareStudents);

    saveData();

    printf("Students Sorted Alphabetically!\n");
    displayStudents();
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n================================\n");
        printf("     COLLEGE MANAGEMENT SYSTEM\n");
        printf("================================\n");

        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Sort Students\n");
        printf("7. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                sortStudents();
                break;

            case 7:
                printf("Thank You for Using College Management System!\n");
                break;

            default:
                printf("Invalid Choice! Try Again.\n");
        }

    } while(choice != 7);

    return 0;
}
