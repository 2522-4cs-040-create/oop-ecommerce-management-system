#pragma once
#include <iostream>
#include <string>
#include <climits>
using namespace std;

class Product {
private:
    string id, name, category;
    int price = 0;
    int stock = 0;

public:
    Product() {
    }

    //parameterized constructor

    Product(string id, string name, string category, int price, int stock) {
        setProduct(id, name, category, price, stock);
    }

    void setProduct(string newId, string newName, string newCategory,
                    int newPrice, int newStock) {
        id = newId;
        name = newName;
        category = newCategory;
        price = newPrice;
        stock = newStock;
    }

    string getId() {
        return id;
    }

    string getName() {
        return name;
    }

    string getCategory() {
        return category;
    }

    int getPrice() {
        return price;
    }

    int getStock() {
        return stock;
    }

    void addStock(int quantity) {
        stock += quantity;
    }

    bool sell(int quantity) {
        if (quantity < 1 || quantity > stock) {
            return false;
        }

        stock = stock - quantity;
        return true;
    }

    void show() {
        cout << id << " | " << name << " | " << category
             << " | Rs. " << price << " | Stock: " << stock << endl;
    }
};

bool readNumber(int& number) {     //& for reference to modify the original variable
    string restOfLine;

    if (!(cin >> number)) {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, restOfLine);
        }
        return false;
    }

    getline(cin, restOfLine);
    return restOfLine.find_first_not_of(" \t\r") == string::npos;
}

long long showCart(Product products[], int cart[], int count) {
    long long total = 0;
    for (int i = 0; i < count; i++) {
        if (cart[i] > 0) {
            long long price = products[i].getPrice();
            long long subtotal = price * cart[i];
            cout << products[i].getId() << " | " << products[i].getName()
                 << " | Rs. " << price << " x " << cart[i] << " = Rs. " << subtotal << endl;
            if (subtotal > LLONG_MAX - total) {
                cout << "Cart total is too large. Reduce the quantity.\n";
                return -1;
            }
            total += subtotal;
        }
    }
    if (total == 0) {
        cout << "Cart is empty.\n";
    }
    cout << "Total: Rs. " << total << endl;
    return total;
}

struct OrderItem {
    string productId, name;
    int quantity, price;
};

class Order {
public:
    int id;
    int customerId;
    OrderItem items[100];
    int itemCount = 0;
    string status = "Pending";
    long long total;
    int method;
    long long date;
};

#include "CustomerStore.h"

int startStore(int argc, char* argv[]) {
    // React ke liye Vite --api ke saath isi program ko chalata hai.
    if (argc == 3) fileName = argv[2];
    if (!loadRecords()) {
        cerr << "Cannot read customer-store.txt. Check the file before retrying.\n";
        return 1;
    }
    if (revision == 0 && !saveRecords()) {
        cerr << "Could not create the records file. Check permissions and retry.\n";
        return 1;
    }
    if (argc == 3 && string(argv[1]) == "--api") {
        string action;
        getline(cin, action);
        string error = apiRequest(action);
        if (!error.empty()) {
            cerr << error;
            return 2;
        }
        if (action != "load" && !saveRecords()) {
            cerr << "Save failed. Check file permissions or refresh records.";
            return 1;
        }
        writeRecords(cout);
        return 0;
    }

    return -1;
}
