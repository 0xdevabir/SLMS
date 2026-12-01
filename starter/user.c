/*
Done by: Abir

What we will do in this file:
- find / add / delete user
- show all users
- register user
- remove user
- login
*/

#include "library.h"

User *userHead = NULL;
User *currentUser = NULL;

User *findUser(const char *username)
{
    User *temp = userHead;
    while (temp != NULL) {
        if (strcmp(temp->username, username) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void addUser(const char *username, const char *password, const char *name, int role)
{
    User *node = malloc(sizeof(User));
    strcpy(node->username, username);
    strcpy(node->password, password);
    strcpy(node->name, name);
    node->role = role;
    node->next = NULL;

    if (userHead == NULL) {
        userHead = node;
    } else {
        User *temp = userHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

int deleteUserNode(const char *username)
{
    (void)username;
    return 0;
}

void showAllUsers(void)
{
    printf("\n%-15s %-25s %-10s\n", "Username", "Name", "Role");
    printf("------------------------------------------------\n");

    User *temp = userHead;
    while (temp != NULL) {
        printf("%-15s %-25.25s ", temp->username, temp->name);
        if (temp->role == ROLE_STUDENT) {
            printf("Student\n");
        } else if (temp->role == ROLE_STAFF) {
            printf("Staff\n");
        } else {
            printf("Librarian\n");
        }
        temp = temp->next;
    }
}

void registerUser(void)
{
}

void removeUser(void)
{
}

void login(void)
{
    char username[30], password[30];

    printf("Username: ");
    scanf(" %29[^\n]", username);
    printf("Password: ");
    scanf(" %29[^\n]", password);

    User *u = findUser(username);
    if (u == NULL || strcmp(u->password, password) != 0) {
        printf("Wrong username or password.\n");
        return;
    }

    currentUser = u;
    printf("\nWelcome, %s\n", u->name);

    if (u->role == ROLE_STUDENT) {
        studentMenu();
    } else if (u->role == ROLE_STAFF) {
        staffMenu();
    } else {
        librarianMenu();
    }

    currentUser = NULL;
    printf("Logged out.\n");
}
