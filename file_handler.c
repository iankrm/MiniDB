
#include <stdio.h>
#include "database.h"
#include "file_handler.h"

#define DATA_FILE "records.dat"

void saveRecords(void)
{
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        printf("ERROR: Could not open database file for saving.\n");
        return;
    }

    int count = 0;
    const Record *records = getRecords(&count);

    if (fwrite(&count, sizeof(int), 1, file) != 1 ||
        (count > 0 &&
         fwrite(records, sizeof(Record), count, file) != (size_t)count)) {
        printf("ERROR: Failed to write database records.\n");
    } else {
        printf("Database saved successfully. Records: %d\n", count);
    }

    fclose(file);
}

void loadRecords(void)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL) {
        printf("No existing database. Starting fresh.\n");
        return;
    }

    int count = 0;

    if (fread(&count, sizeof(int), 1, file) != 1 ||
        count < 0 || count > 100000) {
        printf("ERROR: Invalid database file.\n");
        fclose(file);
        return;
    }

    int loaded = 0;

    for (int i = 0; i < count; i++) {
        Record record;

        if (fread(&record, sizeof(Record), 1, file) != 1) {
            printf("WARNING: Database file is incomplete.\n");
            break;
        }

        record.name[MAX_NAME - 1] = '\0';
        record.category[MAX_CATEGORY - 1] = '\0';

        if (addLoadedRecord(&record)) {
            loaded++;
        }
    }

    printf("Loaded %d of %d records.\n", loaded, count);

    fclose(file);
}
