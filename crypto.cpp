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