#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// Single Inheritance: Admin inherits from User
class Admin : public User {
private:
    std::string roleTitle;

public:
    Admin(int id = 1, const std::string& n = "System Admin",
          const std::string& e = "admin@store.com",
          const std::string& role = "Administrator")
        : User(id, n, e), roleTitle(role) {}

    std::string getRoleTitle() const { return roleTitle; }

    // Function Overriding (Runtime Polymorphism)
    void displayRoleInfo() const override {
        std::cout << "\n--- Logged-in User Profile ---\n";
        std::cout << "ID    : " << userId << "\n";
        std::cout << "Name  : " << name << "\n";
        std::cout << "Email : " << email << "\n";
        std::cout << "Role  : " << roleTitle << " (Full Product & Order Access)\n";
        std::cout << "------------------------------\n";
    }
};

#endif