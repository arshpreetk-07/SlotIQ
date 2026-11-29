#include <stdio.h>      // Provides file handling functions like fopen(), fwrite(), fread(), fclose()
#include "parking.h"    // Gives access to Vehicle, parking[], totalRevenue and totalExits


/*
    Function: saveData
    Purpose: Saves all parking information into a file
             so that data is not lost when the program closes.
*/
void saveData(void)
{
    // Create a file pointer to work with our data file
    FILE *file;

    // Open parking.dat in binary write mode
    // "wb" means write binary
    file = fopen("parking.dat", "wb");

    // Check whether the file was opened successfully
    if (file == NULL)
    {
        // Display an error if the file could not be opened
        printf("\nError: Unable to save parking data!");

        // Stop the function because saving cannot continue
        return;
    }

    // Save the complete parking array into the file
    // This stores all 10 Vehicle structures
    fwrite(parking, sizeof(Vehicle), MAX_SLOTS, file);

    // Save the total revenue after the parking records
    fwrite(&totalRevenue, sizeof(float), 1, file);

    // Save the total number of vehicle exits
    fwrite(&totalExits, sizeof(int), 1, file);

    // Close the file after writing is complete
    fclose(file);

    // Inform the user that data was saved successfully
    printf("\nParking data saved successfully!");
}


/*
    Function: loadData
    Purpose: Loads previously saved parking information
             when SLOT IQ starts again.
*/
void loadData(void)
{
    // Create a file pointer to access the saved data
    FILE *file;

    // Variable used for initializing parking slots
    int i;

    // Open parking.dat in binary read mode
    // "rb" means read binary
    file = fopen("parking.dat", "rb");

    // If the file does not exist, this may be the first program run
    if (file == NULL)
    {
        // Initialize all parking slots because there is no saved data
        for (i = 0; i < MAX_SLOTS; i++)
        {
            // Assign slot numbers from 1 to MAX_SLOTS
            parking[i].slotNumber = i + 1;

            // Mark every parking slot as empty
            parking[i].occupied = 0;

            // Make the vehicle number an empty string
            parking[i].vehicleNumber[0] = '\0';

            // Set initial entry time to zero
            parking[i].entryTime = 0;

            // Set expected exit time to zero because the slot is initially empty
            parking[i].expectedExitTime = 0;
        }

        // No previous revenue exists
        totalRevenue = 0.0f;

        // No vehicles have exited yet
        totalExits = 0;

        // Tell the user that a new parking system has been initialized
        printf("\nNo previous data found. New parking system initialized.");

        // Stop here because there is nothing to read
        return;
    }

    // Read all Vehicle structures from the saved file
    fread(parking, sizeof(Vehicle), MAX_SLOTS, file);

    // Read the previously saved total revenue
    fread(&totalRevenue, sizeof(float), 1, file);

    // Read the previously saved number of exits
    fread(&totalExits, sizeof(int), 1, file);

    // Close the file after reading is complete
    fclose(file);

    // Inform the user that old data was restored
    printf("\nParking data loaded successfully!");
}