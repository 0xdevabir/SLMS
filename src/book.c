#include "library.h"

Book *bookHead = NULL;
int nextBookId = 1;

Book *findBook(int id)
{
    Book *temp = bookHead;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

Book *addBook(int id, const char *title, const char *author, int total, int available)
{
    Book *node = malloc(sizeof(Book));
    node->id = id;
    strcpy(node->title, title);
    strcpy(node->author, author);
    node->total = total;
    node->available = available;
    node->next = NULL;

    if (bookHead == NULL) {
        bookHead = node;
    } else {
        Book *temp = bookHead;
        while (temp->next != NULL) {  
            temp = temp->next;
        }
        temp->next = node;
    }

    if (id >= nextBookId) {
        nextBookId = id + 1;
    }
    return node;
}

int deleteBookNode(int id)
{
    Book *temp = bookHead;
    Book *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        return 0;
    }

    if (prev == NULL) {
        bookHead = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
    return 1;
}

void showAllBooks(void)
{
    if (bookHead == NULL) {
        printf("\nNo books yet.\n");
        return;
    }

    printf("\n%-5s %-30s %-20s %-6s %-6s\n", "ID", "Title", "Author", "Total", "Avail");
    printf("--------------------------------------------------------------------\n");

    Book *temp = bookHead;
    while (temp != NULL) {
        printf("%-5d %-30.30s %-20.20s %-6d %-6d\n",
               temp->id, temp->title, temp->author, temp->total, temp->available);
        temp = temp->next;
    }
}

void searchBooks(void)
{
    char key[100];
    int found = 0;

    printf("Search title or author: ");
    scanf(" %99[^\n]", key);

    Book *temp = bookHead;
    while (temp != NULL) {
        if (strstr(temp->title, key) != NULL ||
            strstr(temp->author, key) != NULL) {
            if (found == 0) {
                printf("\n%-5s %-30s %-20s %-6s %-6s\n", "ID", "Title", "Author", "Total", "Avail");
                printf("--------------------------------------------------------------------\n");
            }
            printf("%-5d %-30.30s %-20.20s %-6d %-6d\n",
                   temp->id, temp->title, temp->author, temp->total, temp->available);
            found++;
        }
        temp = temp->next;
    }

    if (found == 0) {
        printf("No match found.\n");
    }
}

void newBook(void)
{
    char title[100];
    char author[60];
    int copies;

    printf("Title: ");
    scanf(" %99[^\n]", title);
    printf("Author: ");
    scanf(" %59[^\n]", author);
    copies = 0;
    printf("Copies: ");
    scanf("%d", &copies);

    if (copies <= 0) {
        printf("Copies must be at least 1.\n");
        return;
    }

    Book *b = addBook(nextBookId, title, author, copies, copies);
    printf("Added. Book ID = %d\n", b->id);
}

void removeBook(void)
{
    int id = 0;
    printf("Book ID to delete: ");
    scanf("%d", &id);
    Book *b = findBook(id);

    if (b == NULL) {
        printf("Book not found.\n");
        return;
    }
    if (b->available != b->total) {
        printf("Some copies are out. Cannot delete.\n");
        return;
    }

    deleteBookNode(id);
    printf("Book deleted.\n");
}
