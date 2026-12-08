#include "common.h"
// Adds an entry; count and capacity are changed by reference
void addEntry(Entry e, int &count, int &cap) {
    if (count == cap) expandVault(count, cap);
    vault[count] = e;
    count++;
}

// Removes the entry at index by moving later entries one place left
void removeEntry(int index, int &count) {
    for (int i = index; i < count - 1; i++)
        vault[i] = vault[i + 1];
    count--;
}

/*Basically it adds entries and removes them from the vault so eg
 if a user adds a password and if its full it will expand the vault and add the enteries */