#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <sstream>
#include <iostream>
#include <stdexcept>

class Order {
private:
    int orderId;
    int customerId;
    int productId;
    int quantity;
    double totalAmount;
    std::string status; // Pending, Shipped, Delivered, Cancelled

public:
    Order() : orderId(0), customerId(0), productId(0), quantity(0), totalAmount(0.0), status("Pending") {}

    Order(int oId, int cId, int pId, int qty, double total, const std::string& st = "Pending")
        : orderId(oId), customerId(cId), productId(pId), quantity(qty), totalAmount(total), status(st) {
        if (qty <= 0) throw std::invalid_argument("Order quantity must be greater than 0.");
        if (total < 0) throw std::invalid_argument("Order total cannot be negative.");
    }

    int getOrderId() const { return orderId; }
    int getCustomerId() const { return customerId; }
    int getProductId() const { return productId; }
    int getQuantity() const { return quantity; }
    double getTotalAmount() const { return totalAmount; }
    std::string getStatus() const { return status; }

    void setStatus(const std::string& newStatus) {
        if (newStatus != "Pending" && newStatus != "Shipped" &&
            newStatus != "Delivered" && newStatus != "Cancelled") {
            throw std::invalid_argument("Invalid status! Use: Pending, Shipped, Delivered, or Cancelled.");
        }
        status = newStatus;
    }

    // File saving format: orderId|customerId|productId|quantity|totalAmount|status
    std::string toFileString() const {
        std::ostringstream oss;
        oss << orderId << "|" << customerId << "|" << productId << "|"
            << quantity << "|" << totalAmount << "|" << status;
        return oss.str();
    }

    // File loading format
    static Order fromFileString(const std::string& line) {
        std::stringstream ss(line);
        std::string token;
        int oId, cId, pId, qty;
        double total;
        std::string st;

        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted order line.");
        oId = std::stoi(token);
        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted order line.");
        cId = std::stoi(token);
        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted order line.");
        pId = std::stoi(token);
        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted order line.");
        qty = std::stoi(token);
        if (!std::getline(ss, token, '|')) throw std::runtime_error("Corrupted order line.");
        total = std::stod(token);
        if (!std::getline(ss, st, '|')) throw std::runtime_error("Corrupted order line.");

        return Order(oId, cId, pId, qty, total, st);
    }

    friend std::ostream& operator<<(std::ostream& os, const Order& o) {
        os << "Order ID: " << o.orderId
           << " | Customer ID: " << o.customerId
           << " | Product ID: " << o.productId
           << " | Qty: " << o.quantity
           << " | Total: " << o.totalAmount
           << " | Status: " << o.status;
        return os;
    }
};

#endif