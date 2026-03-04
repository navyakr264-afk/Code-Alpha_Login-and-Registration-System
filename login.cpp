#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <sstream>
using namespace std;
string hashPassword(const string& password) {
    hash<string> hasher;
    size_t hashed = hasher(password);
    stringstream ss;
    ss << hashed;
    return ss.str();
}
void registerUser(const string& username, const string& password) {
    ifstream infile("users.txt");
    string line;
    while (getline(infile, line)) {
        string storedUser = line.substr(0, line.find(':'));
        if (storedUser == username) {
            cout << "Error: Username already exists.\n";
            return;
        }
    }
    infile.close();
    ofstream outfile("users.txt", ios::app);
    outfile << username << ":" << hashPassword(password) << endl;
    outfile.close();
    cout << "Registration successful for user: " << username << endl;
}
void loginUser(const string& username, const string& password) {
    ifstream infile("users.txt");
    string line;
    string hashedInput = hashPassword(password);
    while (getline(infile, line)) {
        string storedUser = line.substr(0, line.find(':'));
        string storedPass = line.substr(line.find(':') + 1);

        if (storedUser == username && storedPass == hashedInput) {
            cout << "Login successful! Welcome, " << username << endl;
            return;
        }
    }
    cout << "Error: Invalid username or password.\n";
}

int main() {
    int choice;
    string username, password;
    do {
        cout << "\n--- Login & Registration System ---\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                registerUser(username, password);
                break;
            case 2:
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                loginUser(username, password);
                break;
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

    return 0;
}