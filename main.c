#include <stdio.h>
#include <string.h>
#include "database.h"
#include "file_handler.h"
#include "statistics.h"

int main(void) {
    int choice;

    loadRecords();

    do {
        printf("\n=======================================\n");
        printf("MINIDB MANAGEMENT SYSTEM \n");
        printf("===========================================\n");

        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search Record by ID\n");
        printf("4. Update Record\n");
        printf("5. Delete Record\n");
        printf("6. Sort Records\n");
        printf("7. Search by Name\n");
        printf("8. Database Statistics\n");
        printf("0. Exit\n");
        printf("------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;

        }

        switch (choice) {
            case 1:
                 addRecord();
                 break;
            case 2:
                 displayRecords();
                 break;
            case 3: 
                 searchRecord();
                 break;
            case 4:
                 updateRecord();
                 break;
            case 5: 
                 deleteRecord();
                 break;
            case 6:
                 sortRecords();
                 break;
            case 7:
                 searchByName();
                 break;
            case 8:
                 showStatistics();
                 break;
            case 0:
                 saveRecords();
                 printf("Database Saved.\n");
                 break;
            default:
                 printf("Invalid Choice. Try again.");
                
        }
    } while (choice != 0);

    return 0;
}