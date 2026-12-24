#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct User {
    string username;
    string password;
    string role;
};

vector<User> users;

int loggedIn = -1;

// Save users
void saveUsers() {
    ofstream file("users.txt");

    for (int i = 0; i < (int)users.size(); i++) {
        file << users[i].username << " "
             << users[i].password << " "
             << users[i].role << endl;
    }

    file.close();
}

// Load users
void loadUsers() {
    ifstream file("users.txt");

    User u;

    while (file >> u.username >> u.password >> u.role) {
        users.push_back(u);
    }

    file.close();

    if (users.size() == 0) {
        User admin;

        admin.username = "admin";
        admin.password = "admin123";
        admin.role = "Admin";

        users.push_back(admin);

        saveUsers();
    }
}

// Check username
bool exists(string name) {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i].username == name)
            return true;
    }

    return false;
}

// Register
void registerUser() {
    User u;

    cout << "\nEnter username: ";
    cin >> u.username;

    if (exists(u.username)) {
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter password: ";
    cin >> u.password;

    u.role = "User";

    users.push_back(u);

    saveUsers();

    cout << "Registration successful!\n";
}

// Login
void login() {
    string name, pass;

    cout << "\nUsername: ";
    cin >> name;

    cout << "Password: ";
    cin >> pass;

    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i].username == name &&
            users[i].password == pass) {

            loggedIn = i;

            cout << "\nLogin successful!\n";
            cout << "Welcome " << name << "!\n";

            return;
        }
    }

    cout << "Wrong username or password!\n";
}

// Show users
void showUsers() {
    if (loggedIn == -1 ||
        users[loggedIn].role != "Admin") {

        cout << "Access denied!\n";
        return;
    }

    cout << "\n--- Users List ---\n";

    for (int i = 0; i < (int)users.size(); i++) {
        cout << users[i].username
             << " - "
             << users[i].role << endl;
    }
}

// Update password
void updatePassword() {
    if (loggedIn == -1) {
        cout << "Please login first!\n";
        return;
    }

    string pass;

    cout << "Enter new password: ";
    cin >> pass;

    users[loggedIn].password = pass;

    saveUsers();

    cout << "Password updated!\n";
}

// Delete user
void deleteUser() {
    if (loggedIn == -1 ||
        users[loggedIn].role != "Admin") {

        cout << "Access denied!\n";
        return;
    }

    string name;

    cout << "Enter username to delete: ";
    cin >> name;

    if (name == users[loggedIn].username) {
        cout << "Cannot delete active admin!\n";
        return;
    }

    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i].username == name) {

            users.erase(users.begin() + i);

            saveUsers();

            cout << "User deleted!\n";
            return;
        }
    }

    cout << "User not found!\n";
}

// Logout
void logout() {
    if (loggedIn != -1) {
        loggedIn = -1;
        cout << "Logout successful!\n";
    } else {
        cout << "You are not logged in!\n";
    }
}

// Main
int main() {

    loadUsers();

    int choice;

    do {
        cout << "\n========================\n";
        cout << " USER MANAGEMENT SYSTEM\n";
        cout << "========================\n";

        if (loggedIn == -1) {
            cout << "1. Register\n";
            cout << "2. Login\n";
        } else {
            cout << "Logged in: "
                 << users[loggedIn].username << endl;

            cout << "3. Show Users\n";
            cout << "4. Update Password\n";
            cout << "5. Delete User\n";
            cout << "6. Logout\n";
        }

        cout << "0. Exit\n";
        cout << "Choose: ";

        cin >> choice;

        switch (choice) {
        	case 1:
                if (loggedIn == -1)
                    registerUser();
                break;

            case 2:
                if (loggedIn == -1)
                    login();
                break;

            case 3:
                showUsers();
                break;

            case 4:
                updatePassword();
                break;

            case 5:
                deleteUser();
                break;

            case 6:
                logout();
                break;

            case 0:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}