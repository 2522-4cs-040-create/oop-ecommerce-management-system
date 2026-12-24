#pragma once
#include "PortalUsers.h"
#include <memory>

// Ye examples sirf viva ke liye hain. Asal orders ya stock change nahi karte.
class StaffBadge {
public:
    string name;
    virtual string role() const { return "Staff"; }
    virtual ~StaffBadge() = default;
};

// Virtual base ki wajah se manager ke paas aik hi StaffBadge hota hai.
class StockStaff : virtual public StaffBadge {
public:
    void checkStock() const { cout << name << " checks stock.\n"; }
};

class BillingStaff : virtual public StaffBadge {
public:
    void checkBill() const { cout << name << " checks bills.\n"; }
};

// Multiple + multilevel inheritance mil kar hybrid inheritance banate hain.
class StoreManager : protected StockStaff, private BillingStaff {
public:
    explicit StoreManager(string name) { this->name = name; }
    string role() const override { return "Store manager"; }

    void showDuties() const {
        checkStock();
        checkBill();
    }

    // Reference se asli manager milta hai, copy nahi banti.
    const StaffBadge& badge() const { return *this; }
};

// Aik hi function name, lekin parameters alag hain (overloading).
void showBadge(const StaffBadge& badge) {
    cout << badge.name << " | " << badge.role() << endl;
}

void showBadge(const StaffBadge& badge, string label) {
    cout << label << ": ";
    showBadge(badge);
}

void demoInheritance() {
    StoreManager manager("Salik");
    manager.showDuties();
    showBadge(manager.badge(), "Reference");

    // Slicing jaan boojh kar sirf yahan dikhayi hai.
    StaffBadge copy = manager.badge();
    showBadge(copy, "Base copy");

    // Parent pointer se Customer ka overridden function chalega.
    // unique_ptr scope ke end par delete khud karta hai.
    unique_ptr<User> person(new Customer(1, "Demo customer", "demo@example.com", "Karachi"));
    person->displayProfile();
}

void demoCart() {
    Cart original;
    original[0] = 2;
    CartView view(original);
    CartView shared(view);
    Cart separate(original);
    original[0] = 5;
    cout << "Shallow view: " << shared.firstQuantity() << endl;
    cout << "Deep copy: " << separate[0] << endl;

    Cart moved(std::move(separate));
    cout << "Moved quantity: " << moved[0] << endl;
    cout << "Live carts: " << Cart::activeCount() << endl;
}

void oopDemo() {
    static int runs = 0;
    runs++;
    cout << "OOP demo #" << runs << endl;
    demoInheritance();
    demoCart();
    cout << "Live carts after destructors: " << Cart::activeCount() << endl;
}
