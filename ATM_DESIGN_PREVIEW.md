# ATM System - New Design Preview

## Features of the Real ATM-Style Interface

The ATM management system now features a professional ATM-style design with:

### ✨ Design Elements

1. **Box Drawing Characters** - Using Unicode box-drawing characters for borders
   - Double-line borders (╔══╗) for major headings
   - Single-line borders (┌──┐) for menu sections
   - Professional appearance similar to real ATM screens

2. **Centered Text Layout** - All content is properly centered and aligned

3. **Clear Section Separation** - Visual hierarchy with different border styles

4. **Professional Messages** - Formatted success/error messages in boxes

---

## Screen Examples

### 🔐 Login Screen

```
		╔════════════════════════════════════════════════╗
		║                                                ║
		║            ATM BANKING SYSTEM                 ║
		║                                                ║
		╚════════════════════════════════════════════════╝


		┌────────────────────────────────────────────────┐
		│             USER AUTHENTICATION                │
		├────────────────────────────────────────────────┤
		│                                                │
		│  Please enter your credentials                 │
		│                                                │
		└────────────────────────────────────────────────┘


		  Username: [input]

		  Password: [hidden]
```

### 🏠 Main Menu

```
		╔════════════════════════════════════════════════╗
		║                                                ║
		║          WELCOME TO ATM SERVICES              ║
		║                                                ║
		╚════════════════════════════════════════════════╝

		┌────────────────────────────────────────────────┐
		│  Hello, [Username]                             │
		└────────────────────────────────────────────────┘

		┌────────────────────────────────────────────────┐
		│         PLEASE SELECT A SERVICE:               │
		├────────────────────────────────────────────────┤
		│                                                │
		│  [1]  Create New Account                       │
		│                                                │
		│  [2]  Update Account Information               │
		│                                                │
		│  [3]  Check Account Details                    │
		│                                                │
		│  [4]  View All Accounts                        │
		│                                                │
		│  [5]  Make Transaction                         │
		│                                                │
		│  [6]  Remove Account                           │
		│                                                │
		│  [7]  Transfer Ownership                       │
		│                                                │
		│  [8]  Exit ATM                                 │
		│                                                │
		└────────────────────────────────────────────────┘

		  Enter your choice:
```

### 📝 Create Account Screen

```
		╔════════════════════════════════════════════════╗
		║                                                ║
		║          CREATE NEW ACCOUNT                   ║
		║                                                ║
		╚════════════════════════════════════════════════╝

		┌────────────────────────────────────────────────┐
		│  Please fill in the account details:           │
		└────────────────────────────────────────────────┘

		Today's Date (mm/dd/yyyy):

		Account Number:

		Country:

		Phone Number:

		Deposit Amount: $

		┌────────────────────────────────────────────────┐
		│  SELECT ACCOUNT TYPE:                          │
		├────────────────────────────────────────────────┤
		│  → savings                                     │
		│  → current                                     │
		│  → fixed01  (1 year)                          │
		│  → fixed02  (2 years)                         │
		│  → fixed03  (3 years)                         │
		└────────────────────────────────────────────────┘

		Enter your choice:
```

### ✅ Success Messages

```
		  ╔══════════════════════════════════════╗
		  ║   ✔ TRANSACTION SUCCESSFUL            ║
		  ║   Your request has been completed     ║
		  ╚══════════════════════════════════════╝
```

### ❌ Error Messages

```
		  ╔══════════════════════════════════════╗
		  ║   ✖ INVALID INPUT                    ║
		  ║   Please enter a number (1-8)        ║
		  ╚══════════════════════════════════════╝
```

### 👋 Exit Screen

```
		╔════════════════════════════════════════════════╗
		║                                                ║
		║     Thank you for using our ATM services!      ║
		║                                                ║
		║          Have a wonderful day!                 ║
		║                                                ║
		╚════════════════════════════════════════════════╝
```

---

## How to Run

```bash
cd /home/hussain-hht/Desktop/reboot/atm-management-system/atm-system
./atm
```

## Key Improvements

✅ Professional ATM-style box borders  
✅ Centered and aligned text  
✅ Clear visual hierarchy  
✅ Consistent error/success message formatting  
✅ User-friendly prompts  
✅ Clean and organized layout  
✅ Real ATM machine appearance

---

**Note:** The interface now looks like a real ATM terminal with proper borders, spacing, and professional formatting!
