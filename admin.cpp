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