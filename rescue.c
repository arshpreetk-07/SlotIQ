
#include <stdio.h>
#include <string.h>
#include "parking.h"


// Find blocking vehicle
int findBlockingSlot(int slotIndex)
{
    int i;

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 1 &&
            parking[i].slotNumber < slotIndex)
        {
            return 1;
        }
    }

    return 0;
}


// Rescue blocked vehicle
void rescueVehicle(void)
{
    char number[MAX_NUMBER_LENGTH];
    int i, found = 0, blockers = 0;
    int targetSlot;

    printf("\n===== VEHICLE RESCUE =====");

    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

    // Search target vehicle
    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 1 &&
            strcmp(parking[i].vehicleNumber, number) == 0)
        {
            targetSlot = parking[i].slotNumber;
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nVehicle Not Found!");
        return;
    }

    printf("\nTarget Vehicle: %s", number);
    printf("\nTarget Slot: %d", targetSlot);

    // Check blocking vehicles
    printf("\n\nChecking blocking vehicles...\n");

    if (findBlockingSlot(targetSlot) == 1)
    {
        for (i = 0; i < MAX_SLOTS; i++)
        {
            if (parking[i].occupied == 1 &&
                parking[i].slotNumber < targetSlot)
            {
                printf("\nMove Vehicle: %s",
                       parking[i].vehicleNumber);

                printf(" from Slot %d",
                       parking[i].slotNumber);

                blockers++;
            }
        }
    }

    // Display result
    printf("\n\n===== RESCUE REPORT =====");

    if (blockers == 0)
    {
        printf("\nNo vehicles blocking!");
        printf("\nVehicle can exit safely.");
    }
    else
    {
        printf("\nTotal Blocking Vehicles: %d", blockers);
        printf("\nMove blocking vehicles first.");
    }

    printf("\n");
}
