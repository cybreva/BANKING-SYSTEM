# Bank Management System

## Overview
This project is a modular bank management application written in modern C++17. It supports both banker and customer sessions with persistent CSV storage for clients, bankers, and transaction history.

## Features
- Banker login and customer login
- Create, delete, search, edit, and list customers
- Customer balance checks, deposits, withdrawals, PIN changes, and transfers
- Automatic transaction logging to history.csv
- Safe input validation and graceful error handling
- CSV-backed persistence for all account data

## Folder Structure
- include/: header files for clients, bankers, database, banking, history, authentication, and utility helpers
- src/: implementations for each module
- data/: CSV database and history files
- MAIN.cpp: application entry point
- Makefile: build helper

## Compilation
Run the following command:

```bash
g++ MAIN.cpp src/*.cpp -o BANK
```

## Usage
1. Start the application with `./BANK`
2. Choose a banker or customer login flow
3. Use the interactive menu to manage accounts and transactions

## Future Improvements
- Add role-based permissions and audit logging
- Support encrypted PIN storage
- Add a graphical user interface
- Add unit tests for core banking logic
