#include "common.h" // common header file with a complete list of variables and etc with everthing we could need

// Shared data used by every file
User users[MAX_USERS];            int userCount = 0;
string logs[MAX_USERS][MAX_LOGS]; int logCount[MAX_USERS];
Entry *vault = nullptr;           int entryCount = 0, capacity = 0;
string currentUser = "";
string masterKey = "";

void pauseScreen() { // Waits for Enter so the user can read the result
    cout <<endl<<"Press Enter to continue...";
    string tmp;
    if (!getline(cin, tmp)) exit(0); // when anything is entered it will exit
}
// Menu for a normal user (vault owner)
void userMenu() {
    int c;
    do {
        printHeader("WELCOME, " + currentUser + "  |  Vault: " + to_string(entryCount)
                    + " / " + to_string(capacity) + " used");
        cout << " 1. Add a password\n 2. View all passwords\n 3. Search by website\n"
             << " 4. Search by keyword\n 5. Filter by category\n 6. Edit an entry\n"
             << " 7. Delete an entry\n 8. Generate a strong password\n"
             << " 9. Check a password's strength\n10. Vault health report\n"
             << "11. Change Master Password\n 0. Logout\n";
        c = readInt(0, 11);
        switch (c) {
            case 1:  addCredential(""); break;
            case 2:  viewAllCredentials(); break;
            case 3:  searchWebsite(); break;
            case 4:  searchByKeyword(); break;
            case 5:  filterByCategory(); break;
            case 6:  editCredential(); break;
            case 7:  deleteCredential(); break;
            case 8:  runGenerator(); break;
            case 9:  checkPasswordTool(); break;
            case 10: vaultHealthReport(); break;
            case 11: changeMasterPassword(); break;
            case 0:  cout << "Logging out...\n"; break;
        }
        if (c != 0) pauseScreen();
    } while (c != 0);
}

// Menu for the admin: manages accounts, never sees passwords
void adminMenu() {
    int c;
    do {
        printHeader("ADMIN CONTROL PANEL");
        cout << "1. View all users\n2. View security log\n3. View one user's log\n"
             << "4. Security summary\n5. Unlock an account\n6. Delete a user\n"
             << "7. Generate a strong password\n8. Check a password's strength\n"
             << "9. Change my Master Password\n0. Logout\n";
        c = readInt(0, 9);
        switch (c) {
            case 1: viewAllUsers(); break;
            case 2: viewSecurityLogs(); break;
            case 3: viewUserLogs(); break;
            case 4: securitySummary(); break;
            case 5: unlockAccount(); break;
            case 6: deleteUser(); break;
            case 7: runGenerator(); break;
            case 8: checkPasswordTool(); break;
            case 9: changeMasterPassword(); break;
            case 0: cout << "Logging out...\n"; break;
        }
        if (c != 0) pauseScreen();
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

void showMenuByRole() { // Opens the right menu For the  user, if admin show that if user show that
    int idx = findUserIndex(currentUser);
    if (users[idx].role == "admin") { // checks if the user is an admin
        adminMenu(); // if yes then they shown admin menu, else user menu
    } else {
        createVault(); // creats and loads the contents of the vault for the user to use
        loadVault();
        userMenu(); // shows user menu
        closeVault();                        
    }
    saveAll(); // saves all the changes made
    currentUser = ""; // reset them to null 
    masterKey = ""; // resets this to null as well
}
int main() {
    srand(time(0));                                  // for the password generator
    initFiles();
    loadUsers();
    loadLogs();
    createDefaultAdmin();
    int choice;
    do {
        printHeader("SECURE VAULT - PASSWORD MANAGER");
        cout << "1. Login\n2. Register new user\n0. Exit\n";
        choice = readInt(0, 2);
        switch (choice) {
            case 1:
                if (loginUser()) showMenuByRole();
                break;
            case 2:
                registerUser();
                break;
            case 0:
                cout << "Are you sure you want to exit? 1. Yes 2. No\n";
                if (readInt(1, 2) == 1) { saveAll(); cout << "Goodbye!\n"; }
                else choice = -1;                    // stay in the loop
                break;
        }
    } while (choice != 0);
    return 0;
}