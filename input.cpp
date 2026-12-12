#include"common.h"

// Reads a whole number between min and max; refuses letters
int readInt(int min, int max) { 
    int x;
    while (true){
        cout << "Enter a number (" << min << "-" << max << "): ";
        cin >> x;
        if (cin.fail()) {                      // user typed letters
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please type a number.\n";
        } else if (x < min || x > max) {
            cin.ignore(1000, '\n');
            cout << "Number must be between " << min << " and " << max << ".\n";
        } else {
            cin.ignore(1000, '\n');            // remove the Enter key
             return x;  
        }    
    }
}

// Reads a line of text (spaces allowed); refuses empty input
string readLine(string prompt) {
    string s;
    do {
        cout << prompt;
        if (!getline(cin, s)) exit(0);         // input closed: stop the program
    } while (s.empty());
    return s;
}
// Replaces | so user text cannot break our file format
string cleanText(string text) {
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] == '|') text[i] = '/';
    return text;
}

// True (with a message) when an array has no space left
bool isFull(int count, int max) {
    if (count >= max) { cout << "Storage is full.\n"; return true; }
    return false;
}

// Creates users.txt and logs.txt if they do not exist yet
void initFiles() {
    string files[2] = {"users.txt", "logs.txt"};
    for (int i = 0; i < 2; i++) {
        ifstream test(files[i]);
        if (!test) { ofstream create(files[i]); }
    }
}
// Replaces | so user text cannot break our file format
string cleanText(string text) {
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] == '|') text[i] = '/';
    return text;
}

// True (with a message) when an array has no space left
bool isFull(int count, int max) {
    if (count >= max) { cout << "Storage is full.\n"; return true; }
    return false;
}

// Creates users.txt and logs.txt if they do not exist yet
void initFiles() {
    string files[2] = {"users.txt", "logs.txt"};
    for (int i = 0; i < 2; i++) {
        ifstream test(files[i]);
        if (!test) { ofstream create(files[i]); }
    }
}