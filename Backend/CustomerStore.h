#pragma once
#include <filesystem>
#include <fstream>
#include <sstream>
#include <ctime>

// Product aur Order classes Round1_Usman.cpp mein hain.
struct CustomerRecord {
    string name, contact;
};

const int MAX_PRODUCTS = 100;
Product products[MAX_PRODUCTS];
Order orders[100];
CustomerRecord customers[100];
int countProducts = 0;
int orderCount = 0;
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

int findProduct(string id) {
    for (int i = 0; i < countProducts; i++) {
        if (products[i].getId() == id) return i;
    }
    return -1;
}

// Har line mein fields tab se alag hain. END se adhoori file pakri jati hai.
void writeRecords(ostream& out) {
    out << "STORE1\t" << revision << '\n';
    for (int i = 0; i < customerCount; i++) {
        out << "C\t" << customers[i].name << '\t' << customers[i].contact << '\n';
    }
    for (int i = 0; i < countProducts; i++) {
        Product& p = products[i];
        out << "P\t" << p.getId() << '\t' << p.getName() << '\t' << p.getCategory()
            << '\t' << p.getPrice() << '\t' << p.getStock() << '\n';
    }
    for (int i = 0; i < orderCount; i++) {
        Order& o = orders[i];
        out << "O\t" << o.id << '\t' << o.customerId << '\t' << o.date << '\t'
            << o.method << '\t' << o.total << '\n' << o.items;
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
        countProducts = 2;
        return true;
    }
    ifstream file(fileName);
    string tag, line;
    if (!(file >> tag >> revision) || tag != "STORE1" || revision < 1 || revision >= INT_MAX)
        return false;
    getline(file, line);
    if (!line.empty()) return false;
    long long remaining = 0;
    while (getline(file, line)) {
        if (line == "END") return remaining == 0 && customerCount > 0 && file.peek() == EOF;
        istringstream row(line);
        getline(row, tag, '\t');
        if (tag != "I" && remaining != 0) return false;
        if (tag == "C") {
            string name, contact;
            getline(row, name, '\t');
            getline(row, contact);
            if (customerCount >= 100 || !validText(name, 80) || !validContact(contact)) return false;
            customers[customerCount++] = {name, contact};
        } else if (tag == "P") {
            string id, name, category;
            int price, stock;
            getline(row, id, '\t');
            getline(row, name, '\t');
            getline(row, category, '\t');
            if (!(row >> price >> stock) || !row.eof() || price < 1 || price > 1000000000 || stock < 0
                || countProducts >= MAX_PRODUCTS || findProduct(id) != -1 || !validText(id, 40)
                || !validText(name, 80) || !validText(category, 80)) return false;
            products[countProducts++] = Product(id, name, category, price, stock);
        } else if (tag == "O") {
            if (orderCount >= 100) return false;
            Order& o = orders[orderCount];
            if (!(row >> o.id >> o.customerId >> o.date >> o.method >> o.total) || !row.eof()
                || o.id != 501 + orderCount || o.customerId < 1 || o.customerId > customerCount
                || o.method < 1 || o.method > 3 || o.date <= 0 || o.total <= 0) return false;
            remaining = o.total;
            orderCount++;
        } else if (tag == "I") {
            string name;
            int quantity, price;
            getline(row, name, '\t');
            if (!validText(name, 80) || !(row >> quantity >> price) || !row.eof()
                || quantity < 1 || price < 1 || remaining < 1LL * quantity * price) return false;
            remaining -= 1LL * quantity * price;
            orders[orderCount - 1].items += line + "\n";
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
    else ok = (old >> tag >> saved) && tag == "STORE1" && saved == revision;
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
string checkout(int cart[], int customerId, int method) {
    if (customerId < 1 || customerId > customerCount) return "Select a valid customer.";
    if (method < 1 || method > 3) return "Invalid payment method.";
    if (orderCount >= 100) return "Order list is full.";
    Order& order = orders[orderCount];
    order.id = 501 + orderCount;
    order.customerId = customerId;
    order.method = method;
    order.date = time(nullptr);
    order.total = 0;
    order.items = "";
    for (int i = 0; i < countProducts; i++) {
        if (cart[i] == 0) continue;
        if (cart[i] < 0 || cart[i] > products[i].getStock()) return "Invalid quantity or insufficient stock.";
        int price = products[i].getPrice();
        long long subtotal = 1LL * price * cart[i];
        if (subtotal > 9007199254740991LL - order.total) return "Total is too large.";
        order.total += subtotal;
        order.items += "I\t" + products[i].getName() + "\t" + to_string(cart[i]) + "\t" + to_string(price) + "\n";
    }
    if (order.total == 0) return "Cart is empty.";
    for (int i = 0; i < countProducts; i++) {
        if (cart[i] > 0) products[i].sell(cart[i]);
        cart[i] = 0;
    }
    orderCount++;
    return "";
}

string apiRequest(string action) {
    if (action == "load") return "";
    int version;
    if (!readNumber(version) || version != revision) return "Records changed. Refresh and review your cart.";
    if (action == "customer") {
        string name, contact;
        getline(cin, name);
        getline(cin, contact);
        if (customerCount >= 100) return "Customer list is full.";
        if (!validText(name, 80) || !validContact(contact)) return "Enter a valid name and phone or email.";
        for (int i = 0; i < customerCount; i++) {
            if (customers[i].contact == contact) return "Contact already registered.";
        }
        customers[customerCount++] = {name, contact};
        return "";
    }
    if (action != "order") return "Invalid action.";
    int customer, method, lines;
    if (!readNumber(customer) || !readNumber(method) || !readNumber(lines)
        || lines < 1 || lines > countProducts) return "Invalid checkout.";
    int cart[MAX_PRODUCTS] = {};
    for (int i = 0; i < lines; i++) {
        string id;
        getline(cin, id);
        int index = findProduct(id);
        if (index < 0 || cart[index] != 0 || !readNumber(cart[index]) || cart[index] < 1)
            return "Invalid product or quantity.";
    }
    return checkout(cart, customer, method);
}
