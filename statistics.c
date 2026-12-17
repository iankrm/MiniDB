
#include <stdio.h>
#include "database.h"
#include "statistics.h"

void showStatistics(void)
{
    int count = 0;
    const Record *records = getRecords(&count);

    int totalQuantity = 0;
    double totalValue = 0.0;
    double totalUnitPrice = 0.0;

    printf("\n================================\n");
    printf("       DATABASE STATISTICS\n");
    printf("================================\n");

    if (count == 0) {
        printf("No records available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        totalQuantity += records[i].quantity;

        totalValue += records[i].quantity *
                      records[i].unitPrice;

        totalUnitPrice += records[i].unitPrice;
    }

    printf("Total records       : %d\n", count);
    printf("Total quantity      : %d\n", totalQuantity);
    printf("Total inventory     : %.2f\n", totalValue);
    printf("Average unit price  : %.2f\n",
           totalUnitPrice / count);

    printf("================================\n");
}
