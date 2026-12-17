#include"common.h"


// Converts text to lowercase so searching and sorting ignore capital letters
string toLowerStr(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    return s;
}

// Shows the category list for the users to choose what platform they will save their credentials eg "gmail.com" etc.
string chooseCategory() {
    cout << "Category:\n";
    for (int i = 0; i < NUM_CATEGORIES; i++)
        cout << "  " << i + 1 << ". " << CATEGORIES[i] << "\n";
    return CATEGORIES[readInt(1, NUM_CATEGORIES) - 1];
}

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

 void saveVault() {

    ofstream out("vault_" + currentUser + ".txt");
    for (int i = 0; i < entryCount; i++)

        out << vault[i].website << '|' << vault[i].login << '|' << vault[i].category << '|'

            << vault[i].cipher << '|' << vault[i].dateAdded << '\n';
}

/*line 5 starts with vault_user.txt to save the vault for a particular user and then in the for loop it basically cycles through
all the categories of each option eg website login ciper etc*/

/*Added the load vault option*/
void loadVault() {
    ifstream in("vault_" + currentUser + ".txt");
    Entry e;
    while (getline(in, e.website, '|')) {
        getline(in, e.login, '|');
        getline(in, e.category, '|');
        getline(in, e.cipher, '|');
        getline(in, e.dateAdded);
        addEntry(e, entryCount, capacity);
    }
}

/* it uses ifstream and getline which are relatively new in c++ for us basically if stream uses
 in to open a file to input just like cin but instead of using a terminal
for input it uses the file as input get file gets all of the website login category etc till | which acts like a divider*/

// Returns the position of a website already in the vault, or -1
int findDuplicate(string website) {
    for (int i = 0; i < entryCount; i++)
        if (toLowerStr(vault[i].website) == toLowerStr(website)) return i;
    return -1;

    /*Basically it runs a loop through the vault to see if the website and uses ToLowerStrng function to see 
    that eg GITHUB.COM is not a match for github.com so it doesnt take them as duplicates*/
}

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

// Swaps two entries using pointers
void swapEntries(Entry *a, Entry *b) {
    Entry tmp = *a;
    *a = *b;
    *b = tmp;
}

// Selection sort A to Z by website (ignores upper/lower case)
void sortByWebsite() {
    for (int i = 0; i < entryCount - 1; i++) {
        int min = i;
        for (int j = i + 1; j < entryCount; j++)
            if (toLowerStr(vault[j].website) < toLowerStr(vault[min].website)) min = j;
        if (min != i) swapEntries(&vault[i], &vault[min]);
    }
}

// Recursive binary search on the sorted vault; returns position or -1
int binarySearchWebsite(string site, int low, int high) {
    if (low > high) return -1;                       // base case: not found
    int mid = (low + high) / 2;
    string midSite = toLowerStr(vault[mid].website);
    if (midSite == site) return mid;
    if (midSite < site) return binarySearchWebsite(site, mid + 1, high);
    return binarySearchWebsite(site, low, mid - 1);
}

// Menu option: find one website exactly
void searchWebsite() {
    string site = toLowerStr(readLine("Website to find: "));
    sortByWebsite();                                 // binary search needs sorted data
    int i = binarySearchWebsite(site, 0, entryCount - 1);
    if (i == -1) { cout << "Not found in your vault.\n"; return; }
    cout << "[Found] " << vault[i].website << " | " << vault[i].login
         << " | " << decryptPassword(vault[i].cipher, masterKey) << "\n";
}

// Menu option: any entry whose website or username contains a word
void searchByKeyword() {
    string key = toLowerStr(readLine("Search for: "));
    Entry *found = new Entry[entryCount + 1];
    int n = 0;
    for (int i = 0; i < entryCount; i++)
        if (toLowerStr(vault[i].website + " " + vault[i].login).find(key) != string::npos)
            found[n++] = vault[i];
    if (n == 0) cout << "Nothing matches \"" << key << "\".\n";
    else displayEntries(found, n, true);
    delete[] found;
}

// Menu option: show only one category
void filterByCategory() {
    string cat = chooseCategory();
    Entry *found = new Entry[entryCount + 1];
    int n = 0;
    for (int i = 0; i < entryCount; i++)
        if (vault[i].category == cat) found[n++] = vault[i];
    if (n == 0) cout << "No entries in " << cat << ".\n";
    else displayEntries(found, n, false);
    delete[] found;
}


// The end of member 3 code