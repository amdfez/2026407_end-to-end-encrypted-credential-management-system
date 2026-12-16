#include"common.h"
// Menu option: change the username or password of one entry
void editCredential() {
    if (entryCount == 0) { cout << "Your vault is empty.\n"; return; }
    displayEntries(vault, entryCount, false);
    cout << "Entry to edit - ";
    int i = readInt(1, entryCount) - 1;
    cout << "1. Change username/email  2. Change password\n";
    if (readInt(1, 2) == 1) {
        vault[i].login = cleanText(readLine("New username/email: "));
    } else {
        string pwd;
        do {
            pwd = readLine("New password: ");
        } while (!confirmWeakPassword(pwd));
        vault[i].cipher = encryptPassword(pwd, masterKey);
    }
    saveVault();
    cout << "Updated.\n";
}

// 1. Exits early with a message if the vault currently has no entries (entryCount == 0).
// 2. Prints the vault table with masked passwords and uses readInt(1, entryCount) - 1 to pick a 0-based index.
// 3. Prompts whether to update the username/email (1) or the password (2).
// 4. For a username/email, reads and sanitizes input with cleanText(readLine(...)) before storing.
// 5. For a password, loops until a strong password is entered or a weak one is confirmed, then encrypts it.
// 6. Saves the updated vault to disk with saveVault() and prints a confirmation message.
