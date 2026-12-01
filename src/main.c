#include "library.h"

int main(void)
{
    int choice;

    if (loadAll() == 1) {
        createDefaultData();
    }

    while (1) {
        printf("\n==========================================\n");
        printf("    SMART LIBRARY MANAGEMENT SYSTEM\n");
        printf("==========================================\n");
        printf("1. Login\n");
        printf("0. Exit\n");

        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {   // letters typed instead of a number
            while (getchar() != '\n');      // throw the wrong input away
            choice = -1;
        }

        switch (choice) {
            case 1:
                login();
                break;
            case 0:
                saveAll();
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}
