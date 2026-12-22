#include <iostream>
#include <string>
using namespace std;

class Product {
private:
    string id, name, category;
    int price = 0;
    int stock = 0;

public:
    Product() {
    }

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

bool readNumber(int& number) {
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

int main() {
    const int MAX_PRODUCTS = 100;
    Product products[MAX_PRODUCTS];
    int count = 2;

    products[0] = Product("P-101", "Wireless Keyboard", "Electronics", 4500, 12);
    products[1] = Product("P-102", "Study Desk Lamp", "Home & Study", 2800, 8);

    while (true) {
        cout << "\n1. Show products\n2. Search product\n3. Add product\n"
             << "4. Update product\n5. Delete product\n0. Exit\nChoice: ";

        int choice;
        if (!readNumber(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Enter a whole number.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            for (int i = 0; i < count; i++) {
                products[i].show();
            }
            if (count == 0) {
                cout << "Catalogue is empty.\n";
            }
        } else if (choice == 2) {
            string search;
            bool found = false;
            cout << "Enter product ID or name: ";
            getline(cin, search);

            for (int i = 0; i < count; i++) {
                if (products[i].getId() == search ||
                    products[i].getName().find(search) != string::npos) {
                    products[i].show();
                    found = true;
                }
            }

            if (!found) {
                cout << "No matching products.\n";
            }
        } else if (choice >= 3 && choice <= 5) {
            string id;
            cout << "Enter product ID: ";
            getline(cin, id);

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (products[i].getId() == id) {
                    index = i;
                    break;
                }
            }

            if (choice == 3 && index != -1) {
                cout << "Product ID already exists.\n";
            } else if (choice != 3 && index == -1) {
                cout << "Product not found.\n";
            } else if (choice == 5) {
                for (int i = index; i < count - 1; i++) {
                    products[i] = products[i + 1];
                }
                count--;
                cout << "Product deleted.\n";
            } else if (choice == 3 && count == MAX_PRODUCTS) {
                cout << "Catalogue is full.\n";
            } else {
                string name, category;
                int price, stock;

                cout << "Enter name: ";
                getline(cin, name);
                cout << "Enter category: ";
                getline(cin, category);

                cout << "Enter price: ";
                if (!readNumber(price)) {
                    cout << "Enter a whole number.\n";
                    continue;
                }

                cout << "Enter stock: ";
                if (!readNumber(stock)) {
                    cout << "Enter a whole number.\n";
                    continue;
                }

                if (id.empty() || name.empty() || category.empty()) {
                    cout << "ID, name and category are required.\n";
                } else if (price < 1 || price > 1000000000 || stock < 0) {
                    cout << "Invalid price or stock.\n";
                } else if (choice == 3) {
                    products[count].setProduct(id, name, category, price, stock);
                    count++;
                    cout << "Product added.\n";
                } else {
                    products[index].setProduct(id, name, category, price, stock);
                    cout << "Product updated.\n";
                }
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
