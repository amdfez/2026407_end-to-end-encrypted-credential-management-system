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
