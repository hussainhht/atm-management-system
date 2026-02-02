#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

#define USERS_PATH "./data/users.txt"

int usernameExists(const char *name)
{
    FILE *fp = fopen(USERS_PATH, "r");
    if (!fp) return 0;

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
    if (!fp) return 0; 

    int id, lastId = -1;
    char uname[50], pass[50];

    while (fscanf(fp, "%d %49s %49s", &id, uname, pass) == 3)
    {
        lastId = id;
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
    char name[50];
    char pass[50];

    while (1)
    {
        system("clear");
        printf("\n\n\t\t======= ATM =======\n");
        printf("\n\t\t-->> Register new user:\n");

        printf("\nEnter username: ");
        scanf("%49s", name);

        if (usernameExists(name))
        {
            printf("\n✖ Username already exists. Try another one.\n");
            printf("Press Enter to continue...");
            getchar(); getchar();
            continue;
        }

        printf("\nEnter password: ");
        scanf("%49s", pass);

        int newId = getNextUserId();

        u->id = newId;
        strcpy(u->name, name);
        strcpy(u->password, pass);

        appendUser(newId, name, pass);

        printf("\n✔ Registered successfully!\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        break;
    }
}
