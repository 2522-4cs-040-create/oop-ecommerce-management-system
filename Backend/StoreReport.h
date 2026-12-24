#pragma once
#include "Store.h"
#include <algorithm>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>

// ID ke mutabiq totals rakho. T int (quantity) ya long long (rupees) ho sakta hai.
template<class T>
class CustomerTotals {
    map<int, T> totals;
public:
    void add(int customerId, T value) {
        totals[customerId] += value;
    }

    T get(int customerId) const {
        auto record = totals.find(customerId);
        if (record == totals.end()) return 0;
        return record->second;
    }
};

// Report customer aur order ko sirf parhti hai. Dono ki apni alag lifetime hai.
class CustomerOrder {
    const CustomerRecord& customer;
    const Order& order;
public:
    CustomerOrder(const CustomerRecord& customer, const Order& order)
        : customer(customer), order(order) {}

    void show() const {
        cout << "Order #" << order.id << " | C-" << order.customerId << " | "
             << customer.name << " | Rs. " << order.total
             << " | " << methods[order.method] << endl;
        displayItems(order);
    }
};

void inventoryReport() {
    unordered_map<string, int> stock;
    vector<string> ids;
    list<string> lowStock;

    for (int i = 0; i < Product::count; i++) {
        string id = products[i].getId();
        ids.push_back(id);
        stock[id] = products[i].getStock();
    }

    // Sirf report ki copy sort hoti hai. Asal catalogue ka order same rehta hai.
    sort(ids.begin(), ids.end());
    cout << "Inventory by product ID\n";
    for (const string& id : ids) {
        cout << id << " | Stock: " << stock.at(id) << endl;
        if (stock.at(id) <= 6) lowStock.push_back(id);
    }
    cout << "Low stock (6 or less): " << lowStock.size() << endl;
    for (const string& id : lowStock) cout << id << endl;
}

void orderReport() {
    set<int> buyers;
    queue<int> pending;
    stack<int> recent;
    CustomerTotals<int> deliveredCount;
    CustomerTotals<long long> spent;

    for (int i = 0; i < Order::count; i++) {
        const Order& order = orders[i];
        recent.push(order.id);
        if (order.status == "Pending") pending.push(order.id);
        if (order.status == "Delivered") {
            buyers.insert(order.customerId);
            deliveredCount.add(order.customerId, 1);
            spent.add(order.customerId, order.total);
        }
    }

    cout << "Pending orders (oldest first):";
    while (!pending.empty()) {
        cout << " #" << pending.front();
        pending.pop();
    }
    cout << "\nLatest orders:";
    for (int i = 0; i < 3 && !recent.empty(); i++) {
        cout << " #" << recent.top();
        recent.pop();
    }
    cout << "\nCustomers with deliveries: " << buyers.size() << endl;
    for (int id : buyers) {
        cout << "C-" << id << " | Delivered: " << deliveredCount.get(id)
             << " | Rs. " << spent.get(id) << endl;
    }
}
