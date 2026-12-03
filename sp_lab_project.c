#include <stdio.h>
#include <string.h>

#define MAX_DONORS 50
#define FILE_NAME "donors.txt"

// Structure to store detailed donor information
struct Donor {
    int id;
    char name[50];
    int age;
    char gender[10];
    char bloodGroup[5];
    char phone[15];
    char city[30];
    char lastDonationDate[15];
};

// Global variables
struct Donor donors[MAX_DONORS];
int donorCount = 0;
int nextId = 101; // Donor IDs start automatically from 101

// Function Prototypes
void showHeader();
void loadDataFromFile();
void saveDataToFile();
void addDonor();
void viewAllDonors();
void searchByBloodGroup();
void searchByCity();
void printDonorCard(struct Donor d);

int main() {
    int choice;

    // Load existing records from file when program starts
    loadDataFromFile();

    while (1) {
        showHeader();
        printf("  [1] Register New Donor\n");
        printf("  [2] View All Donors\n");
        printf("  [3] Search Donor by Blood Group\n");
        printf("  [4] Search Donor by City\n");
        printf("  [5] Exit System\n");
        printf("  ======================================================\n");
        printf("  Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addDonor();
                break;
            case 2:
                viewAllDonors();
                break;
            case 3:
                searchByBloodGroup();
                break;
            case 4:
                searchByCity();
                break;
            case 5:
                printf("\n  Saving data... Thank you for using Green University System. Exiting...\n\n");
                return 0;
            default:
                printf("\n  [!] Invalid choice! Please select an option between 1 and 5.\n");
        }

        // Pause execution until user presses Enter
        printf("\n  Press ENTER to return to main menu...");
        getchar();
        getchar();
    }

    return 0;
}

// ------------------- FILE HANDLING FUNCTIONS -------------------

// Loads donor data from 'donors.txt' file into the program array
void loadDataFromFile() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        // File does not exist yet (first time running)
        return;
    }

    donorCount = 0;
    while (fscanf(file, "%d;%49[^;];%d;%9[^;];%4[^;];%14[^;];%29[^;];%14[^\n]\n",
                  &donors[donorCount].id,
                  donors[donorCount].name,
                  &donors[donorCount].age,
                  donors[donorCount].gender,
                  donors[donorCount].bloodGroup,
                  donors[donorCount].phone,
                  donors[donorCount].city,
                  donors[donorCount].lastDonationDate) != EOF) {
        donorCount++;
    }

    // Set nextId to be higher than the last registered donor ID
    if (donorCount > 0) {
        nextId = donors[donorCount - 1].id + 1;
    }

    fclose(file);
}

// Saves all donor array records back into 'donors.txt'
void saveDataToFile() {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("\n  [!] Error: Unable to save data to file!\n");
        return;
    }

    for (int i = 0; i < donorCount; i++) {
        fprintf(file, "%d;%s;%d;%s;%s;%s;%s;%s\n",
                donors[i].id,
                donors[i].name,
                donors[i].age,
                donors[i].gender,
                donors[i].bloodGroup,
                donors[i].phone,
                donors[i].city,
                donors[i].lastDonationDate);
    }

    fclose(file);
}

// ------------------- SYSTEM FUNCTIONS -------------------

// Displays the Green University Blood Donation Society header
void showHeader() {
    printf("\n======================================================\n");
    printf("   *** GREEN UNIVERSITY BLOOD DONATION SOCIETY ***    \n");
    printf("======================================================\n");
}

// Option 1: Adds a new donor and updates the file immediately
void addDonor() {
    if (donorCount >= MAX_DONORS) {
        printf("\n  [!] Storage Full! Cannot register more donors.\n");
        return;
    }

    struct Donor d;
    d.id = nextId++; // Auto-incrementing unique ID

    printf("\n  --- Enter New Donor Details ---\n");
    printf("  ID Number: %d (Auto Generated)\n", d.id);

    printf("  1. Full Name: ");
    scanf(" %[^\n]", d.name);

    printf("  2. Age: ");
    scanf("%d", &d.age);

    printf("  3. Gender (Male/Female/Other): ");
    scanf("%s", d.gender);

    printf("  4. Blood Group (e.g., A+, O-, B+): ");
    scanf("%s", d.bloodGroup);

    printf("  5. Phone Number: ");
    scanf("%s", d.phone);

    printf("  6. City: ");
    scanf(" %[^\n]", d.city);

    printf("  7. Last Donation Date (DD/MM/YYYY): ");
    scanf("%s", d.lastDonationDate);

    // Store in memory array
    donors[donorCount] = d;
    donorCount++;

    // Save to permanent file
    saveDataToFile();

    printf("\n  [✓] Donor successfully registered & saved with ID: %d!\n", d.id);
}

// Option 2: Displays all registered donors
void viewAllDonors() {
    if (donorCount == 0) {
        printf("\n  [!] No donors registered yet.\n");
        return;
    }

    printf("\n  --------------------------------------------------------------------------------------\n");
    printf("  %-6s | %-18s | %-4s | %-6s | %-13s | %-10s\n", "ID", "Name", "Age", "Blood", "Phone", "City");
    printf("  --------------------------------------------------------------------------------------\n");

    for (int i = 0; i < donorCount; i++) {
        printf("  %-6d | %-18s | %-4d | %-6s | %-13s | %-10s\n",
               donors[i].id,
               donors[i].name,
               donors[i].age,
               donors[i].bloodGroup,
               donors[i].phone,
               donors[i].city);
    }
    printf("  --------------------------------------------------------------------------------------\n");
    printf("  Total Registered Donors: %d\n", donorCount);
}

// Option 3: Searches donor by blood group
void searchByBloodGroup() {
    if (donorCount == 0) {
        printf("\n  [!] No donors registered in the system.\n");
        return;
    }

    char targetGroup[5];
    int foundCount = 0;

    printf("\n  Enter Blood Group to search (e.g., O+): ");
    scanf("%s", targetGroup);

    printf("\n  --- Donors Found for Blood Group '%s' ---\n", targetGroup);

    for (int i = 0; i < donorCount; i++) {
        if (strcasecmp(donors[i].bloodGroup, targetGroup) == 0) {
            printDonorCard(donors[i]);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf("  [!] No donors found matching this blood group.\n");
    } else {
        printf("  [✓] Total %d matching donor(s) found.\n", foundCount);
    }
}

// Option 4: Searches donor by city
void searchByCity() {
    if (donorCount == 0) {
        printf("\n  [!] No donors registered in the system.\n");
        return;
    }

    char targetCity[30];
    int foundCount = 0;

    printf("\n  Enter City Name to search: ");
    scanf(" %[^\n]", targetCity);

    printf("\n  --- Donors Found in '%s' ---\n", targetCity);

    for (int i = 0; i < donorCount; i++) {
        if (strcasecmp(donors[i].city, targetCity) == 0) {
            printDonorCard(donors[i]);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf("  [!] No donors found in this city.\n");
    } else {
        printf("  [✓] Total %d matching donor(s) found.\n", foundCount);
    }
}

// Helper function to print single donor card
void printDonorCard(struct Donor d) {
    printf("  --------------------------------------\n");
    printf("  ID                : %d\n", d.id);
    printf("  Name              : %s (%d yrs, %s)\n", d.name, d.age, d.gender);
    printf("  Blood Group       : %s\n", d.bloodGroup);
    printf("  Phone             : %s\n", d.phone);
    printf("  City              : %s\n", d.city);
    printf("  Last Donation Date: %s\n", d.lastDonationDate);
    printf("  --------------------------------------\n");
}
