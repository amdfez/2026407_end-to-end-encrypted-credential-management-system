#include "common.h"

//next few days work starts from here:

// Used to turn the master password into a number
long hashPassword(string text) {
    long h = 7; // used incase small passwords are being used so it doessn't return the same ASCII number
    for (int i = 0; i < (int)text.length(); i++) {
       h = (h * 31 + text[i]) % 1000000007;// used 100000007 as it is a large prime number which reduces collision
        // multiply by 31 to stop duplicate numbers From abcd and bdac    
    return h;
    }
}
//Defining a Function to find the user In the Array
// Position of a user in the array and -1 if not found
int findUserIndex(string username){
    for (int i = 0; i < userCount; i++)
        if (users[i].username == username) return i;// compares and if found returns the index at which it  was found
    return -1;
}
//function to check if the username is already in Use
bool isUsernameTaken(string username) {
    return findUserIndex(username) != -1;// checks using the above find user function and compares with -1 as that means username is free
}
//used to save data in the user.txt file for later Use
//No return Needed as We Just need to save the data
//And not read anything back from the file
void saveUsers() {
    ofstream out("users.txt");
    for (int i = 0; i < userCount; i++)
    //writes everthing to the file using built in functions and everything is divided by | to make reading easier
        out << users[i].username << '|' << users[i].passHash << '|' << users[i].role << '|' << users[i].locked << '\n';
}
// This loads the Stored Users From the Users.txt file back into the Users array
void loadUsers() {
    ifstream in("users.txt");
    string f;
    userCount = 0;
    while (getline(in, f, '|')) {
        User u; // this is a structure declared in commom.h and it can store multiple data types 
        u.username = f; //
        getline(in, f, '|'); 
        u.passHash = stol(f); // stol stands for string to long built in c++ function
        getline(in, u.role, '|');
        getline(in, f);  
        u.locked = (f == "1");
        users[userCount++] = u; // an array made of the structure which can use a single user slot which itself can store multiple data types
    }
}
//Next few days work starts from here:

bool isMasterPasswordValid(string p, string confirm) {
    if (p != confirm) {
        cout << "Passwords do not match.\n";
        return false;
    }
    if (checkStrength(p) < 5) {
        cout << "Master password must be at least 8 characters and include uppercase, lowercase, a digit, and a symbol.\n";
        return false;
    }
    return true;
}

void createDefaultAdmin() {
    if (userCount == 0) {
        User admin;
        admin.username = "admin";
        admin.passHash = hashPassword("Admin@123");
        admin.role = "admin";
        admin.locked = false;
        users[userCount++] = admin;
        saveUsers();
    }
}

//next few days work starts from here :

void registerUser() {
    if (userCount >= MAX_USERS) {
        cout << "Maximum user capacity reached (" << MAX_USERS << ").\n";
        return;
    }

    string username, password, confirm;
    cout << "\n--- Register New User ---\n";
    cout << "Enter username: ";
    cin >> username;

    if (username.empty()) {
        cout << "Username cannot be empty.\n";
        return;
    }

    if (isUsernameTaken(username)) {
        cout << "Username is already taken.\n";
        return;
    }

    cout << "Enter master password: ";
    cin >> password;
    cout << "Confirm master password: ";
    cin >> confirm;

    if (!isMasterPasswordValid(password, confirm)) {
        return;
    }

    User newUser;
    newUser.username = username;
    newUser.passHash = hashPassword(password);
    newUser.role = "user";
    newUser.locked = false;

    users[userCount++] = newUser;
    saveUsers();

    cout << "Registration successful for '" << username << "'.\n";
}




