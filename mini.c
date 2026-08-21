#include <stdio.h>
#include <string.h>
#include <time.h>

int parkSlot[500] = {0};
char vNumber[500][20];
int vType[500];
int inTime[500];
int totalVehicle = 0;
int totalMoney = 0;

// Function to get current hour
int getCurrentHour() {
    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    return tm_info->tm_hour;
}

// Menu
void showMenu() {
    printf("\n\n====== PARKING MANAGEMENT SYSTEM ======");
    printf("\n1. Add Vehicle");
    printf("\n2. Remove Vehicle");
    printf("\n3. View Parked Vehicles");
    printf("\n4. Search Vehicle");
    printf("\n5. Show Total Income");
    printf("\n6. Exit");
}

// Add Vehicle (Auto Entry Time)
void addVehicle() {
    int i, type;
    char num[20];

    if(totalVehicle == 500) {
        printf("\nParking is full!");
        return;
    }

    printf("\nEnter vehicle number: ");
    scanf("%s", num);

    printf("\nSelect vehicle type:");
    printf("\n1. 2 Wheeler");
    printf("\n2. 4 Wheeler");
    printf("\n3. 6-12 Wheeler");
    printf("\nEnter choice: ");
    scanf("%d", &type);

    if(type != 1 && type != 2 && type != 3) {
        printf("\nInvalid type!");
        return;
    }

    int time = getCurrentHour(); // auto time
    printf("Entry Time (Auto): %d\n", time);

    for(i = 0; i < 500; i++) {
        if(parkSlot[i] == 0) {
            parkSlot[i] = 1;
            strcpy(vNumber[i], num);
            vType[i] = type;
            inTime[i] = time;
            totalVehicle++;
            printf("\nVehicle parked at slot %d", i+1);
            break;
        }
    }
}

// Remove Vehicle (Auto Exit Time + Billing)
void removeVehicle() {
    int i, outTime, stayHour, charge;
    char num[20];

    printf("\nEnter vehicle number to exit: ");
    scanf("%s", num);

    for(i = 0; i < 500; i++) {
        if(parkSlot[i] == 1 && strcmp(vNumber[i], num) == 0) {

            outTime = getCurrentHour(); // auto exit time
            printf("Exit Time (Auto): %d\n", outTime);

            if(outTime >= inTime[i])
                stayHour = outTime - inTime[i];
            else
                stayHour = (24 - inTime[i]) + outTime;

            if(stayHour < 1)
                stayHour = 1;

            if(vType[i] == 1)
                charge = stayHour * 10;
            else if(vType[i] == 2)
                charge = stayHour * 20;
            else
                charge = stayHour * 40;

            totalMoney += charge;
            parkSlot[i] = 0;
            totalVehicle--;

            printf("\nTotal Hours = %d", stayHour);
            printf("\nParking Charge = Rs.%d", charge);
            return;
        }
    }

    printf("\nVehicle not found!");
}

// View Vehicles
void viewVehicles() {
    int i;
    printf("\n--- Parked Vehicles ---");
    for(i = 0; i < 500; i++) {
        if(parkSlot[i] == 1) {
            printf("\nSlot %d : %s", i+1, vNumber[i]);
        }
    }
}

// Search Vehicle
void searchVehicle() {
    int i;
    char num[20];

    printf("\nEnter vehicle number to search: ");
    scanf("%s", num);

    for(i = 0; i < 500; i++) {
        if(parkSlot[i] == 1 && strcmp(vNumber[i], num) == 0) {
            printf("\nVehicle found at slot %d", i+1);
            return;
        }
    }

    printf("\nVehicle not found!");
}

// Show Income
void showIncome() {
    printf("\nTotal Income = Rs.%d", totalMoney);
}

// Main Function
int main() {
    int choice;

    while(1) {
        showMenu();
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addVehicle(); break;
            case 2: removeVehicle(); break;
            case 3: viewVehicles(); break;
            case 4: searchVehicle(); break;
            case 5: showIncome(); break;
            case 6: return 0;
            default: printf("\nInvalid choice!");
        }
    }
}