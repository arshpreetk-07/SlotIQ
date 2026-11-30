#include <stdio.h>      // Provides file handling functions like fopen(), fwrite(), fread(), fclose()
#include "parking.h"    // Gives access to Vehicle, parking[], totalRevenue and totalExits
void saveData(void)
{                                   
    FILE *file;                   // Create a file pointer to work with our data file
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
    fwrite(parking, sizeof(Vehicle), MAX_SLOTS, file);      // This stores all 10 Vehicle structures                                                
    fwrite(&totalRevenue, sizeof(float), 1, file);          // Save the total revenue after the parking records
    fwrite(&totalExits, sizeof(int), 1, file);             // Save the total number of vehicle exits
    fclose(file);                                         // Close the file after writing is complete
    printf("\nParking data saved successfully!");         // Inform the user that data was saved successfully
}
void loadData(void)
{
    FILE *file;                                        // Create a file pointer to access the saved data
    int i;                                       // Variable used for initializing parking slots
    // Open parking.dat in binary read mode
    // "rb" means read binary
    file = fopen("parking.dat", "rb");
    if (file == NULL)                        // If the file does not exist, this may be the first program run
    {
        for (i = 0; i < MAX_SLOTS; i++)     // Initialize all parking slots because there is no saved data
        {
                                                  
            parking[i].slotNumber = i + 1;            // Assign slot numbers from 1 to MAX_SLOTS                              
            parking[i].occupied = 0;                   // Mark every parking slot as empty                                           
            parking[i].vehicleNumber[0] = '\0';        // Make the vehicle number an empty string
            parking[i].entryTime = 0;                   // Set initial entry time to zero
            parking[i].expectedExitTime = 0;       // Set expected exit time to zero because the slot is initially empty
        }
        totalRevenue = 0.0f;                       // No previous revenue exists
        totalExits = 0;                          // No vehicles have exited yet
        printf("\nNo previous data found. New parking system initialized."); // Tell the user that a new parking system has been initialized
        
        return;                      // Stop here because there is nothing to read
    }                                                  
    fread(parking, sizeof(Vehicle), MAX_SLOTS, file);         // Read all Vehicle structures from the saved file
    fread(&totalRevenue, sizeof(float), 1, file);               // Read the previously saved total revenue
    fread(&totalExits, sizeof(int), 1, file);                  // Read the previously saved number of exits
    fclose(file);                                           // Close the file after reading is complete
    printf("\nParking data loaded successfully!");     // Inform the user that old data was restored
}