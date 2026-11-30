# HACKATHON
# Personal Expense Tracker in C

A lightweight, terminal-based personal finance utility written in standard C. It allows users to set a monthly budget, log and categorize expenses, view entries sorted by amount, filter by date, and save records to a local text file.

---

## Table of Contents

- Features
- Project Structure
- Architecture and Data Structures
- File Storage Format
- Compilation and Setup
- Menu Options
- Recommended .gitignore
- Planned Improvements
- License

---

## Features

- Budget Tracking: Tracks current spending against a user-defined monthly limit, displaying warnings at 90% and 100% capacity.
- Categorization: Assigns expenses to one of four categories: Food, Travel, Books, or Entertainment.
- Sorted Output: Sorts transactions in descending order by amount before displaying.
- Date Filtering: Search transactions by exact date (DD/MM/YYYY) or summarize by month (MM/YYYY).
- Category Summary: Calculates total expenses per category and highlights the largest spending category.
- File Storage: Automatically writes budget and expense records to a local file (expenses.txt).
- Clear Data: Clears in-memory records and removes the saved storage file.

---

## Project Structure

```text
personal-expense-tracker/
|-- main.c
|-- expenses.txt
|-- .gitignore
`-- README.md
```

---

## Architecture and Data Structures

Transactions are stored in a fixed-size array with a maximum capacity of 100 items:

```c
struct Expense {
    char description[50];
    float amount;
    int category;
    int day, month, year;
};
```

### Core Functions

- addExpense: Prompts for description, amount, date, and category; appends the item to the list.
- viewExpenses: Creates a copy of the list, sorts entries in descending order using bubble sort, and prints a formatted table.
- searchExpenses: Filters records by a specific day or entire month, printing matches and a calculated subtotal.
- showSummary: Computes total expenditures, displays remaining budget, category breakdowns, and status alerts.
- saveData: Writes the current budget and all logged expenses to expenses.txt.

---

## File Storage Format

Data is stored in `expenses.txt` using the following plain-text layout:

Line 1:
```text
<monthly_budget>
```

Subsequent lines:
```text
<category_index> <amount> <day> <month> <year> <description>
```

Example file contents:
```text
12000.00
0 250.50 14 10 2024 College Canteen
1 120.00 15 10 2024 Metro Card Recharge
2 650.00 16 10 2024 Programming in C Textbook
```

---

## Compilation and Setup

### Prerequisites

A standard C compiler such as GCC, Clang, or MinGW.

### Build and Run

```bash
# Clone the repository
git clone https://github.com/your-username/personal-expense-tracker.git
cd personal-expense-tracker

# Compile the source code
gcc -Wall -Wextra -std=c99 main.c -o expense_tracker

# Run on Linux / macOS
./expense_tracker

# Run on Windows
expense_tracker.exe
```

---

## Menu Options

Upon launch, enter your monthly budget. Then choose from the numeric menu:

1. Add Expense: Record a new transaction (description, amount, date, category).
2. View All Expenses: Print all logged expenses sorted from highest to lowest cost.
3. Search By Date: View all items recorded on a specific day (DD MM YYYY).
4. Search By Month: View all items recorded in a specific month (MM YYYY).
5. Show Summary: Display budget utilization, category totals, and status warnings.
6. Change Budget: Update the monthly budget threshold.
7. Save Data: Save current state to expenses.txt.
8. Clear Data: Reset in-memory entries and delete expenses.txt.
9. Exit: Save all data to expenses.txt and quit the application.

---

## Recommended .gitignore

Create a `.gitignore` file in your repository root with these entries:

```gitignore
# Compiled binaries and object files
*.exe
*.out
*.o
*.obj
expense_tracker

# Local data and runtime files
expenses.txt

# Editor and system files
.DS_Store
Thumbs.db
.vscode/
.idea/
```

---

## Planned Improvements

- Automatic file reading to load previous records upon application start.
- Dynamic memory allocation to support unlimited expense entries.
- Input validation for numeric fields to prevent scan errors.
- Export options for CSV or tabular reporting.

---

## License

This project is open source and available under the MIT License.
