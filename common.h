#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <cstdio>
using namespace std;

const int MAX_USERS = 50, MAX_LOGS = 20, MAX_ATTEMPTS = 3, START_CAPACITY = 5;
const int NUM_CATEGORIES = 6;
const string CATEGORIES[NUM_CATEGORIES] = {"Social", "Email", "Banking", "University", "Shopping", "Other"};

struct User  { string username; long passHash; string role; bool locked; };   // role: user / admin
struct Entry { string website, login, category, cipher, dateAdded; };          // cipher = encrypted password (hex)

// Shared data (the real variables are created in main.cpp)
extern User users[MAX_USERS];            extern int userCount;
extern string logs[MAX_USERS][MAX_LOGS]; extern int logCount[MAX_USERS];   // 2D security log
extern Entry *vault;                     extern int entryCount, capacity;  // dynamic vault
extern string currentUser;   // "" when nobody is logged in
extern string masterKey;     // logged-in user's Master Password (kept in memory only)

// ===== Member 1: main.cpp, users.cpp =====
long hashPassword(string text); int findUserIndex(string username); bool isUsernameTaken(string username);
bool isMasterPasswordValid(string p, string confirm); void registerUser(); void saveUsers(); void loadUsers();
void createDefaultAdmin(); bool loginAttempt(int idx, int attemptsLeft); bool loginUser(); void lockAccount(int idx);
void showMenuByRole(); void userMenu(); void adminMenu(); void changeMasterPassword();

// ===== Member 2: crypto.cpp =====
int checkStrength(string pwd); string strengthLabel(int score); void printStrengthBar(int score);
void cipherTransform(char *data, int len, string key); int hexValue(char c);
string toHex(const char *data, int len); int fromHex(string hex, char *out);
string encryptPassword(string plain, string key); string decryptPassword(string hex, string key);
string generatePassword(int length); void ensureAllTypes(string &pwd); int inputPasswordLength();
void runGenerator(); void checkPasswordTool(); bool confirmWeakPassword(string pwd); void vaultHealthReport();

// ===== Member 3: vault.cpp =====
string toLowerStr(string s); string chooseCategory(); void createVault(); void expandVault(int count, int &cap);
void addEntry(Entry e, int &count, int &cap); void removeEntry(int index, int &count); void saveVault(); void loadVault();
void closeVault(); string maskPassword(string plain); void displayEntries(Entry *list, int n, bool reveal);
int findDuplicate(string website); void addCredential(string password); void viewAllCredentials();
void editCredential(); void deleteCredential(); void swapEntries(Entry *a, Entry *b); void sortByWebsite();
int binarySearchWebsite(string site, int low, int high); void searchWebsite(); void searchByKeyword(); void filterByCategory();

// ===== Member 4: input.cpp, admin.cpp =====
int readInt(int min, int max); string readLine(string prompt); string cleanText(string text); bool isFull(int count, int max);
void initFiles(); void saveAll(); void printLine(); void printHeader(string title); string getDateTime();
void addLog(int idx, string action); void saveLogs(); void loadLogs(); int countVaultEntries(string username);
void viewAllUsers(); void viewSecurityLogs(); void viewUserLogs(); void unlockAccount(); void deleteUser(); void securitySummary();
#endif