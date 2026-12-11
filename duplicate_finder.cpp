#include"common.h"


// Returns the position of a website already in the vault, or -1
int findDuplicate(string website) {
    for (int i = 0; i < entryCount; i++)
        if (toLowerStr(vault[i].website) == toLowerStr(website)) return i;
    return -1;

    /*Basically it runs a loop through the vault to see if the website and uses ToLowerStrng function to see 
    that eg GITHUB.COM is not a match for github.com so it doesnt take them as duplicates*/
}