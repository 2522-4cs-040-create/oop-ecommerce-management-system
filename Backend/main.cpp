#include "ShoppingMenu.h"
#include "StoreReport.h"
#include "OopDemo.h"

void showOrders() {
    if (Order::count == 0) cout << "No orders yet.\n";
    for (int i = 0; i < Order::count; i++) {
        Order& order = orders[i];
        CustomerOrder bill(customers[order.customerId - 1], order);
        bill.show();
    }
}

void salesReport() {
    long long sales = 0;
    int delivered = 0, cancelled = 0;
    for (int i = 0; i < Order::count; i++) {
        if (orders[i].status == "Delivered") {
            sales += orders[i].total;
            delivered++;
        }
        if (orders[i].status == "Cancelled") cancelled++;
    }
    cout << "Delivered: " << delivered << " | Cancelled: " << cancelled
         << " | Active: " << Order::count - delivered - cancelled
         << " | Delivered sales: Rs. " << sales << endl;
}

int adminMenu(const Admin& admin) {
    while (true) {
        admin.displayMenu();
        int choice;
        cout << "Choice: ";
        if (!readNumber(choice)) {
            if (cin.eof()) return 0;
            cout << "Enter a whole number.\n";
            continue;
        }
        if (choice == 0) return 0;
        if (choice >= 2 && choice <= 4) {
            string search;
            if (choice != 2) {
                cout << "Search: ";
                getline(cin, search);
            }
            bool found = false;
            for (int i = 0; i < Product::count; i++) {
                if (choice == 2 || (choice == 3 && products[i].getId() == search)
                    || (choice == 4 && products[i].getName().find(search) != string::npos)) {
                    products[i].show();
                    found = true;
                }
            }
            if (!found) cout << "No products found.\n";
        } else if (choice == 7) showOrders();
        else if (choice == 9) admin.displayProfile();
        else if (choice == 10) {
            for (int i = 0; i < customerCount; i++) {
                if (customers[i].name.empty()) continue;
                cout << "C-" << i + 1 << " | " << customers[i].name << " | "
                     << customers[i].contact << " | " << customers[i].phone << " | "
                     << customers[i].address << endl;
            }
        } else if (choice == 14) salesReport();
        else if (choice == 15) {
            inventoryReport();
            orderReport();
        } else if (choice == 16) oopDemo();
        else {
            string action;
            if (choice == 1) action = "addProduct";
            else if (choice == 5) action = "editProduct";
            else if (choice == 6) action = "deleteProduct";
            else if (choice == 8) action = "status";
            else if (choice == 11) action = "customer";
            else if (choice == 12) action = "editCustomer";
            else if (choice == 13) action = "deleteCustomer";
            else {
                cout << "Invalid choice.\n";
                continue;
            }
            string error = adminRequest(action, true);
            if (!error.empty()) cout << error << endl;
            else if (!saveRecords()) {
                cerr << "Not saved. Restart to reload records.\n";
                return 1;
            } else cout << "Saved successfully.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    // Backend folder se run karne par bhi project ki same data file use karo.
    if (filesystem::exists("ShoppingMenu.h")) fileName = "../customer-store.txt";
    int result = startStore(argc, argv);
    if (result != -1) return result;

    static Admin admin(1, "Syed Muhammad Salik", "salik@ecommerce.com", "Store Operations");
    while (true) {
        cout << "\n1. Admin\n2. Customer\n0. Exit\nChoice: ";
        int choice;
        if (!readNumber(choice)) {
            if (cin.eof()) break;
            cout << "Enter a whole number.\n";
            continue;
        }
        if (choice == 0) break;
        if (choice == 1) {
            if (adminMenu(admin) != 0) return 1;
        } else if (choice == 2) {
            printHeader("CUSTOMER PORTAL");
            if (shoppingMenu(true) != 0) return 1;
        } else cout << "Invalid choice.\n";
    }
    return 0;
}
