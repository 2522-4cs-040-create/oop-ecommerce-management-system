#ifndef PRODUCT_VIEW_H
#define PRODUCT_VIEW_H

#include <iostream>
#include <vector>
#include <string>
#include "../Models/Product.h"

class ProductView {
public:
    // --- Generic Template Function (document requirement) ---
    // Kisi bhi type ki vector list ko screen par print karne ke liye
    template <typename T>
    void displayList(const std::vector<T>& items, const std::string& title = "List") const {
        std::cout << "\n========== " << title << " ==========\n";
        if (items.empty()) {
            std::cout << "Koi record maujood nahi hai.\n";
            return;
        }
        for (const auto& item : items) {
            std::cout << item << "\n";
        }
        std::cout << "==================================\n";
    }

    // --- Admin Menu Display ---
    void showAdminMenu() const {
        std::cout << "\n===== ADMIN PRODUCT MANAGEMENT =====\n";
        std::cout << "1. Add Product\n";
        std::cout << "2. View All Products\n";
        std::cout << "3. Search Product by ID\n";
        std::cout << "4. Search Product by Name\n";
        std::cout << "5. Update Product\n";
        std::cout << "6. Delete Product\n";
        std::cout << "7. Sort Products by Price\n";
        std::cout << "8. Sort Products by Name\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
    }

    // --- Single Product Display ---
    void showProduct(const Product* p) const {
        if (p == nullptr) {
            std::cout << "Product nahi mila.\n";
            return;
        }
        std::cout << "\n--- Product Details ---\n";
        std::cout << *p << "\n";
        std::cout << "Status: " << (p->isAvailable() ? "Available" : "Out of Stock") << "\n";
        if (p->isLowStock()) {
            std::cout << "[Alert] Low Stock!\n";
        }
    }

    // --- Messages ---
    void showMessage(const std::string& msg) const {
        std::cout << "[INFO] " << msg << "\n";
    }

    void showError(const std::string& err) const {
        std::cerr << "[ERROR] " << err << "\n";
    }
};

#endif