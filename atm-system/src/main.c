#include "header.h"

void mainMenu(struct User u)
{
    int option;
    system("clear"); // Clear the console screen
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║          WELCOME TO ATM SERVICES               ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  Hello, %-38s│\n", u.name);
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│         PLEASE SELECT A SERVICE:               │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [1]  Create New Account                       │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [2]  Update Account Information               │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [3]  Check Account Details                    │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [4]  View All Accounts                        │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [5]  Make Transaction                         │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [6]  Remove Account                           │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [7]  Transfer Ownership                       │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [8]  Exit ATM                                 │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\t  Enter your choice: ");

    int status = readIntInput(&option);
    if (status != INPUT_OK)
    {
        printf("\n\n\t\t  ╔══════════════════════════════════════╗\n");
        if (status == INPUT_EMPTY)
            printf("\t\t  ║   ✖ INPUT CANNOT BE EMPTY           ║\n");
        else
            printf("\t\t  ║   ✖ INVALID INPUT                    ║\n");
        printf("\t\t  ║   Please enter a number (1-8)        ║\n");
        printf("\t\t  ╚══════════════════════════════════════╝\n");
        printf("\n\t\t  Press Enter to continue...");
        getchar();
        mainMenu(u);
        return;
    }

    switch (option)
    {
    case 1:
        createNewAcc(u);
        break;
    case 2:
        //* TODO : add your **Update account information** function
        updateAccountInfo(u);
        break;
    case 3:
        //* TODO : add your **Check the details of existing accounts** function
        checkAccountDetails(u);
        break;
    case 4:
        checkAllAccounts(u);
        break;
    case 5:
        //* TODO : add your **Make transaction** function
        makeTransaction(u);
        break;
    case 6:
        //* TODO : add your **Remove existing account** function
        removeExistingAccount(u);
        break;
    case 7:
        //* TODO : add your **Transfer ownership** function
        transferOwnership(u);

        break;
    case 8:
        system("clear");
        printf("\n\n");
        printf("\t\t╔════════════════════════════════════════╗\n");
        printf("\t\t║   EXIT ATM                             ║\n");
        printf("\t\t├────────────────────────────────────────┤\n");
        printf("\t\t║                                        ║\n");
        printf("\t\t║   [1] Return to Login                  ║\n");
        printf("\t\t║   [2] Quit                             ║\n");
        printf("\t\t║                                        ║\n");
        printf("\t\t╚════════════════════════════════════════╝\n\n");
        printf("\t\t  Enter your choice: ");

        int exitChoice;
        int exitStatus = readIntInput(&exitChoice);
        if (exitStatus == INPUT_OK)
        {
            if (exitChoice == 1)
            {
                system("clear");
                initMenu(u); // Return to login/register menu
                return;
            }
            else if (exitChoice == 2)
            {
                system("clear");
                printf("\n\n");
                printf("\t\t╔════════════════════════════════════════════════╗\n");
                printf("\t\t║                                                ║\n");
                printf("\t\t║     Thank you for using our ATM services!      ║\n");
                printf("\t\t║                                                ║\n");
                printf("\t\t║          Have a wonderful day!                 ║\n");
                printf("\t\t║                                                ║\n");
                printf("\t\t╚════════════════════════════════════════════════╝\n\n");
                exit(0);
            }
            else
            {
                printf("\n✖ Invalid choice.\n");
                printf("Press Enter to continue...");
                getchar();
                mainMenu(u);
                return;
            }
        }
        else
        {
            printf("\n✖ Invalid input.\n");
            printf("Press Enter to continue...");
            getchar();
            mainMenu(u);
            return;
        }
        break;
    default:
        printf("\n\n\t\t  ╔══════════════════════════════════════╗\n");
        printf("\t\t  ║   ✖ INVALID OPTION                  ║\n");
        printf("\t\t  ║   Please select option 1-8          ║\n");
        printf("\t\t  ╚══════════════════════════════════════╝\n");
        printf("\n\t\t  Press Enter to continue...");
        getchar();
        getchar();
        mainMenu(u);
        return;
    }
};

void initMenu(struct User *u)
{
    int r = 0;
    int option;
    int attempts = 0;
    const int MAX_ATTEMPTS = 5;

    system("clear");
    printf("\n\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║              ATM BANKING SYSTEM                ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║            Welcome to Our Services             ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│          AUTHENTICATION REQUIRED               │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [1]  Login to Existing Account                │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [2]  Register New Account                     │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t│  [3]  Exit                                     │\n");
    printf("\t\t│                                                │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\t  Enter your choice: ");

    while (!r && attempts < MAX_ATTEMPTS)
    {
        printf("\nAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        int status = readIntInput(&option);
        if (status != INPUT_OK)
        {
            if (status == INPUT_EMPTY)
                printf("\nInput cannot be empty! Please enter a number (1-3): ");
            else
                printf("\nInvalid input! Please enter a number (1-3): ");
            attempts++;
            continue;
        }

        attempts = 0; // Reset on successful input

        switch (option)
        {
        case 1:
            loginMenu(u->name, u->password);
            if (checkLogin(u->name, u->password))
            {
                printf("\n\n");
                printf("\t\t  ╔══════════════════════════════════════╗\n");
                printf("\t\t  ║   ✔ LOGIN SUCCESSFUL                 ║\n");
                printf("\t\t  ║   Welcome, %-25s║\n", u->name);
                printf("\t\t  ╚══════════════════════════════════════╝\n");

                // Get user ID
                u->id = getUserIdByName(u->name);

                printf("\n\t\t  Press Enter to continue...");
                getchar();
                r = 1;
            }
            else
            {
                system("clear");
                printf("\n\n");
                printf("\t\t  ╔══════════════════════════════════════╗\n");
                printf("\t\t  ║   ✖ AUTHENTICATION FAILED            ║\n");
                printf("\t\t  ║   Invalid username or password       ║\n");
                printf("\t\t  ║   Please try again                   ║\n");
                printf("\t\t  ╚══════════════════════════════════════╝\n");
                printf("\n\t\t  Press Enter to continue...");
                getchar();
                getchar();
                initMenu(u);
                return;
            }
            break;
        case 2:
            registerMenu(u);
            printf("\n\n");
            printf("\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   ✔ REGISTRATION SUCCESSFUL          ║\n");
            printf("\t\t  ║   Welcome, %-25s║\n", u->name);
            printf("\t\t  ║   You can now use your account       ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to continue...");
            getchar();
            r = 1;
            break;
        case 3:
            printf("\n\n");
            printf("\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   Thank you for visiting our ATM     ║\n");
            printf("\t\t  ║   Have a great day!                  ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n\n");
            exit(0);
            break;
        default:
            printf("\nInvalid operation! Please choose 1, 2, or 3: ");
            attempts++;
            break;
        }
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        system("clear");
        printf("\n\n");
        printf("\t\t╔════════════════════════════════════════╗\n");
        printf("\t\t║   ✖ TOO MANY FAILED ATTEMPTS           ║\n");
        printf("\t\t║                                        ║\n");
        printf("\t\t║   [1] Return to Menu                   ║\n");
        printf("\t\t║   [2] Exit                             ║\n");
        printf("\t\t╚════════════════════════════════════════╝\n\n");
        printf("Enter your choice: ");

        int choice;
        int choiceStatus = readIntInput(&choice);
        if (choiceStatus == INPUT_OK)
        {
            if (choice == 1)
            {
                initMenu(u); // Return to initMenu
            }
            else if (choice == 2)
            {
                printf("\n\nThank you for using our ATM services!\n\n");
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
};

int main()
{
    struct User u;

    initMenu(&u);
    mainMenu(u);
    return 0;
}
