#pragma once
#include <stdexcept>
#include <utility>

const int MAX_PRODUCTS = 100;

class Cart {
private:
    int* quantities;
    inline static int active = 0;

    friend class CartView;
    friend int occupiedSlots(const Cart& cart);

public:
    Cart() {
        quantities = new int[MAX_PRODUCTS]();
        active++;
    }

    // Deep copy: dono carts ki apni alag memory hai.
    Cart(const Cart& other) : Cart() {
        if (other.quantities != nullptr) {
            for (int i = 0; i < MAX_PRODUCTS; i++) {
                quantities[i] = other.quantities[i];
            }
        }
    }

    // Move: memory ka malik ab naya cart hai.
    Cart(Cart&& other) noexcept {
        quantities = other.quantities;
        other.quantities = nullptr;
        active++;
    }

    // Pehle copy ya move se temporary cart banta hai.
    // Swap ke baad temporary ka destructor purani memory free karta hai.
    Cart& operator=(Cart other) {
        std::swap(quantities, other.quantities);
        return *this;
    }

    ~Cart() {
        delete[] quantities;
        active--;
    }

    static int activeCount() { return active; }

    int& operator[](int index) {
        if (quantities == nullptr || index < 0 || index >= MAX_PRODUCTS)
            throw std::out_of_range("Invalid cart position.");
        return quantities[index];
    }
};

// Friend function private quantities ko parh kar different products ginta hai.
inline int occupiedSlots(const Cart& cart) {
    if (cart.quantities == nullptr) return 0;
    int count = 0;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (cart.quantities[i] > 0) count++;
    }
    return count;
}

// View memory ka malik nahi hai. Isko original cart ki lifetime mein use karo.
class CartView {
    const int* quantities;
public:
    explicit CartView(const Cart& cart) : quantities(cart.quantities) {}

    // Shallow copy: dono views aik hi array ko parhte hain.
    CartView(const CartView& other) : quantities(other.quantities) {}

    int firstQuantity() const {
        if (quantities == nullptr) return 0;
        return quantities[0];
    }
};
