#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date
{
    int month, day, year;
};

// all fields for each record of an account
struct Record
{
    int id;
    int userId;
    char name[100];
    char country[100];
    int phone;
    char accountType[10];
    int accountNbr;
    double amount;
    struct Date deposit;
    struct Date withdraw;
};

struct User
{
    int id;
    char name[50];
    char password[50];
};

#define INPUT_OK 1
#define INPUT_EMPTY 0
#define INPUT_INVALID -1

int readLineInput(char *buf, size_t size);
int readIntInput(int *out);
int readDoubleInput(double *out);
int readCharInput(char *out);

// authentication functions
void loginMenu(char a[50], char pass[50]);
void registerMenu(struct User *u);
int checkLogin(const char *name, const char *pass);
void updateAccountInfo(struct User u);
void checkAccountDetails(struct User u);
void makeTransaction(struct User u);
void removeExistingAccount(struct User u);
void transferOwnership(struct User u);
int getUserIdByName(const char *name);

// system function
void createNewAcc(struct User u);
void mainMenu(struct User u);
void checkAllAccounts(struct User u);
void initMenu(struct User *u);
