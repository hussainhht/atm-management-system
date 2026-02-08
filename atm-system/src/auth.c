#include <termios.h>
#include "header.h"

char *USERS = "./data/users.txt";

void loginMenu(char a[50], char pass[50])
{
    struct termios oflags, nflags;

    system("clear");
    printf("\n\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║            ATM BANKING SYSTEM                  ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│             USER AUTHENTICATION                │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  Please enter your credentials                 │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\n");
    int userStatus = INPUT_INVALID;
    while (userStatus != INPUT_OK)
    {
        printf("\t\t  Username: ");
        userStatus = readLineInput(a, 50);
        if (userStatus == INPUT_EMPTY)
        {
            printf("\n\t\t  ✖ Username cannot be empty.\n\n");
        }
        else if (userStatus != INPUT_OK)
        {
            printf("\n\t\t  ✖ Invalid username input.\n\n");
        }
    }

    // disabling echo
    if (tcgetattr(fileno(stdin), &oflags) != 0)
    {
        perror("tcgetattr");
        exit(1);
    }

    nflags = oflags;
    nflags.c_lflag &= ~ECHO;
    nflags.c_lflag |= ECHONL;

    if (tcsetattr(fileno(stdin), TCSANOW, &nflags) != 0)
    {
        perror("tcsetattr");
        exit(1);
    }

    printf("\n\t\t  Password: ");
    int passStatus = INPUT_INVALID;
    while (passStatus != INPUT_OK)
    {
        passStatus = readLineInput(pass, 50);
        if (passStatus == INPUT_EMPTY)
        {
            printf("\n\t\t  ✖ Password cannot be empty.\n\n");
            printf("\t\t  Password: ");
        }
        else if (passStatus != INPUT_OK)
        {
            printf("\n\t\t  ✖ Invalid password input.\n\n");
            printf("\t\t  Password: ");
        }
    }

    // restore terminal
    if (tcsetattr(fileno(stdin), TCSANOW, &oflags) != 0)
    {
        perror("tcsetattr");
        exit(1);
    }

    printf("\n\t\t  ┌────────────────────────────────────────┐\n");
    printf("\t\t  │  Processing... Please wait             │\n");
    printf("\t\t  └────────────────────────────────────────┘\n");
};

int checkLogin(const char *name, const char *pass)
{
    if (!name || !pass)
    {
        fprintf(stderr, "Error: NULL parameter passed to checkLogin\n");
        return 0;
    }

    if (strlen(name) == 0 || strlen(pass) == 0)
    {
        fprintf(stderr, "Error: Empty username or password\n");
        return 0;
    }

    FILE *fp = fopen("./data/users.txt", "r");
    if (!fp)
    {
        perror("Error: Could not open users database");
        return 0;
    }

    int id;
    char uname[50], upass[50];

    while (fscanf(fp, "%d %49s %49s", &id, uname, upass) == 3)
    {
        if (strcmp(uname, name) == 0 && strcmp(upass, pass) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
