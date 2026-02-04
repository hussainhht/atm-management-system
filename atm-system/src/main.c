#include "header.h"

void mainMenu(struct User u)
{
    int option;
    system("clear"); // Clear the console screen
    printf("\n\n\t\t======= ATM =======\n\n");
    printf("\n\t\t-->> Feel free to choose one of the options below <<--\n");
    printf("\n\t\t[1]- Create a new account\n");
    printf("\n\t\t[2]- Update account information\n");
    printf("\n\t\t[3]- Check accounts\n");
    printf("\n\t\t[4]- Check list of owned account\n");
    printf("\n\t\t[5]- Make Transaction\n");
    printf("\n\t\t[6]- Remove existing account\n");
    printf("\n\t\t[7]- Transfer ownership\n");
    printf("\n\t\t[8]- Exit\n");

    if (scanf("%d", &option) != 1)
    {
        // Clear input buffer on error
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("\nInvalid input! Please enter a number.\n");
        printf("Press Enter to continue...");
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
        printf("\n✔ Thank you for using our ATM system!\n");
        printf("Goodbye and have a great day!\n\n");
        exit(0);
        break;
    default:
        printf("\n✖ Invalid operation! Please choose a number from 1 to 8.\n");
        printf("Press Enter to continue...");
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
    printf("\n\n\t\t======= ATM =======\n");
    printf("\n\t\t-->> Feel free to login / register :\n");
    printf("\n\t\t[1]- login\n");
    printf("\n\t\t[2]- register\n");
    printf("\n\t\t[3]- exit\n");

    while (!r && attempts < MAX_ATTEMPTS)
    {
        if (scanf("%d", &option) != 1)
        {
            // Clear input buffer on scanf error
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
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
                printf("\n\n✔ Login successful! Welcome, %s!\n", u->name);

                // Get user ID
                u->id = getUserIdByName(u->name);

                printf("Press Enter to continue...");
                getchar();
                r = 1;
            }
            else
            {
                system("clear");
                printf("\n✖ Authentication Failed!\n");
                printf("Invalid username or password. Please try again.\n\n");
                printf("Press Enter to continue...");
                getchar();
                getchar();
                initMenu(u);
                return;
            }
            break;
        case 2:
            registerMenu(u);
            printf("\n\n✔ Registration Successful! Welcome, %s!\n", u->name);
            printf("You can now use your account.\n");
            printf("Press Enter to continue...");
            getchar();
            r = 1;
            break;
        case 3:
            printf("\nThank you for using ATM. Goodbye!\n");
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
        printf("\nToo many invalid attempts. Exiting...\n");
        exit(1);
    }
};

int main()
{
    struct User u;

    initMenu(&u);
    mainMenu(u);
    return 0;
}
