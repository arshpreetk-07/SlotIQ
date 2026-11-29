
#include <stdio.h>
#include <string.h>
#include "parking.h"

// Shared parking data
Vehicle parking[MAX_SLOTS] = {0};
float totalRevenue = 0.0f;
int totalExits = 0;

int findVehicle(const char number[])
{
    for (int i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 1 &&
            strcmp(parking[i].vehicleNumber, number) == 0)
        {
            return i;
        }
    }

    return -1;
}



int findSmartSlot(int expectedExitTime)
{
    int i;

    // First preference: independent slots (5 to 10)
    for (i = 4; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 0)
        {
            return i;
        }
    }

    // Second preference: empty tandem pairs
    // Inner slots: indexes 0 and 2
    for (i = 0; i < 4; i += 2)
    {
        if (parking[i].occupied == 0 &&
            parking[i + 1].occupied == 0)
        {
            return i;
        }
    }

    // Third preference: outer tandem slots
    for (i = 1; i < 4; i += 2)
    {
        if (parking[i].occupied == 0 &&
            parking[i - 1].occupied == 1 &&
            expectedExitTime <
                parking[i - 1].expectedExitTime)
        {
            return i;
        }
    }

    // No suitable slot available
    return -1;
}

void vehicleEntry(void)
{
    char number[MAX_NUMBER_LENGTH];
    int entryTime, expectedExitTime;
    int slot;

    printf("\n===== VEHICLE ENTRY =====\n");

    printf("Enter vehicle number: ");
    if (scanf("%19s", number) != 1)
        return;

    // Check for duplicate vehicle
    if (findVehicle(number) != -1)
    {
        printf("Vehicle is already parked!\n");
        return;
    }

    printf("Enter entry time (0-1439 minutes): ");
    if (scanf("%d", &entryTime) != 1)
    {
        printf("Invalid entry time!\n");
        return;
    }

    printf("Enter expected exit time (0-1439 minutes): ");
    if (scanf("%d", &expectedExitTime) != 1)
    {
        printf("Invalid exit time!\n");
        return;
    }

    // Same-day parking validation
    if (entryTime < 0 || entryTime >= 1440 ||
        expectedExitTime <= entryTime ||
        expectedExitTime >= 1440)
    {
        printf("Invalid parking time range!\n");
        return;
    }

    // Find a suitable parking slot
    slot = findSmartSlot(expectedExitTime);

    if (slot == -1)
    {
        printf("No suitable parking slot available!\n");
        return;
    }

    // Store vehicle details
    strcpy(parking[slot].vehicleNumber, number);
    parking[slot].slotNumber = slot + 1;
    parking[slot].occupied = 1;
    parking[slot].entryTime = entryTime;
    parking[slot].expectedExitTime = expectedExitTime;

    printf("\nVehicle parked successfully!\n");
    printf("Vehicle Number: %s\n", number);
    printf("Assigned Slot: %d\n", slot + 1);
    printf("Expected Exit: %02d:%02d\n",
           expectedExitTime / 60,
           expectedExitTime % 60);

    // Save records using Raima's file handling
    saveData();
}


