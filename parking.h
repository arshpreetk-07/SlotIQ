
#ifndef PARKING_H
#define PARKING_H

/* SLOT IQ - Smart Campus Parking & Rescue System */
/* Team: Prompt Pirates | Batch: B18 | Team: B18-T03 */

#define MAX_SLOTS 10
#define MAX_NUMBER_LENGTH 20
#define RATE_PER_HOUR 20.0f

/* Information stored for each parking slot */
typedef struct {
    char vehicleNumber[MAX_NUMBER_LENGTH];
    int slotNumber;
    int occupied;
    int entryTime;
    int expectedExitTime; 
} Vehicle;

/* Shared parking data */
extern Vehicle parking[MAX_SLOTS];
extern float totalRevenue;
extern int totalExits;

/* Core parking operations - parking.c */
void vehicleEntry(void);
void vehicleExit(void);

int findVehicle(const char number[]);
int findSmartSlot(int entryTime, int expectedExitTime);
int isOverstaying(int slotIndex, int currentTime);


/* Billing operations - billing.c */
float calculateFee(int durationMinutes);
void printReceipt(const Vehicle *vehicle,
                  int durationMinutes,
                  float fee);

/* Dashboard operations - dashboard.c */
void showDashboard(void);
void searchVehicle(void);
void revenueReport(void);

/* Blocked vehicle rescue - rescue.c */
int findBlockingSlot(int slotIndex);
void rescueVehicle(void);

/* File handling - filehandling.c */
void saveData(void);
void loadData(void);


#endif
