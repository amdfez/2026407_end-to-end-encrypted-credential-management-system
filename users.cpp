#include "common.h"

//next few days work starts from here:

// Used to turn the master password into a number
long hashPassword(string text) {
    long h = 7; // used incase small passwords are being used so it doessn't return the same ASCII number
    for (int i = 0; i < (int)text.length(); i++) {
       h = (h * 31 + text[i]) % 1000000007;// used 100000007 as it is a large prime number which reduces collision
        // multiply by 31 to stop duplicate numbers From abcd and bdac    
    }
    return h; // moved outside the loop so the whole password is hashed, not just the first letter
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

bool isMasterPasswordValid(string p, string confirm) { // p is the password and confirm is the confirmation of the password that weather it is correct
    if (p != confirm) { // checking if the password and confirmation match or not
        cout << "Passwords do not match.\n"; 
        return false;
    }
    if (checkStrength(p) < 5) { // uses the function of other member to check the strength of the password and if it is less than 5 then it is not a strong password
        cout << "Master password must be at least 8 characters and include uppercase, lowercase, a digit, and a symbol.\n";
        return false;
    }
    return true;
}

void createDefaultAdmin() { // creates a default admin user if there are no users in the system
    if (userCount == 0) {
        User admin;
        admin.username = "admin"; // default username created and structure variable of type user which can store multiple data types and we are using it to store the default admin user
        admin.passHash = hashPassword("Admin@123"); // default password created
        admin.role = "admin"; 
        admin.locked = false;
        users[userCount++] = admin; // incrementing the user count as it is also stored in the users file
        saveUsers();// calling the save users function to save the default admin user in the users file
    }
}

//next few days work starts from here :

void registerUser() { // it calls all of the above functions to register a new user and store it in the users file
    if (userCount >= MAX_USERS) { // checks if there is enough space to register  a new user
        cout << "Maximum user capacity reached (" << MAX_USERS << ").\n";
        return;
    }
// decleration of variables to store the username, password and confirmation of the password and then their checks and inputs
    cout << "\n--- Register New User ---\n";
    string username = readLine("Enter username (no spaces): ");
 
    if (username.empty()) { // verifications checks to ensure that a correct username has been entered and it is not empty or already taken
        cout << "Username cannot be empty."<<endl;
        return;
    }

    if (username.find(' ') != string::npos || username.find('|') != string::npos) { // prevents spaces or '|' from breaking users.txt parsing
        cout << "Username cannot contain spaces or '|'."<<endl;
        return;
    }

    if (isUsernameTaken(username)) {
        cout << "Username is already taken."<<endl;
        return;
    }

    string password = readLine("Enter master password: ");
    string confirm  = readLine("Confirm master password: ");

    if (!isMasterPasswordValid(password, confirm)) { // checks if the password entered is valid or not and if it is not then returns to the main menue
        return;
    }

    User newUser; // takes a new user structure and then stores all the collected information in that 
    newUser.username = username;
    newUser.passHash = hashPassword(password); // uses the function created by the other team members, to encryt the password
    newUser.role = "user";
    newUser.locked = false;

    users[userCount++] = newUser; // increments the users after the user has been sucessfully created
    saveUsers();

    cout << "Registration successful for '" << username << "'.\n"; // output message to show that the new user has been registered with all their information
}
void lockAccount(int idx) { // takes the index and for that user sets the status to locked
    users[idx].locked = true; // set to true and can't be unlocked by the user, only admin can unlock it
    saveUsers();
    addLog(idx, "LOCKED_OUT"); // adds a log to show that the  user is locked out
    cout << "Too many wrong attempts. Account locked: ask the admin to unlock it.\n"; // Output message shown
}



// Recursive login: each wrong password calls itself with one attempt less
bool loginAttempt(int idx, int attemptsLeft) {
    if (attemptsLeft == 0) {                         // base case is if the attemtpts left reaches zero
        lockAccount(idx); // if zero then lock that account
        return false; // return false to show that login was not successful
    }
    string p = readLine("Master Password: ");
    if (hashPassword(p) == users[idx].passHash) { // checks if pass is correct by converting the string into a hash as well and comparing it with the stored password
        currentUser = users[idx].username; // if true then asssign current user this user
        masterKey = p;         // key for this session only
        addLog(idx, "LOGIN_OK"); // add a log to show the activity 
        cout << "Welcome, " << currentUser << "!\n";
        return true;
    }
    addLog(idx, "FAILED_LOGIN"); // if password doesn't match then login was failed, store that in the logs file 
    cout << "[!] Wrong password. " << attemptsLeft - 1 << " attempt(s) left.\n"; 
    return loginAttempt(idx, attemptsLeft - 1);      // recursive call too call the function again with one less call, if 0 it will be false in the next call.
}

// Asks for the username, then starts the recursive login
bool loginUser() { // created a login function which is used to login a user
    printHeader("Login");
    string name = readLine("Username: "); // takes the name as input and then will check the fle for the same username
    int idx = findUserIndex(name);
    if (idx == -1) { cout << "No such user.\n"; return false; } // if the retured value from the findser function is -1 that means user not found and will retrn false
    if (users[idx].locked) { cout << "This account is locked. Ask the admin.\n"; return false; } // if locked then output this message
    return loginAttempt(idx, MAX_ATTEMPTS); // if the user is found and not locked then call the login attempt function to check the password and return true or false based on that
}


void changeMasterPassword() {
    int idx = findUserIndex(currentUser);
    string old = readLine("Current Master Password: ");
    if (hashPassword(old) != users[idx].passHash) { cout << "Wrong password.\n"; return; }
    string p, c;
    do {
        p = readLine("New Master Password: ");
        c = readLine("Confirm new Master Password: ");
    } while (!isMasterPasswordValid(p, c));
}

    users[idx].passHash = hashPassword(p); // saves the new master password hash
    masterKey = p; // updates the active session key
    saveUsers(); // writes the updated user record to users.txt
    addLog(idx, "CHANGED_PASSWORD");
    cout << "Master password updated successfully.\n";
}
