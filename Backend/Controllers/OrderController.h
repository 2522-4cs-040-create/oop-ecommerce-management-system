#ifndef ORDER_CONTROLLER_H
#define ORDER_CONTROLLER_H

#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>
#include "../Models/Order.h"

class OrderController {
private:
    std::vector<Order> orders;
    std::string dataFile;

public:
    OrderController(const std::string& filePath = "Backend/Data/orders.txt")
        : dataFile(filePath) {
        loadFromFile();
    }

    void loadFromFile() {
        orders.clear();
        std::ifstream file(dataFile);
        if (!file.is_open()) return;

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                try {
                    orders.push_back(Order::fromFileString(line));
                } catch (...) {
                    // Corrupted line skip karega
                }
            }
        }
        file.close();
    }

    void saveToFile() const {
        std::ofstream file(dataFile);
        if (!file.is_open()) {
            throw std::runtime_error("Order file open nahi ho saki: " + dataFile);
        }
        for (const auto& o : orders) {
            file << o.toFileString() << "\n";
        }
        file.close();
    }

    const std::vector<Order>& getAllOrders() const {
        return orders;
    }

    Order* searchById(int orderId) {
        for (auto& o : orders) {
            if (o.getOrderId() == orderId) {
                return &o;
            }
        }
        return nullptr;
    }

    void updateOrderStatus(int orderId, const std::string& newStatus) {
        Order* o = searchById(orderId);
        if (o == nullptr) {
            throw std::runtime_error("Order nahi mila.");
        }
        o->setStatus(newStatus);
        saveToFile();
    }

    // Active Order Check (FR-04): product delete karne se pehle check karega
    bool isProductInActiveOrder(int productId) const {
        for (const auto& o : orders) {
            if (o.getProductId() == productId &&
                (o.getStatus() == "Pending" || o.getStatus() == "Shipped")) {
                return true;
            }
        }
        return false;
    }
};

#endif