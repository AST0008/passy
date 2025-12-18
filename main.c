#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ANSI Color Codes for UI
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_RESET "\x1b[0m"
#define COLOR_BOLD "\x1b[1m"

// UI Helper Functions
void clearScreen()
{
    printf("\033[H\033[J");
}

void printHeader(const char *title)
{
    printf("\n" COLOR_CYAN "========================================" COLOR_RESET "\n");
    printf("   %s\n", title);
    printf(COLOR_CYAN "========================================" COLOR_RESET "\n");
}

// constants
#define MAX_ENTRIES 100 // number of passwords i want to store
#define ENTRY_SIZE 100
#define MAX_PASSWORD_SIZE 128

int currentEntryCount = 0;
char validationString[6] = "VALID";

typedef struct Entry
{
    char service[ENTRY_SIZE];
    char username[ENTRY_SIZE];
    char password[MAX_PASSWORD_SIZE];
} Entry;

Entry entries[MAX_ENTRIES];

char menu[6][100] = {
    "1. Add a entry",
    "2. List entries",
    "3. View a entry",
    "4. Delete a entry",
    "5. Edit a entry",
    "6. Save and quit"};

void toggleEncryption(Entry *entries, int currentEntryCount, char *key)
{

    for (int i = 0; i < currentEntryCount; i++)
    {
        for (int j = 0; j < strlen(entries[i].service); j++)
        {
            entries[i].service[j] ^= key[j % strlen(key)];
        }

        for (int j = 0; j < strlen(entries[i].username); j++)
        {

            entries[i].username[j] ^= key[j % strlen(key)];
        }
        for (int j = 0; j < strlen(entries[i].password); j++)
        {
            entries[i].password[j] ^= key[j % strlen(key)];
        }
    }
}

void saveEntry(Entry *entries, int currentEntryCount, char *key)
{

    // toggleEncryption(entries, currentEntryCount, key);
    FILE *fptr;

    fptr = fopen("vault.dat", "wb");
    toggleEncryption(entries, currentEntryCount, key);
    fwrite(&currentEntryCount, sizeof(int), 1, fptr);
    fwrite(entries, sizeof(Entry), currentEntryCount, fptr);

    fclose(fptr);

    toggleEncryption(entries, currentEntryCount, key);

    printf("Vault saved successfully!\n");
}

int loadEntry(char *key)
{
    FILE *fptr;
    fptr = fopen("vault.dat", "rb");

    if (!fptr)
    {
        printf("No existing vault found. Starting a new vault.\n");
        return 0;
    }

    fread(&currentEntryCount, sizeof(int), 1, fptr);
    fread(entries, sizeof(Entry), currentEntryCount, fptr);
    fclose(fptr);

    // 2. Now that data is in RAM, unscramble it using the key provided
    toggleEncryption(entries, currentEntryCount, key);

    return 1; // Success
}

void addEntry(char *key)
{

    if (currentEntryCount >= MAX_ENTRIES)
    {
        printf("Maximum entry limit reached!\n");
        return;
    }
    printf("Service: ");
    // scanf("%s", entries[currentEntryCount].service);
    getchar();
    fgets(entries[currentEntryCount].service, ENTRY_SIZE, stdin);
    entries[currentEntryCount].service[strcspn(entries[currentEntryCount].service, "\n")] = 0; // remove the extra new line character

    printf("Username: ");
    scanf("%s", entries[currentEntryCount].username);

    printf("Password: ");
    scanf("%s", entries[currentEntryCount].password);

    currentEntryCount++;
    printf(COLOR_GREEN "Successfully added the New Entry!\n" COLOR_RESET);

    printf("Save changes now? (Y/N): ");
    char c;
    scanf(" %c", &c);

    if (c == 'Y' || c == 'y')
        saveEntry(entries, currentEntryCount, key);

    return;
}

void listEntries()
{
    printHeader("STORED PASSWORDS");

    if (currentEntryCount == 0)
    {
        printf(COLOR_YELLOW "  No entries found.\n" COLOR_RESET);
        return;
    }

    printf(COLOR_BOLD "%-4s | %-20s | %-20s\n" COLOR_RESET, "ID", "Service", "Username");
    printf("------------------------------------------------\n");

    for (int i = 0; i < currentEntryCount; i++)
    {
        printf("%-4d | %-20s | %-20s\n", i + 1, entries[i].service, entries[i].username);
    }
    printf("------------------------------------------------\n");
}

void viewEntry()
{
    printHeader("VIEW ENTRY DETAILS");

    if (currentEntryCount == 0)
    {
        printf(COLOR_YELLOW "No entries to view.\n" COLOR_RESET);
        return;
    }

    for (int i = 0; i < currentEntryCount; i++)
        printf("%d - %s \n", i + 1, entries[i].service);

    printf("\nEnter ID to view: ");
    int temp;
    scanf("%d", &temp);
    temp--;

    if (temp < 0 || temp >= currentEntryCount)
    {
        printf(COLOR_RED "Invalid Entry ID.\n" COLOR_RESET);
        return;
    }

    printf("\n" COLOR_CYAN "--- Details for %s ---" COLOR_RESET "\n", entries[temp].service);
    printf(COLOR_BOLD "Service:  " COLOR_RESET "%s\n", entries[temp].service);
    printf(COLOR_BOLD "Username: " COLOR_RESET "%s\n", entries[temp].username);
    printf(COLOR_BOLD "Password: " COLOR_RESET "%s\n", entries[temp].password);
    printf("------------------------\n");

    printf("\nPress Enter to continue...");
    getchar();
    getchar();

    return;
}

void deleteEntry(char *key)
{

    if (currentEntryCount == 0)
    {
        printf("No entry to delete\n");
        return;
    }

    printf("Enter the id of the service which you want to delete: 1-%d", currentEntryCount);
    int temp;
    scanf("%d", &temp);
    temp--;

    if (temp < 0 || temp > currentEntryCount)
    {
        printf("Invalid Entry: \n");
        return;
    }

    for (int i = temp; i < currentEntryCount - 1; i++)
        entries[i] = entries[i + 1];

    currentEntryCount--; // Decrease the total count
    saveEntry(entries, currentEntryCount, key);
    printf("Service: %s deleted\n", entries[temp].service);
}

void editEntry(char *key)

{
    if (currentEntryCount == 0)
    {
        printf("No entry to edit\n");
        return;
    } // To be implemented

    printf("Enter the id of the service which you want to edit: 1-%d \n", currentEntryCount);
    // show the services
    for (int i = 0; i < currentEntryCount; i++)
        printf("%d - %s \n", i + 1, entries[i].service);

    int temp;
    scanf("%d", &temp);
    temp--;

    if (temp < 0 || temp > currentEntryCount)
    {
        printf("Invalid Entry: \n");
        return;
    }

    // select the fields to edit
    printf("Select field to edit:\n1. Service\n2. Username \n3. Password\n");
    int field;
    scanf("%d", &field);

    switch (field)
    {
    case 1:
        printf("Enter new Service: ");
        getchar();
        fgets(entries[temp].service, ENTRY_SIZE, stdin);
        entries[temp].service[strcspn(entries[temp].service, "\n")] = 0; // remove the extra new line character
        break;
    case 2:
        printf("Enter new Username: ");
        scanf("%s", entries[temp].username);
        break;
    case 3:
        printf("Enter new Password: ");
        scanf("%s", entries[temp].password);
        break;
    default:
        printf("Invalid field\n");
        return;
    }

    saveEntry(entries, currentEntryCount, key);
    printf("Entry updated successfully\n");
}

void copyToClipboard(const char *text)
{
    // Platform-specific clipboard copy can be implemented here

    FILE *pipe = popen("xclip -selection clipboard", "w");
    if (pipe == NULL)
    {
        printf(COLOR_RED "Error: Could not find 'xclip'. Please install it: sudo apt install xclip\n" COLOR_RESET);
        return;
    }


    fprintf(pipe, "%s", text);
    pclose(pipe);

    printf("Copied to clipboard: %s\n", text);
}



void copyPasswordToClipboard()
{
    printHeader("COPY PASSWORD TO CLIPBOARD");

    if (currentEntryCount == 0)
    {
        printf(COLOR_YELLOW "No entries to copy.\n" COLOR_RESET);
        return;
    }

    for (int i = 0; i < currentEntryCount; i++)
        printf("%d - %s \n", i + 1, entries[i].service);

    printf("\nEnter ID to copy password: ");
    int temp;
    scanf("%d", &temp);
    temp--;

    if (temp < 0 || temp >= currentEntryCount)
    {
        printf(COLOR_RED "Invalid Entry ID.\n" COLOR_RESET);
        return;
    }

    copyToClipboard(entries[temp].password);
}





int main()
{
    char masterKey[100];
    int running = 1;

    printf("--- PASSWORD MANAGER ---\n");
    printf("Enter Master Key to unlock: ");
    scanf("%s", masterKey);
    loadEntry(masterKey);
    while (running)
    {
        // clearScreen(); // Optional: Uncomment if you want a fresh screen every time
        printHeader("MAIN MENU");

        for (int i = 0; i < 6; i++)
            printf(COLOR_BLUE "%s" COLOR_RESET "\n", menu[i]);

        int input;
        printf("\n" COLOR_BOLD "Select an option: " COLOR_RESET);
        scanf("%d", &input);

        printf("\n"); // Spacer

        switch (input)
        {
        case 1:
            addEntry(masterKey);
            break;
        case 2:
            listEntries();
            // Pause so user can see the list
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        case 3:
            viewEntry();
            break;
        case 4:
            deleteEntry(masterKey);
            break;
        case 5:
            editEntry(masterKey);
            break;
        case 6:
            saveEntry(entries, currentEntryCount, masterKey);
            printf(COLOR_GREEN "Exiting the program. Stay safe!\n" COLOR_RESET);
            running = 0;
            break;
        default:
            printf(COLOR_RED "Invalid option, please try again.\n" COLOR_RESET);
            break;
        }
    }

    return 0;
}
