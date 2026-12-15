#include <iostream>
#include <stdexcept>
#include <string>

using std::string;
using Money = long long;

class Product {
    string id, name, category;
    Money price;
    int stock;

public:
    Product(string id, string name, string category, Money price, int stock)
        : id(id), name(name), category(category), price(price), stock(stock) {
        if (price <= 0 || price > 1000000000 || stock < 0) {
            throw std::invalid_argument("Invalid product price or stock.");
        }
    }

    const string& getId() const { return id; }
    const string& getName() const { return name; }
    const string& getCategory() const { return category; }
    Money getPrice() const { return price; }
    int getStock() const { return stock; }

    void sell(int quantity) {
        if (quantity <= 0 || quantity > stock) {
            throw std::invalid_argument("Insufficient stock for " + id + ".");
        }
        stock -= quantity;
    }
};

int main() {
    Product keyboard("P-101", "Keyboard", "Electronics", 4500, 5);
    std::cout << keyboard.getName() << " stock: " << keyboard.getStock() << '\n';

    keyboard.sell(2);
    std::cout << "Stock after selling 2: " << keyboard.getStock() << '\n';

    try {
        keyboard.sell(4);
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }

    try {
        Product invalid("P-102", "Mouse", "Electronics", 1200, -1);
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }

    return 0;
}
