#include"common.h"

void deleteCredential() {
    if (entryCount == 0) { cout << "Your vault is empty.\n"; return; }
    displayEntries(vault, entryCount, false);
    cout << "Entry to delete - ";
    int i = readInt(1, entryCount) - 1;
    cout << "Delete " << vault[i].website << "? 1. Yes 2. No\n";
    if (readInt(1, 2) == 2) return;
    string site = vault[i].website;
    removeEntry(i, entryCount);
    saveVault();
    addLog(findUserIndex(currentUser), "DELETED_ENTRY " + site);
    cout << "Deleted.\n";
}
// 1. Exits early with a message if the vault has no entries to delete (entryCount == 0).
// 2. Displays the vault with hidden passwords and uses readInt(1, entryCount) - 1 to select a 0-based index.
// 3. Asks for confirmation (1. Yes, 2. No) and returns early without deleting if the user chooses 2.
// 4. Saves the website name in site before removal so it is still available after array shifting.
// 5. Calls removeEntry(i, entryCount) to shift later entries left and decrement entryCount.
// 6. Saves the updated vault file, logs "DELETED_ENTRY <site>", and prints a confirmation message.