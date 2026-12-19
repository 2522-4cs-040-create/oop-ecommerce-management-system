#include <iostream>
#include <string>
#include <limits>
#include "Models/User.h"
#include "Models/Admin.h"
#include "Models/Product.h"
#include "Models/Order.h"
#include "Controllers/ProductController.h"
#include "Controllers/OrderController.h"
#include "Views/ProductView.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    // Polymorphism: Base class pointer -> Derived class object
    Admin adminObj(1, "Syed Muhammad Salik", "salik@ecommerce.com", "Administrator");
    User* currentUser = &adminObj;

    ProductController productController;
    OrderController orderController;
    ProductView view;

    int mainChoice = -1;

    while (mainChoice != 0) {
        std::cout << "\n========= ADMIN PORTAL =========\n";
        std::cout << "1. Product Management\n";
        std::cout << "2. Order Management\n";
        std::cout << "3. View Admin Profile\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> mainChoice)) {
            clearInput();
            view.showError("Sirf valid number enter karo.");
            continue;
        }
        clearInput();

        try {
            if (mainChoice == 1) {
                int choice = -1;
                while (choice != 0) {
                    view.showAdminMenu();
                    if (!(std::cin >> choice)) {
                        clearInput();
                        view.showError("Sirf valid number enter karo.");
                        continue;
                    }
                    clearInput();

                    try {
                        if (choice == 1) {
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
                            productController.addProduct(p);
                            view.showMessage("Product successfully add aur save ho gaya!");
                        }
                        else if (choice == 2) {
                            view.displayList(productController.getAllProducts(), "All Products");
                        }
                        else if (choice == 3) {
                            int id;
                            std::cout << "Enter Product ID to search: ";
                            if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                            clearInput();
                            view.showProduct(productController.searchById(id));
                        }
                        else if (choice == 4) {
                            std::string name;
                            std::cout << "Enter exact Product Name to search: ";
                            std::getline(std::cin, name);
                            view.showProduct(productController.searchByName(name));
                        }
                        else if (choice == 5) {
                            int id, stock;
                            double price;
                            std::string name, category;

                            std::cout << "Enter Product ID to update: ";
                            if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                            clearInput();

                            if (productController.searchById(id) == nullptr) {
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

                            productController.updateProduct(id, name, category, price, stock);
                            view.showMessage("Product successfully update ho gaya!");
                        }
                        else if (choice == 6) {
                            int id;
                            std::cout << "Enter Product ID to delete: ";
                            if (!(std::cin >> id)) { clearInput(); throw std::invalid_argument("Invalid ID."); }
                            clearInput();

                            // FR-04 Delete Check: Active order mein product delete nahi hoga
                            if (orderController.isProductInActiveOrder(id)) {
                                throw std::runtime_error("Ye product active order (Pending/Shipped) mein hai, delete nahi ho sakta!");
                            }

                            productController.deleteProduct(id);
                            view.showMessage("Product successfully delete ho gaya!");
                        }
                        else if (choice == 7) {
                            view.displayList(productController.getProductsSortedByPrice(), "Products Sorted by Price");
                        }
                        else if (choice == 8) {
                            view.displayList(productController.getProductsSortedByName(), "Products Sorted by Name");
                        }
                        else if (choice != 0) {
                            view.showError("Galat choice! 0 se 8 ke darmiyan number daalo.");
                        }
                    } catch (const std::exception& e) {
                        view.showError(e.what());
                    }
                }
            }
            else if (mainChoice == 2) {
                int oChoice = -1;
                while (oChoice != 0) {
                    std::cout << "\n===== ADMIN ORDER MANAGEMENT =====\n";
                    std::cout << "1. View All Orders\n";
                    std::cout << "2. Update Order Status\n";
                    std::cout << "0. Back to Admin Portal\n";
                    std::cout << "Enter choice: ";

                    if (!(std::cin >> oChoice)) {
                        clearInput();
                        view.showError("Sirf valid number enter karo.");
                        continue;
                    }
                    clearInput();

                    try {
                        if (oChoice == 1) {
                            // Wahi generic template function Order ke liye reuse ho raha hai!
                            view.displayList(orderController.getAllOrders(), "Customer Orders");
                        }
                        else if (oChoice == 2) {
                            int oId;
                            std::string newStatus;
                            std::cout << "Enter Order ID: ";
                            if (!(std::cin >> oId)) { clearInput(); throw std::invalid_argument("Invalid Order ID."); }
                            clearInput();

                            std::cout << "Enter New Status (Pending / Shipped / Delivered / Cancelled): ";
                            std::getline(std::cin, newStatus);

                            orderController.updateOrderStatus(oId, newStatus);
                            view.showMessage("Order status successfully update ho gaya!");
                        }
                        else if (oChoice != 0) {
                            view.showError("Galat choice!");
                        }
                    } catch (const std::exception& e) {
                        view.showError(e.what());
                    }
                }
            }
            else if (mainChoice == 3) {
                currentUser->displayRoleInfo(); // Polymorphic call
            }
            else if (mainChoice == 0) {
                view.showMessage("Admin Portal band ho raha hai. Data save hai!");
            }
            else {
                view.showError("Galat choice! 0 se 3 ke darmiyan number daalo.");
            }
        } catch (const std::exception& e) {
            view.showError(e.what());
        }
    }

    return 0;
}