
#ifndef PARKING_H
#define PARKING_H


#define MAX_SLOTS 10
#define MAX_NUMBER_LENGTH 20
#define RATE_PER_HOUR 20.0f

//dfining the struture
typedef struct {
    char vehicleNumber[MAX_NUMBER_LENGTH];
    int slotNumber;
    int occupied;
    int entryTime;
    int expectedExitTime; 
} Vehicle;

// variables that all files can use
extern Vehicle parking[MAX_SLOTS];
extern float totalRevenue;
extern int totalExits;
extern int demoMode;
//functions used in parking.c
void vehicleEntry(void);
void vehicleExit(void);
int findVehicle(const char number[]);
int findSmartSlot(int entryTime, int expectedExitTime);
int isOverstaying(int slotIndex, int currentTime);
int getCurrentTime(void);


// functions used in billing.c 
float calculateFee(int durationMinutes);
void printReceipt(const Vehicle *vehicle,
                  int durationMinutes,
                  float fee);

//functions used in dashboard.c 
void showDashboard(void);
void searchVehicle(void);
void revenueReport(void);

// functions used in rescue.c 
int findBlockingSlot(int slotIndex);
void rescueVehicle(void);

//functions used in filehandling.c 
void saveData(void);
void loadData(void);


#endif
