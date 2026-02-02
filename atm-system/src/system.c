#include "header.h"

const char *RECORDS = "./data/records.txt";
#define RECORDS_PATH "./data/records.txt"


int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr, "%d %d %s %d %d/%d/%d %s %d %lf %s",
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
                  r->accountType) != EOF;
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
    if (notGood == 0)
    {
        system("clear");
        printf("\n✖ Record not found!!\n");
    invalid:
        printf("\nEnter 0 to try again, 1 to return to main menu and 2 to exit:");
        scanf("%d", &option);
        if (option == 0)
            f(u);
        else if (option == 1)
            mainMenu(u);
        else if (option == 2)
            exit(0);
        else
        {
            printf("Insert a valid operation!\n");
            goto invalid;
        }
    }
    else
    {
        printf("\nEnter 1 to go to the main menu and 0 to exit:");
        scanf("%d", &option);
    }
    if (option == 1)
    {
        system("clear");
        mainMenu(u);
    }
    else
    {
        system("clear");
        exit(1);
    }
}

void success(struct User u)
{
    int option;
    printf("\n✔ Success!\n\n");
invalid:
    printf("Enter 1 to go to the main menu and 0 to exit!\n");
    scanf("%d", &option);
    system("clear");
    if (option == 1)
    {
        mainMenu(u);
    }
    else if (option == 0)
    {
        exit(1);
    }
    else
    {
        printf("Insert a valid operation!\n");
        goto invalid;
    }
}

void createNewAcc(struct User u)
{
    struct Record r;
    struct Record cr;
    char userName[50];
    FILE *pf = fopen(RECORDS, "a+");
    if (!pf)
    {
        perror("Error opening file");
        exit(1);
    }

noAccount:
    system("clear");
    printf("\t\t\t===== New record =====\n");

    printf("\nEnter today's date(mm/dd/yyyy):");
    scanf("%d/%d/%d", &r.deposit.month, &r.deposit.day, &r.deposit.year);
    printf("\nEnter the account number:");
    scanf("%d", &r.accountNbr);

    while (getAccountFromFile(pf, userName, &cr))
    {
        if (strcmp(userName, u.name) == 0 && cr.accountNbr == r.accountNbr)
        {
            printf("✖ This Account already exists for this user\n\n");
            goto noAccount;
        }
    }
    printf("\nEnter the country:");
    scanf("%s", r.country);
    printf("\nEnter the phone number:");
    scanf("%d", &r.phone);
    printf("\nEnter amount to deposit: $");
    scanf("%lf", &r.amount);
    printf("\nChoose the type of account:\n\t-> saving\n\t-> current\n\t-> fixed01(for 1 year)\n\t-> fixed02(for 2 years)\n\t-> fixed03(for 3 years)\n\n\tEnter your choice:");
    scanf("%s", r.accountType);

    saveAccountToFile(pf, u, r);

    fclose(pf);
    success(u);
}

void checkAllAccounts(struct User u)
{
    char userName[100];
    struct Record r;

    FILE *pf = fopen(RECORDS, "r");

    system("clear");
    printf("\t\t====== All accounts from user, %s =====\n\n", u.name);
    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0)
        {
            printf("_____________________\n");
            printf("\nAccount number:%d\nDeposit Date:%d/%d/%d \ncountry:%s \nPhone number:%d \nAmount deposited: $%.2f \nType Of Account:%s\n",
                   r.accountNbr,
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year,
                   r.country,
                   r.phone,
                   r.amount,
                   r.accountType);
        }
    }
    fclose(pf);
    success(u);
}


void updateAccountInfo(struct User u)
{
    int accountNbr;
    int choice;

    system("clear");
    printf("\t\t===== Update Account Information =====\n\n");
    printf("Enter account number: ");
    if (scanf("%d", &accountNbr) != 1) {
        printf("Invalid input.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    FILE *fp = fopen(RECORDS_PATH, "r");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    
    struct Record records[2000];
    char names[2000][100];   
    int n = 0;

    struct Record r;
    char userName[100];

    while (getAccountFromFile(fp, userName, &r)) {
        if (n >= 2000) break;
        records[n] = r;
        strcpy(names[n], userName);
        n++;
    }
    fclose(fp);

    int idx = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(names[i], u.name) == 0 && records[i].accountNbr == accountNbr) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    printf("\nWhat do you want to update?\n");
    printf("[1] Country\n");
    printf("[2] Phone number\n");
    printf("Choice: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    if (choice == 1) {
        printf("\nEnter new country: ");
        scanf("%99s", records[idx].country);
    } else if (choice == 2) {
        printf("\nEnter new phone number: ");
        scanf("%d", &records[idx].phone);
    } else {
        printf("\nInvalid choice.\n");
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    fp = fopen(RECORDS_PATH, "w");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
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
    if (strcmp(type, "savings") == 0) return 0.07;
    if (strcmp(type, "fixed01") == 0) return 0.04;
    if (strcmp(type, "fixed02") == 0) return 0.05;
    if (strcmp(type, "fixed03") == 0) return 0.08;
    return 0.0; 
}

void checkAccountDetails(struct User u)
{
    int accNbr;
    system("clear");
    printf("\t\t===== Check Account Details =====\n\n");
    printf("Enter account number: ");
    if (scanf("%d", &accNbr) != 1)
    {
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    FILE *fp = fopen(RECORDS_PATH, "r");
    if (!fp)
    {
        perror("fopen");
        exit(1);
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
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    
    system("clear");
    printf("\t\t===== Account Details =====\n\n");
    printf("Account number: %d\n", r.accountNbr);
    printf("Deposit date: %d/%d/%d\n", r.deposit.month, r.deposit.day, r.deposit.year);
    printf("Country: %s\n", r.country);
    printf("Phone number: %d\n", r.phone);
    printf("Amount deposited: $%.2lf\n", r.amount);
    printf("Account type: %s\n\n", r.accountType);

    if (strcmp(r.accountType, "current") == 0)
    {
        printf("Interest: No interest for current accounts.\n");
    }
    else
    {
        double rate = getRate(r.accountType);
        if (rate <= 0.0)
        {
            printf("Interest: Unknown account type.\n");
        }
        else
        {
            double yearlyInterest = r.amount * rate;
            printf("Interest rate: %.0lf%%\n", rate * 100.0);
            printf("Estimated yearly interest: $%.2lf\n", yearlyInterest);
        }
    }

    success(u);
}