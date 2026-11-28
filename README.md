
# Personal Finance Tracker

A beginner-friendly C++ console application to manage personal income, expenses, and finances using CSV file storage.

## Features

- Add income and expense transactions
- View all transactions
- Search transactions by ID
- Update transaction details
- Delete transactions
- Filter transactions by category
- Filter transactions by date
- View financial summary
- Save transaction data using CSV file storage
- Validate dates and handle CSV fields containing commas or quotes

## Technologies Used

- C++
- Object-Oriented Programming
- File Handling
- CSV Storage

## How to Run

Compile the project using:

```bash
g++ main.cpp src/Transaction.cpp src/FinanceManager.cpp -I include -o finance_tracker
```

Run the application:

```bash
./finance_tracker
```

On Windows PowerShell, use:

```powershell
.\finance_tracker.exe
```

## Project Structure

```text
Personal-Finance-Tracker/
├── include/
│   ├── FinanceManager.h
│   └── Transaction.h
├── src/
│   ├── FinanceManager.cpp
│   └── Transaction.cpp
├── data/
├── .vscode/
├── main.cpp
├── .gitignore
└── README.md
```

## Author

Created as a personal C++ learning project.
