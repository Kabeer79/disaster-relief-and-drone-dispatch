#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct relief_request {
    int request_id;
    string camp_name;
    string supply_type;
    double supply_weight;   // in kg
    int urgency;            // 1-5 standard, 6-10 critical SOS
    string status;          // "Queued", "In-Transit", "Delivered"
    string assigned_pilot;
};

struct staff_user {
    string username;
    string password;
    string pin;
    string role;            // "reporter", "coordinator", "admin"
};

class auth_system {
private:
    staff_user users[100];
    int user_count;
    string filename;

public:
    auth_system(string fname = "users.txt") {
        filename = fname;
        user_count = 0;
        load_users();
    }

    void load_users() {
        ifstream fin(filename);
        user_count = 0;

        if (!fin.is_open()) {
            users[0] = {"reporter", "123", "1111", "reporter"};
            users[1] = {"coord", "123", "2222", "coordinator"};
            users[2] = {"admin", "123", "3333", "admin"};
            user_count = 3;
            save_users();
            return;
        }

        while (user_count < 100 &&
               fin >> users[user_count].username
                   >> users[user_count].password
                   >> users[user_count].pin
                   >> users[user_count].role) {
            user_count++;
        }
        fin.close();

        if (user_count == 0) {
            users[0] = {"reporter", "123", "1111", "reporter"};
            users[1] = {"coord", "123", "2222", "coordinator"};
            users[2] = {"admin", "123", "3333", "admin"};
            user_count = 3;
            save_users();
        }
    }

    void save_users() {
        ofstream fout(filename);
        for (int i = 0; i < user_count; i++) {
            fout << users[i].username << " "
                 << users[i].password << " "
                 << users[i].pin << " "
                 << users[i].role << "\n";
        }
        fout.close();
    }

    int find_user_index(string uname) {
        for (int i = 0; i < user_count; i++) {
            if (users[i].username == uname) return i;
        }
        return -1;
    }

    void register_user() {
        if (user_count >= 100) {
            cout << "Staff limit reached.\n";
            return;
        }

        string uname, pass, pin, role;
        int role_choice;

        cout << "\n--- Register New Staff Account ---\n";
        cout << "Username (no spaces): ";
        cin >> uname;

        if (find_user_index(uname) != -1) {
            cout << "Username already exists.\n";
            return;
        }

        cout << "Password (no spaces): ";
        cin >> pass;
        cout << "4-digit Security PIN: ";
        cin >> pin;
        cout << "Select Role:\n1. Field Reporter\n2. Dispatch Coordinator\n3. Relief Admin\nChoice: ";
        cin >> role_choice;

        if (role_choice == 1) role = "reporter";
        else if (role_choice == 2) role = "coordinator";
        else if (role_choice == 3) role = "admin";
        else {
            cout << "Invalid role.\n";
            return;
        }

        users[user_count] = {uname, pass, pin, role};
        user_count++;
        save_users();
        cout << "Account registered and saved to " << filename << ".\n";
    }

    bool login_user(string &logged_role, string &logged_name) {
        string uname, pass;
        cout << "\n--- Staff Login ---\n";
        cout << "Username: ";
        cin >> uname;
        cout << "Password: ";
        cin >> pass;

        int idx = find_user_index(uname);
        if (idx != -1 && users[idx].password == pass) {
            logged_role = users[idx].role;
            logged_name = users[idx].username;
            cout << "Login successful! Welcome, " << logged_name << " (" << logged_role << ").\n";
            return true;
        }
        cout << "Invalid username or password.\n";
        return false;
    }

    void recover_password() {
        string uname, pin, new_pass;
        cout << "\n--- Password Recovery ---\n";
        cout << "Username: ";
        cin >> uname;
        cout << "4-digit Security PIN: ";
        cin >> pin;

        int idx = find_user_index(uname);
        if (idx != -1 && users[idx].pin == pin) {
            cout << "Enter new password: ";
            cin >> new_pass;
            users[idx].password = new_pass;
            save_users();
            cout << "Password updated successfully.\n";
        } else {
            cout << "Username or PIN did not match.\n";
        }
    }

    void view_all_staff() {
        cout << "\n--- Registered Staff Accounts ---\n";
        for (int i = 0; i < user_count; i++) {
            cout << i + 1 << ". " << users[i].username << " [" << users[i].role << "]\n";
        }
    }

   void delete_staff() {
        string uname;
        cout << "enter username to delete: ";
        cin >> uname;

        if (uname == "admin") {
            cout << "cannot delete default admin account.\n";
            return;
        }

        int idx = find_user_index(uname);
        if (idx == -1) {
            cout << "account not found.\n";
            return;
        }
        for (int i = idx; i < user_count - 1; i++) {
            users[i] = users[i + 1];
        }
        user_count--;
        save_users();
        cout << "staff account deleted.\n";
    }
};

#endif