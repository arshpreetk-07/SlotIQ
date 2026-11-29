
#include <stdio.h>
#include <string.h>
#include "parking.h"

// Returns the blocking vehicle's array index,
// or -1 when no vehicle is blocking.
int findBlockingSlot(int slotIndex)
{
    int blockerIndex = -1;

    if (slotIndex < 0 || slotIndex >= MAX_SLOTS)
        return -1;

    // Slot 2 blocks Slot 1
    if (slotIndex == 0)
        blockerIndex = 1;

    // Slot 4 blocks Slot 3
    else if (slotIndex == 2)
        blockerIndex = 3;

    if (blockerIndex == -1)
        return -1;

    if (parking[blockerIndex].occupied == 1)
        return blockerIndex;

    return -1;
}

// Rescue report
void rescueVehicle(void)
{
    char number[MAX_NUMBER_LENGTH];
    int targetIndex, blockerIndex;

    printf("\n===== SLOT IQ VEHICLE RESCUE =====\n");
    printf("Enter vehicle number: ");

    if (scanf("%19s", number) != 1)
    {
        printf("Invalid vehicle number!\n");
        return;
    }

    targetIndex = findVehicle(number);

    if (targetIndex == -1)
    {
        printf("Vehicle not found!\n");
        return;
    }

    printf("\nTarget Vehicle: %s\n",
           parking[targetIndex].vehicleNumber);

    printf("Target Slot: %d\n",
           parking[targetIndex].slotNumber);

    blockerIndex = findBlockingSlot(targetIndex);

if (blockerIndex != -1)
{
    int currentTime;

    printf("\nEnter current time (HHMM, e.g. 1600): ");

    if (scanf("%d", &currentTime) != 1)
    {
        printf("Invalid time!\n");
        return;
    }

    int hours = currentTime / 100;
    int minutes = currentTime % 100;

    if (hours > 23 || minutes > 59 ||
        hours < 0 || minutes < 0)
    {
        printf("Invalid time!\n");
        return;
    }

    currentTime = hours * 60 + minutes;

    if (isOverstaying(blockerIndex, currentTime))
    {
        printf("\nOVERSTAYING BLOCKER DETECTED!\n");
        printf("Vehicle: %s\n",
               parking[blockerIndex].vehicleNumber);
        printf("Expected Exit: %02d:%02d\n",
               parking[blockerIndex].expectedExitTime / 60,
               parking[blockerIndex].expectedExitTime % 60);
    }
}



    printf("\n===== RESCUE REPORT =====\n");


    if (blockerIndex == -1)
    {
        printf("No vehicle is blocking the exit.\n");
        printf("Vehicle can exit safely.\n");
    }
    else
    {
        printf("WARNING: EXIT BLOCKED!\n");

        printf("Blocking Vehicle: %s\n",
               parking[blockerIndex].vehicleNumber);

        printf("Blocking Slot: %d\n",
               parking[blockerIndex].slotNumber);

        printf("Suggested Action:\n");
        printf("Move the blocking vehicle first.\n");
    }
}
