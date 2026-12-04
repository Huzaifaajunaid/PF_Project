/*
    Project   : Smart Campus Parking and Access Management System
    Course    : Programming Fundamentals
    Section   : SE(1A)

    Group Members:
    26K-3011  Muhammad Huzaifa
    26K-3016  Haseeb ur Rehman
    26K-3017  Neel Kanth
*/
#include <stdio.h>
#include <string.h>
#include<stdlib.h>

struct Vehicle {
    int id;
    char type;
    char category;
    char zone;
};

int isAllowed(char ch, char allowed[]) {
    int len = strlen(allowed);
    for (int i = 0; i < len; i++) {
        if (ch == allowed[i]) {
            return 1;
        }
    }
    return 0;
}
char getValidInput(char msg[], char allowed[]) {
    char ch;
    int valid;
    do {
        printf("%s", msg);
        scanf(" %c", &ch);
        while (getchar() != '\n');
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - 32;
        }
        valid = isAllowed(ch, allowed);
        if (valid == 0) {
            printf("Wrong input '%c'. Allowed letters: %s\n", ch, allowed);
        }
    } while (valid == 0);
    return ch;
}
int readCount() {
    int n;
    printf("Enter number of expected vehicles: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number. Try again: \n");
        while (getchar() != '\n');
        return readCount();
    }
    while (getchar() != '\n');
    return n;
}
int getUnits(char type) {
    if (type == 'V') {
        return 2;
    }
    return 1;
}
// returns 1 if zone z has enough free units
int hasSpace(int zones[3][2], int z, int units) {
    int freeUnits = zones[z][0] - zones[z][1];
    if (freeUnits >= units) {
        return 1;
    }
    return 0;
}
// checks zones one by one, returns -1 if none has space
int findEmergencyZone(int zones[3][2], int z, int units) {
    if (z >= 3) {
        return -1;
    }
    if (hasSpace(zones, z, units) == 1) {
        return z;
    }
    return findEmergencyZone(zones, z + 1, units);
}
// returns zone number (0 = A, 1 = B, 2 = C) or -1 if rejected
int findZone(char type, char category, char permit, char emergency, int zones[3][2], char reason[]) {
    int units = getUnits(type);
    int pref;
    if (permit == 'N' && emergency == 'N') {
        strcpy(reason, "Invalid permit");
        return -1;
    }
    // first choice zone
    if (category == 'F') {
        pref = 0;
    }
    else if (category == 'S') {
        if (type == 'V') {
            pref = 2;
        }
        else {
            pref = 1;
        }
    }
    else {
        pref = 2;
    }
    if (hasSpace(zones, pref, units) == 1) {
        return pref;
    }
    // first choice is full
    if (emergency == 'Y') {
        int emergZone = findEmergencyZone(zones, 0, units);
        if (emergZone != -1) {
            return emergZone;
        }
    }
    else if (category == 'F' && hasSpace(zones, 2, units) == 1) {
        return 2;
    }
    if (category == 'S' && type == 'V') {
        strcpy(reason, "No suitable zone");
    }
    else {
        strcpy(reason, "No space available");
    }
    return -1;
}
// shows the reason and counts the rejected vehicle
void rejectVehicle(char reason[], int *rejected) {
    (*rejected)++;
    printf("[REJECTED]: %s\n", reason);
}
// parks the vehicle, updates the counters, warns if zone is almost full
void parkVehicle(int zones[3][2], int zone, char type, int *cars, int *bikes, int *vans) {
    int units = getUnits(type);
    int percent;
    zones[zone][1] += units;
    if (type == 'C') {
        (*cars)++;
    }
    else if (type == 'B') {
        (*bikes)++;
    }
    else {
        (*vans)++;
    }
    printf("\n[SUCCESS]: Parked in Zone %c! Remaining space: %d\n", 'A' + zone, zones[zone][0] - zones[zone][1]);
    percent = zones[zone][1] * 100 / zones[zone][0];
    if (percent > 80) {
        printf("Warning: Zone %c is %d%% full.\n", 'A' + zone, percent);
    }
}
// prints a receipt for a parked vehicle
void printReceipt(int no, char type, int zone, char zoneNames[3][20], int zones[3][2]) {
    char typeNames[3][10] = {"Car", "Bike", "Van"};
    int t = 2;
    if (type == 'C') {
        t = 0;
    }
    else if (type == 'B') {
        t = 1;
    }
    printf("------ PARKING RECEIPT ------\n");
    printf("Vehicle no : %d\n", no);
    printf("Type       : %s\n", typeNames[t]);
    printf("Zone      : %c (%s)\n", 'A' + zone, zoneNames[zone]);
    printf("Units used : %d\n", getUnits(type));
    printf("Remaining  : %d\n", zones[zone][0] - zones[zone][1]);
}
// prints the final report
void showSummary(int zones[3][2], char zoneNames[3][20], int total, int cars, int bikes, int vans, int rejected, struct Vehicle records[], int parkedCount)  {
    int usedAll = 0, capAll = 0;
    int percent, highPercent = -1, highest = 0;
    printf("\n========== SUMMARY ==========\n");
    printf("Total processed: %d\n", total);
    printf("Accepted: %d\n", cars + bikes + vans);
    printf("Rejected: %d\n", rejected);
    printf("Cars: %d, Bikes: %d, Vans: %d\n", cars, bikes, vans);
    for (int i = 0; i < 3; i++) {
        percent = zones[i][1] * 100 / zones[i][0];
        printf("Zone %c (%s): %d/%d used (%d%%), remaining %d\n", 'A' + i, zoneNames[i], zones[i][1], zones[i][0], percent, zones[i][0] - zones[i][1]);
        usedAll += zones[i][1];
        capAll += zones[i][0];
        if (percent > highPercent) {
            highPercent = percent;
            highest = i;
        }
    }
    printf("Highest occupancy: Zone %c\n", 'A' + highest);
    if (usedAll == capAll) {
        printf("Parking facility is FULL.\n");
    }
    else {
        printf("Parking facility is not full.\n");
    }
    FILE *fp = fopen("parking_report.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "========== PARKING REPORT ==========\n");
        fprintf(fp, "Total: %d | Accepted: %d | Rejected: %d\n", total, cars + bikes + vans, rejected);
        fprintf(fp, "Cars: %d, Bikes: %d, Vans: %d\n", cars, bikes, vans);
        fprintf(fp, "Parked Vehicle Log:\n");
        for (int i = 0; i < parkedCount; i++) {
            fprintf(fp, "  Vehicle #%d -> Type: %c | Category: %c | Zone: %c\n",
                    records[i].id, records[i].type, records[i].category, records[i].zone);
        }
        fprintf(fp, "================================\n\n");
        fclose(fp);
        printf("Report saved to parking_report.txt\n");
    }
}
int main() {
    int zones[3][2] = {{20, 0}, {40, 0}, {15, 0}};
    char zoneNames[3][20] = {"Faculty", "Student", "Visitor"};
    int cars = 0, bikes = 0, vans = 0, rejected = 0;
    int parkedCount = 0;
    int total;
    char type, category, permit, emergency;
    printf("=================================\n");
    printf(" SMART CAMPUS PARKING SYSTEM\n");
    printf("=================================\n");
    total = readCount();

    struct Vehicle *records = (struct Vehicle *)malloc(total * sizeof(struct Vehicle));
    if (records == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    // show the zones
    for (int i = 0; i < 3; i++) {
        printf("\nZone %c : %s", 'A' + i, zoneNames[i]);
        printf("\nCapacity: %d\n", zones[i][0]);
    }
    // take the details of each vehicle
    for (int i = 1; i <= total; i++) {
        printf("\n--- Vehicle %d ---\n", i);
        type = getValidInput("Vehicle type (C/B/V): ", "CBV");
        category = getValidInput("Category (F/S/G): ", "FSG");
        permit = getValidInput("Valid permit (Y/N): ", "YN");
        emergency = getValidInput("Emergency vehicle (Y/N): ", "YN");
        char reason[50] = "";
        int zone = findZone(type, category, permit, emergency, zones, reason);
        // park or reject
        if (zone != -1) {
            parkVehicle(zones, zone, type, &cars, &bikes, &vans);
            printReceipt(i, type, zone, zoneNames, zones);

            records[parkedCount].id = i;
            records[parkedCount].type = type;
            records[parkedCount].category = category;
            records[parkedCount].zone = 'A' + zone;
            parkedCount++;
        }
        else {
            rejectVehicle(reason, &rejected);
        }
    }
    showSummary(zones, zoneNames, total, cars, bikes, vans, rejected, records, parkedCount);
    free(records);
    return 0;
}