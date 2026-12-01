#include "library.h"

Report *reportTop = NULL;

void pushReport(const char *username, int bookId, const char *action)
{
    Report *node = malloc(sizeof(Report));
    strcpy(node->username, username);
    node->bookId = bookId;
    strcpy(node->action, action);
    time_t now = time(NULL);   // current time
    strftime(node->date, sizeof(node->date), "%Y-%m-%d %H:%M", localtime(&now));
    node->next = reportTop;
    reportTop = node;
}

int countActions(const char *username, int bookId, const char *action)
{
    int count = 0;
    Report *temp = reportTop;

    while (temp != NULL) {
        if ((username == NULL || strcmp(temp->username, username) == 0) &&
            (bookId == 0 || temp->bookId == bookId) &&
            strcmp(temp->action, action) == 0) {
            count++;
        }
        temp = temp->next;
    }
    return count;
}

void showActivityLog(const char *username)
{
    int count = 0;
    Report *temp = reportTop;

    while (temp != NULL) {
        if (username == NULL || strcmp(temp->username, username) == 0) {
            Book *b = findBook(temp->bookId);
            if (count == 0) {
                printf("\n%-17s %-15s %-8s %-8s %-25s\n",
                       "Date", "Student", "Action", "BookID", "Title");
                printf("--------------------------------------------------------------------\n");
            }
            printf("%-17s %-15s %-8s %-8d %-25.25s\n",
                   temp->date, temp->username, temp->action, temp->bookId,
                   b ? b->title : "(gone)");
            count++;
        }
        temp = temp->next;
    }

    if (count == 0) {
        printf("\nNo activity yet.\n");
    }
}

void showLibrarySummary(void)
{
    int titles = 0, copies = 0, available = 0;
    int students = 0, staff = 0, librarians = 0;
    int pending = 0, activeLoans = 0;

    Book *b = bookHead;
    while (b != NULL) {
        titles++;
        copies += b->total;
        available += b->available;
        b = b->next;
    }

    User *u = userHead;
    while (u != NULL) {
        if (u->role == ROLE_STUDENT) students++;
        else if (u->role == ROLE_STAFF) staff++;
        else librarians++;
        u = u->next;
    }

    Request *r = queueFront;
    while (r != NULL) {
        pending++;
        r = r->next;
    }

    Loan *l = loanHead;
    while (l != NULL) {
        if (l->status == STATUS_BORROWED) activeLoans++;
        l = l->next;
    }

    printf("\n===== LIBRARY SUMMARY =====\n");
    printf("Book titles        : %d\n", titles);
    printf("Total copies       : %d\n", copies);
    printf("On the shelf       : %d\n", available);
    printf("Borrowed out       : %d\n", copies - available);
    printf("Users              : %d (Students %d, Staff %d, Librarians %d)\n",
           students + staff + librarians, students, staff, librarians);
    printf("Pending requests   : %d\n", pending);
    printf("Active loans       : %d\n", activeLoans);
    printf("Total borrows      : %d\n", countActions(NULL, 0, "BORROW"));
    printf("Total returns      : %d\n", countActions(NULL, 0, "RETURN"));
}

void showPopularBooks(void)
{
    Book *best = NULL;
    int bestCount = 0;
    int found = 0;

    Book *b = bookHead;
    while (b != NULL) {
        int times = countActions(NULL, b->id, "BORROW");
        if (times > 0) {
            if (found == 0) {
                printf("\n%-5s %-30s %-15s\n", "ID", "Title", "Times borrowed");
                printf("----------------------------------------------------\n");
            }
            printf("%-5d %-30.30s %-15d\n", b->id, b->title, times);
            found++;
            if (times > bestCount) {
                bestCount = times;
                best = b;
            }
        }
        b = b->next;
    }

    if (found == 0) {
        printf("\nNo book has been borrowed yet.\n");
    } else {
        printf("\nMost popular: \"%s\" (%d times)\n", best->title, bestCount);
    }
}

void showUserReport(const char *username)
{
    User *u = findUser(username);
    if (u == NULL) {
        printf("User not found.\n");
        return;
    }

    int holding = 0, pending = 0;

    Loan *l = loanHead;
    while (l != NULL) {
        if (strcmp(l->username, username) == 0 && l->status == STATUS_BORROWED) {
            holding++;
        }
        l = l->next;
    }

    Request *r = queueFront;
    while (r != NULL) {
        if (strcmp(r->username, username) == 0) {
            pending++;
        }
        r = r->next;
    }

    printf("\n===== REPORT: %s =====\n", u->name);
    printf("Username           : %s\n", u->username);
    if (u->role == ROLE_STUDENT) {
        printf("Role               : Student\n");
    } else if (u->role == ROLE_STAFF) {
        printf("Role               : Staff\n");
    } else {
        printf("Role               : Librarian\n");
    }
    printf("Books borrowed     : %d\n", countActions(username, 0, "BORROW"));
    printf("Books returned     : %d\n", countActions(username, 0, "RETURN"));
    printf("Holding now        : %d\n", holding);
    printf("Pending requests   : %d\n", pending);

    showActivityLog(username);
}
