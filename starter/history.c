/*
Done by: Anika

What we will do in this file:
- push borrow / return on stack
- show history (newest first)
*/

#include "library.h"

History *historyTop = NULL;

void pushHistory(const char *username, int bookId, const char *action)
{
    History *node = malloc(sizeof(History));
    strcpy(node->username, username);
    node->bookId = bookId;
    strcpy(node->action, action);
    time_t now = time(NULL);   // current time
    strftime(node->date, sizeof(node->date), "%Y-%m-%d %H:%M", localtime(&now));
    node->next = historyTop;
    historyTop = node;
}

void showHistory(const char *username)
{
    (void)username;
}
