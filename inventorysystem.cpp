#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Item {
public:
    string name;
    int quantity;
    double price;

    Item(string n, int q, double p) {
        name = n;
        quantity = q;
        price = p;
    }
};

class Inventory {
private:
    vector<Item> items;

public:
    void addItem() {
        string name;
        int quantity;
        double price;

        cout << "Enter item name: ";
        cin >> name;
        cout << "Enter quantity: ";
        cin >> quantity;
        cout << "Enter price: ";
        cin >> price;

        items.push_back(Item(name, quantity, price));
        cout << "Item added successfully!\n";
    }

    void updateItem() {
        string name;
        cout << "Enter item name to update: ";
        cin >> name;

        for (auto &item : items) {
            if (item.name == name) {
                cout << "Enter new quantity: ";
                cin >> item.quantity;
                cout << "Enter new price: ";
                cin >> item.price;

                cout << "Item updated successfully!\n";
                return;
            }
        }

        cout << "Item not found!\n";
    }

    void removeItem() {
        string name;
        cout << "Enter item name to remove: ";
        cin >> name;

        for (auto it = items.begin(); it != items.end(); it++) {
            if (it->name == name) {
                items.erase(it);
                cout << "Item removed successfully!\n";
                return;
            }
        }

        cout << "Item not found!\n";
    }

    void displayInventory() {
        if (items.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        cout << "\n----- Inventory -----\n";
        cout << "Name\tQuantity\tPrice\n";

        for (const auto &item : items) {
            cout << item.name << "\t"
                 << item.quantity << "\t\t"
                 << item.price << endl;
        }
    }
};

int main() {
    Inventory inventory;
    int choice;

    do {
        cout << "\n===== Inventory Management System =====\n";
        cout << "1. Add Item\n";
        cout << "2. Update Item\n";
        cout << "3. Remove Item\n";
        cout << "4. Display Inventory\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inventory.addItem();
                break;
            case 2:
                inventory.updateItem();
                break;
            case 3:
                inventory.removeItem();
                break;
            case 4:
                inventory.displayInventory();
                break;
            case 5:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}