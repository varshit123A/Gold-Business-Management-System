#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <ctime>
#include <sstream>
using namespace std;

// Utility to get current year
int getCurrentYear() {
    time_t t = time(0);
    struct tm * now = localtime(&t);
    return (now->tm_year + 1900);
}

// Base Class
class Person {
protected:
    string name;
    string phone;
public:
    Person() { cout << "[Constructor] Person default constructor called.\n"; }
    Person(string n, string p) : name(n), phone(p) {
        cout << "[Constructor] Person parameterized constructor called.\n";
    }
    virtual ~Person() { cout << "[Destructor] Person destroyed.\n"; }

    virtual void displayInfo() const {
        cout << "Name: " << name << ", Phone: " << phone << endl;
    }
};

// Derived Class
class Customer : public Person {
    int customerID;
    int purchaseCount;
    bool isElite;
    vector<string> purchaseHistory;
public:
    Customer() : customerID(0), purchaseCount(0), isElite(false) {
        cout << "[Constructor] Customer default constructor called.\n";
    }
    Customer(int id, string n, string p) : Person(n, p), customerID(id), purchaseCount(0), isElite(false) {
        cout << "[Constructor] Customer parameterized constructor called.\n";
    }
    ~Customer() {
        cout << "[Destructor] Customer ID " << customerID << " destroyed.\n";
    }

    // Function Overloading: Overloaded addPurchase
    void addPurchase(const string& detail) {
        purchaseHistory.push_back(detail);
        purchaseCount++;
        if (purchaseCount > 5) {
            isElite = true;
        }
    }
    void addPurchase(const string& detail, int count) { // overload for bulk purchases
        for (int i = 0; i < count; ++i) {
            purchaseHistory.push_back(detail);
            purchaseCount++;
        }
        if (purchaseCount > 5) {
            isElite = true;
        }
    }

    bool getIsElite() const { return isElite; }
    int getID() const { return customerID; }
    string getName() const { return name; }

    void displayInfo() const override { // Overriding base class method
        Person::displayInfo();
        cout << "Customer ID: " << customerID << ", Purchases: " << purchaseCount
             << ", Status: " << (isElite ? "Elite (5% discount)" : "Regular") << endl;
        cout << "--- Purchase History ---" << endl;
        for (const auto& ph : purchaseHistory) {
            cout << ph << endl;
        }
    }
};

// Inventory Class
class GoldInventory {
    float goldStockGrams;
    float pricePerGram;
public:
    GoldInventory(float stock = 0.0, float price = 6000.0) : goldStockGrams(stock), pricePerGram(price) {
        cout << "[Constructor] GoldInventory initialized.\n";
    }
    ~GoldInventory() {
        cout << "[Destructor] GoldInventory destroyed.\n";
    }

    void addGold(float grams) {
        goldStockGrams += grams;
    }

    void updatePrice(float price) {
        pricePerGram = price;
    }

    bool sellGold(float grams) {
        if (grams > goldStockGrams) return false;
        goldStockGrams -= grams;
        return true;
    }

    float getPricePerGram() const { return pricePerGram; }
    float getStock() const { return goldStockGrams; }

    void showInventory() const {
        cout << fixed << setprecision(2);
        cout << "\nCurrent Inventory: " << goldStockGrams << " grams" << endl;
        cout << "Current Price per Gram: Rs. " << pricePerGram << endl;
    }
};

// Transaction Class
class Transaction {
    int transactionID;
    int customerID;
    float gramsSold;
    float totalPrice;
    string itemDetail;
    int year;
    float discountApplied;
public:
    Transaction(int tid, int cid, float grams, float rate, bool isElite, const string& detail)
        : transactionID(tid), customerID(cid), gramsSold(grams), year(getCurrentYear()), itemDetail(detail) {

        totalPrice = grams * rate;
        if (isElite) {
            discountApplied = totalPrice * 0.05f;
            totalPrice *= 0.95f;
        } else {
            discountApplied = 0.0f;
        }
        cout << "[Constructor] Transaction created.\n";
    }

    ~Transaction() {
        cout << "[Destructor] Transaction ID " << transactionID << " destroyed.\n";
    }

    void showTransaction() const {
        cout << fixed << setprecision(2);
        cout << "Transaction ID: " << transactionID
             << ", Customer ID: " << customerID
             << ", Gold Sold: " << gramsSold << "g"
             << ", Discount: Rs. " << discountApplied
             << ", Total Price: Rs. " << totalPrice
             << ", Year: " << year << endl;
        cout << "Item Detail: " << itemDetail << endl;
    }

    int getCustomerID() const { return customerID; }
    int getYear() const { return year; }
};

// Main Management System
class GoldBusinessSystem {
    vector<Customer> customers;
    vector<Transaction> transactions;
    GoldInventory inventory;
    int customerCounter = 1;
    int transactionCounter = 1;

public:
    GoldBusinessSystem() {
        cout << "[Constructor] GoldBusinessSystem started.\n";
    }
    ~GoldBusinessSystem() {
        cout << "[Destructor] GoldBusinessSystem shutting down.\n";
    }

    void addCustomer() {
        string name, phone;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter phone: ";
        getline(cin, phone);
        customers.emplace_back(customerCounter++, name, phone);
        cout << "Customer added successfully!\n";
    }

    Customer* findCustomer(int id) {
        for (auto& cust : customers) {
            if (cust.getID() == id) return &cust;
        }
        return nullptr;
    }

    void sellGold() {
        int cid;
        float grams;
        string itemDetail;

        cout << "Enter Customer ID: ";
        cin >> cid;
        Customer* cust = findCustomer(cid);
        if (!cust) {
            cout << "Customer not found!\n";
            return;
        }

        cout << "Enter grams to sell: ";
        cin >> grams;
        cin.ignore();
        cout << "Enter item detail (e.g., Ring, Necklace): ";
        getline(cin, itemDetail);

        if (!inventory.sellGold(grams)) {
            cout << "Not enough gold in inventory!\n";
            return;
        }

        float price = inventory.getPricePerGram();
        Transaction t(transactionCounter++, cid, grams, price, cust->getIsElite(), itemDetail);
        transactions.push_back(t);

        stringstream ss;
        ss << "Purchased: " << grams << "g, Item: " << itemDetail << ", Price: Rs. " << fixed << setprecision(2) << grams * price;
        cust->addPurchase(ss.str());

        cout << "Transaction successful!\n";
    }

    void addGoldStock() {
        float grams;
        cout << "Enter gold in grams to add: ";
        cin >> grams;
        inventory.addGold(grams);
        cout << "Stock updated.\n";
    }

    void updateGoldPrice() {
        float price;
        cout << "Enter new price per gram: ";
        cin >> price;
        inventory.updatePrice(price);
        cout << "Price updated.\n";
    }

    void viewInventory() const {
        inventory.showInventory();
    }

    void viewCustomers() const {
        for (const auto& cust : customers) {
            cout << "------------------------\n";
            cust.displayInfo();
        }
    }

    void viewTransactions() const {
        for (const auto& trans : transactions) {
            cout << "------------------------\n";
            trans.showTransaction();
        }
    }

    void generateEliteReport() const {
        cout << "\n=== Elite Customers Report ===\n";
        for (const auto& cust : customers) {
            if (cust.getIsElite()) {
                cust.displayInfo();
                cout << "------------------------\n";
            }
        }
    }

    void run() {
        int choice;
        do {
            cout << "\n===== Gold Business Management =====" << endl;
            cout << "1. Add Customer" << endl;
            cout << "2. Add Gold to Inventory" << endl;
            cout << "3. Update Gold Price" << endl;
            cout << "4. Sell Gold" << endl;
            cout << "5. View Inventory" << endl;
            cout << "6. View Customers" << endl;
            cout << "7. View Transactions" << endl;
            cout << "8. View Elite Customers" << endl;
            cout << "0. Exit" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addCustomer(); break;
                case 2: addGoldStock(); break;
                case 3: updateGoldPrice(); break;
                case 4: sellGold(); break;
                case 5: viewInventory(); break;
                case 6: viewCustomers(); break;
                case 7: viewTransactions(); break;
                case 8: generateEliteReport(); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice.\n"; break;
            }
        } while (choice != 0);
    }
};

int main() {
    GoldBusinessSystem system;
    system.run();
    return 0;
}
