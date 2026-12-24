#pragma once
#include "Store.h"

void printLine(char ch = '=', int length = 65) {
    // 0 se lekar length tak loop chalega
    for (int i = 0; i < length; i++) {
        // Har step par ek character print hoga
        cout << ch;
    }
    // Line khatam hone ke baad agli line par jane ke liye endl
    cout << endl;
}

// Ye function har section ka khoobsurat title banner print karta hai
void printHeader(string title) {
    // Upar thodi khali jagah banane ke liye new line
    cout << endl;
    // Upar wali '=' line print ki
    printLine('=');
    // Beech mein title print kiya
    cout << "   " << title << endl;
    // Neeche wali '=' line print ki
    printLine('=');
}

// User parent class hai. Admin aur Customer dono is se inherit karte hain.
class User {
// Protected ka matlab: bahar se private hai, lekin child classes (Admin, Customer) ise use kar sakti hain
protected:
    // User ki ID
    int userId;
    // User ka naam
    string name;
    // User ki email
    string email;
    // User ka role (Administrator ya Customer)
    string role;

public:
    // Parent class ka constructor jo common values (id, name, email, role) set karta hai
    User(int id, string name, string email, string role) {
        this->userId = id;
        this->name = name;
        this->email = email;
        this->role = role;
    }

    // Virtual destructor: polymorphism use karte waqt memory safely free karne ke liye
    virtual ~User() {}

    // Common getters jo Admin aur Customer dono ko mil jayenge
    int getUserId() const { return userId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getRole() const { return role; }

    // Pure virtual functions (= 0): inka code child classes khud likhengi (Abstraction + Polymorphism)
    // Ye function lazmi Admin aur Customer dono ko banana hoga
    virtual void displayProfile() const = 0;
    // Ye function bhi dono apne-apne hisab se banayenge (Admin ka menu alag, Customer ka alag)
    virtual void displayMenu() const = 0;
};

// ============================================================
//              DERIVED CLASS: ADMIN (Inheritance)
// ============================================================

// Admin class User class se inherit kar rahi hai (: public User)
class Admin : public User {
// Admin ki apni extra private property
private:
    // Admin kis department ka hai
    string department;

public:
    // Admin constructor: pehle User (parent) ke constructor ko values bhejta hai
    Admin(int id, string name, string email, string dept = "Operations")
        // Role fixed "Administrator" bhej kar parent constructor call kiya
        : User(id, name, email, "Administrator") {
        // Department save kiya
        department = dept;
    }

    // Parent ke pure virtual function displayProfile ko yahan complete (override) kiya
    void displayProfile() const override {
        printHeader("ADMIN PROFILE");
        cout << "  User ID    : " << userId << endl;
        cout << "  Name       : " << name << endl;
        cout << "  Email      : " << email << endl;
        cout << "  Role       : " << role << endl;
        cout << "  Department : " << department << endl;
        printLine('-');
    }

    // Parent ke pure virtual function displayMenu ko Admin ke liye complete (override) kiya
    void displayMenu() const override {
        printHeader("ADMIN DASHBOARD MENU");
        cout << "  1. Add New Product" << endl;
        cout << "  2. View All Products" << endl;
        cout << "  3. Search Product by ID" << endl;
        cout << "  4. Search Product by Name" << endl;
        cout << "  5. Update Product Details" << endl;
        cout << "  6. Delete Product" << endl;
        cout << "  7. View All Orders" << endl;
        cout << "  8. Update Order Status" << endl;
        cout << "  9. View Admin Profile" << endl;
        cout << "  10. Show Customers" << endl;
        cout << "  11. Add Customer" << endl;
        cout << "  12. Update Customer" << endl;
        cout << "  13. Delete Customer" << endl;
        cout << "  14. Sales Report" << endl;
        cout << "  15. Inventory and Order Summary (STL)" << endl;
        cout << "  16. OOP Viva Demo" << endl;
        cout << "  0. Save & Return to Main Menu" << endl;
        printLine('-');
    }
};

// ============================================================
//             DERIVED CLASS: CUSTOMER (Inheritance)
// ============================================================

// Customer class bhi User class se inherit kar rahi hai (: public User)
class Customer : public User {
// Customer ki apni extra private property
private:
    // Customer ka delivery address
    string address;

public:
    // Customer constructor: pehle User constructor ko call karke common data set karta hai
    Customer(int id, string name, string email, string addr = "Karachi, Pakistan")
        : User(id, name, email, "Customer") {
        // Address save kiya
        address = addr;
    }

    // Parent ke displayProfile function ko Customer ke liye override kiya
    void displayProfile() const override {
        printHeader("CUSTOMER PROFILE");
        cout << "  Customer ID : " << userId << endl;
        cout << "  Name        : " << name << endl;
        cout << "  Contact     : " << email << endl;
        cout << "  Role        : " << role << endl;
        cout << "  Address     : " << address << endl;
        printLine('-');
    }

    // Parent ke displayMenu function ko Customer ke liye override kiya
    void displayMenu() const override {
        printHeader("CUSTOMER PORTAL");
        cout << "Use option 10 to select your customer record.\n";
    }
};
