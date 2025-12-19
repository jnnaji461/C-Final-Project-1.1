/*
Program name: Medical Store Management.cpp
Author: Judith Nnaji
Date: 12/18/2025
Purpose:A comprehensive pharmacy management solution that handles inventory tracking,
sales processing, user authentication, and expiry monitoring. Demonstrates
C++ OOP concepts including inheritance, polymorphism, and STL containers
for efficient medical store operations management.
*/

#pragma warning(disable: 4996)

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <iomanip>
#include <algorithm>
using namespace std;

// ==============================
// ENUMERATIONS
// ==============================
enum class UserRole { ADMIN, PHARMACIST, CASHIER };
enum class MedicineCategory { TABLET, SYRUP, INJECTION, OINTMENT, CAPSULE, DROPS, INHALER, OTHER };
enum class PaymentType { CASH, CARD, INSURANCE, ONLINE };

// ==============================
// DATE HELPER CLASS
// ==============================
class Date {
private:
    int day, month, year;

public:
    Date(int d = 1, int m = 1, int y = 2025) : day(d), month(m), year(y) { validate(); }
    Date(const string& dateStr) {
        sscanf(dateStr.c_str(), "%d/%d/%d", &day, &month, &year);
        validate();
    }

    void validate() {
        if (month < 1 || month > 12) month = 1;
        if (day < 1 || day > 31) day = 1;
    }

    string toString() const {
        return (day < 10 ? "0" : "") + to_string(day) + "/" +
            (month < 10 ? "0" : "") + to_string(month) + "/" +
            to_string(year);
    }

    bool isExpired() const {
        // Simple expiration check
        return year < 2025;
    }
};

// ==============================
// MEDICINE CLASS
// ==============================
class Medicine {
private:
    string medicineID, name, manufacturer, batchNumber, description;
    MedicineCategory category;
    double price;
    int quantity, reorderLevel;
    Date expiryDate;

public:
    Medicine(string id, string n, string manu, MedicineCategory cat, double p, int qty, Date exp, string batch, int reorder = 10, string desc = "")
        : medicineID(id), name(n), manufacturer(manu), category(cat), price(p), quantity(qty),
        expiryDate(exp), batchNumber(batch), reorderLevel(reorder), description(desc) {
    }

    // Getters
    string getID() const { return medicineID; }
    string getName() const { return name; }
    string getManufacturer() const { return manufacturer; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    Date getExpiryDate() const { return expiryDate; }
    bool needsReorder() const { return quantity <= reorderLevel; }
    bool isExpired() const { return expiryDate.isExpired(); }

    // Setters
    void setPrice(double p) { price = p; }
    void setQuantity(int q) { quantity = q; }
    void addStock(int amount) { quantity += amount; }
    bool removeStock(int amount) {
        if (amount > quantity) return false;
        quantity -= amount;
        return true;
    }

    void display() const {
        string catStr;
        switch (category) {
        case MedicineCategory::TABLET: catStr = "Tablet"; break;
        case MedicineCategory::SYRUP: catStr = "Syrup"; break;
        case MedicineCategory::INJECTION: catStr = "Injection"; break;
        case MedicineCategory::OINTMENT: catStr = "Ointment"; break;
        case MedicineCategory::CAPSULE: catStr = "Capsule"; break;
        case MedicineCategory::DROPS: catStr = "Drops"; break;
        case MedicineCategory::INHALER: catStr = "Inhaler"; break;
        default: catStr = "Other"; break;
        }

        cout << "\n===================================" << endl;
        cout << "ID: " << medicineID << endl;
        cout << "Name: " << name << endl;
        cout << "Manufacturer: " << manufacturer << endl;
        cout << "Category: " << catStr << endl;
        cout << "Price: $" << fixed << setprecision(2) << price << endl;
        cout << "Quantity: " << quantity << " units" << endl;
        cout << "Expiry: " << expiryDate.toString() << endl;
        cout << "Batch: " << batchNumber << endl;
        if (!description.empty()) cout << "Description: " << description << endl;
        if (needsReorder()) cout << "LOW STOCK - REORDER NEEDED" << endl;
        if (isExpired()) cout << "EXPIRED" << endl;
        cout << "===================================" << endl;
    }
};

// ==============================
// SALE ITEM CLASS
// ==============================
class SaleItem {
private:
    string medicineID, medicineName;
    int quantity;
    double unitPrice, discount;

public:
    SaleItem(string medID, string medName, int qty, double price, double disc = 0.0)
        : medicineID(medID), medicineName(medName), quantity(qty), unitPrice(price), discount(disc) {
    }

    double getSubtotal() const {
        double subtotal = quantity * unitPrice;
        return subtotal - (subtotal * discount / 100.0);
    }

    void display() const {
        cout << left << setw(15) << medicineID
            << setw(20) << medicineName
            << setw(8) << quantity
            << "$" << setw(8) << fixed << setprecision(2) << unitPrice
            << setw(8) << discount << "%"
            << "$" << setw(10) << getSubtotal() << endl;
    }
};

// ==============================
// SALE CLASS
// ==============================
class Sale {
private:
    string saleID, customerName, cashierID;
    Date saleDate;
    PaymentType paymentMethod;
    vector<SaleItem> items;
    double totalAmount;

public:
    Sale(string id, Date date, string custName, string cashier, PaymentType pm)
        : saleID(id), saleDate(date), customerName(custName), cashierID(cashier),
        paymentMethod(pm), totalAmount(0.0) {
    }

    void addItem(const SaleItem& item) {
        items.push_back(item);
        totalAmount += item.getSubtotal();
    }

    double calculateTax() const { return totalAmount * 0.08; }
    double calculateTotal() const { return totalAmount + calculateTax(); }

    void generateReceipt() const {
        cout << "\n=========================================" << endl;
        cout << "        MEDICAL STORE RECEIPT" << endl;
        cout << "=========================================" << endl;
        cout << "Sale ID: " << saleID << endl;
        cout << "Date: " << saleDate.toString() << endl;
        cout << "Customer: " << customerName << endl;
        cout << "Cashier: " << cashierID << endl;
        cout << "-----------------------------------------" << endl;

        cout << left << setw(15) << "Medicine ID"
            << setw(20) << "Name"
            << setw(8) << "Qty"
            << setw(10) << "Price"
            << setw(10) << "Disc%"
            << setw(10) << "Subtotal" << endl;
        cout << "-----------------------------------------" << endl;

        for (const auto& item : items) {
            item.display();
        }

        cout << "-----------------------------------------" << endl;
        cout << "Subtotal: $" << fixed << setprecision(2) << totalAmount << endl;
        cout << "Tax (8%): $" << calculateTax() << endl;
        cout << "TOTAL: $" << calculateTotal() << endl;

        string pmStr;
        switch (paymentMethod) {
        case PaymentType::CASH: pmStr = "Cash"; break;
        case PaymentType::CARD: pmStr = "Card"; break;
        case PaymentType::INSURANCE: pmStr = "Insurance"; break;
        case PaymentType::ONLINE: pmStr = "Online"; break;
        }
        cout << "Payment: " << pmStr << endl;
        cout << "=========================================" << endl;
    }
};

// ==============================
// USER CLASS (ABSTRACT)
// ==============================
class User {
protected:
    string userID, name, password;
    UserRole role;

public:
    User(string id, string n, string pwd, UserRole r)
        : userID(id), name(n), password(pwd), role(r) {
    }

    virtual ~User() = default;
    virtual void displayMenu() = 0;

    bool authenticate(const string& pwd) const {
        return password == pwd;
    }

    string getUserID() const { return userID; }
    string getName() const { return name; }
    UserRole getRole() const { return role; }
};

// ==============================
// DERIVED USER CLASSES
// ==============================
class Admin : public User {
public:
    Admin(string id, string n, string pwd)
        : User(id, n, pwd, UserRole::ADMIN) {
    }

    void displayMenu() override {
        cout << "\n-----------------------------------------" << endl;
        cout << "          ADMINISTRATOR MENU" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "1. View All Users" << endl;
        cout << "2. View System Reports" << endl;
        cout << "3. View All Medicines" << endl;
        cout << "4. View All Sales" << endl;
        cout << "5. View Expiry Alerts" << endl;
        cout << "6. Logout" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "Enter your choice: ";
    }
};

class Pharmacist : public User {
public:
    Pharmacist(string id, string n, string pwd)
        : User(id, n, pwd, UserRole::PHARMACIST) {
    }

    void displayMenu() override {
        cout << "\n-----------------------------------------" << endl;
        cout << "          PHARMACIST MENU" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "1. View Inventory" << endl;
        cout << "2. Add New Medicine" << endl;
        cout << "3. Search Medicine" << endl;
        cout << "4. Process Sale" << endl;
        cout << "5. View Expiry Alerts" << endl;
        cout << "6. Logout" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "Enter your choice: ";
    }
};

class Cashier : public User {
public:
    Cashier(string id, string n, string pwd)
        : User(id, n, pwd, UserRole::CASHIER) {
    }

    void displayMenu() override {
        cout << "\n-----------------------------------------" << endl;
        cout << "            CASHIER MENU" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "1. Process New Sale" << endl;
        cout << "2. Search Medicine" << endl;
        cout << "3. Logout" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "Enter your choice: ";
    }
};

// ==============================
// MAIN MEDICALSTORE CLASS
// ==============================
class MedicalStore {
private:
    map<string, unique_ptr<Medicine>> medicines;
    map<string, unique_ptr<User>> users;
    vector<unique_ptr<Sale>> sales;
    User* currentUser;

public:
    MedicalStore() : currentUser(nullptr) {
        cout << "\n=========================================" << endl;
        cout << "  MEDICAL STORE MANAGEMENT SYSTEM v1.1" << endl;
        cout << "         M08 Final Project" << endl;
        cout << "         Student: Judith Nnaji" << endl;
        cout << "=========================================" << endl;

        initializeUsers();
        initializeMedicines();
    }

    void initializeUsers() {
        users["admin1"] = make_unique<Admin>("admin1", "System Admin", "admin123");
        users["pharm1"] = make_unique<Pharmacist>("pharm1", "Dr. Sarah Johnson", "pharm123");
        users["cash1"] = make_unique<Cashier>("cash1", "John Cashier", "cash123");

        cout << "System initialized successfully!" << endl;
    }

    void initializeMedicines() {
        medicines["MED101"] = make_unique<Medicine>("MED101", "Paracetamol", "GSK",
            MedicineCategory::TABLET, 5.99, 100, Date("31/12/2025"), "BATCH001", 10,
            "Pain reliever and fever reducer");

        medicines["MED102"] = make_unique<Medicine>("MED102", "Aspirin", "GSK",
            MedicineCategory::TABLET, 7.99, 300, Date("18/09/2030"), "3456", 2,
            "Pain reliever and fever reducer tablet, 325mg");
    }

    void showMainMenu() {
        cout << "\n=========================================" << endl;
        cout << "        MEDICAL STORE MAIN MENU" << endl;
        cout << "=========================================" << endl;
        cout << "1. Login" << endl;
        cout << "2. Exit" << endl;
        cout << "=========================================" << endl;
        cout << "Enter your choice: ";
    }

    bool login() {
        string userID, password;

        cout << "\n=========================================" << endl;
        cout << "         MEDICAL STORE LOGIN" << endl;
        cout << "=========================================" << endl;

        cout << "User ID: ";
        cin >> userID;
        cout << "Password: ";
        cin >> password;

        transform(userID.begin(), userID.end(), userID.begin(), ::tolower);

        auto it = users.find(userID);
        if (it != users.end() && it->second->authenticate(password)) {
            currentUser = it->second.get();
            cout << "\nLogin successful! Welcome, " << currentUser->getName() << "!" << endl;
            return true;
        }

        cout << "\nLogin failed! Invalid credentials." << endl;
        return false;
    }

    void run() {
        while (true) {
            showMainMenu();
            int choice;
            cin >> choice;

            if (choice == 1) {
                // Login
                if (login()) {
                    // User logged in successfully, show their menu
                    userSession();
                }
                else {
                    cout << "\nPress Enter to return to main menu...";
                    cin.ignore();
                    cin.get();
                }
            }
            else if (choice == 2) {
                // Exit
                cout << "\nExiting system. Goodbye!" << endl;
                break;
            }
            else {
                cout << "Invalid choice! Please enter 1 or 2." << endl;
            }
        }
    }

    void userSession() {
        while (currentUser != nullptr) {
            currentUser->displayMenu();
            int choice;
            cin >> choice;

            bool userWantsToLogout = handleUserChoice(choice);

            if (userWantsToLogout) {
                cout << "\nLogging out " << currentUser->getName() << "..." << endl;
                currentUser = nullptr;
                cout << "Returning to main menu..." << endl;
                break;
            }
        }
    }

    bool handleUserChoice(int choice) {
        UserRole role = currentUser->getRole();

        switch (role) {
        case UserRole::ADMIN:
            return handleAdminChoice(choice);
        case UserRole::PHARMACIST:
            return handlePharmacistChoice(choice);
        case UserRole::CASHIER:
            return handleCashierChoice(choice);
        }
        return false;
    }

    bool handleAdminChoice(int choice) {
        switch (choice) {
        case 1: manageUsers(); break;
        case 2: viewReports(); break;
        case 3: viewAllMedicines(); break;
        case 4: viewAllSales(); break;
        case 5: viewExpiryAlerts(); break;
        case 6: return true;  // Logout
        default: cout << "Invalid choice!" << endl;
        }
        return false;
    }

    bool handlePharmacistChoice(int choice) {
        switch (choice) {
        case 1: viewInventory(); break;
        case 2: addMedicine(); break;
        case 3: searchMedicine(); break;
        case 4: processSale(); break;
        case 5: viewExpiryAlerts(); break;
        case 6: return true;  // Logout
        default: cout << "Invalid choice!" << endl;
        }
        return false;
    }

    bool handleCashierChoice(int choice) {
        switch (choice) {
        case 1: processSale(); break;
        case 2: searchMedicine(); break;
        case 3: return true;  // Logout
        default: cout << "Invalid choice!" << endl;
        }
        return false;
    }

    // ==============================
    // CORE METHODS (ALL WORKING)
    // ==============================
    void viewInventory() {
        cout << "\n=========================================" << endl;
        cout << "           INVENTORY LIST" << endl;
        cout << "=========================================" << endl;

        if (medicines.empty()) {
            cout << "No medicines in inventory!" << endl;
            return;
        }

        int count = 1;
        for (const auto& pair : medicines) {
            cout << "\n[" << count++ << "] ";
            pair.second->display();
        }
    }

    void addMedicine() {
        cout << "\n=========================================" << endl;
        cout << "          ADD NEW MEDICINE" << endl;
        cout << "=========================================" << endl;

        string id = "MED" + to_string(medicines.size() + 101);
        string name, manufacturer, batch, desc;
        int category, quantity, reorder;
        double price;
        string expStr;

        cin.ignore();
        cout << "Medicine Name: ";
        getline(cin, name);
        cout << "Manufacturer: ";
        getline(cin, manufacturer);

        cout << "Category (0-Tablet,1-Syrup,2-Injection,3-Ointment,4-Capsule,5-Drops,6-Inhaler,7-Other): ";
        cin >> category;

        cout << "Price: $";
        cin >> price;

        cout << "Quantity: ";
        cin >> quantity;

        cout << "Expiry Date (DD/MM/YYYY): ";
        cin >> expStr;

        cout << "Batch Number: ";
        cin >> batch;

        cout << "Reorder Level: ";
        cin >> reorder;

        cin.ignore();
        cout << "Description (optional): ";
        getline(cin, desc);

        MedicineCategory medCat = static_cast<MedicineCategory>(category);
        medicines[id] = make_unique<Medicine>(id, name, manufacturer, medCat, price, quantity,
            Date(expStr), batch, reorder, desc);

        cout << "\nMedicine added successfully! ID: " << id << endl;
    }

    void searchMedicine() {
        cout << "\n=========================================" << endl;
        cout << "          SEARCH MEDICINE" << endl;
        cout << "=========================================" << endl;

        string searchTerm;
        cout << "Enter medicine name or ID to search: ";
        cin.ignore();
        getline(cin, searchTerm);

        vector<Medicine*> results;
        for (const auto& pair : medicines) {
            if (pair.second->getName().find(searchTerm) != string::npos ||
                pair.second->getID().find(searchTerm) != string::npos) {
                results.push_back(pair.second.get());
            }
        }

        if (results.empty()) {
            cout << "No medicines found!" << endl;
        }
        else {
            cout << "\nFound " << results.size() << " medicine(s):" << endl;
            for (int i = 0; i < results.size(); i++) {
                cout << "\n[" << (i + 1) << "] ";
                results[i]->display();
            }
        }
    }

    void processSale() {
        cout << "\n=========================================" << endl;
        cout << "           PROCESS SALE" << endl;
        cout << "=========================================" << endl;

        string saleID = "SALE" + to_string(sales.size() + 1);
        string customerName;
        int paymentChoice;

        cin.ignore();
        cout << "Customer Name: ";
        getline(cin, customerName);

        cout << "Payment Method (0-Cash, 1-Card, 2-Insurance, 3-Online): ";
        cin >> paymentChoice;

        Sale sale(saleID, Date(), customerName, currentUser->getUserID(),
            static_cast<PaymentType>(paymentChoice));

        char addMore = 'y';
        while (tolower(addMore) == 'y') {
            string medID;
            cout << "\nEnter Medicine ID: ";
            cin >> medID;

            auto it = medicines.find(medID);
            if (it == medicines.end()) {
                cout << "Medicine not found!" << endl;
                continue;
            }

            Medicine* med = it->second.get();
            med->display();

            int quantity;
            cout << "Enter quantity: ";
            cin >> quantity;

            if (quantity > med->getQuantity()) {
                cout << "Insufficient stock! Available: " << med->getQuantity() << endl;
                continue;
            }

            double discount = 0.0;
            cout << "Enter discount % (0 for none): ";
            cin >> discount;

            SaleItem item(medID, med->getName(), quantity, med->getPrice(), discount);
            sale.addItem(item);

            med->removeStock(quantity);

            cout << "Item added to sale." << endl;
            cout << "Add another item? (y/n): ";
            cin >> addMore;
        }

        sale.generateReceipt();
        sales.push_back(make_unique<Sale>(sale));
        cout << "\nSale completed successfully!" << endl;
    }

    void viewExpiryAlerts() {
        cout << "\n=========================================" << endl;
        cout << "           EXPIRY ALERTS" << endl;
        cout << "=========================================" << endl;

        int alertCount = 0;
        for (const auto& pair : medicines) {
            if (pair.second->isExpired()) {
                cout << "\nEXPIRED: ";
                pair.second->display();
                alertCount++;
            }
        }

        if (alertCount == 0) {
            cout << "No expiry alerts at this time." << endl;
        }
        else {
            cout << "\nTotal expired items: " << alertCount << endl;
        }
    }

    void manageUsers() {
        cout << "\n=========================================" << endl;
        cout << "           SYSTEM USERS" << endl;
        cout << "=========================================" << endl;

        cout << "Total users: " << users.size() << endl;
        for (const auto& pair : users) {
            cout << "\nUser ID: " << pair.first << endl;
            cout << "Name: " << pair.second->getName() << endl;
            cout << "Role: ";
            switch (pair.second->getRole()) {
            case UserRole::ADMIN: cout << "Administrator"; break;
            case UserRole::PHARMACIST: cout << "Pharmacist"; break;
            case UserRole::CASHIER: cout << "Cashier"; break;
            }
            cout << endl;
        }
    }

    void viewReports() {
        cout << "\n=========================================" << endl;
        cout << "         SYSTEM REPORTS" << endl;
        cout << "=========================================" << endl;

        double totalInventoryValue = 0;
        int totalMedicines = medicines.size();
        int lowStockCount = 0;
        int expiredCount = 0;

        for (const auto& pair : medicines) {
            totalInventoryValue += pair.second->getPrice() * pair.second->getQuantity();
            if (pair.second->needsReorder()) lowStockCount++;
            if (pair.second->isExpired()) expiredCount++;
        }

        cout << "Total Medicines: " << totalMedicines << endl;
        cout << "Total Inventory Value: $" << fixed << setprecision(2) << totalInventoryValue << endl;
        cout << "Low Stock Items: " << lowStockCount << endl;
        cout << "Expired Items: " << expiredCount << endl;
        cout << "Total Sales: " << sales.size() << endl;
    }

    void viewAllMedicines() {
        viewInventory();
    }

    void viewAllSales() {
        cout << "\n=========================================" << endl;
        cout << "          SALES HISTORY" << endl;
        cout << "=========================================" << endl;

        if (sales.empty()) {
            cout << "No sales recorded yet!" << endl;
            return;
        }

        cout << "Total sales: " << sales.size() << endl;
        for (int i = 0; i < sales.size(); i++) {
            cout << "\nSale #" << (i + 1) << " - Processed" << endl;
        }
    }
};

// ==============================
// MAIN FUNCTION
// ==============================
int main() {
    MedicalStore store;
    store.run();

    cout << "\n=========================================" << endl;
    cout << "  Thank you for using Medical Store" << endl;
    cout << "    Management System! Goodbye!" << endl;
    cout << "=========================================" << endl;

    return 0;
}