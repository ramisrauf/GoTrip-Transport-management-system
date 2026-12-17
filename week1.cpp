#include <iostream>
#include <string>
using namespace std;

// global variables (same names as the admin panel code)
const int user = 1;
const int seller = 2;
const int admin = 3;
const int max_Users = 50;   // the admin code has 5; 50 leaves room to register

//function 1: turns a role number into its name
string role_Name(int role) {
    if (role == user) return "User";
    else if (role == seller) return "Seller";
    else if (role == admin) return "Admin";
    else return "Unknown Role";
}

//function 2: checks id, password and role; returns the person's index, or -1 if nothing matches
int login_User(const string user_IDs[], const string user_Passwords[], const string user_Names[],
               const int user_Roles[], int size, int role) {
    string id, pass;
    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> pass;

    for (int i = 0; i < size; i++) {
        if (user_IDs[i] == id && user_Passwords[i] == pass && user_Roles[i] == role) {
            cout << "Welcome, " << user_Names[i] << "!" << endl;
            cout << endl;
            return i;
        }
    }
    cout << "Wrong ID, password or role." << endl;
    cout << endl;
    return -1;
}

//function 3: adds a new person at the end of the arrays; rejects an ID that is already taken
void register_Account(string user_IDs[], string user_Passwords[], string user_Names[],
                      int user_Roles[], int &user_Count, int role) {
    if (user_Count >= max_Users) {
        cout << "No space for new accounts." << endl;
        cout << endl;
        return;
    }

    string id, pass, name;
    cout << "Choose an ID: ";
    cin >> id;

    for (int i = 0; i < user_Count; i++) {
        if (user_IDs[i] == id) {
            cout << "This ID is already taken." << endl;
            cout << endl;
            return;
        }
    }

    cout << "Choose a Password: ";
    cin >> pass;
    cout << "Your name (use _ instead of spaces): ";
    cin >> name;

    user_IDs[user_Count] = id;
    user_Passwords[user_Count] = pass;
    user_Names[user_Count] = name;
    user_Roles[user_Count] = role;
    user_Count++;

    cout << "Account created! You can now log in." << endl;
    cout << endl;
}

//function 4: teammates' menus (stubs until the branches are merged)
void userMenu(int index)   { cout << "User menu reached" << endl; }
void sellerMenu(int index) { cout << "Seller menu reached" << endl; }
void adminMenu(int index)  { cout << "Admin menu reached" << endl; }

//function 5: Login / Register / Back for the chosen role; admins cannot register
void role_Menu(int role, string user_IDs[], string user_Passwords[], string user_Names[],
               int user_Roles[], int &user_Count) {
    int choice;
    do {
        cout << "~~~~~~~~~~ " << role_Name(role) << " ~~~~~~~~~~" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "3. Back" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); choice = 0; }

        switch (choice) {
            case 1: {
                int index = login_User(user_IDs, user_Passwords, user_Names, user_Roles, user_Count, role);
                if (index != -1) {
                    if (role == user) userMenu(index);
                    else if (role == seller) sellerMenu(index);
                    else if (role == admin) adminMenu(index);
                }
                break;
            }
            case 2:
                if (role == admin) {
                    cout << "Admins cannot register." << endl;
                    cout << endl;
                } else {
                    register_Account(user_IDs, user_Passwords, user_Names, user_Roles, user_Count, role);
                }
                break;
            case 3:
                cout << "Going back..." << endl;
                cout << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                cout << endl;
        }
    } while (choice != 3);
}

int main() {
    // same sample users as the admin panel code, plus passwords
    string user_IDs[max_Users]       = {"user1", "user2", "user3", "user4", "user5"};
    string user_Passwords[max_Users] = {"1234", "1234", "1234", "1234", "admin123"};
    string user_Names[max_Users]     = {"ali", "sarah", "Ahmed", "ayesha", "alishba"};
    int user_Roles[max_Users]        = {user, user, seller, seller, admin};
    int user_Count = 5;

    int choice;
    do {
        cout << "~~~~~~~~~~ TRIP MANAGEMENT SYSTEM ~~~~~~~~~~" << endl;
        cout << "1. User" << endl;
        cout << "2. Seller" << endl;
        cout << "3. Admin" << endl;
        cout << "4. Exit" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); choice = 0; }

        switch (choice) {
            case 1: role_Menu(user, user_IDs, user_Passwords, user_Names, user_Roles, user_Count); break;
            case 2: role_Menu(seller, user_IDs, user_Passwords, user_Names, user_Roles, user_Count); break;
            case 3: role_Menu(admin, user_IDs, user_Passwords, user_Names, user_Roles, user_Count); break;
            case 4: cout << "Exiting the program." << endl; break;
            default: cout << "Invalid choice. Please try again." << endl; cout << endl;
        }
    } while (choice != 4);

    return 0;

    cout<<"HIIII";


    
}