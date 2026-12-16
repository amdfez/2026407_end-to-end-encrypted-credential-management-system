#include"common.h"
// Menu option: add a login. If password is "" the user types one.
void addCredential(string password) {
    printHeader("Add a Password");
    Entry e;
    e.website = cleanText(readLine("Website (e.g. github.com): "));
    if (findDuplicate(e.website) != -1) {
        cout << e.website << " is already in your vault. 1. Add anyway 2. Cancel\n";
        if (readInt(1, 2) == 2) return;
    }
    e.login = cleanText(readLine("Username or email: "));
    e.category = chooseCategory();
    if (password == "") {
        do {
            password = readLine("Password: ");
        } while (!confirmWeakPassword(password));
    }
    e.cipher = encryptPassword(password, masterKey);    // encrypted before saving
    e.dateAdded = getDateTime().substr(0, 10);
    addEntry(e, entryCount, capacity);
    saveVault();
    addLog(findUserIndex(currentUser), "ADDED_ENTRY " + e.website);
    cout << "Saved! Strength: ";
    printStrengthBar(checkStrength(password));
}

/*How It Works (In Simple Words)

* **Header & new `Entry`**: It prints the `"Add a Password"` header and creates a new `Entry` struct `e` to hold the details for one website login[cite: 1].
* **Website & duplicate check**: It reads the website name, cleans out any `|` characters using `cleanText(...)`, and calls `findDuplicate(e.website)`[cite: 1]. If that website is already in the vault (returning an index other than `-1`), it asks whether to **Add anyway (`1`)** or **Cancel (`2`)**[cite: 1].
* **Username & category**: It reads and cleans the username/email (`e.login`) and calls `chooseCategory()` so the user picks a valid category from the numbered menu (`e.category`)[cite: 1].
* **Password input & weak-password warning**:
  * If `password` is `""` (empty), the user types a password themselves, and `confirmWeakPassword(password)` checks if it's weak—if they choose to type a different one instead of keeping a weak password, the `do-while` loop asks again[cite: 1].
  * If a password was already passed in (for example, from the password generator), it skips typing one manually[cite: 1].
* **Encrypt, timestamp, store, save, and log**:
  * `encryptPassword(password, masterKey)` scrambles the password into encrypted hex text (`e.cipher`) using `masterKey` before anything is saved[cite: 1].
  * `getDateTime().substr(0, 10)` takes just the date portion (`dd/mm/yyyy`) for `e.dateAdded`[cite: 1].
  * `addEntry(e, entryCount, capacity)` puts `e` into the dynamic `vault` array (expanding it if full)[cite: 1].
  * `saveVault()` writes the updated vault to `vault_<username>.txt`, and `addLog(...)` records `"ADDED_ENTRY <website>"` in the security log[cite: 1].
  * Finally, it prints `"Saved!"` along with the password's strength bar
  * 
  * guys this took me a lot of time to explain so please understand this*/