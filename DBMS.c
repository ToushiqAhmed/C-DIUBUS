#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_BUSES 100
#define MAX_BOOKINGS 1000

// =====================================================
// STRUCTURES AND GLOBAL VARIABLES
// Shared by all five group members
// =====================================================

struct Bus {
    int busID;
    char busNumber[20];
    char route[30];
    char departureTime[20];
    int row;
    int column;
};

struct Booking {
    int studentID;
    int busID;
};

struct Bus buses[MAX_BUSES];
struct Booking bookings[MAX_BOOKINGS];

int busCount = 0;
int bookingCount = 0;


// =====================================================
// COMMON INPUT FUNCTIONS
// Used to prevent invalid-input and infinite-loop problems
// =====================================================

int readLine(char text[], int size) {
    int ch;
    size_t length;

    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    length = strlen(text);

    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear extra characters from the input line
        }
    }

    return 1;
}

int readInt(const char prompt[], int *number) {
    char line[100];
    char *end;
    long value;

    printf("%s", prompt);

    if (!readLine(line, sizeof(line))) {
        return 0;
    }

    value = strtol(line, &end, 10);

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (line[0] == '\0' || *end != '\0') {
        printf("Invalid input! Please enter a number.\n");
        return -1;
    }

    if (value < -2147483647L - 1 || value > 2147483647L) {   //Protects the program from unexpected input
        printf("Number is out of range!\n");
        return -1;
    }

    *number = (int)value;
    return 1;
}

int readWord(const char prompt[], char text[], int size) {
    printf("%s", prompt);

    if (!readLine(text, size)) {
        return 0;
    }

    if (text[0] == '\0') {
        printf("Input cannot be empty!\n");
        return -1;
    }

    return 1;
}

int sameText(const char first[], const char second[]) {
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0') {
        if (tolower((unsigned char)first[i]) !=
            tolower((unsigned char)second[i])) {
            return 0;
        }
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

void normalizeTime(char time[]) {
    char cleaned[20];
    int i, j = 0;

    for (i = 0; time[i] != '\0' && j < 19; i++) {
        if (!isspace((unsigned char)time[i])) {
            cleaned[j++] = (char)toupper((unsigned char)time[i]);
        }
    }
    cleaned[j] = '\0';

    if (strcmp(cleaned, "1:00") == 0 ||
        strcmp(cleaned, "01:00") == 0 ||
        strcmp(cleaned, "1:00PM") == 0 ||
        strcmp(cleaned, "01:00PM") == 0) {
        strcpy(time, "01:00PM");
    } else {
        strcpy(time, cleaned);
    }
}


// =====================================================
// PERSON 1: FILE HANDLING
// Functions: saveData() and loadData()
// Purpose: Save and load bus and reservation information
// =====================================================

void saveBusData() {
    FILE *file;
    int i;

    file = fopen("buses.txt", "w");

    if (file == NULL) {
        printf("Error saving bus information!\n");
        return;
    }

    fprintf(file, "%d\n", busCount);

    for (i = 0; i < busCount; i++) {
        fprintf(file, "%d %s %s %s %d %d\n",
                buses[i].busID,
                buses[i].busNumber,
                buses[i].route,
                buses[i].departureTime,
                buses[i].row,
                buses[i].column);
    }

    fclose(file);
}

void saveBookingData() {
    FILE *file;
    int i;

    file = fopen("bookings.txt", "w");

    if (file == NULL) {
        printf("Error saving reservation information!\n");
        return;
    }

    fprintf(file, "%d\n", bookingCount);

    for (i = 0; i < bookingCount; i++) {
        fprintf(file, "%d %d\n",
                bookings[i].studentID,
                bookings[i].busID);
    }

    fclose(file);
}

void saveData() {
    saveBusData();
    saveBookingData();
}

void loadData() {
    FILE *file;
    int i;
    int busFileMissing = 0;

    file = fopen("buses.txt", "r");

    if (file == NULL) {
        // Sample bus information for the first run
        busFileMissing = 1;
        busCount = 3;

        buses[0].busID = 1;
        strcpy(buses[0].busNumber, "DIU-01");
        strcpy(buses[0].route, "Dhanmondi");
        strcpy(buses[0].departureTime, "01:00PM");
        buses[0].row = 1;
        buses[0].column = 2;

        buses[1].busID = 2;
        strcpy(buses[1].busNumber, "DIU-02");
        strcpy(buses[1].route, "Mirpur");
        strcpy(buses[1].departureTime, "01:00PM");
        buses[1].row = 1;
        buses[1].column = 4;

        buses[2].busID = 3;
        strcpy(buses[2].busNumber, "DIU-03");
        strcpy(buses[2].route, "Narayanganj");
        strcpy(buses[2].departureTime, "01:00PM");
        buses[2].row = 2;
        buses[2].column = 1;
    } else {
        if (fscanf(file, "%d", &busCount) != 1 ||
            busCount < 0 || busCount > MAX_BUSES) {
            busCount = 0;
        }

        for (i = 0; i < busCount; i++) {
            if (fscanf(file, "%d %19s %29s %19s %d %d",
                       &buses[i].busID,
                       buses[i].busNumber,
                       buses[i].route,
                       buses[i].departureTime,
                       &buses[i].row,
                       &buses[i].column) != 6) {
                busCount = i;
                break;
            }
        }

        fclose(file);
    }

    // Load reservations BEFORE saving any default bus information.
    file = fopen("bookings.txt", "r");

    if (file == NULL) {
        bookingCount = 0;
    } else {
        if (fscanf(file, "%d", &bookingCount) != 1 ||
            bookingCount < 0 || bookingCount > MAX_BOOKINGS) {
            bookingCount = 0;
        }

        for (i = 0; i < bookingCount; i++) {
            if (fscanf(file, "%d %d",
                       &bookings[i].studentID,
                       &bookings[i].busID) != 2) {
                bookingCount = i;
                break;
            }
        }

        fclose(file);
    }

    // Project requirement: all buses depart at 1:00 PM.
    for (i = 0; i < busCount; i++) {
        strcpy(buses[i].departureTime, "01:00PM");
    }

    // Save after both files have been loaded, so old bookings are preserved.
    if (busFileMissing) {
        saveBusData();
    } else {
        saveBusData();
    }
}


// =====================================================
// PERSON 2: BUS SEARCH AND RESERVATION
// Function: searchAndReserveBus()
// Purpose: Search buses and reserve a seat
// =====================================================

void searchAndReserveBus() {
    char route[30];
    char time[20];
    char answer[10];

    int i;
    int found = 0;
    int busID;
    int studentID;
    int selectedBus = -1;
    int inputStatus;

    inputStatus = readWord("\nEnter your destination: ", route, sizeof(route));
    if (inputStatus <= 0) return;

    inputStatus = readWord("Enter your preferred time (example: 1:00): ",
                           time, sizeof(time));
    if (inputStatus <= 0) return;

    normalizeTime(time);

    printf("\n========== AVAILABLE BUSES ==========\n");

    for (i = 0; i < busCount; i++) {
        if (sameText(buses[i].route, route) &&
            strcmp(buses[i].departureTime, time) == 0) {

            printf("\nBus ID: %d\n", buses[i].busID);
            printf("Bus Number: %s\n", buses[i].busNumber);
            printf("Route: %s\n", buses[i].route);
            printf("Departure Time: %s\n", buses[i].departureTime);
            printf("Bus Position: Row %d, Column %d\n",
                   buses[i].row, buses[i].column);

            found = 1;
        }
    }

    if (found == 0) {
        printf("\nSorry! No bus found for this route and time.\n");
        return;
    }

    inputStatus = readInt("\nEnter the Bus ID you want to reserve: ", &busID);
    if (inputStatus <= 0) return;

    for (i = 0; i < busCount; i++) {
        if (buses[i].busID == busID &&
            sameText(buses[i].route, route) &&
            strcmp(buses[i].departureTime, time) == 0) {
            selectedBus = i;
            break;
        }
    }

    if (selectedBus == -1) {
        printf("Invalid Bus ID!\n");
        return;
    }

    inputStatus = readWord("\nDo you want to reserve a seat? (yes/no): ",
                           answer, sizeof(answer));
    if (inputStatus <= 0) return;

    if (!sameText(answer, "yes")) {
        printf("Reservation not completed.\n");
        return;
    }

    inputStatus = readInt("Enter your Student ID: ", &studentID);
    if (inputStatus <= 0) return;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].studentID == studentID &&
            bookings[i].busID == busID) {
            printf("You have already reserved this bus!\n");
            return;
        }
    }

    if (bookingCount >= MAX_BOOKINGS) {
        printf("Reservation storage is full!\n");
        return;
    }

    bookings[bookingCount].studentID = studentID;
    bookings[bookingCount].busID = busID;
    bookingCount++;

    saveBookingData();

    printf("\nYour seat has been reserved!\n");
}


// =====================================================
// PERSON 3: DISPLAY BUS INFORMATION
// Functions: viewAllBuses() and viewBusPosition()
// Purpose: Show all buses and their positions
// =====================================================

void viewAllBuses() {
    int i;

    printf("\n========== ALL BUSES ==========\n");

    if (busCount == 0) {
        printf("No bus information available.\n");
        return;
    }

    printf("%-8s %-12s %-15s %-12s %-10s\n",
           "Bus ID", "Bus Number", "Route", "Time", "Position");

    for (i = 0; i < busCount; i++) {
        printf("%-8d %-12s %-15s %-12s Row %d Col %d\n",
               buses[i].busID,
               buses[i].busNumber,
               buses[i].route,
               buses[i].departureTime,
               buses[i].row,
               buses[i].column);
    }
}

void viewBusPosition() {
    int busID;
    int i;
    int found = 0;
    int inputStatus;

    inputStatus = readInt("\nEnter Bus ID: ", &busID);
    if (inputStatus <= 0) return;

    for (i = 0; i < busCount; i++) {
        if (buses[i].busID == busID) {
            printf("\nBus Number: %s\n", buses[i].busNumber);
            printf("Route: %s\n", buses[i].route);
            printf("Bus Position: Row %d, Column %d\n",
                   buses[i].row, buses[i].column);

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Bus not found!\n");
    }
}


// =====================================================
// PERSON 4: ADD NEW BUS AND FIND BUS
// Functions: addNewBus() and findBus()
// Purpose: Add bus information and find a bus using ID
// =====================================================

int findBus(int busID) {
    int i;

    for (i = 0; i < busCount; i++) {
        if (buses[i].busID == busID) {
            return i;
        }
    }

    return -1;
}

void addNewBus() {
    int busID;
    int inputStatus;

    if (busCount >= MAX_BUSES) {
        printf("Bus storage is full!\n");
        return;
    }

    inputStatus = readInt("\nEnter Bus ID: ", &busID);
    if (inputStatus <= 0) return;

    if (findBus(busID) != -1) {
        printf("This Bus ID already exists!\n");
        return;
    }

    buses[busCount].busID = busID;

    inputStatus = readWord("Enter Bus Number: ",
                           buses[busCount].busNumber,
                           sizeof(buses[busCount].busNumber));
    if (inputStatus <= 0) return;

    inputStatus = readWord("Enter Route: ",
                           buses[busCount].route,
                           sizeof(buses[busCount].route));
    if (inputStatus <= 0) return;

    strcpy(buses[busCount].departureTime, "01:00PM");

    inputStatus = readInt("Enter Row Number: ", &buses[busCount].row);
    if (inputStatus <= 0) return;

    inputStatus = readInt("Enter Column Number: ", &buses[busCount].column);
    if (inputStatus <= 0) return;

    busCount++;

    saveBusData();

    printf("\nNew bus added successfully!\n");
}


// =====================================================
// PERSON 5: VIEW RESERVATIONS AND MAIN MENU
// Functions: viewMyReservations() and main()
// Purpose: Show student reservations and run the system
// =====================================================

void viewMyReservations() {
    int studentID;
    int i;
    int found = 0;
    int inputStatus;

    inputStatus = readInt("\nEnter your Student ID: ", &studentID);
    if (inputStatus <= 0) return;

    printf("\n========== MY RESERVATIONS ==========\n");

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].studentID == studentID) {
            int index = findBus(bookings[i].busID);

            if (index != -1) {
                printf("\nBus Number: %s\n", buses[index].busNumber);
                printf("Route: %s\n", buses[index].route);
                printf("Departure Time: %s\n",
                       buses[index].departureTime);
                found = 1;
            }
        }
    }

    if (found == 0) {
        printf("No reservation found for this Student ID.\n");
    }
}

int main() {
    int choice = 0;
    int inputStatus;

    loadData();

    do {
        printf("\n\n========================================\n");
        printf("     UNIVERSITY BUS MANAGEMENT SYSTEM\n");
        printf("========================================\n");

        printf("1. Search Bus and Reserve Seat\n");
        printf("2. View All Buses\n");
        printf("3. View Bus Position\n");
        printf("4. View My Reservations\n");
        printf("5. Add New Bus\n");
        printf("6. Exit\n");

        inputStatus = readInt("\nEnter your choice: ", &choice);

        if (inputStatus == 0) {
            // End the program if the input stream is closed.
            break;
        }

        if (inputStatus == -1) {
            continue;
        }

        switch (choice) {
            case 1:
                searchAndReserveBus();
                break;

            case 2:
                viewAllBuses();
                break;

            case 3:
                viewBusPosition();
                break;

            case 4:
                viewMyReservations();
                break;

            case 5:
                addNewBus();
                break;

            case 6:
                saveData();
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
