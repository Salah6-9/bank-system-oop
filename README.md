# Bank System (OOP)

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2B%2B&logoColor=white)
![Build](https://img.shields.io/badge/build-make-blue)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey)
![License](https://img.shields.io/badge/license-unspecified-lightgrey)

A terminal-based banking management system written in **C++17**. The project applies object-oriented programming principles to manage bank clients, application users, financial transactions, currencies, and operational logs through a menu-driven command-line interface.

> **Note:** This is an educational project and is not intended for real banking use.

---

## Table of Contents

- [Features](#features)
- [Technology Stack](#technology-stack)
- [Project Structure](#project-structure)
- [The MyLibrary Utility Library](#the-mylibrary-utility-library)
- [Requirements](#requirements)
- [Build and Run](#build-and-run)
- [Interactive Example](#interactive-example)
- [Demo Credentials](#demo-credentials)
- [Data Files](#data-files)
- [Permissions](#permissions)
- [Running the Project from Another Location](#running-the-project-from-another-location)
- [Security Notice](#security-notice)
- [License](#license)

---

## Features

- **Client management** — list, add, find, update, and delete client records.
- **Financial transactions** — deposit, withdraw, transfer funds between accounts, and view total balances.
- **User management** — create, find, update, list, and remove system users.
- **Role-based access control** — permissions are stored as a bitmask; administrators can grant access to individual features.
- **Currency management** — list and search currencies, update exchange rates, and calculate currency conversions.
- **Activity logs** — records login activity and money transfers in dedicated log files.
- **Input validation** — validates user input and limits failed login attempts.
- **File-based persistence** — stores application data locally in text files, with fields separated by `#//#`.

## Technology Stack

| Component  | Details                                        |
| ---------- | ----------------------------------------------- |
| Language   | C++17                                            |
| Compiler   | `g++`                                            |
| Build tool | `make`                                           |
| Interface  | Interactive command-line interface (CLI) with ANSI colors |
| Storage    | Local text files in `Resources/`                 |

## Project Structure

```text
.
├── include/
│   ├── CORE/                          # Domain classes, configuration, and global state
│   │   ├── BankSystemConfig.h
│   │   ├── clsBankClient.h
│   │   ├── clsCurrency.h
│   │   ├── clsPerson.h
│   │   ├── clsScreen.h
│   │   ├── clsUser.h
│   │   └── Global.h
│   ├── Screens/
│   │   ├── Client/                    # Add, delete, find, update, list clients
│   │   ├── Currencies/                # List, find, update rate, and calculator screens
│   │   ├── Reports/                   # Login register, transfer log, total balances
│   │   ├── Shared/                    # Login and main menu screens
│   │   ├── Transactions/              # Deposit, withdraw, transfer screens
│   │   └── User/                      # Add, delete, find, list, update, manage users
│   └── Utilities/
│       └── MyLibrary/                 # Reusable utility library (see below)
│           ├── modules/
│           │   ├── MyArray.h
│           │   ├── MyBank/
│           │   ├── MyDate/            # MyDateFP (procedural) and MyDateOOP (clsDate)
│           │   ├── MyFile.h
│           │   ├── MyInputValidation/
│           │   ├── MyIO.h
│           │   ├── MyKey.h
│           │   ├── MyMath.h
│           │   ├── MyMatrix/
│           │   ├── MyString/          # MyStringFP (procedural) and MyStringOOP (clsString)
│           │   ├── MySystem.h
│           │   ├── MyUtility/         # clsUtil.h — colored output, number-to-words
│           │   └── MyVector.h
│           └── MyLib.h
├── Resources/                         # Application data and log files
│   ├── Clients.txt
│   ├── Currencies.txt
│   ├── LastUpdateCurrency.txt
│   ├── LoginRegister.txt
│   ├── TransferLog.txt
│   └── Users.txt
├── screenshot/                        # CLI screenshots used in this README
├── src/main.cpp                       # Application entry point
├── Makefile                           # Build configuration
└── README.md
```

## The MyLibrary Utility Library

The `include/Utilities/MyLibrary/` directory is a standalone, reusable C++ utility library — not code tied specifically to this banking application. It provides general-purpose helpers for file I/O, input validation, string handling, date operations, and colored console output.

Because it has no dependency on the bank system's domain classes, `MyLibrary` can be dropped into other C++ projects as-is. If you're starting a new terminal-based C++ project, consider reusing it rather than rewriting these utilities from scratch.

## Requirements

- A C++17-compatible compiler, such as `g++`
- `make`
- A terminal that supports ANSI escape sequences (Linux, macOS, or a compatible Windows terminal)

Check that the required tools are available:

```bash
g++ --version
make --version
```

## Build and Run

From the project root, run:

```bash
make
./BankSystem.out
```

To remove generated object, dependency, and executable files:

```bash
make clean
```

## Interactive Example

A walkthrough of the CLI, from a failed login attempt through the core screens:

| | |
|---|---|
| **Failed login attempt** | **Login** |
| ![Failed login attempt](screenshot/0.LoginAttempFiled.png) | ![Login screen](screenshot/1.Login.png) |
| **Main menu** | **Client list** |
| ![Main screen](screenshot/2.MainScreen.png) | ![Client list](screenshot/3.ClientList.png) |
| **Transactions** | **Manage users** |
| ![Transaction screen](screenshot/4.TransactionScreen.png) | ![Manage users](screenshot/5.MangeUser.png) |
| **Currency tools** | **Currency list** |
| ![Currency screen](screenshot/6.CurrencyScreen.png) | ![Currencies list](screenshot/7.CurrenceisList.png) |

## Demo Credentials

Sample user accounts are available in `Resources/Users.txt`. One account with full permissions is:

```text
Username: user37
Password: 1234
```

## Data Files

| File                                  | Purpose                                              |
| -------------------------------------- | ----------------------------------------------------- |
| `Resources/Clients.txt`                | Client profiles, account numbers, PINs, and balances  |
| `Resources/Users.txt`                  | Application users and assigned permissions            |
| `Resources/TransferLog.txt`            | Fund transfer history                                 |
| `Resources/LoginRegister.txt`          | Login activity history                                |
| `Resources/Currencies.txt`             | Currency information and exchange rates               |
| `Resources/LastUpdateCurrency.txt`     | Date of the most recent currency-rate update           |

> These files change while the program is in use. Back them up before testing if you need to preserve the provided sample data.

## Permissions

Each user has a permission value that controls access to client operations, transactions, user management, login records, and currency tools. Permissions are represented as a bitmask; a value of `-1` grants full access.

## Running the Project from Another Location

> ⚠️ **Important:** [`include/CORE/BankSystemConfig.h`](include/CORE/BankSystemConfig.h) hardcodes **absolute** file-system paths to the `Resources/` directory. The project will not find its data files after being moved or cloned to a new location until you edit this file.

To run the project from a new location:

1. Open `include/CORE/BankSystemConfig.h`.
2. Locate every path constant that points into `Resources/` (e.g. the paths for `Clients.txt`, `Users.txt`, `TransferLog.txt`, `LoginRegister.txt`, `Currencies.txt`, and `LastUpdateCurrency.txt`).
3. Replace each one with the absolute path to `Resources/` on your machine.
4. Rebuild the project:

```bash
make clean
make
```

## Security Notice

This project uses local text files and a simple reversible password transformation for demonstration purposes. A production banking application should instead use secure database storage, password hashing with a strong salt, encryption at rest, robust authorization, auditing, and comprehensive security testing.

## License

No license is currently specified. Add a license file (e.g. MIT, Apache 2.0) before distributing or reusing this project.
