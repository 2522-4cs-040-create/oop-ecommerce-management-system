#include <iostream>
#include <string>
#include <limits>
#include "Models/Product.h"
#include "Controllers/ProductController.h"
#include "Views/ProductView.h"

// Galat input (jaise number ki jagah text) saaf karne ke liye helper
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    ProductController controller;
    ProductView view;
    int choice = -1;

    while (choice != 0) {
        view.showAdminMenu();

        if (!(std::cin >> choice)) {
            clearInput();
            view.showError("Sirf valid number enter karo.");
            continue;
        }
        clearInput(); // Enter key buffer se hatane ke liye

        try {
            if (choice == 1) {
                // --- ADD PRODUCT ---
                int id, stock;
                double price;
                std::string name, category;

                std::cout << "Enter Product ID: ";
                if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                clearInput();

                std::cout << "Enter Product Name: ";
                std::getline(std::cin, name);

                std::cout << "Enter Category: ";
                std::getline(std::cin, category);

                std::cout << "Enter Price: ";
                if (!(std::cin >> price)) { clearInput(); throw std::invalid_argument("Invalid Price."); }

                std::cout << "Enter Stock Quantity: ";
                if (!(std::cin >> stock)) { clearInput(); throw std::invalid_argument("Invalid Stock."); }
                clearInput();

                Product p(id, name, category, price, stock);
                controller.addProduct(p);
                view.showMessage("Product successfully add aur save ho gaya!");
            }
            else if (choice == 2) {
                // --- VIEW ALL ---
                view.displayList(controller.getAllProducts(), "All Products");
            }
            else if (choice == 3) {
                // --- SEARCH BY ID ---
                int id;
                std::cout << "Enter Product ID to search: ";
                if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                clearInput();

                view.showProduct(controller.searchById(id));
            }
            else if (choice == 4) {
                // --- SEARCH BY NAME ---
                std::string name;
                std::cout << "Enter exact Product Name to search: ";
                std::getline(std::cin, name);

                view.showProduct(controller.searchByName(name));
            }
            else if (choice == 5) {
                // --- UPDATE PRODUCT ---
                int id, stock;
                double price;
                std::string name, category;

                std::cout << "Enter Product ID to update: ";
                if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                clearInput();

                if (controller.searchById(id) == nullptr) {
                    throw std::runtime_error("Product nahi mila.");
                }

                std::cout << "Enter New Name: ";
                std::getline(std::cin, name);

                std::cout << "Enter New Category: ";
                std::getline(std::cin, category);

                std::cout << "Enter New Price: ";
                if (!(std::cin >> price)) { clearInput(); throw std::invalid_argument("Invalid Price."); }

                std::cout << "Enter New Stock Quantity: ";
                if (!(std::cin >> stock)) { clearInput(); throw std::invalid_argument("Invalid Stock."); }
                clearInput();

                controller.updateProduct(id, name, category, price, stock);
                view.showMessage("Product successfully update ho gaya!");
            }
            else if (choice == 6) {
                // --- DELETE PRODUCT ---
                int id;
                std::cout << "Enter Product ID to delete: ";
                if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                clearInput();

                controller.deleteProduct(id);
                view.showMessage("Product successfully delete ho gaya!");
            }
            else if (choice == 7) {
                // --- SORT BY PRICE ---
                view.displayList(controller.getProductsSortedByPrice(), "Products Sorted by Price");
            }
            else if (choice == 8) {
                // --- SORT BY NAME ---
                view.displayList(controller.getProductsSortedByName(), "Products Sorted by Name");
            }
            else if (choice == 0) {
                view.showMessage("Program band ho raha hai. Data save hai!");
            }
            else {
                view.showError("Galat choice! 0 se 8 ke darmiyan number daalo.");
            }
        }
        catch (const std::exception& e) {
            view.showError(e.what());
        }
    }

    return 0;
}