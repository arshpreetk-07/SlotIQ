
#include <stdio.h>
#include <string.h>
#include "parking.h"

int findBlockingSlot(int slotIndex)
{
    if (slotIndex == 1 && parking[1].occupied == 1)
    {
        return 2;
    }

    if (slotIndex == 3 && parking[3].occupied == 1)
    {
        return 4;
    }

    return 0;
}

void rescueVehicle(void)
{
    char number[MAX_NUMBER_LENGTH];
    int i, found = 0;
    int targetSlot, blockingSlot;

    printf("\n===== VEHICLE RESCUE =====");
    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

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

    printf("\nVehicle Number: %s", number);
    printf("\nTarget Slot: %d", targetSlot);

    blockingSlot = findBlockingSlot(targetSlot);

    printf("\n\n===== RESCUE REPORT =====");

    if (blockingSlot == 0)
    {
        printf("\nNo vehicles blocking!");
        printf("\nVehicle can exit safely.");
    }
    else
    {
        printf("\nVehicle in Slot %d is blocking!", blockingSlot);
        printf("\nMove the blocking vehicle first.");
    }

    printf("\n");
}

