#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Product {
    string id, name, category;
    int price, stock;

public:
    Product(string id, string name, string category, int price, int stock)
        : id(id), name(name), category(category), price(price), stock(stock) {
        if (price < 1 || price > 1000000000 || stock < 0) {
            throw invalid_argument("Price must be 1 to 1000000000 and stock cannot be negative.");
        }
    }

    const string& getId() const { return id; }
    const string& getName() const { return name; }

    bool sell(int quantity) {
        if (quantity <= 0 || quantity > stock) {
            return false;
        }
        stock -= quantity;
        return true;
    }

    void show() const {
        cout << id << " | " << name << " | " << category
             << " | Rs. " << price << " | Stock: " << stock << '\n';
    }
};

int findProduct(const vector<Product>& products, const string& id) {
    for (int i = 0; i < static_cast<int>(products.size()); i++) {
        if (products[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

bool readNumber(const char* prompt, int& number) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        return false;
    }

    istringstream input(line);
    char extra;
    if (!(input >> number) || (input >> extra)) {
        cout << "Enter a whole number.\n";
        return false;
    }
    return true;
}

int main() {
    vector<Product> products = {
        Product("P-101", "Wireless Keyboard", "Electronics", 4500, 12),
        Product("P-102", "Study Desk Lamp", "Home & Study", 2800, 8)
    };

    string choice;
    while (true) {
        cout << "\n1. Show catalogue\n2. Search by ID or name\n3. Add product\n"
             << "4. Update product\n5. Delete product\n0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0") {
            break;
        }
        if (choice == "1") {
            if (products.empty()) {
                cout << "Catalogue is empty.\n";
            }
            for (const Product& product : products) {
                product.show();
            }
            continue;
        }

        if (choice == "2") {
            string query;
            cout << "Search text: ";
            if (!getline(cin, query)) {
                break;
            }
            bool found = false;
            for (const Product& product : products) {
                if (product.getId() == query || product.getName().find(query) != string::npos) {
                    product.show();
                    found = true;
                }
            }
            if (!found) {
                cout << "No matching products.\n";
            }
            continue;
        }

        if (choice != "3" && choice != "4" && choice != "5") {
            cout << "Invalid choice.\n";
            continue;
        }

        string id;
        cout << "Product ID: ";
        if (!getline(cin, id)) {
            break;
        }
        int index = findProduct(products, id);

        if (choice == "3" && index != -1) {
            cout << "This product ID already exists.\n";
            continue;
        }
        if (choice != "3" && index == -1) {
            cout << "Product not found.\n";
            continue;
        }
        if (choice == "5") {
            products.erase(products.begin() + index);
            cout << "Product deleted.\n";
            continue;
        }

        string name, category;
        int price, stock;
        cout << "Product name: ";
        if (!getline(cin, name)) {
            break;
        }
        cout << "Category: ";
        if (!getline(cin, category)) {
            break;
        }
        if (id.empty() || name.empty() || category.empty()) {
            cout << "ID, name, and category are required.\n";
            continue;
        }
        if (!readNumber("Price in rupees: ", price) || !readNumber("Stock: ", stock)) {
            continue;
        }

        try {
            Product product(id, name, category, price, stock);
            if (choice == "3") {
                products.push_back(product);
                cout << "Product added.\n";
            } else {
                products[index] = product;
                cout << "Product updated.\n";
            }
        } catch (const invalid_argument& error) {
            cout << error.what() << '\n';
        }
    }
}