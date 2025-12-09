#include <stdio.h>
#include <string.h>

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

char menu[5][100] = {
    "1. Add a entry",
    "2. List entries",
    "3. View a entry",
    "4. Delete a entry",
    "5. Save and quit"};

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
    printf("Successfully added the New Entry ");

    printf("Save?.. Y or N\n");
    char c;
    scanf(" %c", &c);

    if (c == 'Y' || c == 'y')
        saveEntry(entries, currentEntryCount, key);

    return;
}

void listEntries()
{

    for (int i = 0; i < currentEntryCount; i++)
        printf("%d. %s \n", i + 1, entries[i].service);

    if (currentEntryCount == 0)
    {
        printf("No entries to view \n");
        return;
    }

    return;
}

void viewEntry()
{

    for (int i = 0; i < currentEntryCount; i++)
        printf("%d - %s \n", i + 1, entries[i].service);

    if (currentEntryCount == 0)
    {
        printf("No entries to view \n");
        return;
    }

    int temp;

    scanf("%d", &temp);
    temp--;

    printf("Service: %s\n", entries[temp].service);
    printf("Username: %s\n", entries[temp].username);
    printf("Password: %s\n", entries[temp].password);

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
        printf("Invalid Entry: \n");

    for (int i = temp; i < currentEntryCount - 1; i++)
        entries[i] = entries[i + 1];

    currentEntryCount--; // Decrease the total count
    saveEntry(entries, currentEntryCount, key);
    printf("Service: %s deleted\n", entries[temp].service);
}

int main()
{
    char masterKey[100];

    printf("--- PASSWORD MANAGER ---\n");
    printf("Enter Master Key to unlock: ");
    scanf("%s", masterKey);

    // Pass the key to load
    loadEntry(masterKey);
    int running = 1;

    while (running)
    {

        printf("--------**** PASSY IS HERE **** ---------\n\n");
        for (int i = 0; i < 5; i++)
            printf("%s\n", menu[i]);

        int input;
        printf("Select an option: ");
        scanf("%d", &input);
        switch (input)
        {
        case 1:
            addEntry(masterKey);
            break;
        case 2:
            listEntries();
            break;
        case 3:
            viewEntry();
            break;
        case 4:
            deleteEntry(masterKey);
            break;
        case 5:
            saveEntry(entries, currentEntryCount, masterKey);
            printf("Exiting the program\n");
            running = 0;
            break;
        default:
            saveEntry(entries, currentEntryCount, masterKey);
            printf("Invalid option\n");
            running = 0;
            printf("Crash Exiting the program\n");
            break;
        }
    }

    return 0;
}
