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
    char uname[50], pass[50];

    while (fscanf(fp, "%d %49s %49s", &id, uname, pass) == 3)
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

    char name[50];
    char pass[50];
    int attempts = 0;
    const int MAX_ATTEMPTS = 5;

    while (attempts < MAX_ATTEMPTS)
    {
        system("clear");
        printf("\n\n\t\t======= ATM =======\n");
        printf("\n\t\t-->> Register new user:\n");
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);

        printf("\nEnter username: ");
        int nameStatus = readLineInput(name, sizeof(name));
        if (nameStatus != INPUT_OK)
        {
            if (nameStatus == INPUT_EMPTY)
                printf("\n✖ Username cannot be empty. Try again.\n");
            else
                printf("\n✖ Invalid input. Try again.\n");
            printf("Press Enter to continue...");
            getchar();
            attempts++;
            continue;
        }

        if (usernameExists(name))
        {
            printf("\n✖ Username already exists. Try another one.\n");
            printf("Press Enter to continue...");
            getchar();
            getchar();
            attempts++;
            continue;
        }

        printf("\nEnter password: ");
        int passStatus = readLineInput(pass, sizeof(pass));
        if (passStatus != INPUT_OK)
        {
            if (passStatus == INPUT_EMPTY)
                printf("\n✖ Password cannot be empty. Try again.\n");
            else
                printf("\n✖ Invalid input. Try again.\n");
            printf("Press Enter to continue...");
            getchar();
            attempts++;
            continue;
        }

        if (strlen(pass) < 4)
        {
            printf("\n✖ Password too short. Minimum 4 characters.\n");
            printf("Press Enter to continue...");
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

        printf("\n✔ Registered successfully!\n");
        printf("Press Enter to continue...");
        getchar();
        getchar();
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        printf("\n✖ Too many failed attempts. Exiting...\n");
        exit(1);
    }
}
