#include <stdio.h>
#include <string.h>

// constants
#define MAX_ENTRIES 100 // number of passwords i want to store
#define ENTRY_SIZE 100
#define MAX_PASSWORD_SIZE 128

int currentEntryCount = 0;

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

void saveEntry(Entry *entries, int currentEntryCount)
{

    FILE *fptr;

    fptr = fopen("vault.dat", "wb");
    fwrite(&currentEntryCount, sizeof(int), 1, fptr);
    fwrite(entries, sizeof(Entry), currentEntryCount, fptr);

    fclose(fptr);
}

void loadEntry()
{
    FILE *fptr;
    fptr = fopen("vault.dat", "rb");

    if (!fptr)
        return;

    fread(&currentEntryCount, sizeof(int), 1, fptr);
    fread(entries, sizeof(Entry), currentEntryCount, fptr);

    fclose(fptr);
}

void addEntry()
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
        saveEntry(entries, currentEntryCount);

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

void deleteEntry()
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
    saveEntry(entries, currentEntryCount);
    printf("Service: %s deleted\n", entries[temp].service);
}

int main()
{

    loadEntry();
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
            addEntry();
            break;
        case 2:
            listEntries();
            break;
        case 3:
            viewEntry();
            break;
        case 4:
            deleteEntry();
            break;
        case 5:
            saveEntry(entries, currentEntryCount);
            printf("Exiting the program\n");
            running = 0;
            break;
        default:
            saveEntry(entries, currentEntryCount);
            printf("Invalid option\n");
            running = 0;
            printf("Crash Exiting the program\n");
            break;
        }
    }

    return 0;
}
