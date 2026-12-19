#ifndef PRODUCT_CONTROLLER_H
#define PRODUCT_CONTROLLER_H

#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include "../Models/Product.h"

class ProductController {
private:
    // STL map: Product ID key hai aur Product object value hai
    std::map<int, Product> products;
    std::string dataFile;

public:
    // Constructor: file ka path set karta hai aur start par data load karta hai
    ProductController(const std::string& filePath = "Backend/Data/products.txt")
        : dataFile(filePath) {
        loadFromFile();
    }

    // --- 1. File se data load karna (ifstream) ---
    void loadFromFile() {
        products.clear();
        std::ifstream file(dataFile);
        if (!file.is_open()) {
            return; // Pehli baar file nahi hogi to program crash nahi karega
        }

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                try {
                    Product p = Product::fromFileString(line);
                    products[p.getId()] = p;
                } catch (...) {
                    // Kharab line skip kar dega
                }
            }
        }
        file.close();
    }

    // --- 2. File mein data save karna (ofstream) ---
    void saveToFile() const {
        std::ofstream file(dataFile);
        if (!file.is_open()) {
            throw std::runtime_error("File open nahi ho saki: " + dataFile);
        }

        for (const auto& pair : products) {
            file << pair.second.toFileString() << "\n";
        }
        file.close();
    }

    // --- 3. ADD Product (Create) ---
    void addProduct(const Product& p) {
        if (products.find(p.getId()) != products.end()) {
            throw std::invalid_argument("Yeh Product ID pehle se maujood hai.");
        }
        products[p.getId()] = p;
        saveToFile();
    }

    // --- 4. VIEW All Products (Read) ---
    std::vector<Product> getAllProducts() const {
        std::vector<Product> list;
        for (const auto& pair : products) {
            list.push_back(pair.second);
        }
        return list;
    }

    // --- 5. SEARCH by ID ---
    Product* searchById(int id) {
        auto it = products.find(id);
        if (it != products.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    // --- 6. SEARCH by Name (STL find_if) ---
    Product* searchByName(const std::string& name) {
        auto it = std::find_if(products.begin(), products.end(),
            [&name](const auto& pair) {
                return pair.second.getName() == name;
            });

        if (it != products.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    // --- 7. SORT by Price (STL sort) ---
    std::vector<Product> getProductsSortedByPrice() const {
        std::vector<Product> list = getAllProducts();
        std::sort(list.begin(), list.end(),
            [](const Product& a, const Product& b) {
                return a.getPrice() < b.getPrice();
            });
        return list;
    }

    // --- 8. SORT by Name (STL sort) ---
    std::vector<Product> getProductsSortedByName() const {
        std::vector<Product> list = getAllProducts();
        std::sort(list.begin(), list.end(),
            [](const Product& a, const Product& b) {
                return a.getName() < b.getName();
            });
        return list;
    }

    // --- 9. UPDATE Product ---
    void updateProduct(int id, const std::string& name, const std::string& category, double price, int stock) {
        Product* p = searchById(id);
        if (p == nullptr) {
            throw std::runtime_error("Product nahi mila.");
        }
        p->setName(name);
        p->setCategory(category);
        p->setPrice(price);
        p->setStockQuantity(stock);
        saveToFile();
    }

    // --- 10. DELETE Product ---
    void deleteProduct(int id) {
        auto it = products.find(id);
        if (it == products.end()) {
            throw std::runtime_error("Product nahi mila.");
        }
        products.erase(it);
        saveToFile();
    }
};

#endif