#include"common.h"
// On logout: save, then free the dynamic memory
void closeVault() {
    if (vault == nullptr) return;
    saveVault();
    delete[] vault;
    vault = nullptr;
    entryCount = 0;
    capacity = 0;
}

// 1. Returns early if vault is already nullptr (no active vault to close).
// 2. Saves the current vault entries to vault_<username>.txt before freeing memory.
// 3. Frees the heap array with delete[] and sets vault to nullptr to avoid dangling pointers.
// 4. Resets entryCount and capacity back to 0 for the next login session.