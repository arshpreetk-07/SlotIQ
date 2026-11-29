
#include <stdio.h>
#include "parking.h"

int main(void) {
    int choice;

    // Load previously saved parking records
    loadData();

    do {
        printf("\n====================================\n");
        printf("         SLOT IQ - PARKING SYSTEM    \n");
        printf("           TEAM PROMPT PIRATES      \n");
        printf("====================================\n");

        printf("\n1. Vehicle Entry");
        printf("\n2. Vehicle Exit");
        printf("\n3. View Parking Dashboard");
        printf("\n4. Search Vehicle");
        printf("\n5. Blocked Vehicle Rescue");
        printf("\n6. Revenue Report");
        printf("\n7. Save Data");
        printf("\n8. Exit");

        printf("\n\nEnter your choice: ");

        // Validate menu input
        if (scanf("%d", &choice) != 1) {
            int ch;

            printf("\nInvalid input! Enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Clear invalid input
            }

            continue;
        }

        switch (choice) {
            case 1:
                vehicleEntry();
                break;

            case 2:
                vehicleExit();
                break;

            case 3:
                showDashboard();
                break;

            case 4:
                searchVehicle();
                break;

            case 5:
                rescueVehicle();
                break;

            case 6:
                revenueReport();
                break;

            case 7:
                saveData();
                printf("\nParking data saved!\n");
                break;

            case 8:
                saveData();
                printf("\nThank you for using SLOT IQ!\n");
                printf("Developed by Team Prompt Pirates.\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}
