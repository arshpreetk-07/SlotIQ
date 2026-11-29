
#include <stdio.h>
#include <string.h>
#include "parking.h"

// Display parking slots
void showDashboard(void)
{
    int i;

    printf("\n===== PARKING DASHBOARD =====\n");

    for (i = 0; i < MAX_SLOTS; i++)
    {
        printf("\nSlot %d: ", parking[i].slotNumber);

        if (parking[i].occupied == 1)
        {
            printf("Occupied");
            printf(" - %s", parking[i].vehicleNumber);
        }
        else
        {
            printf("Empty");
        }
    }

    revenueReport();
}


// Search vehicle
void searchVehicle(void)
{
    char number[MAX_NUMBER_LENGTH];
    int i, found = 0;

    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (strcmp(parking[i].vehicleNumber, number) == 0 &&
            parking[i].occupied == 1)
        {
            printf("\nVehicle Found!");
            printf("\nVehicle Number: %s", parking[i].vehicleNumber);
            printf("\nSlot Number: %d", parking[i].slotNumber);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nVehicle Not Found!");
    }
}


// Display revenue
void revenueReport(void)
{
    printf("\n\n===== REVENUE REPORT =====");
    printf("\nTotal Revenue: Rs. %.2f", totalRevenue);
    printf("\nTotal Exits: %d\n", totalExits);
}
