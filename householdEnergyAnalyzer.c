#include <stdio.h>

#define MAX 12                      /* one record per month */

int main(void)
{
    int month[MAX];                 /* month number 1-12 */
    float units[MAX];               /* units (kWh) used */
    float bill[MAX];                /* bill amount in Rs. */
    int count = 0;                  /* records stored so far */
    int choice, i, m, found;
    float u, amount, totalUnits;

    do
    {
        /* ---- menu ---- */
        printf("\n====================================\n");
        printf("   HOUSEHOLD ENERGY ANALYZER\n");
        printf("====================================\n");
        printf("  1. Add month\n");
        printf("  2. View all months\n");
        printf("  3. Search by month number\n");
        printf("  4. Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
                break;
            scanf("%*[^\n]");       /* discard bad input */
            choice = 0;
        }

        switch (choice)
        {
        case 1:                     /* Add month */
            if (count >= MAX)
            {
                printf("All 12 months are already entered.\n");
                break;
            }
            printf("Enter month number (1-12): ");
            if (scanf("%d", &m) != 1 || m < 1 || m > 12)
            {
                scanf("%*[^\n]");
                printf("Invalid month! Enter a number from 1 to 12.\n");
                break;
            }

            /* reject a month already entered */
            found = 0;
            for (i = 0; i < count; i++)
                if (month[i] == m)
                    found = 1;
            if (found)
            {
                printf("Month %d is already entered!\n", m);
                break;
            }

            printf("Enter units used: ");
            if (scanf("%f", &u) != 1 || u < 0)
            {
                scanf("%*[^\n]");
                printf("Invalid units! Enter a non-negative number.\n");
                break;
            }

            /* slab rates: 0-100 @ Rs.3, 101-200 @ Rs.5, above 200 @ Rs.7 */
            if (u <= 100)
                amount = u * 3;
            else if (u <= 200)
                amount = 100 * 3 + (u - 100) * 5;
            else
                amount = 100 * 3 + 100 * 5 + (u - 200) * 7;

            month[count] = m;
            units[count] = u;
            bill[count] = amount;
            count++;
            printf("Record added with S.No. %d. Bill: Rs. %.2f\n", count, amount);
            break;

        case 2:                     /* View all months */
            if (count == 0)
            {
                printf("No records to display.\n");
                break;
            }
            totalUnits = 0;
            printf("\n%-6s %-8s %-10s %-10s\n", "S.No.", "Month", "Units", "Bill (Rs.)");
            printf("-------------------------------------\n");
            for (i = 0; i < count; i++)
            {
                printf("%-6d %-8d %-10.2f %-10.2f\n", i + 1, month[i], units[i], bill[i]);
                totalUnits += units[i];
            }
            printf("-------------------------------------\n");
            printf("Total units: %.2f\n", totalUnits);
            break;

        case 3:                     /* Search by month number */
            printf("Enter month number to search: ");
            if (scanf("%d", &m) != 1)
            {
                scanf("%*[^\n]");
                printf("Invalid month!\n");
                break;
            }
            found = 0;
            for (i = 0; i < count; i++)
            {
                if (month[i] == m)
                {
                    printf("\n%-6s %-8s %-10s %-10s\n", "S.No.", "Month", "Units", "Bill (Rs.)");
                    printf("-------------------------------------\n");
                    printf("%-6d %-8d %-10.2f %-10.2f\n", i + 1, month[i], units[i], bill[i]);
                    found = 1;
                }
            }
            if (found == 0)
                printf("No record found for month %d.\n", m);
            break;

        case 4:
            printf("Exiting program. Goodbye!\n");
            break;

        default:
            printf("Invalid choice! Please enter 1-4.\n");
        }
    } while (choice != 4);

    return 0;
}
