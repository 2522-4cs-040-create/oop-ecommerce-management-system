#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>

class Product {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int stockQuantity;

    // Total products count karne ke liye static variable
    static int productCount;

public:
    // 1. Default Constructor
    Product() : id(0), name("Unknown"), category("General"), price(0.0), stockQuantity(0) {
        productCount++;
    }

    // 2. Parameterized Constructor
    Product(int id, const std::string& name, const std::string& category, double price, int stockQuantity) {
        setId(id);
        setName(name);
        setCategory(category);
        setPrice(price);
        setStockQuantity(stockQuantity);
        productCount++;
    }

    // 3. Copy Constructor
    Product(const Product& other)
        : id(other.id), name(other.name), category(other.category),
          price(other.price), stockQuantity(other.stockQuantity) {
        productCount++;
    }

    // 4. Destructor
    ~Product() {
        productCount--;
    }

    // --- Getters (values read karne ke liye) ---
    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getCategory() const { return category; }
    double getPrice() const { return price; }
    int getStockQuantity() const { return stockQuantity; }
    static int getProductCount() { return productCount; }

    // --- Setters (validation ke saath values set karne ke liye) ---
    void setId(int id) {
        if (id <= 0) {
            throw std::invalid_argument("Product ID must be greater than 0.");
        }
        this->id = id;
    }

    void setName(const std::string& name) {
        if (name.empty()) {
            throw std::invalid_argument("Product name cannot be empty.");
        }
        this->name = name;
    }

    void setCategory(const std::string& category) {
        if (category.empty()) {
            throw std::invalid_argument("Category cannot be empty.");
        }
        this->category = category;
    }

    void setPrice(double price) {
        if (price <= 0) {
            throw std::invalid_argument("Product price must be greater than 0.");
        }
        this->price = price;
    }

    void setStockQuantity(int stockQuantity) {
        if (stockQuantity < 0) {
            throw std::invalid_argument("Stock quantity cannot be negative.");
        }
        this->stockQuantity = stockQuantity;
    }

    // --- Helper functions ---
    bool isAvailable() const { return stockQuantity > 0; }
    bool isLowStock(int threshold = 5) const { return stockQuantity > 0 && stockQuantity <= threshold; }

    // --- File handling ke liye text format mein convert karna ---
    std::string toFileString() const {
        std::ostringstream oss;
        oss << id << "|" << name << "|" << category << "|" << price << "|" << stockQuantity;
        return oss.str();
    }

    static Product fromFileString(const std::string& line) {
        std::stringstream ss(line);
        std::string token;
        int id, stock;
        double price;
        std::string name, category;

        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted product record (ID).");
        id = std::stoi(token);

        if (!std::getline(ss, name, '|')) throw std::runtime_error("Corrupted product record (Name).");
        if (!std::getline(ss, category, '|')) throw std::runtime_error("Corrupted product record (Category).");

        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted product record (Price).");
        price = std::stod(token);

        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted product record (Stock).");
        stock = std::stoi(token);

        return Product(id, name, category, price, stock);
    }

    // Friend function: cout << p se directly print karne ke liye
    friend std::ostream& operator<<(std::ostream& os, const Product& p) {
        os << "ID: " << p.id
           << " | Name: " << p.name
           << " | Category: " << p.category
           << " | Price: " << p.price
           << " | Stock: " << p.stockQuantity;
        return os;
    }
};

// Static member initialization
inline int Product::productCount = 0;

#endif