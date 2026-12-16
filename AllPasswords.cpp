#include"common.h"
// Menu option: show the vault with passwords hidden, reveal on request
void viewAllCredentials() {
    printHeader("My Vault");
    if (entryCount == 0) { cout << "Your vault is empty.\n"; return; }
    displayEntries(vault, entryCount, false);
    cout << "\n1. Show passwords  0. Back\n";
    if (readInt(0, 1) == 1) displayEntries(vault, entryCount, true);
}
// 1. Prints the "My Vault" header and exits early if entryCount is 0.
// 2. Displays all entries with passwords masked ('*') by default.
// 3. Prompts the user to choose 1 (show passwords) or 0 (go back).
// 4. Re-prints the table with decrypted plain passwords only if 1 is chosen.