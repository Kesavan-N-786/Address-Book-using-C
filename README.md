# Address Book in C

A terminal application for creating, finding, editing, deleting and listing contacts. It checks for duplicate phone numbers and email addresses when you create or edit a contact.

## Run on Windows

Open PowerShell in the folder containing main.c. With GCC installed, run the following commands.

```powershell
gcc -std=c11 -Wall -Wextra main.c contact.c file.c -o address_book.exe
.\address_book.exe
```

## Try it

1. Choose **1** and enter a fictional name, phone number and email.
2. Choose **5** to see the saved entry in the list.
3. Choose **6** to save or **7** to save and exit. Restart in the same folder and choose **5** to verify the contact is still there.

The program stores contacts in plain text in `contacts.txt`. Keep that file private when sharing the project.

## Source files

| Files | Responsibility |
| --- | --- |
| main.c | Menu and command selection |
| contact.c and contact.h | Contact data, validation and operations |
| file.c and file.h | Loading and saving records |
