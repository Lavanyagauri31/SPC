
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;
};

struct Book books[MAX];
int count = 0;

void loadBooks() {
    FILE *fp = fopen("library.dat", "rb");

    if(fp == NULL)
        return;

    count = (int)fread(books, sizeof(struct Book), MAX, fp);

    fclose(fp);
}

void saveBooks() {
    FILE *fp = fopen("library.dat", "wb");

    if(fp == NULL) {
        printf("Unable to Save Records!\n");
        return;
    }

    fwrite(books, sizeof(struct Book), count, fp);
    fclose(fp);
}

void addBook() {
    if(count >= MAX) {
        printf("Library Storage Full!\n");
        return;
    }

    struct Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    for(int i = 0; i < count; i++) {
        if(books[i].id == b.id) {
            printf("Book ID Already Exists!\n");
            return;
        }
    }

    if(b.id <= 0) {
        printf("Invalid Book ID!\n");
        return;
    }

    printf("Enter Book Title: ");
    scanf(" %49[^\n]", b.title);

    printf("Enter Author Name: ");
    scanf(" %49[^\n]", b.author);

    b.issued = 0;

    books[count] = b;
    count++;

    saveBooks();

    printf("Book Added Successfully!\n");
}

void displayBooks() {
    if(count == 0) {
        printf("No Books Available!\n");
        return;
    }

    printf("\n===== LIBRARY BOOKS =====\n");

    for(int i = 0; i < count; i++) {
        printf("\nBook ID: %d\n", books[i].id);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Status: %s\n",
               books[i].issued ? "Issued" : "Available");
    }
}

void searchByID() {
    int id, found = 0;

    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(books[i].id == id) {
            printf("\nBook Found!\n");
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Status: %s\n",
                   books[i].issued ? "Issued" : "Available");
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Book Not Found!\n");
}

void searchByTitle() {
    char title[50];
    int found = 0;

    printf("Enter Book Title: ");
    scanf(" %49[^\n]", title);

    for(int i = 0; i < count; i++) {
        if(strcmp(books[i].title, title) == 0) {
            printf("\nBook Found!\n");
            printf("ID: %d\n", books[i].id);
            printf("Author: %s\n", books[i].author);
            found = 1;
        }
    }

    if(!found)
        printf("Book Not Found!\n");
}

int compareBooks(const void *a, const void *b) {
    const struct Book *x = a;
    const struct Book *y = b;

    return strcmp(x->title, y->title);
}

void sortBooks() {
    qsort(books, count, sizeof(struct Book), compareBooks);

    saveBooks();

    printf("Books Sorted Alphabetically!\n");
    displayBooks();
}

void issueBook() {
    int id, found = 0;

    printf("Enter Book ID to Issue: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(books[i].id == id) {
            found = 1;

            if(books[i].issued) {
                printf("Book Already Issued!\n");
            } else {
                books[i].issued = 1;
                saveBooks();
                printf("Book Issued Successfully!\n");
            }

            break;
        }
    }

    if(!found)
        printf("Book Not Found!\n");
}

void returnBook() {
    int id, found = 0;

    printf("Enter Book ID to Return: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(books[i].id == id) {
            found = 1;

            if(!books[i].issued) {
                printf("Book Was Not Issued!\n");
            } else {
                books[i].issued = 0;
                saveBooks();
                printf("Book Returned Successfully!\n");
            }

            break;
        }
    }

    if(!found)
        printf("Book Not Found!\n");
}

int main() {
    int choice;

    loadBooks();

    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search By ID\n");
        printf("4. Search By Title\n");
        printf("5. Sort Books\n");
        printf("6. Issue Book\n");
        printf("7. Return Book\n");
        printf("8. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchByID(); break;
            case 4: searchByTitle(); break;
            case 5: sortBooks(); break;
            case 6: issueBook(); break;
            case 7: returnBook(); break;
            case 8: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 8);

    return 0;
}
