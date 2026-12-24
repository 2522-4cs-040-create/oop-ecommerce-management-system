#pragma once
#include <filesystem>
#include <fstream>
#include <sstream>
#include <ctime>

// Product aur Order classes Store.h mein hain.
struct CustomerRecord {
    string name, contact, phone = "", address = "";
};

vector<Product> products(MAX_PRODUCTS);
Order orders[100];
vector<CustomerRecord> customers(100);
int customerCount = 0;
int revision = 0;
string fileName = "customer-store.txt";

bool validText(string value, int limit) {
    if (value.empty() || value.size() > size_t(limit) || value.find_first_not_of(' ') == string::npos)
        return false;
    for (unsigned char ch : value) {
        if (ch < 32 || ch == 127) return false;
    }
    return true;
}

bool validContact(string contact) {
    if (!validText(contact, 100)) return false;
    size_t at = contact.find('@');
    if (at != string::npos) {
        size_t dot = contact.rfind('.');
        return at > 0 && contact.rfind('@') == at && contact.find(' ') == string::npos
            && dot != string::npos && dot > at + 1 && dot + 1 < contact.size();
    }
    int digits = 0;
    for (char ch : contact) {
        if (ch >= '0' && ch <= '9') digits++;
        else if (ch != '+' && ch != '-' && ch != ' ') return false;
    }
    return digits >= 7 && digits <= 15;
}

// T koi bhi record ho sakta hai jis ka getId() ho.
template<class T>
int findById(const vector<T>& records, int count, const string& id) {
    for (int i = 0; i < count; i++) {
        if (records[i].getId() == id) return i;
    }
    return -1;
}

int findProduct(const string& id) {
    return findById(products, Product::count, id);
}

// Har line mein fields tab se alag hain. END se adhoori file pakri jati hai.
void writeRecords(ostream& out) {
    out << "STORE2\t" << revision << '\n';
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].name.empty()) {
            out << "D\n";
            continue;
        }
        out << "C\t" << customers[i].name << '\t' << customers[i].contact
            << '\t' << customers[i].phone << '\t' << customers[i].address << '\n';
    }
    for (int i = 0; i < Product::count; i++) {
        Product& p = products[i];
        out << "P\t" << p.getId() << '\t' << p.getName() << '\t' << p.getCategory()
            << '\t' << p.getPrice() << '\t' << p.getStock() << '\n';
    }
    for (int i = 0; i < Order::count; i++) {
        Order& o = orders[i];
        out << "O\t" << o.id << '\t' << o.customerId << '\t' << o.date << '\t'
            << o.method << '\t' << o.total << '\t' << o.status << '\n';
        for (int j = 0; j < o.itemCount; j++) {
            Order::Item& item = o.items[j];
            out << "I\t" << item.name << '\t' << item.quantity << '\t' << item.price
                << '\t' << item.productId << '\n';
        }
    }
    out << "END\n";
}

bool loadRecords() {
    if (!filesystem::exists(fileName)) {
        customers[0] = {"Ayesha Khan", "ayesha.khan@example.com"};
        customers[1] = {"Hamza Ali", "+92 300 1234567"};
        customers[2] = {"Sara Ahmed", "sara.ahmed@example.com"};
        customerCount = 3;
        products[0] = Product("P-101", "Wireless Keyboard", "Electronics", 4500, 12);
        products[1] = Product("P-102", "Study Desk Lamp", "Home & Study", 2800, 8);
        Product::count = 2;
        return true;
    }
    ifstream file(fileName);
    string tag, line;
    if (!(file >> tag >> revision) || (tag != "STORE1" && tag != "STORE2") || revision < 1 || revision >= INT_MAX)
        return false;
    bool oldFormat = tag == "STORE1";
    getline(file, line);
    if (!line.empty()) return false;
    long long remaining = 0;
    while (getline(file, line)) {
        if (line == "END") return remaining == 0 && customerCount > 0 && file.peek() == EOF;
        istringstream row(line);
        getline(row, tag, '\t');
        if (tag != "I" && remaining != 0) return false;
        if (tag == "D" && !oldFormat) {
            if (customerCount >= 100) return false;
            customerCount++;
        } else if (tag == "C") {
            string name, contact;
            getline(row, name, '\t');
            string phone, address;
            getline(row, contact, '\t');
            if (!oldFormat) {
                getline(row, phone, '\t');
                getline(row, address);
                if (!phone.empty() && !validContact(phone)) return false;
                if (!address.empty() && !validText(address, 160)) return false;
            }
            if (customerCount >= 100 || !validText(name, 80) || !validContact(contact)) return false;
            customers[customerCount++] = {name, contact, phone, address};
        } else if (tag == "P") {
            string id, name, category;
            int price, stock;
            getline(row, id, '\t');
            getline(row, name, '\t');
            getline(row, category, '\t');
            if (!(row >> price >> stock) || !row.eof() || price < 1 || price > 1000000000 || stock < 0
                || Product::count >= MAX_PRODUCTS || findProduct(id) != -1 || !validText(id, 40)
                || !validText(name, 80) || !validText(category, 80)) return false;
            products[Product::count] = Product(id, name, category, price, stock);
            Product::count++;
        } else if (tag == "O") {
            if (Order::count >= 100) return false;
            Order& o = orders[Order::count];
            if (!(row >> o.id >> o.customerId >> o.date >> o.method >> o.total)) return false;
            if (!oldFormat && !(row >> o.status)) return false;
            if (!row.eof() || (o.status != "Pending" && o.status != "Shipped" && o.status != "Delivered" && o.status != "Cancelled")
                || o.id != 501 + Order::count || o.customerId < 1 || o.customerId > customerCount
                || customers[o.customerId - 1].name.empty() || o.method < 1 || o.method > 3 || o.date <= 0 || o.total <= 0) return false;
            remaining = o.total;
            Order::count++;
        } else if (tag == "I") {
            if (Order::count == 0) return false;
            Order& order = orders[Order::count - 1];
            if (order.itemCount >= 100) return false;
            Order::Item& item = order.items[order.itemCount++];
            getline(row, item.name, '\t');
            if (!validText(item.name, 80) || !(row >> item.quantity >> item.price)
                || item.quantity < 1 || item.price < 1) return false;
            if (oldFormat) {
                // Purani file mein product ID nahi thi. Sirf unique name se match karo.
                int matches = 0;
                for (int i = 0; i < Product::count; i++) {
                    if (products[i].getName() == item.name) {
                        item.productId = products[i].getId();
                        matches++;
                    }
                }
                if (matches != 1) return false;
            } else {
                if (row.get() != '\t') return false;
                getline(row, item.productId);
                if (!validText(item.productId, 40)) return false;
            }
            if (!row.eof()) return false;
            for (int j = 0; j < order.itemCount - 1; j++) {
                if (order.items[j].productId == item.productId) return false;
            }
            if ((order.status == "Pending" || order.status == "Shipped")
                && findProduct(item.productId) == -1) return false;
            remaining -= 1LL * item.quantity * item.price;
            if (remaining < 0) return false;
        } else return false;
    }
    return false;
}

// Pehle temporary file poori likho, phir purani file replace karo.
bool saveRecords() {
    error_code error;
    string lock = fileName + ".lock";
    if (!filesystem::create_directory(lock, error)) return false;
    bool ok = true;
    ifstream old(fileName);
    string tag;
    int saved;
    if (revision == 0) ok = !filesystem::exists(fileName);
    else ok = (old >> tag >> saved) && (tag == "STORE1" || tag == "STORE2") && saved == revision;
    old.close();
    if (ok) {
        revision++;
        ofstream file(fileName + ".tmp");
        writeRecords(file);
        file.close();
        if (file) filesystem::rename(fileName + ".tmp", fileName, error);
        ok = file && !error;
    }
    filesystem::remove(lock, error);
    return ok;
}

const string methods[] = {"", "Cash on Delivery", "Card (demo)", "Bank Transfer (demo)"};

// Console aur React dono isi function se stock aur order save karte hain.
void checkQuantity(int quantity, int stock) {
    if (quantity < 1 || quantity > stock)
        throw invalid_argument("Invalid quantity or insufficient stock.");
}

string checkout(Cart& cart, int customerId, int method) {
    if (customerId < 1 || customerId > customerCount || customers[customerId - 1].name.empty()) return "Select a valid customer.";
    if (method < 1 || method > 3) return "Invalid payment method.";
    if (Order::count >= 100) return "Order list is full.";
    // Stock badalne se pehle poori cart verify karo.
    try {
        for (int i = 0; i < Product::count; i++) {
            if (cart[i] != 0) checkQuantity(cart[i], products[i].getStock());
        }
    } catch (const invalid_argument& error) {
        return error.what();
    }
    Order& order = orders[Order::count];
    order.id = 501 + Order::count;
    order.customerId = customerId;
    order.method = method;
    order.date = time(nullptr);
    order.total = 0;
    order.itemCount = 0;
    for (int i = 0; i < Product::count; i++) {
        if (cart[i] == 0) continue;
        int price = products[i].getPrice();
        long long subtotal = 1LL * price * cart[i];
        if (subtotal > 9007199254740991LL - order.total) return "Total is too large.";
        order.total += subtotal;
        order.items[order.itemCount] = {products[i].getId(), products[i].getName(), cart[i], price};
        order.itemCount++;
    }
    if (order.total == 0) return "Cart is empty.";
    for (int i = 0; i < Product::count; i++) {
        if (cart[i] > 0) products[i].sell(cart[i]);
        cart[i] = 0;
    }
    Order::count++;
    return "";
}

#include "AdminActions.h"

string apiRequest(string action) {
    if (action == "load") return "";
    int version;
    if (!readNumber(version) || version != revision) return "Records changed. Refresh and review your cart.";
    if (action != "order") return adminRequest(action);
    int customer, method, lines;
    if (!readNumber(customer) || !readNumber(method) || !readNumber(lines)
        || lines < 1 || lines > Product::count) return "Invalid checkout.";
    Cart cart;
    for (int i = 0; i < lines; i++) {
        string id;
        getline(cin, id);
        int index = findProduct(id);
        if (index < 0 || cart[index] != 0 || !readNumber(cart[index]) || cart[index] < 1)
            return "Invalid product or quantity.";
    }
    return checkout(cart, customer, method);
}
