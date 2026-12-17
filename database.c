#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_handler.h"

#define INITIAL_CAPACITY 10

static Record *records = NULL;
static int recordCount = 0;
static int capacity = 0;

static int ensureCapacity(void) {
    if (recordCount < capacity) {
        return 1;

    }

    int newCapacity = (capacity == 0)
        ? INITIAL_CAPACITY
        : capacity * 2;
    
    Record *temp = realloc(
        records,
        newCapacity * sizeof(Record)
    );

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return 0;
    }

    records = temp;
    capacity = newCapacity;

    return 1;
}

void addRecord(void) {
    Record newRecord;

    printf("\nEnter record ID: ");
    if (scanf("%d", &newRecord.id) != 1 || newRecord.id <= 0) {
        printf("Invalid ID\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == newRecord.id) {
            printf("Duplicate ID detected.\n");
            return;
        }
    }

    printf("Enter name: ");
    scanf(" %49[^\n]", newRecord.name);

    printf("Enter category: ");
    scanf(" %29[^\n]", newRecord.category);

    printf("Enter quantity: ");
    if (scanf("%d", &newRecord.quantity) != 1 || newRecord.quantity < 0) {
        printf("Invalid quantity.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter unit price: ");
    if (scanf("%lf", &newRecord.unitPrice) != 1 || newRecord.unitPrice < 0) {
        printf("Invalid price\n");
        while (getchar() != '\n');
        return;
    }

    if (!ensureCapacity()) {
        return;
    }

    records[recordCount++] = newRecord;

    printf("Record added succesfully.\n");
    saveRecords();
}

void displayRecords(void) {
    if (recordCount == 0) {
        printf("\nDatabase is empty.\n");
        return;
    }

    printf("\n%-8s %-20s %-15s %-10s %-12s\n",
           "ID", "NAME", "CATEGORY", "QUANTITY", "UNIT PRICE");
    printf("--------------------------------------------------------\n");


    for (int i = 0; i < recordCount; i++) {
        printf("%-8d %-20s %-15s %-10d %-12.2f\n",
               records[i].id,
               records[i].name,
               records[i].category,
               records[i].quantity,
               records[i].unitPrice);
    }
    
}

void searchRecord(void) {
    int id;

    printf("Enter ID to search: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i <recordCount; i++) {
        if (records[i].id == id) {
            printf("Record Found:\n");
            printf("ID: %d\n", records[i].id);
            printf("Name: %s\n", records[i].name);
            printf("Category: %s\n", records[i].category);
            printf("Quantity: %d\n", records[i].quantity);
            printf("Unit Price: %.2f\n", records[i].unitPrice);
            return;
        }
    }

    printf("Record not found\n");
}

void updateRecord(void) {
    int id;

    printf("Enter ID to update: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == id) {
            printf("New name: ");
            scanf(" %49[^\n]", records[i].name);

            printf("New category: ");
            scanf(" %29[^\n]", records[i].category);

            printf("New quantity: ");
            if (scanf("%d", &records[i].quantity) != 1 || records[i].quantity < 0) {
                printf("Invalid quantity\n");
                return;
            }

            printf("New Unit Price: ");
            if (scanf("%lf", &records[i].unitPrice) != 1 || records[i].unitPrice < 0) {
                printf("Invalid price\n");
                return;
            }

            saveRecords();
            printf("Records saved successfully.\n");
            return;
        }
    }

    printf("Record not found.\n");
}

void deleteRecord(void){
    int id;

    printf("Enter ID to delete: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID\n");
        while (getchar() != '\n');
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == id) {
            for (int j = i; j < recordCount - 1; j++) {
                records[j] = records[j + 1];
            }

            recordCount--;
            saveRecords();

            printf("Record deleted successfully.\n");
            return;
        }
    }
    printf("Record not found.\n");
}

void sortRecords(void) {
    for (int i = 0; i < recordCount - 1; i++) {
        for (int j = 0; j < recordCount - i - 1; j++) {
            if (records[j].id > records[j + 1].id) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    printf("Records Sorted successfully by ID.\n");
}

void searchByName(void) {
    char name[MAX_NAME];

    printf("Enter name to search: ");
    scanf(" %49[^\n]", name);
    

    int found = 0;

    for (int i = 0; i < recordCount; i++) {
        if (strstr(records[i].name, name) != NULL) {
            printf("ID: %d | Name: %s | Category: %s\n",
                   records[i].id,
                   records[i].name,
                   records[i].category);
            found = 1;
        }
    }
    if (!found) {
        printf("No matching records found.\n");
    }
}

const Record *getRecords(int *count) {
    *count = recordCount;
    return records;

}

int addLoadedRecord(const Record *record) {
    if (record == NULL || record->id <= 0 || record->name[0] == '\0' || record->category[0] == '\0' || record->quantity < 0 || record->unitPrice < 0) {
        return 0;
    }

    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == record->id) {
            return 0;
        }
    }

    ensureCapacity();

    records[recordCount++] = *record;
    return 1;
    
}

