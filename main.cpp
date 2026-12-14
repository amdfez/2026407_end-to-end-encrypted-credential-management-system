#include "common.h"

// Shared data used by every file
User users[MAX_USERS];            int userCount = 0;
string logs[MAX_USERS][MAX_LOGS]; int logCount[MAX_USERS];
Entry *vault = nullptr;           int entryCount = 0, capacity = 0;
string currentUser = "";
string masterKey = "";

void userMenu() { // making a function to include all the features a User Can user in this password manager
    int c;
    do {
        printHeader("WELCOME, " + currentUser); // uses the print header function made by other team members to print the header of the menu 
        cout << " 1. Add a password\n 2. View all passwords\n 3. Search by website\n" // adding all the options as messages
             << " 4. Search by keyword\n 5. Filter by category\n 6. Edit an entry\n"
             << " 7. Delete an entry\n 8. Generate a strong password\n"
             << " 9. Check a password's strength\n10. Vault health report\n"
             << "11. Change Master Password\n 0. Logout\n";
        c = readInt(0, 11); // reads the input to check which one is selected
        switch (c) {
            case 0: cout << "Logging out...\n"; break;
            default: cout << "Coming soon\n"; // for anyother input output will be coming soon
        }
    } while (c != 0);
}

void adminMenu() { // making a function to include all the features an Admin Can user in this password manager
    int c;
    do { // same as the user panel, but this one is for the admin view, only admin can access this panel and it has more features than the user panel
        printHeader("ADMIN PANEL - " + currentUser);
        cout << " 1. View all users\n 2. View security log\n 3. View one user's log\n"
             << " 4. Security summary\n 5. Unlock an account\n 6. Delete a user\n"
             << " 7. Generate a strong password\n 8. Check a password's strength\n"
             << " 9. Change my Master Password\n 0. Logout\n";
        c = readInt(0, 9);
        switch (c) {
            case 0: cout << "Logging out...\n"; break;
            default: cout << "Coming soon\n";
        }
    } while (c != 0);
}

// Opens the right menu; checks weather the user is an admin or a normal user and then executes the correct function based on that 
void showMenuByRole() {
    int idx = findUserIndex(currentUser); // uses the function to find the index of the current logged in user
    if (users[idx].role == "admin") { // checks if they have the role of an admin or not
        adminMenu(); // opens admin menu
    } else { 
        createVault(); // else create and load the vault for user
        loadVault();
        userMenu(); // opens user menu after loading all data in the vault
        closeVault();        // after the user is done with the vault it is closed and saved
    }
    saveAll(); // saves all the data in the vualt and users file after the user is done with it
    currentUser = ""; // set both too null until next login
    masterKey = "";
}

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