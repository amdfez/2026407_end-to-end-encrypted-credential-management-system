#include"common.h"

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