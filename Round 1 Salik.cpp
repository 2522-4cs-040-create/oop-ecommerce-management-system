#include <iostream>
#include <string>

using std::string;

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
};

int main() {
    Admin admin;
    Customer customer("C-201", "Ayesha", "ayesha@example.com");

    std::cout << admin.getId() << " | " << admin.getName()
              << " | " << admin.role() << '\n';
    std::cout << customer.getId() << " | " << customer.getName()
              << " | " << customer.role() << '\n';
    std::cout << "Customer contact: " << customer.getContact() << '\n';

    return 0;
}
