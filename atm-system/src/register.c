#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

#define USERS_PATH "./data/users.txt"

int usernameExists(const char *name)
{
    if (!name)
    {
        fprintf(stderr, "Error: NULL name parameter\n");
        return 0;
    }

    FILE *fp = fopen(USERS_PATH, "r");
    if (!fp)
    {
        // File might not exist yet, that's okay
        return 0;
    }

    int id;
    char uname[20], pass[20];

    while (fscanf(fp, "%d %19s %19s", &id, uname, pass) == 3)
    {
        if (strcmp(uname, name) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int getNextUserId(void)
{
    FILE *fp = fopen(USERS_PATH, "r");
    if (!fp)
    {
        // File doesn't exist yet, start with ID 0
        return 0;
    }

    int id, lastId = -1;
    char uname[50], pass[50];

    while (fscanf(fp, "%d %49s %49s", &id, uname, pass) == 3)
    {
        if (id > lastId)
        {
            lastId = id;
        }
    }

    fclose(fp);
    return lastId + 1;
}

void appendUser(int id, const char *name, const char *pass)
{
    FILE *fp = fopen(USERS_PATH, "a");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    fprintf(fp, "%d %s %s\n", id, name, pass);
    fclose(fp);
}

void registerMenu(struct User *u)
{
    if (!u)
    {
        fprintf(stderr, "Error: NULL user parameter\n");
        exit(1);
    }

    char name[20];
    char pass[20];
    int attempts = 0;
    const int MAX_ATTEMPTS = 5;

    while (attempts < MAX_ATTEMPTS)
    {
        system("clear");
        printf("\n\n");
        printf("\t\t╔════════════════════════════════════════════════╗\n");
        printf("\t\t║                                                ║\n");
        printf("\t\t║          ATM BANKING SYSTEM                    ║\n");
        printf("\t\t║                                                ║\n");
        printf("\t\t╚════════════════════════════════════════════════╝\n");
        printf("\n\n");
        printf("\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│           NEW USER REGISTRATION                │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  Please create your account credentials        │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\n\t\tEnter username: ");
        int nameStatus = readLineInput(name, sizeof(name));
        if (nameStatus != INPUT_OK)
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            if (nameStatus == INPUT_EMPTY)
                printf("\t\t│  ✖ USERNAME CANNOT BE EMPTY                    │\n");
            else
                printf("\t\t│  ✖ INVALID INPUT                               │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            attempts++;
            continue;
        }

        if (strlen(name) > 20)
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✖ USERNAME TOO LONG                           │\n");
            printf("\t\t│  Maximum length: 20 characters                 │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            getchar();
            attempts++;
            continue;
        }

        if (usernameExists(name))
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✖ USERNAME ALREADY EXISTS                     │\n");
            printf("\t\t│  Please choose a different username            │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            getchar();
            attempts++;
            continue;
        }

        printf("\n\n\t\tEnter password: ");
        int passStatus = readLineInput(pass, sizeof(pass));
        if (passStatus != INPUT_OK)
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            if (passStatus == INPUT_EMPTY)
                printf("\t\t│  ✖ PASSWORD CANNOT BE EMPTY                    │\n");
            else
                printf("\t\t│  ✖ INVALID INPUT                               │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            attempts++;
            continue;
        }

        if (strlen(pass) > 20)
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✖ PASSWORD TOO LONG                           │\n");
            printf("\t\t│  Maximum length: 20 characters                 │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            getchar();
            attempts++;
            continue;
        }

        if (strlen(pass) < 4)
        {
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✖ PASSWORD TOO SHORT                          │\n");
            printf("\t\t│  Minimum length: 4 characters                  │\n");
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n\t\tPress Enter to continue...");
            getchar();
            getchar();
            attempts++;
            continue;
        }

        int newId = getNextUserId();

        u->id = newId;
        strcpy(u->name, name);
        strcpy(u->password, pass);

        appendUser(newId, name, pass);

        printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  ✔ REGISTRATION SUCCESSFUL                     │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  Your account has been created successfully!   │\n");
        printf("\t\t│  User ID: %-37d│\n", newId);
        printf("\t\t└────────────────────────────────────────────────┘\n");
        printf("\n\t\tPress Enter to continue...");
        getchar();
        getchar();
        break;

        printf("\n✔ Registered successfully!\n");
        printf("Press Enter to continue...");
        getchar();
        getchar();
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        system("clear");
        printf("\n\n");
        printf("\t\t╔════════════════════════════════════════╗\n");
        printf("\t\t║   ✖ TOO MANY FAILED ATTEMPTS           ║\n");
        printf("\t\t║                                        ║\n");
        printf("\t\t║   [1] Return to Login/Register Menu    ║\n");
        printf("\t\t║   [2] Exit                             ║\n");
        printf("\t\t╚════════════════════════════════════════╝\n\n");
        printf("Enter your choice: ");

        int choice;
        int choiceStatus = readIntInput(&choice);
        if (choiceStatus == INPUT_OK)
        {
            if (choice == 1)
            {
                return; // Return to initMenu
            }
            else if (choice == 2)
            {
                exit(0);
            }
            else
            {
                printf("\n✖ Invalid choice. Exiting...\n");
                exit(1);
            }
        }
        else
        {
            printf("\n✖ Invalid input. Exiting...\n");
            exit(1);
        }
    }
}
