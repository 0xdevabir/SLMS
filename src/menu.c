#include "library.h"

void studentMenu(void)
{
    int choice;

    while (1) {
        printf("\n===== STUDENT MENU =====\n");
        printf("1. Show all books\n");
        printf("2. Search book\n");
        printf("3. Request a book\n");
        printf("4. My requests\n");
        printf("5. My loans\n");
        printf("6. Return a book\n");
        printf("7. My report\n");
        printf("0. Logout\n");

        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {   // letters typed instead of a number
            while (getchar() != '\n');      // throw the wrong input away
            choice = -1;
        }

        switch (choice) {
            case 1:
                showAllBooks();
                break;
            case 2:
                searchBooks();
                break;
            case 3:
                requestBook();
                break;
            case 4:
                showRequests(currentUser->username);
                break;
            case 5:
                showLoans(currentUser->username);
                break;
            case 6:
                returnBook();
                break;
            case 7:
                showUserReport(currentUser->username);
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
        saveAll();
    }
}

void staffMenu(void)
{
    int choice;

    while (1) {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Show all books\n");
        printf("2. Search book\n");
        printf("3. View requests\n");
        printf("4. Approve / reject\n");
        printf("5. View loans\n");
        printf("6. Reports\n");
        printf("0. Logout\n");

        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {   // letters typed instead of a number
            while (getchar() != '\n');      // throw the wrong input away
            choice = -1;
        }

        switch (choice) {
            case 1:
                showAllBooks();
                break;
            case 2:
                searchBooks();
                break;
            case 3:
                showRequests(NULL);
                break;
            case 4:
                processRequests();
                break;
            case 5:
                showLoans(NULL);
                break;
            case 6:
                reportsMenu();
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
        saveAll();
    }
}

void librarianMenu(void)
{
    int choice;

    while (1) {
        printf("\n===== LIBRARIAN MENU =====\n");
        printf("1. Show all books\n");
        printf("2. Search book\n");
        printf("3. View requests\n");
        printf("4. Approve / reject\n");
        printf("5. View loans\n");
        printf("6. Reports\n");
        printf("7. Register user\n");
        printf("8. Delete user\n");
        printf("9. Show users\n");
        printf("10. Add book\n");
        printf("11. Delete book\n");
        printf("0. Logout\n");

        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {   // letters typed instead of a number
            while (getchar() != '\n');      // throw the wrong input away
            choice = -1;
        }

        switch (choice) {
            case 1:
                showAllBooks();
                break;
            case 2:
                searchBooks();
                break;
            case 3:
                showRequests(NULL);
                break;
            case 4:
                processRequests();
                break;
            case 5:
                showLoans(NULL);
                break;
            case 6:
                reportsMenu();
                break;
            case 7:
                registerUser();
                break;
            case 8:
                removeUser();
                break;
            case 9:
                showAllUsers();
                break;
            case 10:
                newBook();
                break;
            case 11:
                removeBook();
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
        saveAll();
    }
}

void reportsMenu(void)
{
    int choice;

    char username[30];

    while (1) {
        printf("\n===== REPORTS =====\n");
        printf("1. Library summary\n");
        printf("2. Most borrowed books\n");
        printf("3. User report\n");
        printf("4. Activity log\n");
        printf("0. Back\n");

        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {   // letters typed instead of a number
            while (getchar() != '\n');      // throw the wrong input away
            choice = -1;
        }

        switch (choice) {
            case 1:
                showLibrarySummary();
                break;
            case 2:
                showPopularBooks();
                break;
            case 3:
                printf("Username: ");
                scanf(" %29[^\n]", username);
                showUserReport(username);
                break;
            case 4:
                showActivityLog(NULL);
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}
