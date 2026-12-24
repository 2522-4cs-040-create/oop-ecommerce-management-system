#pragma once
#include "PortalUsers.h"

int shoppingMenu(bool customerOnly) {
    // cart[i] mein products[i] ki quantity hai. Zero ka matlab cart mein nahi hai.
    int cart[MAX_PRODUCTS] = {};
    int customerId = 0;

    while (true) {
        if (customerOnly) {
            cout << "\n1. Show products\n2. Search product\n";
        } else {
            cout << "\n1. Show products\n2. Search product\n3. Add product\n"
                 << "4. Update product\n5. Delete product\n";
        }
        cout << "6. Add to cart\n7. Update cart quantity\n8. Remove from cart\n"
             << "9. View cart and total\n10. Select customer\n11. Place order\n"
             << "12. Order history\n13. Payment records\n0. Back\nChoice: ";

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

        if (customerOnly && choice >= 3 && choice <= 5) {
            cout << "Admin access required.\n";
            continue;
        }
        if (choice == 1) {
            for (int i = 0; i < countProducts; i++) {
                products[i].show();
            }
            if (countProducts == 0) {
                cout << "Catalogue is empty.\n";
            }
        } else if (choice == 2) {
            string search;
            bool found = false;
            cout << "Enter product ID or name: ";
            getline(cin, search);

            for (int i = 0; i < countProducts; i++) {
                if (products[i].getId() == search ||
                    products[i].getName().find(search) != string::npos) {
                    products[i].show();
                    found = true;
                }
            }

            if (!found) {
                cout << "No matching products.\n";
            }
        } else if (choice == 10) {
            for (int i = 0; i < customerCount; i++) {
                if (customers[i].name.empty()) continue;
                cout << i + 1 << ". " << customers[i].name << endl;
            }
            cout << "Select customer: ";
            int selected;
            if (readNumber(selected) && selected >= 1 && selected <= customerCount && !customers[selected - 1].name.empty()) {
                customerId = selected;
                CustomerRecord& record = customers[customerId - 1];
                Customer selectedCustomer(customerId, record.name, record.contact, record.address);
                selectedCustomer.displayProfile();
            } else {
                customerId = 0;
                cout << "Invalid customer.\n";
            }
        } else if (choice >= 11 && choice <= 13 && customerId == 0) {
            cout << "Select a customer first (option 10).\n";
        } else if (choice == 11) {
            if (showCart(products, cart, countProducts) <= 0) continue;
            cout << "1. Cash on Delivery\n2. Card (demo)\n3. Bank Transfer (demo)\n"
                 << "Choose payment to confirm order (0 to cancel): ";
            int method;
            if (!readNumber(method) || method == 0) {
                cout << "Order cancelled.\n";
                continue;
            }
            string error = checkout(cart, customerId, method);
            if (!error.empty()) {
                cout << error << endl;
                continue;
            }
            if (!saveRecords()) {
                cerr << "Order not saved. Restart to reload records.\n";
                return 1;
            }
            cout << "Order #" << orders[orderCount - 1].id << " placed successfully.\n";
        } else if (choice == 12 || choice == 13) {
            bool found = false;
            for (int i = orderCount - 1; i >= 0; i--) {
                if (orders[i].customerId == customerId) {
                    found = true;
                    cout << "Order #" << orders[i].id << " | Rs. " << orders[i].total << endl;
                    if (choice == 12) {
                        displayItems(orders[i]);
                    } else {
                        cout << methods[orders[i].method] << " | " << paymentStatus(orders[i]) << endl;
                    }
                }
            }
            if (!found) {
                cout << "No records for this customer.\n";
            }
        } else if (choice == 9) {
            showCart(products, cart, countProducts);
        } else if (choice >= 3 && choice <= 8) {
            string id;
            cout << "Enter product ID: ";
            getline(cin, id);

            int index = findProduct(id);

            if (choice == 3 && index != -1) {
                cout << "Product ID already exists.\n";
            } else if (choice != 3 && index == -1) {
                cout << "Product not found.\n";
            } else if (choice >= 6) {
                if (choice != 6 && cart[index] == 0) {
                    cout << "Product is not in the cart.\n";
                    continue;
                }
                if (choice == 8) {
                    cart[index] = 0;
                    cout << "Removed from cart.\n";
                } else {
                    int quantity;
                    if (choice == 6) {
                        cout << "Quantity to add: ";
                    } else {
                        cout << "New quantity: ";
                    }
                    if (!readNumber(quantity) || quantity < 1) {
                        cout << "Enter a positive whole number.\n";
                        continue;
                    }
                    int limit = products[index].getStock();
                    if (choice == 6) {
                        limit -= cart[index];
                    }
                    if (quantity > limit) {
                        cout << "Not enough stock. Maximum quantity: " << limit << endl;
                        continue;
                    }
                    if (choice == 6) {
                        cart[index] += quantity;
                    } else {
                        cart[index] = quantity;
                    }
                }
                showCart(products, cart, countProducts);
            } else if (choice == 5) {
                if (activeProduct(id)) {
                    cout << "Product has an active order.\n";
                    continue;
                }
                for (int i = index; i < countProducts - 1; i++) {
                    products[i] = products[i + 1];
                    cart[i] = cart[i + 1];
                }
                countProducts--;
                cart[countProducts] = 0;
                if (!saveRecords()) {
                    cerr << "Product change not saved. Restart to reload records.\n";
                    return 1;
                }
                cout << "Product deleted.\n";
            } else if (choice == 3 && countProducts == MAX_PRODUCTS) {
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

                if (!validText(id, 40) || !validText(name, 80) || !validText(category, 80)) {
                    cout << "Invalid ID, name or category.\n";
                } else if (price < 1 || price > 1000000000 || stock < 0) {
                    cout << "Invalid price or stock.\n";
                } else if (choice == 3) {
                    products[countProducts].setProduct(id, name, category, price, stock);
                    countProducts++;
                    if (!saveRecords()) {
                        cerr << "Product change not saved. Restart to reload records.\n";
                        return 1;
                    }
                    cout << "Product added.\n";
                } else {
                    if (stock < cart[index]) {
                        cout << "Reduce cart quantity before lowering stock.\n";
                        continue;
                    }
                    products[index].setProduct(id, name, category, price, stock);
                    if (!saveRecords()) {
                        cerr << "Product change not saved. Restart to reload records.\n";
                        return 1;
                    }
                    cout << "Product updated.\n";
                }
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
