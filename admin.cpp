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
// Counts the lines in a user's vault file and the amdin never sees counts or the passwords

int countVaultEntries(string username) {
    ifstream in("vault_" + username + ".txt");
    string line;
    int n = 0;
    while (getline(in, line))
        if (!line.empty()) n++;
    return n;
}

//table of every account

void viewAllUsers() {
    printHeader("Registered Users");
    cout << left << setw(16) << "Username" << setw(8) << "Role"
         << setw(10) << "Status" << "Saved entries\n";
    for (int i = 0; i < userCount; i++)
        cout << left << setw(16) << users[i].username << setw(8) << users[i].role
             << setw(10) << (users[i].locked ? "LOCKED" : "active")
             << countVaultEntries(users[i].username) << "\n";
}
// Admin prints the 2D log array, one block per user

void viewSecurityLogs() {
    printHeader("Security Log");
    bool any = false;
    for (int u = 0; u < userCount; u++) {
        if (logCount[u] == 0) continue;
        any = true;
        cout << users[u].username << ":\n";
        for (int c = 0; c < logCount[u]; c++)
            cout << "   " << logs[u][c] << "\n";
    }
    if (!any) cout << "No activity yet.\n";
}
//  shows the log of one chosen user
void viewUserLogs() {
    string name = readLine("Username: ");
    int idx = findUserIndex(name);
    if (idx == -1) { cout << "User not found.\n"; return; }
    printHeader("Log for " + name);
    if (logCount[idx] == 0) cout << "No activity yet.\n";
    for (int c = 0; c < logCount[idx]; c++)
        cout << "   " << logs[idx][c] << "\n";
}
// unlocks an account that was locked after 3 wrong passwords
void unlockAccount() {
    string name = readLine("Username to unlock: ");
    int idx = findUserIndex(name);
    if (idx == -1) { cout << "User not found.\n"; return; }
    if (!users[idx].locked) { cout << name << " is not locked.\n"; return; }
    users[idx].locked = false;
    saveUsers();
    addLog(idx, "UNLOCKED_BY_ADMIN");
    cout << name << " can log in again.\n";
}
// Admin deletes an account, its log row and its vault file
void deleteUser() {
    string name = readLine("Username to delete: ");
    int idx = findUserIndex(name);
    if (idx == -1) { cout << "User not found.\n"; return; }
    if (name == currentUser) { cout << "You cannot delete yourself.\n"; return; }
    cout << "Delete " << name << " and their whole vault? 1. Yes 2. No\n";
    if (readInt(1, 2) == 2) return;
    for (int r = idx; r < userCount - 1; r++) {      // shift users and log rows up
        users[r] = users[r + 1];
        logCount[r] = logCount[r + 1];
        for (int c = 0; c < MAX_LOGS; c++)
            logs[r][c] = logs[r + 1][c];
    }
    userCount--;
    logCount[userCount] = 0;
    string file = "vault_" + name + ".txt";
    remove(file.c_str());                            // delete their vault file
    saveUsers();
    saveLogs();
    cout << name << " deleted.\n";
}
// Admin counts failed logins per user from the 2D log and flags risky accounts
void securitySummary() {
    printHeader("Security Summary");
    cout << left << setw(16) << "Username" << setw(10) << "Logins" << setw(10) << "Failed" << "Warning\n";
    for (int u = 0; u < userCount; u++) {
        int ok = 0, failed = 0;
        for (int c = 0; c < logCount[u]; c++) {
            if (logs[u][c].find("LOGIN_OK") != string::npos) ok++;
            if (logs[u][c].find("FAILED_LOGIN") != string::npos) failed++;
        }
        cout << left << setw(16)<<users[u].username << setw(10) << ok << setw(10) << failed;
        if (users[u].locked) cout<<"LOCKED";
        else if (failed >= 3) cout << "too many failed attempts";
        cout << "\n";
    }
}