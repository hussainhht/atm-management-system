#include "header.h"
#include <ctype.h>
#include <time.h>


const char *RECORDS = "./data/records.txt";
#define USERS_PATH "./data/users.txt"

// Clear any remaining input in stdin buffer
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static void trimWhitespace(char *s)
{
    char *start = s;
    while (*start && isspace((unsigned char)*start))
        start++;
    if (start != s)
        memmove(s, start, strlen(start) + 1);

    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
    {
        s[len - 1] = '\0';
        len--;
    }
}

static int containsSpace(const char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (isspace((unsigned char)s[i]))
            return 1;
    }
    return 0;
}

int readLineInput(char *buf, size_t size)
{
    if (!fgets(buf, size, stdin))
        return INPUT_INVALID;

    // Check if input was truncated (no newline found)
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n')
    {
        clearInputBuffer(); // Clear remaining input
    }

    buf[strcspn(buf, "\n")] = '\0';
    trimWhitespace(buf);
    if (buf[0] == '\0')
        return INPUT_EMPTY;
    if (containsSpace(buf))
        return INPUT_INVALID;
    return INPUT_OK;
}

int readIntInput(int *out)
{
    char buf[64];
    int st = readLineInput(buf, sizeof(buf));
    if (st != INPUT_OK)
        return st;

    char *end = NULL;
    long val = strtol(buf, &end, 10);
    while (end && (*end == ' ' || *end == '\t'))
        end++;
    if (end && *end != '\0')
        return INPUT_INVALID;
    *out = (int)val;
    return INPUT_OK;
}

int readDoubleInput(double *out)
{
    char buf[64];
    int st = readLineInput(buf, sizeof(buf));
    if (st != INPUT_OK)
        return st;

    char *end = NULL;
    double val = strtod(buf, &end);
    while (end && (*end == ' ' || *end == '\t'))
        end++;
    if (end && *end != '\0')
        return INPUT_INVALID;
    *out = val;
    return INPUT_OK;
}

int readCharInput(char *out)
{
    char buf[8];
    int st = readLineInput(buf, sizeof(buf));
    if (st != INPUT_OK)
        return st;
    if (strlen(buf) != 1)
        return INPUT_INVALID;
    *out = buf[0];
    return INPUT_OK;
}

int getUserIdByName(const char *name)
{
    FILE *fp = fopen(USERS_PATH, "r");
    if (!fp)
    {
        perror("fopen users");
        return -1;
    }

    int id;
    char uname[50], pass[50];

    while (fscanf(fp, "%d %49s %49s", &id, uname, pass) == 3)
    {
        if (strcmp(uname, name) == 0)
        {
            fclose(fp);
            return id;
        }
    }

    fclose(fp);
    return -1;
}

int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr, "%d %d %49s %d %d/%d/%d %99s %d %lf %9s",
                  &r->id,
                  &r->userId,
                  name,
                  &r->accountNbr,
                  &r->deposit.month,
                  &r->deposit.day,
                  &r->deposit.year,
                  r->country,
                  &r->phone,
                  &r->amount,
                  r->accountType) == 11;
}

void saveAccountToFile(FILE *ptr, struct User u, struct Record r)
{
    fprintf(ptr, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
            r.id,
            u.id,
            u.name,
            r.accountNbr,
            r.deposit.month,
            r.deposit.day,
            r.deposit.year,
            r.country,
            r.phone,
            r.amount,
            r.accountType);
}

void stayOrReturn(int notGood, void f(struct User u), struct User u)
{
    int option;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    if (notGood == 0)
    {
        system("clear");
        printf("\n\n");
        printf("\t\t  ╔════════════════════════════════════════╗\n");
        printf("\t\t  ║   ✖ ERROR                              ║\n");
        printf("\t\t  ╚════════════════════════════════════════╝\n");
        printf("\n");

        while (attempts < MAX_ATTEMPTS)
        {
            printf("\nAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            printf("\nEnter 0 to try again, 1 to return to main menu and 2 to exit:");

            int status = readIntInput(&option);
            if (status != INPUT_OK)
            {
                if (status == INPUT_EMPTY)
                    printf("Input cannot be empty! Please enter a number.\n");
                else
                    printf("Invalid input! Please enter a number.\n");
                attempts++;
                continue;
            }

            if (option == 0)
            {
                f(u);
                return;
            }
            else if (option == 1)
            {
                mainMenu(u);
                return;
            }
            else if (option == 2)
            {
                exit(0);
            }
            else
            {
                printf("Invalid operation! Please choose 0, 1, or 2.\n");
                attempts++;
            }
        }

        if (attempts >= MAX_ATTEMPTS)
        {
            printf("\nToo many invalid attempts. Returning to main menu...\n");
            mainMenu(u);
            return;
        }
    }
    else
    {
        while (attempts < MAX_ATTEMPTS)
        {
            printf("\nAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            printf("\nEnter 1 to go to the main menu and 0 to exit:");

            int status = readIntInput(&option);
            if (status != INPUT_OK)
            {
                if (status == INPUT_EMPTY)
                    printf("Input cannot be empty! Please enter 0 or 1.\n");
                else
                    printf("Invalid input! Please enter 0 or 1.\n");
                attempts++;
                continue;
            }

            if (option == 1)
            {
                system("clear");
                mainMenu(u);
                return;
            }
            else if (option == 0)
            {
                system("clear");
                exit(0);
            }
            else
            {
                printf("Invalid operation! Please choose 0 or 1.\n");
                attempts++;
            }
        }

        if (attempts >= MAX_ATTEMPTS)
        {
            printf("\nToo many invalid attempts. Exiting...\n");
            exit(1);
        }
    }
}

void success(struct User u)
{
    int option;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    printf("\n\n");
    printf("\t\t  ╔════════════════════════════════════════╗\n");
    printf("\t\t  ║   ✔ TRANSACTION SUCCESSFUL             ║\n");
    printf("\t\t  ║   Your request has been completed      ║\n");
    printf("\t\t  ╚════════════════════════════════════════╝\n");
    printf("\n");

    while (attempts < MAX_ATTEMPTS)
    {
        printf("\nAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("Enter 1 to go to the main menu and 0 to exit!\n");

        int status = readIntInput(&option);
        if (status != INPUT_OK)
        {
            if (status == INPUT_EMPTY)
                printf("Input cannot be empty! Please enter 0 or 1.\n");
            else
                printf("Invalid input! Please enter 0 or 1.\n");
            attempts++;
            continue;
        }

        system("clear");

        if (option == 1)
        {
            mainMenu(u);
            return;
        }
        else if (option == 0)
        {
            exit(0);
        }
        else
        {
            printf("Invalid operation! Please choose 0 or 1.\n");
            attempts++;
        }
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        printf("\nToo many invalid attempts. Returning to main menu...\n");
        mainMenu(u);
    }
}

static int current_year()
{
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    return lt->tm_year + 1900;
}

static int current_month()
{
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    return lt->tm_mon + 1;
}

static int current_day()
{
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    return lt->tm_mday;
}

void createNewAcc(struct User u)
{
    struct Record r;
    struct Record cr;
    char userName[50];
    int attempts = 0;
    const int MAX_ATTEMPTS = 10;

    FILE *pf = fopen(RECORDS, "a+");
    if (!pf)
    {
        perror("Error opening file");
        exit(1);
    }

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║          CREATE NEW ACCOUNT                    ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  Please fill in the account details:           │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n");

    // Date input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\t\tToday's Date (mm/dd/yyyy): ");
        char dateInput[32];
        int dateStatus = readLineInput(dateInput, sizeof(dateInput));
        if (dateStatus != INPUT_OK)
        {
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            if (dateStatus == INPUT_EMPTY)
                printf("\t\t  ║   ✖ DATE CANNOT BE EMPTY            ║\n");
            else
                printf("\t\t  ║   ✖ INVALID DATE FORMAT             ║\n");
            printf("\t\t  ║   Please use mm/dd/yyyy format      ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        char extra;
        if (sscanf(dateInput, "%d/%d/%d %c", &r.deposit.month, &r.deposit.day, &r.deposit.year, &extra) != 3)
        {
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   ✖ INVALID DATE FORMAT             ║\n");
            printf("\t\t  ║   Please use mm/dd/yyyy format      ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Validate date
        if (r.deposit.month < 1 || r.deposit.month > current_month() ||
            r.deposit.day < 1 || r.deposit.day > current_day() || 
            r.deposit.year < 1900 || r.deposit.year > current_year())
        {
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   ✖ INVALID DATE                    ║\n");
            printf("\t\t  ║   Please enter a valid date         ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Account Number input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\t\tAccount Number: ");
        int accStatus = readIntInput(&r.accountNbr);
        if (accStatus != INPUT_OK)
        {
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            if (accStatus == INPUT_EMPTY)
                printf("\t\t  ║   ✖ ACCOUNT NUMBER CANNOT BE EMPTY ║\n");
            else
                printf("\t\t  ║   ✖ INVALID ACCOUNT NUMBER          ║\n");
            printf("\t\t  ║   Please enter a valid number       ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        if (r.accountNbr <= 0)
        {
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   ✖ INVALID ACCOUNT NUMBER          ║\n");
            printf("\t\t  ║   Must be a positive number         ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Check for duplicate account
        rewind(pf);
        int duplicate = 0;
        while (getAccountFromFile(pf, userName, &cr))
        {
            if (strcmp(userName, u.name) == 0 && cr.accountNbr == r.accountNbr)
            {
                printf("\n\t\t  ╔══════════════════════════════════════╗\n");
                printf("\t\t  ║   ✖ ACCOUNT ALREADY EXISTS           ║\n");
                printf("\t\t  ║   Please use a different number      ║\n");
                printf("\t\t  ╚══════════════════════════════════════╝\n");
                duplicate = 1;
                attempts++;
                printf("\n\t\t  Press Enter to try again...");
                break;
            }
        }

        if (duplicate)
            continue;

        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Country input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  SUGGESTED COUNTRIES:                          │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  → USA          → UK           → Bahrain       │\n");
        printf("\t\t│  → Canada       → Germany      → UAE           │\n");
        printf("\t\t│  → India        → France       → Saudi Arabia  │\n");
        printf("\t\t│  → Australia    → Japan        → Qatar         │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
        printf("\n\t\tCountry: ");
        int countryStatus = readLineInput(r.country, sizeof(r.country));
        if (countryStatus != INPUT_OK)
        {
            if (countryStatus == INPUT_EMPTY)
                printf("\n\t\t  ✖ Country name cannot be empty!\n");
            else
                printf("\n\t\t  ✖ Invalid country name!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Validate country name length
        int countryLen = strlen(r.country);
        if (countryLen < 2 || countryLen > 50)
        {
            printf("\n\t\t  ✖ Country name must be between 2 and 50 characters!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Validate country name contains no numbers
        int hasNumbers = 0;
        for (int i = 0; r.country[i] != '\0'; i++)
        {
            if (r.country[i] >= '0' && r.country[i] <= '9')
            {
                hasNumbers = 1;
                break;
            }
        }
        if (hasNumbers)
        {
            printf("\n\t\t  ✖ Country name cannot contain numbers!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Validate country name contains letters
        int hasLetters = 0;
        for (int i = 0; r.country[i] != '\0'; i++)
        {
            if ((r.country[i] >= 'A' && r.country[i] <= 'Z') ||
                (r.country[i] >= 'a' && r.country[i] <= 'z'))
            {
                hasLetters = 1;
                break;
            }
        }
        if (!hasLetters)
        {
            printf("\n\t\t  ✖ Country must contain letters!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Phone Number input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\t\tPhone Number: ");
        int phoneStatus = readIntInput(&r.phone);
        if (phoneStatus != INPUT_OK)
        {
            if (phoneStatus == INPUT_EMPTY)
                printf("\n\t\t  ✖ Phone number cannot be empty!\n");
            else
                printf("\n\t\t  ✖ Invalid phone number!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        if (r.phone <= 0)
        {
            printf("\n\t\t  ✖ Phone number must be positive!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Validate phone number length (3-50 digits)
        int phoneDigits = 0;
        int tempPhone = r.phone;
        while (tempPhone > 0)
        {
            phoneDigits++;
            tempPhone /= 10;
        }

        if (phoneDigits < 3 || phoneDigits > 50)
        {
            printf("\n\t\t  ✖ Phone number must be between 3 and 50 digits!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Deposit Amount input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\t\tDeposit Amount: $");
        int amountStatus = readDoubleInput(&r.amount);
        if (amountStatus != INPUT_OK)
        {
            if (amountStatus == INPUT_EMPTY)
                printf("\n\t\t  ✖ Amount cannot be empty!\n");
            else
                printf("\n\t\t  ✖ Invalid amount!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        if (r.amount < 0)
        {
            printf("\n\t\t  ✖ Amount cannot be negative!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        else if (r.amount > 1000000000000000)
        {
            printf("\n\t\t  ✖ Amount exceeds the maximum limit of $1,000,000,000,000,000!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        else if (r.amount == 0)
        {
            printf("\n\t\t  ⚠ Warning: Depositing $0.00\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Account Type input loop
    attempts = 0;
    while (attempts < MAX_ATTEMPTS)
    {
        printf("\n\t\tAttempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  SELECT ACCOUNT TYPE:                          │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  [1] Savings                                   │\n");
        printf("\t\t│  [2] Current                                   │\n");
        printf("\t\t│  [3] Fixed01  (1 year)                         │\n");
        printf("\t\t│  [4] Fixed02  (2 years)                        │\n");
        printf("\t\t│  [5] Fixed03  (3 years)                        │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
        printf("\n\t\tEnter your choice (1-5): ");

        int accountChoice;
        int accountStatus = readIntInput(&accountChoice);
        if (accountStatus != INPUT_OK)
        {
            if (accountStatus == INPUT_EMPTY)
                printf("\n\t\t  ✖ Choice cannot be empty!\n");
            else
                printf("\n\t\t  ✖ Invalid input!\n");
            printf("\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }

        // Map choice to account type
        switch (accountChoice)
        {
        case 1:
            strcpy(r.accountType, "savings");
            break;
        case 2:
            strcpy(r.accountType, "current");
            break;
        case 3:
            strcpy(r.accountType, "fixed01");
            break;
        case 4:
            strcpy(r.accountType, "fixed02");
            break;
        case 5:
            strcpy(r.accountType, "fixed03");
            break;
        default:
            printf("\n\t\t  ╔══════════════════════════════════════╗\n");
            printf("\t\t  ║   ✖ INVALID CHOICE                   ║\n");
            printf("\t\t  ║   Please choose 1-5                  ║\n");
            printf("\t\t  ╚══════════════════════════════════════╝\n");
            printf("\n\t\t  Press Enter to try again...");
            attempts++;
            continue;
        }
        break;
    }

    if (attempts >= MAX_ATTEMPTS)
    {
        fclose(pf);
        printf("\n✖ Too many invalid attempts. Returning to main menu...\n");
        printf("Press Enter to continue...");
        mainMenu(u);
        return;
    }

    // Set user ID for this record
    r.userId = u.id;
    r.id = 0; // Will be auto-generated if needed

    saveAccountToFile(pf, u, r);
    fclose(pf);
    printf("\n✔ Account created successfully!\n");
    printf("Account number: %d\n", r.accountNbr);
    printf("Initial balance: $%.2lf\n", r.amount);
    success(u);
}

void checkAllAccounts(struct User u)
{
    char userName[100];
    struct Record r;

    FILE *pf = fopen(RECORDS, "r");
    if (!pf)
    {
        perror("Error opening records file");
        stayOrReturn(0, checkAllAccounts, u);
        return;
    }

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║          VIEW ALL ACCOUNTS                     ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  Account Holder: %-29s│\n", u.name);
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n");

    int found = 0;
    int accountCount = 0;
    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0)
        {
            found = 1;
            accountCount++;
            printf("\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ACCOUNT #%-3d                                  │\n", accountCount);
            printf("\t\t├────────────────────────────────────────────────┤\n");
            printf("\t\t│  Account Number    : %-24d│\n", r.accountNbr);
            printf("\t\t│  Account Type      : %-24s│\n", r.accountType);
            printf("\t\t│  Balance           : $%-23.2f│\n", r.amount);
            printf("\t\t│  Deposit Date      : %02d/%02d/%-19d│\n", r.deposit.month, r.deposit.day, r.deposit.year);
            printf("\t\t│  Country           : %-24s│\n", r.country);
            printf("\t\t│  Phone Number      : %-24d│\n", r.phone);
            printf("\t\t└────────────────────────────────────────────────┘\n");
            printf("\n");
        }
    }

    if (!found)
    {
        printf("\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  ✖ NO ACCOUNTS FOUND                           │\n");
        printf("\t\t│                                                │\n");
        printf("\t\t│  You don't have any accounts yet.              │\n");
        printf("\t\t│  Create a new account to get started.          │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
    }
    else
    {
        printf("\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  Total Accounts: %-33d│\n", accountCount);
        printf("\t\t└────────────────────────────────────────────────┘\n");
    }

    fclose(pf);
    success(u);
}

void updateAccountInfo(struct User u)
{
    int accountNbr;
    int choice;

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║       UPDATE ACCOUNT INFORMATION               ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\tEnter account number: ");
    int accStatus = readIntInput(&accountNbr);
    if (accStatus != INPUT_OK)
    {
        if (accStatus == INPUT_EMPTY)
            printf("\n✖ Account number cannot be empty.\n");
        else
            printf("\n✖ Invalid input! Please enter a valid account number.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    if (accountNbr <= 0)
    {
        printf("\n✖ Invalid account number! Must be positive.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    FILE *fp = fopen(RECORDS, "r");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    struct Record records[2000];
    char names[2000][100];
    int n = 0;

    struct Record r;
    char userName[100];

    while (getAccountFromFile(fp, userName, &r))
    {
        if (n >= 2000)
            break;
        records[n] = r;
        strcpy(names[n], userName);
        n++;
    }
    fclose(fp);

    int idx = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(names[i], u.name) == 0 && records[i].accountNbr == accountNbr)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("\n✖ Error: Account number %d does not exist for user '%s'!\n", accountNbr, u.name);
        printf("Please verify the account number and try again.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  SELECT FIELD TO UPDATE:                       │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│  [1] Country                                   │\n");
    printf("\t\t│  [2] Phone Number                              │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tEnter your choice: ");
    int choiceStatus = readIntInput(&choice);
    if (choiceStatus != INPUT_OK)
    {
        if (choiceStatus == INPUT_EMPTY)
            printf("\n✖ Choice cannot be empty!\n");
        else
            printf("\n✖ Invalid input!\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    if (choice == 1)
    {
        printf("\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  SUGGESTED COUNTRIES:                          │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  → USA          → UK           → Bahrain       │\n");
        printf("\t\t│  → Canada       → Germany      → UAE           │\n");
        printf("\t\t│  → India        → France       → Saudi Arabia  │\n");
        printf("\t\t│  → Australia    → Japan        → Qatar         │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
        printf("\n\t\tEnter new country: ");
        int countryStatus = readLineInput(records[idx].country, sizeof(records[idx].country));
        if (countryStatus != INPUT_OK)
        {
            if (countryStatus == INPUT_EMPTY)
                printf("\n✖ Country name cannot be empty!\n");
            else
                printf("\n✖ Invalid country name!\n");
            stayOrReturn(0, updateAccountInfo, u);
            return;
        }

        printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  ✔ COUNTRY UPDATED SUCCESSFULLY                │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
    }
    else if (choice == 2)
    {
        printf("\n\t\tEnter new phone number: ");
        int phoneStatus = readIntInput(&records[idx].phone);
        if (phoneStatus != INPUT_OK || records[idx].phone <= 0)
        {
            if (phoneStatus == INPUT_EMPTY)
                printf("\n✖ Phone number cannot be empty!\n");
            else
                printf("\n✖ Invalid phone number!\n");
            stayOrReturn(0, updateAccountInfo, u);
            return;
        }

        // Validate phone number length (3-50 digits)
        int phoneDigits = 0;
        int tempPhone = records[idx].phone;
        while (tempPhone > 0)
        {
            phoneDigits++;
            tempPhone /= 10;
        }

        if (phoneDigits < 3 || phoneDigits > 50)
        {
            printf("\n✖ Phone number must be between 3 and 50 digits!\n");
            stayOrReturn(0, updateAccountInfo, u);
            return;
        }
        printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  ✔ PHONE NUMBER UPDATED SUCCESSFULLY           │\n");
        printf("\t\t└────────────────────────────────────────────────┘\n");
    }
    else
    {
        printf("\n✖ Invalid choice! Please choose 1 or 2.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    fp = fopen(RECORDS, "w");
    if (!fp)
    {
        printf("\n✖ Error: Could not save changes to file.\n");
        perror("Error details");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n",
                records[i].id,
                records[i].userId,
                names[i],
                records[i].accountNbr,
                records[i].deposit.month,
                records[i].deposit.day,
                records[i].deposit.year,
                records[i].country,
                records[i].phone,
                records[i].amount,
                records[i].accountType);
    }

    fclose(fp);
    success(u);
}

static double getRate(const char *type)
{
    if (strcmp(type, "savings") == 0)
        return 0.07;
    if (strcmp(type, "fixed01") == 0)
        return 0.04;
    if (strcmp(type, "fixed02") == 0)
        return 0.05;
    if (strcmp(type, "fixed03") == 0)
        return 0.08;
    return 0.0;
}

void checkAccountDetails(struct User u)
{
    int accNbr;
    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║         CHECK ACCOUNT DETAILS                  ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n\t\tEnter account number: ");
    int accStatus = readIntInput(&accNbr);
    if (accStatus != INPUT_OK)
    {
        if (accStatus == INPUT_EMPTY)
            printf("\n✖ Account number cannot be empty.\n");
        else
            printf("\n✖ Invalid input! Please enter a valid account number.\n");
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    if (accNbr <= 0)
    {
        printf("\n✖ Invalid account number! Must be positive.\n");
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    FILE *fp = fopen(RECORDS, "r");
    if (!fp)
    {
        printf("\n✖ Error: Could not open records file.\n");
        perror("Error details");
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    struct Record r;
    char userName[100];
    int found = 0;

    while (getAccountFromFile(fp, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accNbr)
        {
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found)
    {
        printf("\n✖ Error: Account number %d does not exist for user '%s'!\n", accNbr, u.name);
        printf("Please verify the account number and try again.\n");
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║            ACCOUNT DETAILS                     ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  ACCOUNT INFORMATION                           │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│  Account Number    : %-24d│\n", r.accountNbr);
    printf("\t\t│  Account Type      : %-24s│\n", r.accountType);
    printf("\t\t│  Current Balance   : $%-23.2lf│\n", r.amount);
    printf("\t\t│  Deposit Date      : %02d/%02d/%-19d│\n", r.deposit.month, r.deposit.day, r.deposit.year);
    printf("\t\t│  Country           : %-24s│\n", r.country);
    printf("\t\t│  Phone Number      : %-24d│\n", r.phone);
    printf("\t\t├────────────────────────────────────────────────┤\n");

    if (strcmp(r.accountType, "current") == 0)
    {
        printf("\t\t│  Interest Rate     : N/A (Current Account)     │\n");
        printf("\t\t│  Yearly Interest   : $0.00                     │\n");
    }
    else
    {
        double rate = getRate(r.accountType);
        if (rate <= 0.0)
        {
            printf("\t\t│  Interest Rate     : Unknown                   │\n");
            printf("\t\t│  Yearly Interest   : $0.00                     │\n");
        }
        else
        {
            double yearlyInterest = r.amount * rate;
            printf("\t\t│  Interest Rate     : %.0lf%%                        │\n", rate * 100.0);
            printf("\t\t│  Yearly Interest   : $%-23.2lf│\n", yearlyInterest);
        }
    }
    printf("\t\t└────────────────────────────────────────────────┘\n");

    success(u);
}

static int isFixedType(const char *t)
{
    return (strcmp(t, "fixed01") == 0 ||
            strcmp(t, "fixed02") == 0 ||
            strcmp(t, "fixed03") == 0);
}

void makeTransaction(struct User u)
{
    int accNbr;
    int choice;
    double amount;

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║          MAKE TRANSACTION                      ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n\t\tEnter account number: ");
    int accStatus = readIntInput(&accNbr);
    if (accStatus != INPUT_OK)
    {
        if (accStatus == INPUT_EMPTY)
            printf("\n✖ Account number cannot be empty.\n");
        else
            printf("\n✖ Invalid input! Please enter a valid account number.\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    if (accNbr <= 0)
    {
        printf("\n✖ Invalid account number! Must be positive.\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    FILE *fp = fopen(RECORDS, "r");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    // load all records
    struct Record records[2000];
    char names[2000][100];
    int n = 0;

    struct Record r;
    char userName[100];

    while (getAccountFromFile(fp, userName, &r))
    {
        if (n >= 2000)
            break;
        records[n] = r;
        strcpy(names[n], userName);
        n++;
    }
    fclose(fp);

    // find the record for this user + account
    int idx = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(names[i], u.name) == 0 && records[i].accountNbr == accNbr)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("\n✖ Error: Account number %d does not exist for user '%s'!\n", accNbr, u.name);
        printf("Please verify the account number and try again.\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    // block fixed accounts
    if (isFixedType(records[idx].accountType))
    {
        system("clear");
        printf("\n\n");
        printf("\t\t┌────────────────────────────────────────────────┐\n");
        printf("\t\t│  ✖ TRANSACTION NOT ALLOWED                     │\n");
        printf("\t\t├────────────────────────────────────────────────┤\n");
        printf("\t\t│  Transactions are not permitted for            │\n");
        printf("\t\t│  Fixed Deposit accounts (%s)               │\n", records[idx].accountType);
        printf("\t\t└────────────────────────────────────────────────┘\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  Current Balance: $%-28.2lf│\n", records[idx].amount);
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  SELECT TRANSACTION TYPE:                      │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│  [1] Deposit                                   │\n");
    printf("\t\t│  [2] Withdraw                                  │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tEnter your choice: ");
    int choiceStatus = readIntInput(&choice);
    if (choiceStatus != INPUT_OK)
    {
        if (choiceStatus == INPUT_EMPTY)
            printf("\n✖ Choice cannot be empty!\n");
        else
            printf("\n✖ Invalid choice!\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    printf("\n\t\tEnter amount: $");
    int amountStatus = readDoubleInput(&amount);
    if (amountStatus != INPUT_OK)
    {
        system("clear");
        if (amountStatus == INPUT_EMPTY)
            printf("✖ Amount cannot be empty!\n");
        else
            printf("✖ Invalid amount! Please enter a valid number.\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    if (amount <= 0)
    {
        system("clear");
        printf("✖ Amount must be greater than $0.00!\n");
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    while (choice == 1 || choice == 2)
    {

        printf("\n\t\tEnter amount: $");
        amountStatus = readDoubleInput(&amount);

        if (choice == 1)
        {
            if (amount > 1000000000000000)
            {
                system("clear");
                printf("✖ Deposit limit exceeded!\n");
                printf("Maximum deposit per transaction: $100,000.00\n");
                printf("Requested amount: $%.2lf\n", amount);
                continue;
            }
            records[idx].amount += amount;
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✔ DEPOSIT SUCCESSFUL                          │\n");
            printf("\t\t├────────────────────────────────────────────────┤\n");
            printf("\t\t│  Deposited Amount  : $%-24.2lf│\n", amount);
            printf("\t\t│  New Balance       : $%-24.2lf│\n", records[idx].amount);
            printf("\t\t└────────────────────────────────────────────────┘\n");
        }
        else if (choice == 2)
        {
            if (amount > records[idx].amount)
            {
                system("clear");
                printf("✖ Insufficient balance!\n");
                printf("Available balance: $%.2lf\n", records[idx].amount);
                printf("Requested amount: $%.2lf\n", amount);
                continue;
            }
            records[idx].amount -= amount;
            printf("\n\n\t\t┌────────────────────────────────────────────────┐\n");
            printf("\t\t│  ✔ WITHDRAWAL SUCCESSFUL                       │\n");
            printf("\t\t├────────────────────────────────────────────────┤\n");
            printf("\t\t│  Withdrawn Amount  : $%-24.2lf│\n", amount);
            printf("\t\t│  New Balance       : $%-24.2lf│\n", records[idx].amount);
            printf("\t\t└────────────────────────────────────────────────┘\n");
        }
        else
        {
            system("clear");
            printf("✖ Invalid choice! Please choose 1 for Deposit or 2 for Withdraw.\n");
            makeTransaction(u);
            break;
        }

        break;
    }

    if (choice != 1 && choice != 2)
    {
        system("clear");
        printf("✖ Invalid choice! Please choose 1 for Deposit or 2 for Withdraw.\n");
        makeTransaction(u);
        return;
    }

    // write back all records
    fp = fopen(RECORDS, "w");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n",
                records[i].id,
                records[i].userId,
                names[i],
                records[i].accountNbr,
                records[i].deposit.month,
                records[i].deposit.day,
                records[i].deposit.year,
                records[i].country,
                records[i].phone,
                records[i].amount,
                records[i].accountType);
    }

    fclose(fp);
    success(u);
}

void removeExistingAccount(struct User u)
{
    int accNbr;
    char confirmation;

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║         REMOVE EXISTING ACCOUNT                ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  ⚠ WARNING: This action cannot be undone!      │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tEnter account number to remove: ");
    int accStatus = readIntInput(&accNbr);
    if (accStatus != INPUT_OK)
    {
        if (accStatus == INPUT_EMPTY)
            printf("\n✖ Account number cannot be empty.\n");
        else
            printf("\n✖ Invalid input! Please enter a valid account number.\n");
        stayOrReturn(0, removeExistingAccount, u);
        return;
    }

    if (accNbr <= 0)
    {
        printf("\n✖ Invalid account number! Must be positive.\n");
        stayOrReturn(0, removeExistingAccount, u);
        return;
    }

    FILE *fp = fopen(RECORDS, "r");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    // load all records
    struct Record records[2000];
    char names[2000][100];
    int n = 0;

    struct Record r;
    char userName[100];

    while (getAccountFromFile(fp, userName, &r))
    {
        if (n >= 2000)
            break;
        records[n] = r;
        strcpy(names[n], userName);
        n++;
    }
    fclose(fp);

    // find the record for this user + account
    int found = 0;
    int foundIdx = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(names[i], u.name) == 0 && records[i].accountNbr == accNbr)
        {
            found = 1;
            foundIdx = i;
            break;
        }
    }

    if (!found)
    {
        printf("\n✖ Error: Account number %d does not exist for user '%s'!\n", accNbr, u.name);
        printf("Please verify the account number and try again.\n");
        stayOrReturn(0, removeExistingAccount, u);
        return;
    }

    // Show account details and ask for confirmation
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  ACCOUNT FOUND                                 │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│  Account Number    : %-24d│\n", records[foundIdx].accountNbr);
    printf("\t\t│  Account Type      : %-24s│\n", records[foundIdx].accountType);
    printf("\t\t│  Balance           : $%-23.2lf│\n", records[foundIdx].amount);
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tAre you sure you want to delete this account? (y/n): ");
    int confirmStatus = readCharInput(&confirmation);
    if (confirmStatus != INPUT_OK)
    {
        if (confirmStatus == INPUT_EMPTY)
            printf("\n✖ Confirmation cannot be empty.\n");
        else
            printf("\n✖ Invalid confirmation input.\n");
        stayOrReturn(1, removeExistingAccount, u);
        return;
    }

    if (confirmation != 'y' && confirmation != 'Y')
    {
        printf("\n✖ Account deletion cancelled.\n");
        stayOrReturn(1, removeExistingAccount, u);
        return;
    }

    // Remove the record
    for (int j = foundIdx; j < n - 1; j++)
    {
        records[j] = records[j + 1];
        strcpy(names[j], names[j + 1]);
    }
    n--;

    // write back all records
    fp = fopen(RECORDS, "w");
    if (!fp)
    {
        perror("fopen");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n",
                records[i].id,
                records[i].userId,
                names[i],
                records[i].accountNbr,
                records[i].deposit.month,
                records[i].deposit.day,
                records[i].deposit.year,
                records[i].country,
                records[i].phone,
                records[i].amount,
                records[i].accountType);
    }

    fclose(fp);
    success(u);
}

void transferOwnership(struct User u)
{
    int accNbr;
    char newOwner[50];
    char confirmation;

    system("clear");
    printf("\n\n");
    printf("\t\t╔════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t║          TRANSFER OWNERSHIP                    ║\n");
    printf("\t\t║                                                ║\n");
    printf("\t\t╚════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  ⚠ WARNING: This will transfer account         │\n");
    printf("\t\t│     ownership to another user!                 │\n");
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tEnter account number to transfer: ");
    int accStatus = readIntInput(&accNbr);
    if (accStatus != INPUT_OK)
    {
        if (accStatus == INPUT_EMPTY)
            printf("\n✖ Account number cannot be empty.\n");
        else
            printf("\n✖ Invalid input! Please enter a valid account number.\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    if (accNbr <= 0)
    {
        printf("\n✖ Invalid account number! Must be positive.\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    printf("\n\t\tEnter new owner's username: ");
    int ownerStatus = readLineInput(newOwner, sizeof(newOwner));
    if (ownerStatus != INPUT_OK)
    {
        if (ownerStatus == INPUT_EMPTY)
            printf("\n✖ Username cannot be empty!\n");
        else
            printf("\n✖ Invalid username!\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    if (strcmp(newOwner, u.name) == 0)
    {
        system("clear");
        printf("✖ Error: You cannot transfer account ownership to yourself!\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    int newOwnerId = getUserIdByName(newOwner);
    if (newOwnerId == -1)
    {
        system("clear");
        printf("✖ Error: User '%s' does not exist in the system!\n", newOwner);
        printf("Please verify the username and try again.\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    // اقرأ كل records
    FILE *fp = fopen(RECORDS, "r");
    if (!fp)
    {
        perror("fopen records");
        exit(1);
    }

    struct Record records[2000];
    char names[2000][100];
    int n = 0;

    struct Record r;
    char userName[100];

    while (getAccountFromFile(fp, userName, &r))
    {
        if (n >= 2000)
            break;
        records[n] = r;
        strcpy(names[n], userName);
        n++;
    }
    fclose(fp);

    // Check if new owner already has this account number
    for (int i = 0; i < n; i++)
    {
        if (strcmp(names[i], newOwner) == 0 && records[i].accountNbr == accNbr)
        {
            system("clear");
            printf("✖ Error: User '%s' already has an account with number %d!\n", newOwner, accNbr);
            printf("Cannot transfer ownership. Account number must be unique for each user.\n");
            stayOrReturn(0, transferOwnership, u);
            return;
        }
    }

    int idx = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(names[i], u.name) == 0 && records[i].accountNbr == accNbr)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("\n✖ Error: Account number %d does not exist for user '%s'!\n", accNbr, u.name);
        printf("Please verify the account number and try again.\n");
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    // Show details and ask for confirmation
    printf("\n");
    printf("\t\t┌────────────────────────────────────────────────┐\n");
    printf("\t\t│  TRANSFER CONFIRMATION                         │\n");
    printf("\t\t├────────────────────────────────────────────────┤\n");
    printf("\t\t│  Account Number    : %-24d│\n", records[idx].accountNbr);
    printf("\t\t│  Current Owner     : %-24s│\n", u.name);
    printf("\t\t│  New Owner         : %-24s│\n", newOwner);
    printf("\t\t│  Balance           : $%-23.2lf│\n", records[idx].amount);
    printf("\t\t└────────────────────────────────────────────────┘\n");
    printf("\n\t\tAre you sure you want to transfer this account? (y/n): ");
    int confirmStatus = readCharInput(&confirmation);
    if (confirmStatus != INPUT_OK)
    {
        if (confirmStatus == INPUT_EMPTY)
            printf("\n✖ Confirmation cannot be empty.\n");
        else
            printf("\n✖ Invalid confirmation input.\n");
        stayOrReturn(1, transferOwnership, u);
        return;
    }

    if (confirmation != 'y' && confirmation != 'Y')
    {
        printf("\n✖ Transfer cancelled.\n");
        stayOrReturn(1, transferOwnership, u);
        return;
    }

    records[idx].userId = newOwnerId;
    strcpy(names[idx], newOwner);

    fp = fopen(RECORDS, "w");
    if (!fp)
    {
        perror("fopen records");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n",
                records[i].id,
                records[i].userId,
                names[i],
                records[i].accountNbr,
                records[i].deposit.month,
                records[i].deposit.day,
                records[i].deposit.year,
                records[i].country,
                records[i].phone,
                records[i].amount,
                records[i].accountType);
    }

    fclose(fp);
    success(u);
}