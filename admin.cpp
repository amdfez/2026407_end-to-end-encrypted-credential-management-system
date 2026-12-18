#include "common.h"

// Saves one action (like LOGIN_OK) in the user's row of the 2D log
void addLog(int idx, string action) {
    if (idx < 0) return;                       // user not found, nothing to log

    // if this user already has 20 logs, remove the oldest to make space fro new
    if (logCount[idx] == MAX_LOGS) {
        for (int c = 0; c < MAX_LOGS - 1; c++)
            logs[idx][c] = logs[idx][c + 1];   // move every log one step left
        logCount[idx]--;                       // row now has one free slot
    }

    // put the new log in the first free column, with date and time
    logs[idx][logCount[idx]] = getDateTime() + " " + action;
    logCount[idx]++;                           // one more log in this row

    saveLogs();                                // write to logs.txt right away
}

// Writes all logs to logs.txt
void saveLogs() {
    ofstream out("logs.txt");                  // overwrites the old file
    for (int u = 0; u < userCount; u++)        // go through each user (row)
        for (int c = 0; c < logCount[u]; c++)  // go through their logs (columns)
            out << users[u].username << '|' << logs[u][c] << '\n';
}

// Reads logs.txt back into the 2D log array
void loadLogs() {
    ifstream in("logs.txt");
    string name, entry;
    for (int u = 0; u < MAX_USERS; u++) logCount[u] = 0;
    while (getline(in, name, '|') && getline(in, entry)) {
        int idx = findUserIndex(name);
        if (idx == -1) continue;                     // user was deleted
        if (logCount[idx] == MAX_LOGS) {
            for (int c = 0; c < MAX_LOGS - 1; c++) logs[idx][c] = logs[idx][c + 1];
            logCount[idx]--;
        }
        logs[idx][logCount[idx]++] = entry;
    }
}

// Saves every data file (called on logout and exit)
void saveAll() {
    saveUsers();
    saveLogs();
    if (vault != nullptr) saveVault();
}

// Counts the lines in a user's vault file and the admin never sees counts or the passwords
int countVaultEntries(string username) {
    ifstream in("vault_" + username + ".txt");
    string line;
    int n = 0;
    while (getline(in, line))
        if (!line.empty()) n++;
    return n;
}

// Admin: table of every account
void viewAllUsers() {
    printHeader("Registered Users");
    cout << left << setw(16) << "Username" << setw(8) << "Role"
         << setw(10) << "Status" << "Saved entries\n";
    for (int i = 0; i < userCount; i++)
        cout << left << setw(16) << users[i].username << setw(8) << users[i].role
             << setw(10) << (users[i].locked ? "LOCKED" : "active")
             << countVaultEntries(users[i].username) << "\n";
}

// Admin: displays all security log entries across all users
void viewSecurityLogs() {
    printHeader("All Security Logs");
    bool foundAny = false;

    for (int i = 0; i < userCount; i++) {
        if (logCount[i] > 0) {
            foundAny = true;
            cout << "\nUser: " << users[i].username << "\n";
            for (int j = 0; j < logCount[i]; j++) {
                cout << "  - " << logs[i][j] << "\n";
            }
        }
    }

    if (!foundAny) {
        cout << "No security logs recorded yet.\n";
    }
}

// Admin: prompts for a username and displays only that user's logs
void viewUserLogs() {
    printHeader("User Security Logs");
    string username = readLine("Enter username to view logs: ");
    int idx = findUserIndex(username);

    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }

    if (logCount[idx] == 0) {
        cout << "No logs found for \"" << username << "\".\n";
        return;
    }

    cout << "\nLogs for " << users[idx].username << ":\n";
    for (int j = 0; j < logCount[idx]; j++) {
        cout << "  - " << logs[idx][j] << "\n";
    }
}

// Admin: prints a summary of users, locked accounts, and total log events
void securitySummary() {
    printHeader("Security Summary");
    int adminCount = 0;
    int lockedCount = 0;
    int totalLogs = 0;

    for (int i = 0; i < userCount; i++) {
        if (users[i].role == "admin") adminCount++;
        if (users[i].locked) lockedCount++;
        totalLogs += logCount[i];
    }

    cout << "Total Users     : " << userCount << "\n";
    cout << "Admins          : " << adminCount << "\n";
    cout << "Regular Users   : " << (userCount - adminCount) << "\n";
    cout << "Locked Accounts : " << lockedCount << "\n";
    cout << "Total Log Events: " << totalLogs << "\n";
}

// Admin: unlocks a locked user account and saves the updated list
void unlockAccount() {
    printHeader("Unlock Account");
    string username = readLine("Enter username to unlock: ");
    int idx = findUserIndex(username);

    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }

    if (!users[idx].locked) {
        cout << "Account \"" << username << "\" is not locked.\n";
        return;
    }

    users[idx].locked = false;
    saveUsers();
    addLog(idx, "ACCOUNT_UNLOCKED");
    cout << "Account \"" << username << "\" has been unlocked.\n";
}

// Admin: deletes a regular user account and removes their vault file
void deleteUser() {
    printHeader("Delete User");
    string username = readLine("Enter username to delete: ");
    int idx = findUserIndex(username);

    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }

    if (users[idx].username == currentUser) {
        cout << "You cannot delete the currently logged-in account.\n";
        return;
    }

    if (users[idx].role == "admin") {
        cout << "Admin accounts cannot be deleted.\n";
        return;
    }

    // Shift remaining users and their logs left to fill the gap
    for (int i = idx; i < userCount - 1; i++) {
        users[i] = users[i + 1];
        logCount[i] = logCount[i + 1];
        for (int j = 0; j < logCount[i]; j++) {
            logs[i][j] = logs[i + 1][j];
        }
    }
    userCount--;
    saveUsers();
    saveLogs();

    string vaultFile = "vault_" + username + ".txt";
    remove(vaultFile.c_str());

    cout << "User \"" << username << "\" deleted.\n";
}