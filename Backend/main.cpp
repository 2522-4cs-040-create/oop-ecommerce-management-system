// Input aur output (cin, cout) use karne ke liye library
#include <iostream>
// Dynamic array (vector) banane ke liye library jismein products aur orders store honge
#include <vector>
// Text (string) variables use karne ke liye library
#include <string>
// Files (products.txt, orders.txt) ko read aur write karne ke liye library
#include <fstream>
// Table ko seedha aur khoobsurat dikhane (setw, setprecision) ke liye library
#include <iomanip>
// String ko todne aur jodne (pipe '|' se data alag karne) ke liye library
#include <sstream>

// Baar baar std:: na likhna pade isliye std namespace use kar rahe hain
using namespace std;

// ============================================================
//                     HELPER FUNCTIONS
// ============================================================

// Ye function screen par ek seedhi line print karta hai (default '=' character, 65 dafa)
void printLine(char ch = '=', int length = 65) {
    // 0 se lekar length tak loop chalega
    for (int i = 0; i < length; i++) {
        // Har step par ek character print hoga
        cout << ch;
    }
    // Line khatam hone ke baad agli line par jane ke liye endl
    cout << endl;
}

// Ye function har section ka khoobsurat title banner print karta hai
void printHeader(string title) {
    // Upar thodi khali jagah banane ke liye new line
    cout << endl;
    // Upar wali '=' line print ki
    printLine('=');
    // Beech mein title print kiya
    cout << "   " << title << endl;
    // Neeche wali '=' line print ki
    printLine('=');
}

// Ye function screen ko rok kar rakhta hai jab tak user Enter na daba de
void pauseScreen() {
    // User ko message dikhaya
    cout << "\nPress Enter to continue...";
    // Piche bacha hua purana Enter (newline) clear kiya
    cin.ignore();
    // User ke naye Enter dabane ka wait kiya
    cin.get();
}

// ============================================================
//                  PRODUCT CLASS (Encapsulation)
// ============================================================

// Product ka blueprint (class) jo ek product ka sara data hold karega
class Product {
// Private ka matlab ye data sirf is class ke andar hi directly access ho sakta hai (Encapsulation)
private:
    // Product ki unique ID
    int id;
    // Product ka naam
    string name;
    // Product ki category (jaise Electronics, Audio)
    string category;
    // Product ki keemat (price)
    double price;
    // Kitne pieces available hain (stock)
    int stock;

// Public cheezein bahar (main ya ECommerceSystem) se access ki ja sakti hain
public:
    // Default Constructor: jab bina values ke khali Product object banayen
    Product() {
        // ID ko 0 set kiya
        id = 0;
        // Naam ko khali string set kiya
        name = "";
        // Category ko khali string set kiya
        category = "";
        // Price ko 0.0 set kiya
        price = 0.0;
        // Stock ko 0 set kiya
        stock = 0;
    }

    // Parameterized Constructor: jab naya Product banate waqt sari values ek sath den
    Product(int id, string name, string category, double price, int stock) {
        // this->id class ka variable hai, aur right side wala function ka parameter hai
        this->id = id;
        // Parameter wala name class ke name mein save kiya
        this->name = name;
        // Parameter wali category class ki category mein save ki
        this->category = category;
        // Parameter wali price class ki price mein save ki
        this->price = price;
        // Parameter wala stock class ke stock mein save kiya
        this->stock = stock;
    }

    // Getters: Private variables ki value bahar padhne (read) ke liye
    // ID return karta hai (const matlab ye function data change nahi karega)
    int getId() const { return id; }
    // Naam return karta hai
    string getName() const { return name; }
    // Category return karta hai
    string getCategory() const { return category; }
    // Price return karta hai
    double getPrice() const { return price; }
    // Stock return karta hai
    int getStock() const { return stock; }

    // Setters: Private variables ki value bahar se update karne ke liye
    // Naya naam set karta hai
    void setName(string newName) { name = newName; }
    // Nayi category set karta hai
    void setCategory(string newCategory) { category = newCategory; }
    // Nayi price set karta hai
    void setPrice(double newPrice) { price = newPrice; }
    // Naya stock set karta hai
    void setStock(int newStock) { stock = newStock; }

    // Ek product ko table ki ek row ki tarah screen par dikhane ka function
    void displayRow() const {
        // left se align karke har column ko fixed width (setw) dekar data print kiya
        cout << left << setw(8) << id
             // Naam ke liye 22 spaces ki jagah
             << setw(22) << name
             // Category ke liye 15 spaces ki jagah
             << setw(15) << category
             // Price ko 2 decimal points (jaise 8500.00) ke sath 12 spaces mein print kiya
             << setw(12) << fixed << setprecision(2) << price
             // Stock ko 8 spaces mein print karke line khatam ki
             << setw(8) << stock << endl;
    }

    // Product ke data ko file mein save karne ke liye pipe ('|') se joda
    string toFileString() const {
        // Ek stringstream object banaya jismein text joda ja sake
        stringstream ss;
        // Sari values ko '|' se alag karke ss mein dala (e.g. 101|Keyboard|Electronics|8500|15)
        ss << id << "|" << name << "|" << category << "|" << price << "|" << stock;
        // Jod kar bani hui final string wapas return kar di
        return ss.str();
    }
};

// ============================================================
//                  ORDER CLASS (Encapsulation)
// ============================================================

// Order ka blueprint (class) jo ek customer ke order ki details rakhega
class Order {
// Private data members bahar se directly change nahi ho sakte
private:
    // Order ki unique ID (jaise 501)
    int orderId;
    // Kis customer ne order kiya uski ID
    int customerId;
    // Konsa product order kiya uski ID
    int productId;
    // Product ka naam (taake order table mein asani se dikh sake)
    string productName;
    // Kitne pieces order kiye (quantity)
    int quantity;
    // Total bill kitna bana (price * quantity)
    double totalAmount;
    // Order ka status (Pending, Shipped, Delivered, Cancelled)
    string status;

public:
    // Default Constructor: khali order ke liye default values
    Order() {
        orderId = 0;
        customerId = 0;
        productId = 0;
        productName = "";
        quantity = 0;
        totalAmount = 0.0;
        // Naya order default tor par Pending hota hai
        status = "Pending";
    }

    // Parameterized Constructor: naye order mein sari values set karne ke liye
    Order(int oId, int cId, int pId, string pName, int qty, double total, string st) {
        orderId = oId;
        customerId = cId;
        productId = pId;
        productName = pName;
        quantity = qty;
        totalAmount = total;
        status = st;
    }

    // Getters: Order ki details bahar padhne ke liye
    int getOrderId() const { return orderId; }
    int getCustomerId() const { return customerId; }
    int getProductId() const { return productId; }
    string getProductName() const { return productName; }
    int getQuantity() const { return quantity; }
    double getTotalAmount() const { return totalAmount; }
    string getStatus() const { return status; }

    // Setter: Sirf order ka status change karne ke liye
    void setStatus(string newStatus) { status = newStatus; }

    // Ek order ko table ki ek row ki tarah print karne ka function
    void displayRow() const {
        // Har column ko fixed width (setw) dekar order ka data print kiya
        cout << left << setw(10) << orderId
             << setw(10) << customerId
             << setw(10) << productId
             << setw(20) << productName
             << setw(6) << quantity
             << setw(12) << fixed << setprecision(2) << totalAmount
             << setw(12) << status << endl;
    }

    // Order ka data orders.txt file mein save karne ke liye '|' se joda
    string toFileString() const {
        stringstream ss;
        ss << orderId << "|" << customerId << "|" << productId << "|"
           << productName << "|" << quantity << "|" << totalAmount << "|" << status;
        return ss.str();
    }
};

// ============================================================
//              ABSTRACT BASE CLASS: USER (OOP)
// ============================================================

// Ye parent (base) class hai jisse Admin aur Customer dono inherit karenge
class User {
// Protected ka matlab: bahar se private hai, lekin child classes (Admin, Customer) ise use kar sakti hain
protected:
    // User ki ID
    int userId;
    // User ka naam
    string name;
    // User ki email
    string email;
    // User ka role (Administrator ya Customer)
    string role;

public:
    // Parent class ka constructor jo common values (id, name, email, role) set karta hai
    User(int id, string name, string email, string role) {
        this->userId = id;
        this->name = name;
        this->email = email;
        this->role = role;
    }

    // Virtual destructor: polymorphism use karte waqt memory safely free karne ke liye
    virtual ~User() {}

    // Common getters jo Admin aur Customer dono ko mil jayenge
    int getUserId() const { return userId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getRole() const { return role; }

    // Pure virtual functions (= 0): inka code child classes khud likhengi (Abstraction + Polymorphism)
    // Ye function lazmi Admin aur Customer dono ko banana hoga
    virtual void displayProfile() const = 0;
    // Ye function bhi dono apne-apne hisab se banayenge (Admin ka menu alag, Customer ka alag)
    virtual void displayMenu() const = 0;
};

// ============================================================
//              DERIVED CLASS: ADMIN (Inheritance)
// ============================================================

// Admin class User class se inherit kar rahi hai (: public User)
class Admin : public User {
// Admin ki apni extra private property
private:
    // Admin kis department ka hai
    string department;

public:
    // Admin constructor: pehle User (parent) ke constructor ko values bhejta hai
    Admin(int id, string name, string email, string dept = "Operations")
        // Role fixed "Administrator" bhej kar parent constructor call kiya
        : User(id, name, email, "Administrator") {
        // Department save kiya
        department = dept;
    }

    // Parent ke pure virtual function displayProfile ko yahan complete (override) kiya
    void displayProfile() const override {
        printHeader("ADMIN PROFILE");
        cout << "  User ID    : " << userId << endl;
        cout << "  Name       : " << name << endl;
        cout << "  Email      : " << email << endl;
        cout << "  Role       : " << role << endl;
        cout << "  Department : " << department << endl;
        printLine('-');
    }

    // Parent ke pure virtual function displayMenu ko Admin ke liye complete (override) kiya
    void displayMenu() const override {
        printHeader("ADMIN DASHBOARD MENU");
        cout << "  1. Add New Product" << endl;
        cout << "  2. View All Products" << endl;
        cout << "  3. Search Product by ID" << endl;
        cout << "  4. Search Product by Name" << endl;
        cout << "  5. Update Product Details" << endl;
        cout << "  6. Delete Product" << endl;
        cout << "  7. View All Orders" << endl;
        cout << "  8. Update Order Status" << endl;
        cout << "  9. View Admin Profile" << endl;
        cout << "  0. Save & Return to Main Menu" << endl;
        printLine('-');
    }
};

// ============================================================
//             DERIVED CLASS: CUSTOMER (Inheritance)
// ============================================================

// Customer class bhi User class se inherit kar rahi hai (: public User)
class Customer : public User {
// Customer ki apni extra private property
private:
    // Customer ka delivery address
    string address;

public:
    // Customer constructor: pehle User constructor ko call karke common data set karta hai
    Customer(int id, string name, string email, string addr = "Karachi, Pakistan")
        : User(id, name, email, "Customer") {
        // Address save kiya
        address = addr;
    }

    // Parent ke displayProfile function ko Customer ke liye override kiya
    void displayProfile() const override {
        printHeader("CUSTOMER PROFILE");
        cout << "  Customer ID : " << userId << endl;
        cout << "  Name        : " << name << endl;
        cout << "  Email       : " << email << endl;
        cout << "  Role        : " << role << endl;
        cout << "  Address     : " << address << endl;
        printLine('-');
    }

    // Parent ke displayMenu function ko Customer ke liye override kiya
    void displayMenu() const override {
        printHeader("CUSTOMER PORTAL MENU");
        cout << "  1. Browse All Products" << endl;
        cout << "  2. Search Product by Name" << endl;
        cout << "  3. Place an Order" << endl;
        cout << "  4. View My Orders" << endl;
        cout << "  5. View My Profile" << endl;
        cout << "  0. Return to Main Menu" << endl;
        printLine('-');
    }
};

// ============================================================
//              STORE SYSTEM (File Handling + CRUD)
// ============================================================

// Ye main controller class hai jo sare products, orders aur file handling ko chalati hai
class ECommerceSystem {
private:
    // Sare products ko memory mein store karne ke liye vector list
    vector<Product> products;
    // Sare orders ko memory mein store karne ke liye vector list
    vector<Order> orders;
    // Products file ka naam fixed (const) rakha hai
    const string productFile = "products.txt";
    // Orders file ka naam fixed (const) rakha hai
    const string orderFile = "orders.txt";
    // Agle naye order ko auto ID dene ke liye counter
    int nextOrderId;

public:
    // Constructor: jab program start hota hai to ye khud chalta hai
    ECommerceSystem() {
        // Order IDs 501 se shuru hongi
        nextOrderId = 501;
        // File se purane products load kiye
        loadProductsFromFile();
        // File se purane orders load kiye
        loadOrdersFromFile();

        // Agar products.txt khali ho ya pehli dafa program chal raha ho to sample products daal do
        if (products.empty()) {
            products.push_back(Product(101, "Mechanical Keyboard", "Electronics", 8500, 15));
            products.push_back(Product(102, "Wireless Mouse", "Electronics", 3200, 25));
            products.push_back(Product(103, "Gaming Headset", "Audio", 6500, 10));
            products.push_back(Product(104, "USB-C Hub", "Accessories", 4500, 20));
            // In sample products ko file mein save kar diya
            saveProductsToFile();
        }
    }

    // ---------------- FILE HANDLING ----------------

    // products.txt se sara data padh kar vector mein dalne ka function
    void loadProductsFromFile() {
        // Pehle purani list khali ki taake duplicate na hon
        products.clear();
        // File ko read mode (ifstream) mein khola
        ifstream file(productFile);
        // Agar file exist nahi karti ya khuli nahi to yahin se wapas nikal jao
        if (!file.is_open()) return;

        // File ki har line store karne ke liye variable
        string line;
        // Jab tak file mein lines hain, ek-ek line padhte raho
        while (getline(file, line)) {
            // Agar line khali ho to skip kar do
            if (line.empty()) continue;
            // Line ko '|' se todne ke liye stringstream mein dala
            stringstream ss(line);
            // Har tukde ko store karne ke liye strings
            string idStr, name, category, priceStr, stockStr;

            // '|' tak pehla tukda ID mein dala
            getline(ss, idStr, '|');
            // Agla tukda name mein dala
            getline(ss, name, '|');
            // Agla tukda category mein dala
            getline(ss, category, '|');
            // Agla tukda priceStr mein dala
            getline(ss, priceStr, '|');
            // Aakhri tukda stockStr mein dala
            getline(ss, stockStr, '|');

            // Agar ID aur naam khali nahi hain to object bana kar vector mein add karo
            if (!idStr.empty() && !name.empty()) {
                // stoi string ko int mein aur stod string ko double mein badalta hai
                products.push_back(Product(stoi(idStr), name, category, stod(priceStr), stoi(stockStr)));
            }
        }
        // Kaam khatam hone par file band kar di
        file.close();
    }

    // Vector ke sare products ko products.txt mein save karne ka function
    void saveProductsToFile() {
        // File ko write mode (ofstream) mein khola
        ofstream file(productFile);
        // Agar file nahi khul saki to error dikhaya
        if (!file.is_open()) {
            cout << "[Error] Could not open products.txt for saving!" << endl;
            return;
        }
        // Har product par loop chalaya
        for (size_t i = 0; i < products.size(); i++) {
            // Har product ko '|' wali string mein badal kar file mein likha
            file << products[i].toFileString() << endl;
        }
        // File band kar di
        file.close();
    }

    // orders.txt se sare purane orders load karne ka function
    void loadOrdersFromFile() {
        // Purani list khali ki
        orders.clear();
        // orders.txt ko read mode mein khola
        ifstream file(orderFile);
        // Agar file nahi khuli to wapas
        if (!file.is_open()) return;

        string line;
        // Har line ko ek-ek karke padha
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string oId, cId, pId, pName, qty, total, st;

            // '|' se har field alag ki
            getline(ss, oId, '|');
            getline(ss, cId, '|');
            getline(ss, pId, '|');
            getline(ss, pName, '|');
            getline(ss, qty, '|');
            getline(ss, total, '|');
            getline(ss, st, '|');

            if (!oId.empty()) {
                // Order ID ko integer mein badla
                int id = stoi(oId);
                // Order object bana kar vector mein push kiya
                orders.push_back(Order(id, stoi(cId), stoi(pId), pName, stoi(qty), stod(total), st));
                // Taake nextOrderId hamesha aakhri order ID se 1 bada rahe
                if (id >= nextOrderId) {
                    nextOrderId = id + 1;
                }
            }
        }
        file.close();
    }

    // Vector ke sare orders ko orders.txt mein save karne ka function
    void saveOrdersToFile() {
        ofstream file(orderFile);
        if (!file.is_open()) {
            cout << "[Error] Could not open orders.txt for saving!" << endl;
            return;
        }
        for (size_t i = 0; i < orders.size(); i++) {
            file << orders[i].toFileString() << endl;
        }
        file.close();
    }

    // ---------------- PRODUCT CRUD OPERATIONS ----------------

    // Naya product add karne ka function (Create)
    void addProduct() {
        printHeader("ADD NEW PRODUCT");
        int id, stock;
        string name, category;
        double price;

        // Admin se product ID li
        cout << "Enter Product ID       : ";
        cin >> id;

        // Loop laga kar check kiya ke ye ID pehle se to nahi hai
        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getId() == id) {
                cout << "\n[Error] Product with ID " << id << " already exists!" << endl;
                return;
            }
        }

        // cin ke baad getline use karne se pehle newline buffer saaf kiya
        cin.ignore();
        // Product ka poora naam (spaces ke sath) input liya
        cout << "Enter Product Name     : ";
        getline(cin, name);
        // Category input li
        cout << "Enter Product Category : ";
        getline(cin, category);
        // Price input li
        cout << "Enter Price (PKR)      : ";
        cin >> price;
        // Stock input liya
        cout << "Enter Stock Quantity   : ";
        cin >> stock;

        // Naya Product object bana kar vector mein add kiya
        products.push_back(Product(id, name, category, price, stock));
        // Foran file mein bhi save kar diya
        saveProductsToFile();
        cout << "\n[Success] Product added and saved to products.txt!" << endl;
    }

    // Sare products table mein dikhane ka function (Read)
    void viewAllProducts() {
        printHeader("PRODUCT INVENTORY");
        // Agar list khali ho to message dikha kar wapas
        if (products.empty()) {
            cout << "No products available in the store." << endl;
            return;
        }

        // Table ke headings print kiye
        cout << left << setw(8) << "ID"
             << setw(22) << "Product Name"
             << setw(15) << "Category"
             << setw(12) << "Price(PKR)"
             << setw(8) << "Stock" << endl;
        printLine('-');

        // Loop se har product ki row print ki
        for (size_t i = 0; i < products.size(); i++) {
            products[i].displayRow();
        }
        printLine('-');
        // Total kitne products hain dikhaya
        cout << "Total Products: " << products.size() << endl;
    }

    // Product ID ke zariye ek product dhoondne ka function
    void searchProductById() {
        printHeader("SEARCH PRODUCT BY ID");
        int id;
        cout << "Enter Product ID to search: ";
        cin >> id;

        // Track karne ke liye ke product mila ya nahi
        bool found = false;
        for (size_t i = 0; i < products.size(); i++) {
            // Agar current product ki ID match kar jaye
            if (products[i].getId() == id) {
                cout << "\nProduct Found:" << endl;
                printLine('-');
                cout << left << setw(8) << "ID"
                     << setw(22) << "Product Name"
                     << setw(15) << "Category"
                     << setw(12) << "Price(PKR)"
                     << setw(8) << "Stock" << endl;
                printLine('-');
                // Product ki details print ki
                products[i].displayRow();
                // Found true set karke loop rok diya
                found = true;
                break;
            }
        }

        // Agar loop khatam hone tak na mila ho
        if (!found) {
            cout << "\n[Info] No product found with ID " << id << "." << endl;
        }
    }

    // Naam (ya uske kisi lafz) se product dhoondne ka function
    void searchProductByName() {
        printHeader("SEARCH PRODUCT BY NAME");
        string keyword;
        cin.ignore();
        cout << "Enter Product Name (or keyword): ";
        getline(cin, keyword);

        bool found = false;
        cout << endl;
        for (size_t i = 0; i < products.size(); i++) {
            // find() check karta hai ke keyword product ke naam mein maujood hai ya nahi
            if (products[i].getName().find(keyword) != string::npos) {
                // Sirf pehli dafa match hone par table header print karo
                if (!found) {
                    cout << left << setw(8) << "ID"
                         << setw(22) << "Product Name"
                         << setw(15) << "Category"
                         << setw(12) << "Price(PKR)"
                         << setw(8) << "Stock" << endl;
                    printLine('-');
                }
                products[i].displayRow();
                found = true;
            }
        }

        if (!found) {
            cout << "[Info] No matching product found for \"" << keyword << "\"." << endl;
        }
    }

    // Maujooda product ki details edit karne ka function (Update)
    void updateProduct() {
        printHeader("UPDATE PRODUCT");
        int id;
        cout << "Enter Product ID to update: ";
        cin >> id;

        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getId() == id) {
                string name, category;
                double price;
                int stock;

                // Purani details screen par dikhayi
                cout << "\nCurrent Name     : " << products[i].getName() << endl;
                cout << "Current Price    : " << products[i].getPrice() << endl;
                cout << "Current Stock    : " << products[i].getStock() << endl;
                printLine('-');

                // Nayi details input li
                cin.ignore();
                cout << "Enter New Name     : ";
                getline(cin, name);
                cout << "Enter New Category : ";
                getline(cin, category);
                cout << "Enter New Price    : ";
                cin >> price;
                cout << "Enter New Stock    : ";
                cin >> stock;

                // Setters ke zariye values update ki
                products[i].setName(name);
                products[i].setCategory(category);
                products[i].setPrice(price);
                products[i].setStock(stock);

                // Updated data file mein save kiya
                saveProductsToFile();
                cout << "\n[Success] Product updated successfully!" << endl;
                return;
            }
        }
        cout << "\n[Error] Product ID " << id << " not found!" << endl;
    }

    // Product ko list se hatane ka function (Delete)
    void deleteProduct() {
        printHeader("DELETE PRODUCT");
        int id;
        cout << "Enter Product ID to delete: ";
        cin >> id;

        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getId() == id) {
                // Vector ke erase() function se index i wala product delete kiya
                products.erase(products.begin() + i);
                // Updated list file mein save ki
                saveProductsToFile();
                cout << "\n[Success] Product deleted successfully!" << endl;
                return;
            }
        }
        cout << "\n[Error] Product ID " << id << " not found!" << endl;
    }

    // ---------------- ORDER MANAGEMENT ----------------

    // Customer ke liye naya order place karne ka function
    void placeOrder(int customerId) {
        // Pehle customer ko sare products dikhaye taake woh ID dekh sake
        viewAllProducts();
        if (products.empty()) return;

        int pId, qty;
        cout << "\nEnter Product ID to order: ";
        cin >> pId;
        cout << "Enter Quantity           : ";
        cin >> qty;

        // Check kiya ke quantity 0 ya negative na ho
        if (qty <= 0) {
            cout << "[Error] Quantity must be greater than 0!" << endl;
            return;
        }

        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getId() == pId) {
                // Check kiya ke utna stock available hai ya nahi
                if (products[i].getStock() < qty) {
                    cout << "[Error] Not enough stock available! Available: " << products[i].getStock() << endl;
                    return;
                }

                // Total bill calculate kiya
                double total = products[i].getPrice() * qty;
                // Stock mein se order ki gayi quantity minus kar di
                products[i].setStock(products[i].getStock() - qty);

                // Naya Order object banaya aur nextOrderId ko 1 badha diya (nextOrderId++)
                Order newOrder(nextOrderId++, customerId, pId, products[i].getName(), qty, total, "Pending");
                // Order ko vector mein add kiya
                orders.push_back(newOrder);

                // Dono files (products.txt aur orders.txt) ko update kar diya
                saveProductsToFile();
                saveOrdersToFile();

                cout << "\n[Success] Order Placed Successfully!" << endl;
                cout << "Order ID     : " << newOrder.getOrderId() << endl;
                cout << "Total Amount : PKR " << fixed << setprecision(2) << total << endl;
                return;
            }
        }

        cout << "[Error] Product ID not found!" << endl;
    }

    // Admin ke liye sare orders dikhane ka function
    void viewAllOrders() {
        printHeader("ALL ORDERS LIST");
        if (orders.empty()) {
            cout << "No orders have been placed yet." << endl;
            return;
        }

        cout << left << setw(10) << "Order ID"
             << setw(10) << "Cust ID"
             << setw(10) << "Prod ID"
             << setw(20) << "Product"
             << setw(6) << "Qty"
             << setw(12) << "Total(PKR)"
             << setw(12) << "Status" << endl;
        printLine('-');

        for (size_t i = 0; i < orders.size(); i++) {
            orders[i].displayRow();
        }
        printLine('-');
    }

    // Customer ke liye sirf uske apne orders dikhane ka function
    void viewCustomerOrders(int customerId) {
        printHeader("MY ORDER HISTORY");
        bool found = false;
        for (size_t i = 0; i < orders.size(); i++) {
            // Sirf woh orders dikhao jinki customerId match kare
            if (orders[i].getCustomerId() == customerId) {
                if (!found) {
                    cout << left << setw(10) << "Order ID"
                         << setw(10) << "Cust ID"
                         << setw(10) << "Prod ID"
                         << setw(20) << "Product"
                         << setw(6) << "Qty"
                         << setw(12) << "Total(PKR)"
                         << setw(12) << "Status" << endl;
                    printLine('-');
                }
                orders[i].displayRow();
                found = true;
            }
        }
        if (!found) {
            cout << "You have not placed any orders yet." << endl;
        }
    }

    // Admin ke liye order ka status change karne ka function
    void updateOrderStatus() {
        viewAllOrders();
        if (orders.empty()) return;

        int oId, statusChoice;
        cout << "\nEnter Order ID to update: ";
        cin >> oId;

        for (size_t i = 0; i < orders.size(); i++) {
            if (orders[i].getOrderId() == oId) {
                cout << "\nSelect New Status:" << endl;
                cout << "  1. Pending" << endl;
                cout << "  2. Shipped" << endl;
                cout << "  3. Delivered" << endl;
                cout << "  4. Cancelled" << endl;
                cout << "Choice: ";
                cin >> statusChoice;

                string newStatus = "Pending";
                // User ke number ke hisab se status string set ki
                if (statusChoice == 1) newStatus = "Pending";
                else if (statusChoice == 2) newStatus = "Shipped";
                else if (statusChoice == 3) newStatus = "Delivered";
                else if (statusChoice == 4) newStatus = "Cancelled";
                else {
                    cout << "[Error] Invalid status choice!" << endl;
                    return;
                }

                // Order ka naya status set karke file mein save kiya
                orders[i].setStatus(newStatus);
                saveOrdersToFile();
                cout << "\n[Success] Order #" << oId << " status updated to " << newStatus << "!" << endl;
                return;
            }
        }

        cout << "[Error] Order ID not found!" << endl;
    }

    // ---------------- PORTAL LOOPS ----------------

    // Admin ka poora menu loop chalane wala function (Admin object reference se pass hua hai)
    void runAdminPortal(Admin& admin) {
        int choice;
        // Jab tak user 0 na dabaye, menu baar-baar dikhega
        do {
            // Admin class ka overridden displayMenu() call hua
            admin.displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;

            // User ki choice ke hisab se sahi function call kiya
            switch (choice) {
                case 1: addProduct(); break;
                case 2: viewAllProducts(); break;
                case 3: searchProductById(); break;
                case 4: searchProductByName(); break;
                case 5: updateProduct(); break;
                case 6: deleteProduct(); break;
                case 7: viewAllOrders(); break;
                case 8: updateOrderStatus(); break;
                case 9: admin.displayProfile(); break;
                case 0:
                    // Exit se pehle dono files save kar di
                    saveProductsToFile();
                    saveOrdersToFile();
                    cout << "\nData saved. Returning to Main Menu..." << endl;
                    break;
                default:
                    cout << "\n[Error] Invalid option! Please try again." << endl;
            }

            // Agar user exit (0) nahi kar raha to screen pause karo taake output padh sake
            if (choice != 0) {
                pauseScreen();
            }
        } while (choice != 0);
    }

    // Customer ka poora menu loop chalane wala function
    void runCustomerPortal(Customer& customer) {
        int choice;
        do {
            // Customer class ka overridden displayMenu() call hua
            customer.displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: viewAllProducts(); break;
                case 2: searchProductByName(); break;
                // Customer ki ID pass ki taake order usi ke naam par save ho
                case 3: placeOrder(customer.getUserId()); break;
                case 4: viewCustomerOrders(customer.getUserId()); break;
                case 5: customer.displayProfile(); break;
                case 0:
                    cout << "\nReturning to Main Menu..." << endl;
                    break;
                default:
                    cout << "\n[Error] Invalid option! Please try again." << endl;
            }

            if (choice != 0) {
                pauseScreen();
            }
        } while (choice != 0);
    }
};

// ============================================================
//                       MAIN FUNCTION
// ============================================================

// Program ki execution yahan (main) se shuru hoti hai
int main() {
    // ECommerceSystem ka object banaya (is se constructor khud chalega aur files load hongi)
    ECommerceSystem system;
    // Admin ka object banaya (ID 1)
    Admin admin(1, "Syed Muhammad Salik", "salik@ecommerce.com", "Store Operations");
    // Customer ka object banaya (ID 201)
    Customer customer(201, "Ali Ahmed", "ali@customer.com", "North Karachi, Pakistan");

    int choice;
    // Main menu loop: jab tak 0 press na ho program chalta rahega
    do {
        printHeader("E-COMMERCE MANAGEMENT SYSTEM (OOP PROJECT)");
        cout << "  1. Enter as Admin" << endl;
        cout << "  2. Enter as Customer" << endl;
        cout << "  0. Exit Program" << endl;
        printLine('-');
        cout << "Select Option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                // Admin portal khola aur admin object pass kiya
                system.runAdminPortal(admin);
                break;
            case 2:
                // Customer portal khola aur customer object pass kiya
                system.runCustomerPortal(customer);
                break;
            case 0:
                printLine('=');
                cout << "  Thank you for using E-Commerce Management System!" << endl;
                printLine('=');
                break;
            default:
                cout << "\n[Error] Invalid choice! Please enter 1, 2, or 0." << endl;
        }
    } while (choice != 0);

    // 0 return karna matlab program bina kisi error ke successfully khatam hua
    return 0;
}