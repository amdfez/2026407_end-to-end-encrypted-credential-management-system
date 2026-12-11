#include"common.h"

void saveVault() {

    ofstream out("vault_" + currentUser + ".txt");
    for (int i = 0; i < entryCount; i++)

        out << vault[i].website << '|' << vault[i].login << '|' << vault[i].category << '|'

            << vault[i].cipher << '|' << vault[i].dateAdded << '\n';
}

/*line 5 starts with vault_user.txt to save the vault for a particular user and then in the for loop it basically cycles through
all the categories of each option eg website login ciper etc*/