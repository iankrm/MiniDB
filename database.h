#ifndef DATABASE_H
#define DATABASE_H

#define MAX_NAME 50
#define MAX_CATEGORY 30

typedef struct{
    int id;
    char name[MAX_NAME];
    char category[MAX_CATEGORY];
    int quantity;
    double unitPrice;
} Record;

void addRecord(void);
void displayRecords(void);
void searchRecord(void);
void updateRecord(void);
void deleteRecord(void);
void sortRecords(void);
void searchByName(void);

const Record* getRecords(int *count);
int addLoadedRecord(const Record *record);

#endif
