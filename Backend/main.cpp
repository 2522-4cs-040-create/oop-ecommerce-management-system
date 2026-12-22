// Input aur output (cin, cout) use karne ke liye library
#include <iostream>
// Text (string) variables use karne ke liye library
#include <string>
// Dynamic array (vector) banane ke liye library jismein customer pointers store honge
#include <vector>
// Files (customers.txt) ko read aur write karne ke liye library
#include <fstream>
// String ko todne aur jodne ('|' se data alag karne) ke liye library
#include <sstream>
// Table ko seedha aur khoobsurat dikhane (setw) ke liye library
#include <iomanip>

// Baar baar std:: na likhna pade isliye std namespace use kar rahe hain
using namespace std;

// ============================================================
//                     HELPER FUNCTION
// ============================================================

// Ye function screen par ek seedhi line print karta hai (default '=' character, 65 dafa)
void printLine(char ch = '=', int len = 65) {
    // 0 se lekar len tak loop chalega
    for (int i = 0; i < len; i++) {
        // Har step par ek character print hoga
        cout << ch;
    }
    // Line khatam hone ke baad agli line par jane ke liye endl
    cout << endl;
}

// ============================================================
//          1. ABSTRACT BASE CLASS: USER (Abstraction)
// ============================================================

// Ye parent (base) class hai jisse Admin aur Customer dono inherit karenge
class User {
// Protected ka matlab: bahar se private hai, lekin child classes (Admin, Customer) ise directly use kar sakti hain
protected:
    // User ki unique ID
    int id;
    // User ka naam
    string name;
    // User ki email
    string email;
    // User ka role (Administrator ya Customer)
    string role;

public:
    // Parent class ka constructor jo common values (id, name, email, role) set karta hai
    User(int id, string name, string email, string role)
        : id(id), name(name), email(email), role(role) {}

    // Virtual destructor: dynamic memory (User* pointer) safely delete karne ke liye taake memory leak na ho
    virtual ~User() {}

    // Common Getters: protected data ki value bahar padhne (read) ke liye
    int getId() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getRole() const { return role; }

    // Common Setters: bahar se name aur email update karne ke liye
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }

    // Pure Virtual Functions (= 0): inka code child classes khud likhengi (Abstraction + Polymorphism)
    // Ye function lazmi Admin aur Customer dono ko banana hoga
    virtual void displayProfile() const = 0;
    // Ye function bhi dono apne hisab se banayenge (Admin ka dashboard alag, Customer ka alag)
    virtual void displayMenu() const = 0;
};

// ============================================================
//          2. DERIVED CLASS: ADMIN (Inheritance)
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
        // Role fixed "Administrator" bhej kar parent constructor call kiya aur department set kiya
        : User(id, name, email, "Administrator"), department(dept) {}

    // Parent ke pure virtual function displayProfile ko Admin ke liye complete (override) kiya
    void displayProfile() const override {
        printLine('-');
        cout << "  ADMIN PROFILE\n";
        printLine('-');
        // Protected variables (id, name, email, role) seedha parent se access ho rahe hain
        cout << "  ID         : " << id << endl;
        cout << "  Name       : " << name << endl;
        cout << "  Email      : " << email << endl;
        cout << "  Role       : " << role << endl;
        cout << "  Department : " << department << endl;
        printLine('-');
    }

    // Parent ke pure virtual function displayMenu ko Admin dashboard screen ke liye override kiya
    void displayMenu() const override {
        printLine('=');
        cout << "                   ADMIN DASHBOARD SCREEN\n";
        printLine('=');
        // Jo modules poori tarah working hain unka section
        cout << "  [WORKING - Customer Records & File Handling]\n";
        cout << "  1. Add New Customer Record\n";
        cout << "  2. View All Customer Records\n";
        cout << "  3. Update Customer Record\n";
        cout << "  4. Delete Customer Record\n";
        cout << "  5. View Admin Profile\n";
        cout << "-------------------------------------------------------------\n";
        // Jo modules abhi add nahi kiye (Miss ko dikhane ke liye)
        cout << "  [PENDING - Not Implemented Yet]\n";
        cout << "  6. Manage Products Module          [Coming Soon]\n";
        cout << "  7. Manage Orders & Billing         [Coming Soon]\n";
        cout << "  8. Sales Reports & Analytics       [Coming Soon]\n";
        cout << "-------------------------------------------------------------\n";
        cout << "  0. Save & Exit\n";
        printLine('=');
    }
};

// ============================================================
//         3. DERIVED CLASS: CUSTOMER (Inheritance)
// ============================================================

// Customer class bhi User class se inherit kar rahi hai (: public User)
class Customer : public User {
// Customer ki apni extra private properties
private:
    // Customer ka delivery address
    string address;
    // Customer ka phone number
    string phone;

public:
    // Customer constructor: pehle User (parent) constructor call karke common data set karta hai
    Customer(int id, string name, string email, string phone, string address)
        // Role fixed "Customer" bhej kar phone aur address bhi save kiye
        : User(id, name, email, "Customer"), phone(phone), address(address) {}

    // Customer ke extra Getters
    string getPhone() const { return phone; }
    string getAddress() const { return address; }

    // Customer ke extra Setters
    void setPhone(string p) { phone = p; }
    void setAddress(string a) { address = a; }

    // Parent ke displayProfile function ko override kiya taake Customer table ki ek row ban sake
    void displayProfile() const override {
        // left se align karke har column ko fixed width (setw) dekar print kiya
        cout << left << setw(6) << id
             << setw(18) << name
             << setw(22) << email
             << setw(14) << phone
             << setw(20) << address << endl;
    }

    // Parent ke displayMenu function ko Customer ke liye override kiya
    void displayMenu() const override {
        cout << "\n[Customer Portal Menu - Coming Soon]\n";
    }

    // Customer ke data ko file mein save karne ke liye pipe ('|') se jod kar ek string banai
    string toFileString() const {
        // Ek stringstream object banaya jismein text joda ja sake
        stringstream ss;
        // Sari values ko '|' se alag karke ss mein dala (e.g. 1|Ali Khan|ali@email.com|0300-1234567|Karachi)
        ss << id << "|" << name << "|" << email << "|" << phone << "|" << address;
        // Final string wapas return kar di
        return ss.str();
    }
};

// ============================================================
//   4. CUSTOMER MANAGER (Dynamic Memory + File Handling)
// ============================================================

// Ye class sare customer records, dynamic memory (new/delete) aur file handling ko chalati hai
class CustomerManager {
private:
    // Customer pointers ka vector -> Dynamic Memory Allocation (new / delete) ke liye
    vector<Customer*> customers;
    // File ka naam fixed (const) rakha hai
    const string fileName = "customers.txt";

public:
    // Constructor: jab CustomerManager ka object banta hai to ye khud chalta hai
    CustomerManager() {
        // Program start hote hi customers.txt se purana data load kiya
        loadFromFile();
        // Agar file khali ho ya pehli dafa program chal raha ho to 2 sample customers daal do
        if (customers.empty()) {
            // 'new' keyword se Heap memory mein Customer objects banaye
            customers.push_back(new Customer(1, "Ali Khan", "ali@email.com", "0300-1234567", "Karachi"));
            customers.push_back(new Customer(2, "Sara Ahmed", "sara@email.com", "0321-7654321", "Lahore"));
            // Sample records ko file mein save kar diya
            saveToFile();
        }
    }

    // Destructor: jab program band hota hai to ye khud chal kar saari dynamic memory free karta hai
    ~CustomerManager() {
        // Har pointer ko loop se delete kiya taake memory leak na ho
        for (Customer* c : customers) {
            delete c;
        }
        // Vector ko khali kar diya
        customers.clear();
    }

    // ---------------- FILE HANDLING ----------------

    // customers.txt se sara data padh kar vector mein load karne ka function
    void loadFromFile() {
        // Pehle purani dynamically allocated memory free karke vector saaf kiya
        for (Customer* c : customers) delete c;
        customers.clear();

        // File ko read mode (ifstream) mein khola
        ifstream file(fileName);
        // Agar file nahi khuli ya exist nahi karti to yahin se wapas nikal jao
        if (!file.is_open()) return;

        // File ki har line store karne ke liye variable
        string line;
        // Jab tak file mein lines hain, ek-ek line padhte raho
        while (getline(file, line)) {
            // Agar line khali ho to skip kar do
            if (line.empty()) continue;
            // Line ko '|' se todne ke liye stringstream mein dala
            stringstream ss(line);
            string idStr, name, email, phone, address;

            // '|' tak har field ko alag-alag string variable mein nikala
            getline(ss, idStr, '|');
            getline(ss, name, '|');
            getline(ss, email, '|');
            getline(ss, phone, '|');
            getline(ss, address, '|');

            // Agar ID aur naam khali nahi hain to 'new' se object bana kar vector mein add karo
            if (!idStr.empty() && !name.empty()) {
                // stoi(idStr) string ko integer mein badalta hai
                customers.push_back(new Customer(stoi(idStr), name, email, phone, address));
            }
        }
        // Kaam khatam hone par file band kar di
        file.close();
    }

    // Vector ke sare customers ko customers.txt mein save karne ka function
    void saveToFile() {
        // File ko write mode (ofstream) mein khola
        ofstream file(fileName);
        // Agar file open nahi ho saki to error dikhao
        if (!file.is_open()) {
            cout << "[Error] Could not open " << fileName << " for saving!\n";
            return;
        }
        // Har customer pointer par loop chalaya
        for (Customer* c : customers) {
            // Arrow operator (->) se toFileString() call karke file mein likha
            file << c->toFileString() << endl;
        }
        // File band kar di
        file.close();
    }

    // ---------------- CUSTOMER RECORD CRUD ----------------

    // Naya customer record add karne ka function (Create)
    void addCustomer() {
        int id;
        string name, email, phone, address;

        // User se Customer ID li
        cout << "\nEnter Customer ID: ";
        cin >> id;

        // Loop laga kar check kiya ke ye ID pehle se to maujood nahi hai
        for (Customer* c : customers) {
            if (c->getId() == id) {
                cout << "[Error] Customer ID already exists!\n";
                return;
            }
        }

        // cin ke baad getline use karne se pehle pichla Enter (newline) clear kiya
        cin.ignore();
        // Spaces ke sath poora naam aur baqi details input li
        cout << "Enter Full Name  : ";
        getline(cin, name);
        cout << "Enter Email      : ";
        getline(cin, email);
        cout << "Enter Phone      : ";
        getline(cin, phone);
        cout << "Enter Address    : ";
        getline(cin, address);

        // 'new' se dynamically Customer object bana kar vector mein add kiya
        customers.push_back(new Customer(id, name, email, phone, address));
        // Foran file mein bhi save kar diya
        saveToFile();
        cout << "\n[Success] Customer added & saved to customers.txt!\n";
    }

    // Sare customer records table ki shakal mein dikhane ka function (Read)
    void showAllCustomers() const {
        printLine('=');
        cout << "                     CUSTOMER RECORDS\n";
        printLine('=');
        // Agar list khali ho to message dikha kar wapas nikal jao
        if (customers.empty()) {
            cout << "No customer records found.\n";
            return;
        }
        // Table ke column headings print kiye
        cout << left << setw(6) << "ID"
             << setw(18) << "Name"
             << setw(22) << "Email"
             << setw(14) << "Phone"
             << setw(20) << "Address" << endl;
        printLine('-');
        // Loop ke zariye har customer ki row print ki
        for (const Customer* c : customers) {
            c->displayProfile();
        }
        printLine('-');
        // Total customers ki ginti print ki
        cout << "Total Customers: " << customers.size() << endl;
    }

    // Maujooda customer record edit karne ka function (Update)
    void updateCustomer() {
        // Pehle sare records dikhaye taake user ID dekh sake
        showAllCustomers();
        if (customers.empty()) return;

        int id;
        cout << "\nEnter Customer ID to Update: ";
        cin >> id;

        // Loop laga kar ID dhoondi
        for (Customer* c : customers) {
            if (c->getId() == id) {
                string name, email, phone, address;
                // Newline buffer saaf kiya
                cin.ignore();
                cout << "Enter New Name    : ";
                getline(cin, name);
                cout << "Enter New Email   : ";
                getline(cin, email);
                cout << "Enter New Phone   : ";
                getline(cin, phone);
                cout << "Enter New Address : ";
                getline(cin, address);

                // Setters ke zariye purana data update kiya
                c->setName(name);
                c->setEmail(email);
                c->setPhone(phone);
                c->setAddress(address);

                // Updated data file mein save kiya
                saveToFile();
                cout << "\n[Success] Customer updated & saved to customers.txt!\n";
                return;
            }
        }
        // Agar ID na mili ho
        cout << "[Error] Customer ID not found!\n";
    }

    // Customer record delete karne ka function (Delete)
    void deleteCustomer() {
        // Pehle sare records dikhaye taake user ID dekh sake
        showAllCustomers();
        if (customers.empty()) return;

        int id;
        cout << "\nEnter Customer ID to Delete: ";
        cin >> id;

        // Index ke sath loop chalaya taake vector se erase kar sakein
        for (size_t i = 0; i < customers.size(); i++) {
            if (customers[i]->getId() == id) {
                // Pehle heap memory se us object ko delete kiya (memory free ki)
                delete customers[i];
                // Phir vector list se us pointer ko hata diya
                customers.erase(customers.begin() + i);
                // Updated list file mein save kar di
                saveToFile();
                cout << "\n[Success] Customer deleted & customers.txt updated!\n";
                return;
            }
        }
        // Agar ID na mili ho
        cout << "[Error] Customer ID not found!\n";
    }
};

// ============================================================
//                         MAIN FUNCTION
// ============================================================

int main() {
    // CustomerManager ka object banaya (constructor khud file load kar lega)
    CustomerManager manager;

    // Dynamic Memory Allocation + Polymorphism:
    // Parent pointer (User*) mein child object (Admin) ka address store kiya
    User* admin = new Admin(100, "Salik", "admin@store.com", "Management");

    int choice;
    // do-while loop: jab tak user 0 na dabaye menu chalta rahega
    do {
        // Polymorphism ke zariye Admin ka displayMenu() call hoga
        admin->displayMenu();
        cout << "Enter choice: ";
        cin >> choice;

        // User ki choice ke hisab se matching function chalega
        switch (choice) {
            case 1: manager.addCustomer(); break;
            case 2: manager.showAllCustomers(); break;
            case 3: manager.updateCustomer(); break;
            case 4: manager.deleteCustomer(); break;
            case 5: admin->displayProfile(); break;

            // Pending modules: Miss ko dikhane ke liye ke ye next phase mein add karne hain
            case 6:
                cout << "\n[Pending] Manage Products Module abhi implement nahi hua (Next Phase).\n";
                break;
            case 7:
                cout << "\n[Pending] Manage Orders & Billing abhi implement nahi hua (Next Phase).\n";
                break;
            case 8:
                cout << "\n[Pending] Sales Reports & Analytics abhi implement nahi hua (Next Phase).\n";
                break;

            // Exit karne se pehle data save kiya
            case 0:
                manager.saveToFile();
                cout << "\nData saved to customers.txt. Exiting...\n";
                break;

            // Agar user 0 se 8 ke ilawa koi ghalat number dabaye
            default:
                cout << "\n[Error] Invalid choice! Please try again.\n";
        }
        cout << endl;
    } while (choice != 0);

    // Program khatam hone se pehle Admin object ki dynamic memory free ki
    delete admin;
    // Program successfully khatam
    return 0;
}