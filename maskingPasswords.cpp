#include"common.h"
// Returns stars instead of the password
string maskPassword(string plain) {
    return string(plain.length(), '*');
}

// Prints entries as a table; passwords decrypted only if reveal is true
void displayEntries(Entry *list, int n, bool reveal) {
    cout << left << setw(4) << "ID" << setw(20) << "Website" << setw(26) << "Username / Email"
         << setw(12) << "Category" << "Password\n";
    printLine();
    for (int i = 0; i < n; i++) {
        string plain = decryptPassword((list + i)->cipher, masterKey);
        cout << left << setw(4) << i + 1 << setw(20) << (list + i)->website
             << setw(26) << (list + i)->login << setw(12) << (list + i)->category
             << (reveal ? plain : maskPassword(plain)) << "\n";
    }
}

// Replaces every character of a plain password with '*' to hide it on screen
// Prints a formatted table of entries, revealing plain passwords only when reveal is true