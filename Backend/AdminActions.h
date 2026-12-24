#pragma once

// Admin aur Customer ke liye bill ka status ek hi jagah decide hota hai.
class Payment {
    const Order& order;
public:
    explicit Payment(const Order& order) : order(order) {}

    string status() const {
        if (order.status == "Cancelled") {
            if (order.method == 1) return "Cancelled";
            return "Refunded (demo)";
        }
        if (order.method != 1) return "Paid (demo)";
        if (order.status == "Delivered") return "Paid";
        return "Pending";
    }
};

string paymentStatus(const Order& order) {
    Payment payment(order);
    return payment.status();
}

void displayItems(const Order& order) {
    cout << "Status: " << order.status << " | " << paymentStatus(order) << endl;
    for (int i = 0; i < order.itemCount; i++) {
        const Order::Item& item = order.items[i];
        cout << item.productId << " | " << item.name << " x " << item.quantity
             << " @ Rs. " << item.price << endl;
    }
}

bool activeProduct(string id) {
    for (int i = 0; i < Order::count; i++) {
        if (orders[i].status == "Pending" || orders[i].status == "Shipped") {
            for (int j = 0; j < orders[i].itemCount; j++) {
                if (orders[i].items[j].productId == id) return true;
            }
        }
    }
    return false;
}

string updateStatus(int id, string status) {
    if (id < 501 || id >= 501 + Order::count) return "Order not found.";
    Order& order = orders[id - 501];
    if (order.status == "Delivered" || order.status == "Cancelled") return "Order already closed.";
    if (status != "Shipped" && status != "Delivered" && status != "Cancelled")
        return "Invalid status.";
    if (order.status == status) return "Status already set.";

    // Cancel karne par har product ka stock sirf ek baar wapas aata hai.
    if (status == "Cancelled") {
        for (int i = 0; i < order.itemCount; i++) {
            Order::Item& item = order.items[i];
            int index = findProduct(item.productId);
            if (index == -1 || products[index].getStock() > INT_MAX - item.quantity)
                return "Cannot restore stock. Check product details.";
        }
        for (int i = 0; i < order.itemCount; i++) {
            Order::Item& item = order.items[i];
            int index = findProduct(item.productId);
            products[index].addStock(item.quantity);
        }
    }
    order.status = status;
    return "";
}

string changeProduct(string action, bool console) {
    string id, name, category;
    int price, stock;
    if (console) cout << "Product ID (example P-101): ";
    getline(cin, id);
    if (!validText(id, 40)) return "Invalid product ID.";
    int index = findProduct(id);
    if (action == "addProduct") {
        if (index != -1) return "Product ID already exists.";
        if (Product::count == MAX_PRODUCTS) return "Catalogue is full.";
        index = Product::count;
    } else if (index == -1) return "Product not found.";

    if (action == "deleteProduct") {
        if (activeProduct(id)) return "Product has an active order.";
        for (int i = index; i < Product::count - 1; i++) products[i] = products[i + 1];
        Product::count--;
        return "";
    }
    if (console) cout << "Name: ";
    getline(cin, name);
    if (console) cout << "Category: ";
    getline(cin, category);
    if (!validText(name, 80) || !validText(category, 80)) return "Enter name and category.";
    if (console) cout << "Price in rupees: ";
    if (!readNumber(price) || price < 1 || price > 1000000000) return "Invalid price.";
    if (console) cout << "Stock: ";
    if (!readNumber(stock) || stock < 0) return "Invalid stock.";
    products[index].setProduct(id, name, category, price, stock);
    if (action == "addProduct") Product::count++;
    return "";
}

string changeCustomer(string action, bool console) {
    int index = customerCount;
    if (action == "customer") {
        if (customerCount >= 100) return "Customer list is full.";
    } else {
        int id;
        if (console) cout << "Customer number: ";
        if (!readNumber(id) || id < 1 || id > customerCount || customers[id-1].name.empty())
            return "Customer not found.";
        index = id - 1;
    }
    if (action == "deleteCustomer") {
        for (int i = 0; i < Order::count; i++) {
            if (orders[i].customerId == index + 1) return "Customer has order history.";
        }
        // Doosre customers ki ID same rakhne ke liye sirf ye record khali karo.
        customers[index] = {};
        return "";
    }

    string name, contact, phone, address;
    if (console) cout << "Name: ";
    getline(cin, name);
    if (console) cout << "Email or phone: ";
    getline(cin, contact);
    if (console) cout << "Additional phone (optional): ";
    getline(cin, phone);
    if (console) cout << "Address (optional): ";
    getline(cin, address);
    if (!validText(name, 80) || !validContact(contact)) return "Enter a valid name and phone or email.";
    if (!phone.empty() && (!validContact(phone) || phone.find('@') != string::npos)) return "Invalid phone.";
    if (!address.empty() && !validText(address, 160)) return "Invalid address.";
    for (int i = 0; i < customerCount; i++) {
        if (i != index && customers[i].contact == contact) return "Contact already registered.";
    }
    customers[index] = {name, contact, phone, address};
    if (action == "customer") customerCount++;
    return "";
}

string adminRequest(string action, bool console = false) {
    if (action == "customer" || action == "editCustomer" || action == "deleteCustomer")
        return changeCustomer(action, console);
    if (action == "addProduct" || action == "editProduct" || action == "deleteProduct")
        return changeProduct(action, console);
    if (action == "status") {
        int id;
        string status;
        if (console) cout << "Order number: ";
        if (!readNumber(id)) return "Invalid order number.";
        if (console) cout << "New status (Shipped, Delivered, Cancelled): ";
        getline(cin, status);
        return updateStatus(id, status);
    }
    return "Invalid action.";
}
