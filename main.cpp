 #include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class Contact {
public:
    string name, phone, email;

    void input() {
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Phone: ";
        getline(cin, phone);
        cout << "Enter Email: ";
        getline(cin, email);
    }

    void display() {
        cout << left << setw(20) << name 
             << setw(15) << phone 
             << setw(25) << email << endl;
    }
};
void addContact() {
    ofstream file("contacts.txt", ios::app);
    Contact c;
    c.input();
    file << c.name << "|" << c.phone << "|" << c.email << endl;
    file.close();
    cout << "Contact added successfully!\n";
}
void viewContacts() {
    ifstream file("contacts.txt");
    string line;
    cout << "\n--- Contact List ---\n";
    cout << left << setw(20) << "Name" 
         << setw(15) << "Phone" 
         << setw(25) << "Email" << endl;
    cout << "-----------------------------------------------------------\n";
    while (getline(file, line)) {
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1+1);
        string name = line.substr(0, p1);
        string phone = line.substr(p1+1, p2-p1-1);
        string email = line.substr(p2+1);
        Contact c{ name, phone, email };
        c.display();
    }
    file.close();
}
void searchContact() {
    ifstream file("contacts.txt");
    string line, keyword;
    cout << "Enter name to search: ";
    cin.ignore();
    getline(cin, keyword);
    bool found = false;
    while (getline(file, line)) {
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1+1);
        string name = line.substr(0, p1);
        string phone = line.substr(p1+1, p2-p1-1);
        string email = line.substr(p2+1);
        if (name == keyword) {
            cout << "\nContact Found:\n";
            Contact c{ name, phone, email };
            c.display();
            found = true;
        }
    }
    if (!found) cout << "No contact found.\n";
    file.close();
}
void updateContact() {
    ifstream file("contacts.txt");
    ofstream temp("temp.txt");
    string line, keyword;
    cout << "Enter name to update: ";
    cin.ignore();
    getline(cin, keyword);
    bool updated = false;
    while (getline(file, line)) {
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1+1);
        string name = line.substr(0, p1);
        string phone = line.substr(p1+1, p2-p1-1);
        string email = line.substr(p2+1);
        if (name == keyword) {
            Contact c;
            cout << "Enter new details:\n";
            c.input();
            temp << c.name << "|" << c.phone << "|" << c.email << endl;
            updated = true;
        } else {
            temp << line << endl;
        }
    }
    file.close();
    temp.close();
    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");
    if (updated) cout << "Contact updated successfully!\n";
    else cout << "Contact not found.\n";
}
void deleteContact() {
    ifstream file("contacts.txt");
    ofstream temp("temp.txt");
    string line, keyword;
    cout << "Enter name to delete: ";
    cin.ignore();
    getline(cin, keyword);
    bool deleted = false;
    while (getline(file, line)) {
        size_t p1 = line.find("|");
        string name = line.substr(0, p1);
        if (name == keyword) {
            deleted = true;
            continue; 
        }
        temp << line << endl;
    }
    file.close();
    temp.close();
    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");
    if (deleted) cout << "Contact deleted successfully!\n";
    else cout << "Contact not found.\n";
}
int main() {
    int choice;
    do {
        cout << "\n--- Contact Management System ---\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Update Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch(choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: deleteContact(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);
    return 0;
}
