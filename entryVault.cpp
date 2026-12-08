#include "common.h"
// Creates an empty vault on the heap with room for 5 entries
void createVault() {
    capacity = START_CAPACITY;
    vault = new Entry[capacity];
    entryCount = 0;
}

// Doubles the vault: new bigger array, copy, free the old one
void expandVault(int count, int &cap) {
    int newCap = cap * 2;
    Entry *bigger = new Entry[newCap];
    for (int i = 0; i < count; i++)
        bigger[i] = vault[i];
    delete[] vault;
    vault = bigger;
    cap = newCap;
    cout << "(Vault expanded to " << cap << " slots)\n";
}