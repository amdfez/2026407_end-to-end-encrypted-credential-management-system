#include "common.h"

// Shared data used by every file
User users[MAX_USERS];            int userCount = 0;
string logs[MAX_USERS][MAX_LOGS]; int logCount[MAX_USERS];
Entry *vault = nullptr;           int entryCount = 0, capacity = 0;
string currentUser = "";
string masterKey = "";

int main() {
    int choice;
    do {
        cout << "\n=== SECURE VAULT - PASSWORD MANAGER ===\n";
        cout << "1. Login\n2. Register new user\n0. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Coming Soon\n"; break;
            case 2: cout << "Coming Soon\n"; break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Select a valid option\n";
        }
    } while (choice != 0);
    return 0;
}