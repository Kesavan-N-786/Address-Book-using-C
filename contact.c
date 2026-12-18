
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

/* Read one complete line and reject input that exceeds the field size. */
int readInput(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
        return 0;

    char *newline = strchr(str, '\n');
    if (newline != NULL) {
        *newline = '\0';
        return 1;
    }

    int next = getchar();
    if (next == '\n' || next == EOF)
        return 1;
    while (next != '\n' && next != EOF)
        next = getchar();
    puts("Input is too long.");
    return 0;
}

int readChoice(void)
{
    char line[32], extra;
    int choice;
    if (!readInput(line, sizeof line) ||
        sscanf(line, " %1d %c", &choice, &extra) != 1)
        return 0;
    return choice;
}

static int validField(const char *value, int field)
{
    if (!value[0] || strspn(value, " \t") == strlen(value) ||
        strpbrk(value, ",\r\n") != NULL)
        return 0;

    if (field == 2)
        return strlen(value) == 10 && strspn(value, "0123456789") == 10;

    if (field == 3) {
        const char *at = strchr(value, '@');
        if (at == NULL || at == value || strchr(at + 1, '@') ||
            strpbrk(value, " \t") != NULL)
            return 0;
        const char *dot = strchr(at + 1, '.');
        return dot != NULL && dot > at + 1 && dot[1] &&
               strstr(value, "..") == NULL && value[strlen(value) - 1] != '.';
    }

    return 1;
}

/* List all contacts */
void listContacts(AddressBook *addressBook)
{
    int i, j, choice;
    Contact temp;

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\nSort contacts by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    choice = readChoice();

    if (choice < 1 || choice > 3) {
        puts("Invalid choice!");
        return;
    }

    /* Sorting using Bubble Sort */
    for (i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            int result = 0;

            if (choice == 1)
                result = strcmp(addressBook->contacts[j].name,
                                addressBook->contacts[j + 1].name);

            else if (choice == 2)
                result = strcmp(addressBook->contacts[j].phone,
                                addressBook->contacts[j + 1].phone);

            else
                result = strcmp(addressBook->contacts[j].email,
                                addressBook->contacts[j + 1].email);

            if (result > 0)
            {
                temp = addressBook->contacts[j];
                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    printf("\n------ CONTACT LIST ------\n");

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }
}

/* Initialize Address Book */
int initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    return loadContactsFromFile(addressBook);
}

/* Exit only if all changes were saved. */
int saveAndExit(AddressBook *addressBook)
{
    return saveContactsToFile(addressBook);
}

/* Create Contact */
void createContact(AddressBook *addressBook)
{
    int i;
    char name[50], phone[20], email[50];

    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("\nAddress Book is full!\n");
        return;
    }

    printf("\nEnter name: ");
    if (!readInput(name, sizeof name) || !validField(name, 1)) {
        puts("Invalid name.");
        return;
    }

    printf("Enter phone number: ");
    if (!readInput(phone, sizeof phone) || !validField(phone, 2)) {
        puts("Invalid phone.");
        return;
    }

    printf("Enter email: ");
    if (!readInput(email, sizeof email) || !validField(email, 3)) {
        puts("Invalid email.");
        return;
    }

    /* Check duplicate phone and email */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("\nPhone number already exists!\n");
            return;
        }

        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("\nEmail already exists!\n");
            return;
        }
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("\nContact created successfully!\n");
}

/* Search Contact */
void searchContact(AddressBook *addressBook)
{
    int i, choice, found = 0;
    char search[50];

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\nSearch by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    choice = readChoice();

    printf("Enter search value: ");
    if (!readInput(search, sizeof search) || !search[0])
        return;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 &&
             strcmp(addressBook->contacts[i].name, search) == 0) ||

            (choice == 2 &&
             strcmp(addressBook->contacts[i].phone, search) == 0) ||

            (choice == 3 &&
             strcmp(addressBook->contacts[i].email, search) == 0))
        {
            printf("\nContact found!\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            found = 1;
        }
    }

    if (choice < 1 || choice > 3)
        printf("\nInvalid choice!\n");
    else if (found == 0)
        printf("\nContact not found!\n");
}

/* Edit Contact */
void editContact(AddressBook *addressBook)
{
    int i, choice, found = 0;
    char search[50], newValue[50];

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\nSearch contact to edit by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    choice = readChoice();

    printf("Enter search value: ");
    if (!readInput(search, sizeof search) || !search[0])
        return;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 &&
             strcmp(addressBook->contacts[i].name, search) == 0) ||

            (choice == 2 &&
             strcmp(addressBook->contacts[i].phone, search) == 0) ||

            (choice == 3 &&
             strcmp(addressBook->contacts[i].email, search) == 0))
        {
            printf("\nContact found!\n");
            printf("1. Edit Name\n");
            printf("2. Edit Phone\n");
            printf("3. Edit Email\n");
            printf("Enter choice: ");
            choice = readChoice();

            printf("Enter new value: ");
            if (choice < 1 || choice > 3)
                return;
            int size = choice == 2 ? sizeof addressBook->contacts[i].phone
                                   : sizeof newValue;
            if (!readInput(newValue, size) || !validField(newValue, choice)) {
                puts("Invalid contact detail.");
                return;
            }

            if (choice == 1)
            {
                strcpy(addressBook->contacts[i].name, newValue);
            }
            else if (choice == 2)
            {
                int j, duplicate = 0;

                for (j = 0; j < addressBook->contactCount; j++)
                {
                    if (j != i &&
                        strcmp(addressBook->contacts[j].phone,
                               newValue) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("\nPhone number already exists!\n");
                    return;
                }

                strcpy(addressBook->contacts[i].phone, newValue);
            }
            else if (choice == 3)
            {
                int j, duplicate = 0;

                for (j = 0; j < addressBook->contactCount; j++)
                {
                    if (j != i &&
                        strcmp(addressBook->contacts[j].email,
                               newValue) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("\nEmail already exists!\n");
                    return;
                }

                strcpy(addressBook->contacts[i].email, newValue);
            }
            else
            {
                printf("\nInvalid choice!\n");
                return;
            }

            printf("\nContact updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nContact not found!\n");
}

/* Delete Contact */
void deleteContact(AddressBook *addressBook)
{
    int i, j, choice, found = 0;
    char search[50];

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\nDelete contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    choice = readChoice();

    printf("Enter search value: ");
    if (!readInput(search, sizeof search) || !search[0])
        return;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 &&
             strcmp(addressBook->contacts[i].name, search) == 0) ||

            (choice == 2 &&
             strcmp(addressBook->contacts[i].phone, search) == 0) ||

            (choice == 3 &&
             strcmp(addressBook->contacts[i].email, search) == 0))
        {
            printf("\nContact found!\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            printf("Delete this contact? (y/n): ");
            char confirmation[8];
            if (!readInput(confirmation, sizeof confirmation) ||
                (strcmp(confirmation, "y") && strcmp(confirmation, "Y")))
                return;

            /* Shift remaining contacts */
            for (j = i; j < addressBook->contactCount - 1; j++)
            {
                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];
            }

            addressBook->contactCount--;

            printf("\nContact deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (choice < 1 || choice > 3)
        printf("\nInvalid choice!\n");
    else if (found == 0)
        printf("\nContact not found!\n");
}
