#include "common.h"

// Shared data used by every file
User users[MAX_USERS];            int userCount = 0;
string logs[MAX_USERS][MAX_LOGS]; int logCount[MAX_USERS];
Entry *vault = nullptr;           int entryCount = 0, capacity = 0;
string currentUser = "";
string masterKey = "";

int main() {
    loadUsers(); // loading the already existing users from the file before anything else
    createDefaultAdmin(); // if no users exist then create a default admin user with default password and username

    int choice; 
    // basic menu to display choices and get the input from the user and then call the appropriate function based on the choice made by the user
    do {
        cout << "\n=== SECURE VAULT - PASSWORD MANAGER ===\n";
        cout << "1. Login\n2. Register new user\n0. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Coming soon\n"; break;
            case 2: registerUser(); break; // this function added right now and now it will be avalible to call in main.cpp
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option\n";
        }
    } while (choice != 0);
    return 0;
}