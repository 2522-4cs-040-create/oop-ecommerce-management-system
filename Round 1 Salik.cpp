#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class User {
    string id, name;

public:
    User(string id, string name) : id(id), name(name) {}
    virtual ~User() = default;

    const string& getId() const { return id; }
    const string& getName() const { return name; }
    virtual string role() const = 0;
};

class Admin : public User {
public:
    Admin() : User("A-001", "Administrator") {}
    string role() const override { return "admin"; }
};

class Customer : public User {
    string contact;

public:
    Customer(string id, string name, string contact)
        : User(id, name), contact(contact) {}

    const string& getContact() const { return contact; }
    string role() const override { return "customer"; }

    void show() const {
        cout << getId() << " | " << getName() << " | " << contact << '\n';
    }
};

const string FILE_NAME = "customers.txt";

int findCustomer(const vector<Customer>& customers, const string& id) {
    for (int i = 0; i < static_cast<int>(customers.size()); i++) {
        if (customers[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

bool loadCustomers(vector<Customer>& customers) {
    ifstream file(FILE_NAME);
    if (!file) {
        error_code error;
        bool exists = filesystem::exists(FILE_NAME, error);
        return !error && !exists;
    }

    string line;
    while (getline(file, line)) {
        istringstream record(line);
        string id, name, contact, extra;
        if (!(record >> quoted(id) >> quoted(name) >> quoted(contact))
            || (record >> extra) || id.empty() || name.empty() || contact.empty()
            || findCustomer(customers, id) != -1) {
            return false;
        }
        customers.emplace_back(id, name, contact);
    }
    return file.eof() && !file.bad();
}

bool saveCustomers(const vector<Customer>& customers) {
    const string tempName = FILE_NAME + ".tmp";
    ofstream file(tempName);
    for (const Customer& customer : customers) {
        file << quoted(customer.getId()) << ' '
             << quoted(customer.getName()) << ' '
             << quoted(customer.getContact()) << '\n';
    }
    file.close();

    error_code error;
    if (file) {
        filesystem::rename(tempName, FILE_NAME, error);
        if (!error) {
            return true;
        }
    }
    filesystem::remove(tempName, error);
    return false;
}

int main() {
    vector<Customer> customers;
    if (!loadCustomers(customers)) {
        cerr << "Could not load " << FILE_NAME << ".\n";
        return 1;
    }

    Admin admin;
    cout << "Customer records for " << admin.getName() << " (" << admin.role() << ").\n";

    string choice;
    while (true) {
        cout << "\n1. Show customers\n2. Find by ID\n3. Add customer\n"
             << "4. Update customer\n5. Delete customer\n0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0") {
            break;
        }
        if (choice == "1") {
            if (customers.empty()) {
                cout << "No customers yet.\n";
            }
            for (const Customer& customer : customers) {
                customer.show();
            }
            continue;
        }

        if (choice != "2" && choice != "3" && choice != "4" && choice != "5") {
            cout << "Invalid choice.\n";
            continue;
        }

        string id;
        cout << "Customer ID: ";
        if (!getline(cin, id)) {
            break;
        }
        int index = findCustomer(customers, id);

        if (choice == "3" && index != -1) {
            cout << "This customer ID already exists.\n";
            continue;
        }
        if (choice != "3" && index == -1) {
            cout << "Customer not found.\n";
            continue;
        }
        if (choice == "2") {
            customers[index].show();
            continue;
        }

        // Pehle copy par kaam karo. Save fail ho to purani list safe rahegi.
        vector<Customer> updated = customers;
        if (choice == "5") {
            updated.erase(updated.begin() + index);
        } else {
            string name, contact;
            cout << "Name: ";
            if (!getline(cin, name)) break;
            cout << "Phone or email: ";
            if (!getline(cin, contact)) break;

            if (id.find_first_not_of(" \t") == string::npos ||
                name.find_first_not_of(" \t") == string::npos ||
                contact.find_first_not_of(" \t") == string::npos) {
                cout << "ID, name and contact are required.\n";
                continue;
            }
            Customer entry(id, name, contact);
            if (choice == "3") updated.push_back(entry);
            else updated[index] = entry;
        }

        if (!saveCustomers(updated)) {
            cerr << "Save failed. No changes made.\n";
            continue;
        }
        customers.swap(updated);
        if (choice == "3") cout << "Customer added.\n";
        if (choice == "4") cout << "Customer updated.\n";
        if (choice == "5") cout << "Customer deleted.\n";
    }
    return 0;
}
