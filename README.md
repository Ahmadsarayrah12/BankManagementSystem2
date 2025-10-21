# Bank Management System

A simple, console-based Bank Management System written in C++. This application allows users to manage clients, handle financial transactions, and control user access through a permission-based system. All data is stored in local text files.

## About The Project

This project is a comprehensive console application that simulates a basic banking system. It's built with C++ and uses fundamental programming concepts like file handling for data persistence, enums for managing states, and structs for organizing data. It's an excellent example for learning C++ application development.

The system is divided into three main parts:
1.  **Client Management**: Handles all operations related to bank clients, such as adding, updating, deleting, and viewing client information.
2.  **Transactions**: Manages financial operations like deposits and withdrawals.
3.  **User Management**: A permission-based system to manage who can access and perform which operations within the application.

---

## Features

-   **Secure Login System**: Users must log in with a username and password to access the system.
-   **Client Management**:
    - View a formatted list of all clients.
    - Add new clients with unique account numbers.
    - Delete clients from the system.
    - Update client information.
    - Find a specific client using their account number.
-   **Transaction Operations**:
    - Deposit money into a client's account.
    - Withdraw money, with checks for sufficient balance.
    - View the total balance of all accounts in the bank.
-   **User and Permission Management**:
    - An admin user with full access is created by default.
    - Add new users with granular permissions.
    - Assign permissions for showing, adding, deleting, updating, finding, transactions, and managing other users.
    - Delete and update existing users.
-   **Data Persistence**: All client and user data is saved to `Clients.txt` and `User.txt` files, so data is not lost when the program closes.

---

## Getting Started

Follow these instructions to get a local copy of the project up and running on your machine.

### Prerequisites

-   A C++ compiler (like g++ or the one included with Visual Studio).
-   **Microsoft Visual Studio** (Recommended for easy setup).

### How To Run The Code

1.  **Launch Visual Studio**
    *   Open the Visual Studio application on your computer.

2.  **Create a New Project**
    *   Go to `File` > `New` > `Project`.
    *   In the project templates, select **Console App** (for a C++ console application).
    *   Give your project a name (e.g., `BankSystem`) and choose a location to save it. Click **Create**.

3.  **Add the Code**
    *   Visual Studio will create a default `.cpp` file (e.g., `BankSystem.cpp`).
    *   Open this file.
    *   **Copy the entire C++ code** provided to you.
    *   **Paste** it into the editor, replacing any existing code.

4.  **Compile and Run**
    *   To build and run the program, press `Ctrl + F5` on your keyboard, or go to the `Debug` menu and select **Start Without Debugging**.
    *   Visual Studio will compile the code. If there are no errors, a console window will open, and the application will start.

---

## Usage

Upon the first run, the application will automatically generate two files in your project's directory:
-   `Clients.txt`: This file stores the client data and will be populated with a default list of clients.
-   `User.txt`: This file stores user credentials and permissions.

### Default Login Credentials

Use the following credentials to log in as the administrator, who has access to all features:

-   **Username**: `admin`
-   **Password**: `0000`

Once logged in, you can navigate the menus by entering the number corresponding to the desired option.