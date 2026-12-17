#include "common.h"
#include<iostream>
#include<string.h>
// Scores a password 0-5 (pass by value: the original is not changed)
// 1 point each: 8+ characters, uppercase, lowercase, digit, symbol
int checkStrength(string pwd) {
    bool upper = false, lower = false, digit = false, symbol = false;
    for (int i = 0; i < (int)pwd.length(); i++) {
        char c = pwd[i];
        if (c >= 'A' && c <= 'Z') upper = true;
        else if (c >= 'a' && c <= 'z') lower = true;
        else if (c >= '0' && c <= '9') digit = true;
        else symbol = true;
    }
    int score = 0;
    if (pwd.length() >= 8) score++;
    if (upper) score++;
    if (lower) score++;
    if (digit) score++;
    if (symbol) score++;
    return score;
}
// Turns a score into a word
string strengthLabel(int score) {
    if (score <= 2) return "Weak";
    if (score <= 4) return "Medium";
    return "Strong";
}

// Prints a bar like [###  ] Medium
void printStrengthBar(int score) {
    cout << "[";
    for (int i = 0; i < 5; i++) cout << (i < score ? '#' : ' ');
    cout << "] " << strengthLabel(score) << "\n";
}

// Warns about a Weak password; returns true if the user still wants to keep it
bool confirmWeakPassword(string pwd) {
    if (checkStrength(pwd) > 2) return true;
    cout << "Warning: this password is Weak.\n";
    printStrengthBar(checkStrength(pwd));
    cout << "1. Keep it anyway  2. Type a different one\n";
    return readInt(1, 2) == 1;
}
// The cipher: changes every character in place through a char* pointer.
// encrypted[i] = password[i] XOR key[i % keyLength] XOR (i + 7)
// Running it a second time with the same key gives the original back.
void cipherTransform(char *data, int len, string key) {
    int keyLen = key.length();
    for (int i = 0; i < len; i++)
        *(data + i) = *(data + i) ^ key[i % keyLen] ^ (char)(i + 7);
}
// Value of one hex digit: '0'-'9' -> 0-9, 'A'-'F' -> 10-15
int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    return c - 'A' + 10;
}

// Turns raw bytes into safe text like "3A1F09" for the file
string toHex(const char *data, int len) {
    const char digits[] = "0123456789ABCDEF";
    string out = "";
    for (int i = 0; i < len; i++) {
        unsigned char b = *(data + i);
        out += digits[b / 16];
        out += digits[b % 16];
    }
    return out;
}

// Turns hex text back into bytes; returns how many bytes
int fromHex(string hex, char *out) {
    int len = hex.length() / 2;
    for (int i = 0; i < len; i++)
        *(out + i) = (char)(hexValue(hex[2 * i]) * 16 + hexValue(hex[2 * i + 1]));
    return len;
}
// Plain password -> encrypted hex text (uses a temporary dynamic array)
string encryptPassword(string plain, string key) {
    int len = plain.length();
    char *buffer = new char[len + 1];
    for (int i = 0; i < len; i++) buffer[i] = plain[i];
    cipherTransform(buffer, len, key);
    string hex = toHex(buffer, len);
    delete[] buffer;
    return hex;
}

// Encrypted hex text -> plain password (only ever kept in memory)
string decryptPassword(string hex, string key) {
    char *buffer = new char[hex.length() / 2 + 1];
    int len = fromHex(hex, buffer);
    cipherTransform(buffer, len, key);
    string plain(buffer, len);
    delete[] buffer;
    return plain;
}
// 2D array holding the 4 character sets (each row up to 26 chars + null terminator)
const char CHARSETS[4][27] = {
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ", // Set 0: Uppercase (26 chars)
    "abcdefghijklmnopqrstuvwxyz", // Set 1: Lowercase (26 chars)
    "0123456789",                 // Set 2: Digits (10 chars)
    "!@#$%^&*()-_=+[]{}|;:,.<>?"  // Set 3: Symbols (26 chars)
};

// Recursively builds a random password of given length from CHARSETS
string generatePassword(int length) {
    // Base case: stop recursion when no more characters are needed
    if (length <= 0) return "";

    // Pick a random character set (0 to 3)
    int setIdx = rand() % 4;

    // Pick a random character from the chosen row
    int setLen = (int)strlen(CHARSETS[setIdx]);
    char chosen = CHARSETS[setIdx][rand() % setLen];

    // Recursive step: prepend the chosen character to the remaining (length - 1) password
    return string(1, chosen) + generatePassword(length - 1);
}
// Guarantees pwd contains at least one char from each of the 4 sets, then shuffles it
// Passed by reference (&) so it modifies the caller's string directly
void ensureAllTypes(string &pwd) {
    int len = (int)pwd.length();
    if (len < 4) return;

    // 1. Overwrite the first 4 positions with 1 random char from each set (0..3)
    for (int setIdx = 0; setIdx < 4; setIdx++) {
        int setLen = (int)strlen(CHARSETS[setIdx]);
        pwd[setIdx] = CHARSETS[setIdx][rand() % setLen];
    }

    // 2. Fisher-Yates shuffle so the 4 guaranteed types aren't always at the start
    for (int i = len - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = pwd[i];
        pwd[i] = pwd[j];
        pwd[j] = temp;
    }
}
// Prompts the user for a valid password length between 8 and 32
int inputPasswordLength() {
    cout << "Enter desired password length (8-32): ";
    return readInt(8, 32);
}

// Generates a guaranteed-Strong password, displays its bar, and optionally saves it to the vault
void runGenerator() {
    int len = inputPasswordLength();
    string pwd = generatePassword(len);
    ensureAllTypes(pwd);

    cout << "\nGenerated Password: " << pwd << "\n";
    printStrengthBar(checkStrength(pwd));

    // If a normal user (non-admin) is logged in, offer to save it directly via Member 3's addCredential
   if (!currentUser.empty() && currentUser != "admin") {
        cout << "\nSave this password to your vault?\n";
        cout << "1. Yes  2. No\n";
        if (readInt(1, 2) == 1) {
            addCredential(pwd);
        }
    }
}
// Standalone menu tool: prompts for a password, shows its strength bar, and prints tips
void checkPasswordTool() {
    string pwd;
    cout << "Enter a password to check: ";
    getline(cin, pwd);

    int score = checkStrength(pwd);
    printStrengthBar(score);

    if (score == 5) {
        cout << "Great! Your password meets all strength requirements.\n";
        return;
    }

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSymbol = false;
    for (int i = 0; i < (int)pwd.length(); i++) {
        char c = pwd[i];
        if (c >= 'A' && c <= 'Z') hasUpper = true;
        else if (c >= 'a' && c <= 'z') hasLower = true;
        else if (c >= '0' && c <= '9') hasDigit = true;
        else hasSymbol = true;
    }

    cout << "Tips to improve your password:\n";
    if (pwd.length() < 8) cout << "- Use at least 8 characters\n";
    if (!hasUpper)        cout << "- Add at least one uppercase letter (A-Z)\n";
    if (!hasLower)        cout << "- Add at least one lowercase letter (a-z)\n";
    if (!hasDigit)        cout << "- Add at least one digit (0-9)\n";
    if (!hasSymbol)       cout << "- Add at least one special symbol (!@#$...)\n";
}
// Counts weak / medium / strong passwords in the vault
void vaultHealthReport() {
    printHeader("Vault Health Report");
    if (entryCount == 0) { cout << "Your vault is empty.\n"; return; }
    int weak = 0, medium = 0, strong = 0;
    string *plain = new string[entryCount];          // decrypted copies, memory only
    for (int i = 0; i < entryCount; i++) {
        plain[i] = decryptPassword(vault[i].cipher, masterKey);
        string label = strengthLabel(checkStrength(plain[i]));
        if (label == "Weak") weak++;
        else if (label == "Medium") medium++;
        else strong++;
        if (label != "Strong")
            cout << " - " << vault[i].website << " has a " << label << " password\n";
    }
    cout << "Strong: " << strong << "   Medium: " << medium << "   Weak: " << weak << "\n";

    int reused = 0;                                  // same password on two sites
    for (int i = 0; i < entryCount; i++)
        for (int j = i + 1; j < entryCount; j++)
            if (plain[i] == plain[j]) {
                cout << " - " << vault[i].website << " and " << vault[j].website
                     << " use the same password\n";
                reused++;
            }
    if (reused == 0) cout << "No reused passwords. Well done!\n";
    delete[] plain;
}