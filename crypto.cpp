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