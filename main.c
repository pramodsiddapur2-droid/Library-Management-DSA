#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

struct Book {
    int id;
    char title[100];
    struct Book *next;
};

struct Book *table[TABLE_SIZE];

// Hash Function
int hashFunction(int id) {
    return id % TABLE_SIZE;
}

// Add Book
void addBook() {
    int id, index;
    char title[100];

    printf("Enter Book ID: ");
    scanf("%d", &id);
    getchar();

    if (id < 0) {
        printf("Invalid Book ID!\n");
        return;
    }

    index = hashFunction(id);

    struct Book *temp = table[index];

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Book ID already exists!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Enter Book Title: ");
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    if (strlen(title) == 0) {
        printf("Title cannot be empty!\n");
        return;
    }

    struct Book *newBook = malloc(sizeof(struct Book));

    if (newBook == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newBook->id = id;
    strcpy(newBook->title, title);

    newBook->next = table[index];
    table[index] = newBook;

    printf("Book added successfully!\n");
}

// Search Book
void searchBook() {
    int id, index;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    if (id < 0) {
        printf("Invalid Book ID!\n");
        return;
    }

    index = hashFunction(id);

    struct Book *temp = table[index];

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Book Found!\n");
            printf("ID: %d\n", temp->id);
            printf("Title: %s\n", temp->title);
            return;
        }

        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Display All Books
void displayBooks() {
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        struct Book *temp = table[i];

        printf("\nBucket %d: ", i);

        if (temp == NULL) {
            printf("Empty");
        }

        while (temp != NULL) {
            printf("[ID: %d, Title: %s] -> ",
                   temp->id, temp->title);

            temp = temp->next;
        }
    }

    printf("\n");
}

// Delete Book
void deleteBook() {
    int id, index;

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    if (id < 0) {
        printf("Invalid Book ID!\n");
        return;
    }

    index = hashFunction(id);

    struct Book *temp = table[index];
    struct Book *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Book not found!\n");
        return;
    }

    if (prev == NULL) {
        table[index] = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);

    printf("Book deleted successfully!\n");
}

// Main Function
int main() {
    int choice, i;

    for (i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }

    while (1) {
        printf("\n\n--- Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Display Books\n");
        printf("4. Delete Book\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                searchBook();
                break;

            case 3:
                displayBooks();
                break;

            case 4:
                deleteBook();
                break;

            case 5:
                printf("Exiting...\n");

                for (i = 0; i < TABLE_SIZE; i++) {
                    struct Book *temp = table[i];

                    while (temp != NULL) {
                        struct Book *next = temp->next;
                        free(temp);
                        temp = next;
                    }
                }

                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}