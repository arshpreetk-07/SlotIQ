
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "parking.h"


// Shared parking data
Vehicle parking[MAX_SLOTS] = {0};
float totalRevenue = 0.0f;
int totalExits = 0;
int demoMode = 0;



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



int findSmartSlot(int entryTime, int expectedExitTime)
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

     
/* Third preference: Compatible outer tandem slots */
for (i = 1; i < 4; i += 2)
{
    if (parking[i].occupied == 0 &&
        parking[i - 1].occupied == 1 &&
        !isOverstaying(i - 1, entryTime) &&
        expectedExitTime <
            parking[i - 1].expectedExitTime)
    {
        return i;
    }
}

    

    // No suitable slot available
    return -1;
}

int readTime(void)
{
    int hours, minutes;
    char input[50];
    char extra;

    while (1)
    {
        printf("Enter time (HH:MM, 24-hour): ");

        if (scanf("%49s", input) != 1)
        {
            return -1;
        } 
        if (sscanf(input, "%d:%d%c",
                   &hours, &minutes, &extra) != 2)
        {
            printf("Invalid format! Example: 09:30\n");
            continue;
        }

        
        if (hours < 0 || hours > 23 ||
            minutes < 0 || minutes > 59) {
                printf("Invalid time! Try again.\n");
                continue;
        }

        // Converting time to minutes for easy calculation
        return hours * 60 + minutes;
    }
}
int getCurrentTime(void)
{
    // Demo Mode
    if (demoMode == 1)
    {
        printf("[DEMO MODE] Enter simulated current time:\n");
        return readTime();
    }

    // Normal Mode - automatic system time
    time_t now;
    struct tm *localTime;

    time(&now);
    localTime = localtime(&now);

    return localTime->tm_hour * 60 + localTime->tm_min;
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

    
entryTime = getCurrentTime();

printf("\nEntry Time: %02d:%02d (Automatically recorded)\n",
       entryTime / 60,
       entryTime % 60);

printf("\nEXPECTED EXIT TIME\n");
expectedExitTime = readTime();

if (expectedExitTime == -1){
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
    slot = findSmartSlot(entryTime, expectedExitTime);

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

void vehicleExit(void)
{
    char number[MAX_NUMBER_LENGTH];
    int slot, blocker;
    int exitTime, durationMinutes;
    float fee;
    Vehicle exitingVehicle;

    printf("\n===== VEHICLE EXIT =====\n");

    printf("Enter vehicle number: ");
    if (scanf("%19s", number) != 1)
        return;

    // Find the vehicle
    slot = findVehicle(number);

    if (slot == -1)
    {
        printf("Vehicle not found!\n");
        return;
    }

    // Check whether another vehicle blocks the exit
    blocker = findBlockingSlot(slot);

    if (blocker != -1)
    {
        printf("\nEXIT BLOCKED!\n");
        printf("Blocking vehicle: %s\n",
               parking[blocker].vehicleNumber);
        printf("Blocking slot: %d\n",
               parking[blocker].slotNumber);
        printf("Please clear the blocking slot first.\n");
        return;
    }

   exitTime = getCurrentTime();

printf("\nActual Exit Time: %02d:%02d (Automatically recorded)\n",
       exitTime / 60,
       exitTime % 60);

    if (exitTime <= parking[slot].entryTime ||
        exitTime >= 1440)
    {
        printf("Invalid exit time range!\n");
        return;
    }

//overstsy detection
if (exitTime > parking[slot].expectedExitTime)
{
    int delay = exitTime - parking[slot].expectedExitTime;

    printf("\n===== OVERSTAY ALERT =====\n");
    printf("Vehicle: %s\n",
           parking[slot].vehicleNumber);

    printf("Expected Exit: %02d:%02d\n",
           parking[slot].expectedExitTime / 60,
           parking[slot].expectedExitTime % 60);
    printf("Actual Exit: %02d:%02d\n",
           exitTime / 60, exitTime % 60);

    printf("Overstay Duration: %d hours %d minutes\n",
           delay / 60, delay % 60);
    printf("Warning: Vehicle exceeded expected exit time!\n");
}
    // Calculate parking duration and charges
    durationMinutes = exitTime - parking[slot].entryTime;
    fee = calculateFee(durationMinutes);
    exitingVehicle = parking[slot];
    printReceipt(&exitingVehicle, durationMinutes, fee);

    totalRevenue += fee;   // Update revenue and completed exits
    totalExits++;

    parking[slot] = (Vehicle){0}; // Free the parking slot

    // Save updated parking records
    saveData();
    printf("\nVehicle exited successfully!\n");
    printf("Slot %d is now available.\n",
           exitingVehicle.slotNumber);
}

int isOverstaying(int slotIndex, int currentTime)
{
    if (slotIndex < 0 || slotIndex >= MAX_SLOTS)
        return 0;
        
    if (parking[slotIndex].occupied == 0)
        return 0;

    return currentTime >
           parking[slotIndex].expectedExitTime;
}




