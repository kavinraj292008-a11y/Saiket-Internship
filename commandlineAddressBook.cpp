#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Contact {
public:
    string name;
    string phoneNumber;
    string email;

    Contact(string n, string p, string e) {
        name = n;
        phoneNumber = p;
        email = e;
    }
};

class AddressBook {
private:
    vector<Contact> contacts;

public:
    void addContact() {
        string name, phone, email;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        getline(cin, phone);

        cout << "Enter Email Address: ";
        getline(cin, email);

        contacts.push_back(Contact(name, phone, email));

        cout << "\nContact added successfully!\n";
    }

    void searchContact() {
        string searchName;

        cin.ignore();

        cout << "Enter name to search: ";
        getline(cin, searchName);

        bool found = false;

        for (const auto &contact : contacts) {
            if (contact.name == searchName) {
                cout << "\nContact Found:\n";
                cout << "Name  : " << contact.name << endl;
                cout << "Phone : " << contact.phoneNumber << endl;
                cout << "Email : " << contact.email << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\nContact not found!\n";
        }
    }

    void viewContacts() {
        if (contacts.empty()) {
            cout << "\nNo contacts available.\n";
            return;
        }

        cout << "\n===== Contact List =====\n";

        for (const auto &contact : contacts) {
            cout << "\nName  : " << contact.name << endl;
            cout << "Phone : " << contact.phoneNumber << endl;
            cout << "Email : " << contact.email << endl;
            cout << "------------------------\n";
        }
    }
};

int main() {
    AddressBook addressBook;
    int choice;

    do {
        cout << "\n===== Address Book Menu =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. View All Contacts\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addressBook.addContact();
                break;

            case 2:
                addressBook.searchContact();
                break;

            case 3:
                addressBook.viewContacts();
                break;

            case 4:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}