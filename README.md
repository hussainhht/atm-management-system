## ATM Management System

Console-based ATM banking system written in C. It supports user registration and login, multiple accounts per user, basic transactions, and account management. Data is stored in flat files under `atm-system/data`.

## How It Works

1. **Start**: Run the `atm` binary.
2. **Auth**: Choose login or register.
3. **Main Menu**: After successful auth, choose from the available services.
4. **Persistence**: User credentials and account records are stored in text files.

## Features

- Register and login with username/password.
- Create new bank accounts.
- View all accounts for the logged-in user.
- View account details and yearly interest.
- Update account info (country or phone number).
- Deposit and withdraw funds (not allowed for fixed accounts).
- Remove an account.
- Transfer account ownership to another registered user.

## Account Types and Interest

The system supports the following account types and yearly interest rates:

- `current`: no interest
- `savings`: 7%
- `fixed01`: 4%
- `fixed02`: 5%
- `fixed03`: 8%

Fixed accounts do not allow deposits or withdrawals.

## Data Storage

All data is stored in plain text files:

- `atm-system/data/users.txt`
  - Format: `id username password`
- `atm-system/data/records.txt`
  - Format: `id userId name accountNbr mm/dd/yyyy country phone amount accountType`

## Build and Run

From the `atm-system` directory:

```sh
make
./atm
```

If you are on Windows, use **WSL** or **MinGW**. This program uses `system("clear")` and `termios` for password input, which are POSIX-specific. On Windows CMD/PowerShell you may need to run it inside WSL for full functionality.

## Project Layout

```
atm-system/
	atm                # Built binary
	Makefile
	data/
		records.txt
		users.txt
	src/
		auth.c
		header.h
		main.c
		register.c
		system.c
```

## Notes

- Usernames and passwords cannot include spaces.
- Registration enforces a username/password length of 4-20 characters.
- Account numbers must be positive integers.
- The system limits invalid attempts for most inputs and returns to the menu.
