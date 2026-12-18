#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "file.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define CONTACT_FILE "contacts.txt"
#define TEMP_FILE CONTACT_FILE ".tmp"

int saveContactsToFile(AddressBook *addressBook)
{
    FILE *file = fopen(TEMP_FILE, "wx");
    if (file == NULL) {
        perror(TEMP_FILE);
        return 0;
    }

    int success = 1;
    for (int i = 0; i < addressBook->contactCount; ++i) {
        const Contact *contact = &addressBook->contacts[i];
        if (fprintf(file, "%s,%s,%s\n", contact->name, contact->phone,
                    contact->email) < 0) {
            success = 0;
            break;
        }
    }
    if (fclose(file) != 0)
        success = 0;

    /* Replace the existing data only after the new file is complete. */
    if (success) {
#ifdef _WIN32
        success = MoveFileExA(TEMP_FILE, CONTACT_FILE, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        success = rename(TEMP_FILE, CONTACT_FILE) == 0;
#endif
    }
    if (!success) {
        remove(TEMP_FILE);
        fputs("Could not save contacts.\n", stderr);
        return 0;
    }

    puts("Contacts saved successfully!");
    return 1;
}

int loadContactsFromFile(AddressBook *addressBook)
{
    FILE *file = fopen(CONTACT_FILE, "r");
    if (file == NULL) {
        if (errno == ENOENT)
            return 1;
        perror(CONTACT_FILE);
        return 0;
    }

    char line[128];
    int success = 1;
    while (fgets(line, sizeof line, file) != NULL) {
        char *end = line + strcspn(line, "\r\n");
        if ((*end == '\0' && !feof(file)) ||
            (int)strspn(end, "\r\n") != (int)strlen(end)) {
            success = 0;
            break;
        }
        *end = '\0';
        if (!line[0])
            continue;

        Contact contact;
        char extra;
        if (addressBook->contactCount == MAX_CONTACTS ||
            sscanf(line, "%49[^,],%19[^,],%49[^,]%c",
                   contact.name, contact.phone, contact.email, &extra) != 3) {
            success = 0;
            break;
        }
        addressBook->contacts[addressBook->contactCount++] = contact;
    }

    if (ferror(file))
        success = 0;
    fclose(file);
    if (!success)
        fputs("Could not read contacts.txt. Check the file format.\n", stderr);
    return success;
}
