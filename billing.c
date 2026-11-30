#include <stdio.h>      // Gives us printf() for displaying the receipt
#include "parking.h"    // Gives us Vehicle structure, RATE_PER_HOUR, etc.

float calculateFee(int durationMinutes)
{
    float fee;   // Variable used to store the calculated parking fee
    // Convert minutes into hours and multiply by the hourly parking rate
    fee = (durationMinutes / 60.0f) * RATE_PER_HOUR;
    // Return the calculated fee to the function that called calculateFee()
    return fee;
}
void printReceipt(const Vehicle *vehicle, int durationMinutes, float fee)
{
                                                                // Print heading of the receipt
    printf("\n================================");
                                                                // Print SLOT IQ name
    printf("\n        SLOT IQ RECEIPT");
                                                               // Print another separator
    printf("\n================================");
                                                              // Print the vehicle number using the Vehicle structure
    printf("\nVehicle Number : %s", vehicle->vehicleNumber);
                                                              // Print the parking slot number
    printf("\nSlot Number    : %d", vehicle->slotNumber);
                                                              // Print total parking duration in minutes
    printf("\nDuration       : %d minutes", durationMinutes);
                                                               // Print our parking rate
    printf("\nRate           : Rs. %.2f/hour", RATE_PER_HOUR);
                                                              // Print the final calculated parking fee
    printf("\nParking Fee    : Rs. %.2f", fee);
                                                              // Print closing separator
    printf("\n================================\n");
}