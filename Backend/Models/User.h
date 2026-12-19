#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

// Abstract Base Class (Abstraction + Inheritance ke liye)
class User {
protected:
    int userId;
    std::string name;
    std::string email;

public:
    User(int id = 0, const std::string& n = "", const std::string& e = "")
        : userId(id), name(n), email(e) {}

    // Virtual Destructor (Polymorphism best practice)
    virtual ~User() {}

    int getUserId() const { return userId; }
    std::string getName() const { return name; }
    std::string getEmail() const { return email; }

    // Pure Virtual Function -> ye class ko Abstract banata hai
    virtual void displayRoleInfo() const = 0;
};

#endif