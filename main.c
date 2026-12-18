
#include <stdio.h>
#include "contact.h"
#include "file.h"

int main(void)
{
    int choice;

    AddressBook addressBook;

    // Initialize Address Book
    if (!initialize(&addressBook))
        return 1;

    for (;;)
    {
        printf("\n========== ADDRESS BOOK ==========\n");

        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        choice = readChoice();
        if (feof(stdin) || ferror(stdin))
            return 1;

        switch (choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
                listContacts(&addressBook);
                break;

            case 6:
                saveContactsToFile(&addressBook);
                break;

            case 7:
                printf("\nSaving and Exiting...\n");
                if (saveAndExit(&addressBook))
                    return 0;
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    }
}
