#include <iostream>
#include <vector>
#include <limits>
#include <fstream>
#include <algorithm>
#include "customer.h"
#include "product.h"
#include "bill.h"

using namespace std;

// Global vectors to store data
vector<Customer> customers;
vector<Product> products;
int nextCustomerId = 1;
int nextProductId = 1;
int nextBillId = 1;

// Function declarations
void displayMenu();
void addCustomer();
void viewCustomers();
void addProduct();
void viewProducts();
void createBill();
void clearScreen();
void saveData();
void loadData();

int main() {
    loadData();
    int choice;
    
    while (true) {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        clearScreen();
        
        switch (choice) {
            case 1:
                addCustomer();
                break;
            case 2:
                viewCustomers();
                break;
            case 3:
                addProduct();
                break;
            case 4:
                viewProducts();
                break;
            case 5:
                createBill();
                break;
            case 6:
                saveData();
                cout << "Thank you for using the billing system!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        
        cout << "\nPress Enter to continue...";
        cin.get();
        clearScreen();
    }
    
    return 0;
}

void displayMenu() {
    cout << "\n=== Customer Billing System ===" << endl;
    cout << "1. Add Customer" << endl;
    cout << "2. View Customers" << endl;
    cout << "3. Add Product" << endl;
    cout << "4. View Products" << endl;
    cout << "5. Create Bill" << endl;
    cout << "6. Exit" << endl;
}

void addCustomer() {
    string name, phone, email;
    
    cout << "Enter customer details:" << endl;
    cout << "Name: ";
    getline(cin, name);
    cout << "Phone: ";
    getline(cin, phone);
    cout << "Email: ";
    getline(cin, email);
    
    Customer customer(nextCustomerId++, name, phone, email);
    customers.push_back(customer);
    
    cout << "\nCustomer added successfully!" << endl;
}

void viewCustomers() {
    if (customers.empty()) {
        cout << "No customers found!" << endl;
        return;
    }
    
    cout << "\nCustomer List:" << endl;
    cout << std::setw(5) << "ID" << " | "
         << std::setw(20) << "Name" << " | "
         << std::setw(15) << "Phone" << " | "
         << std::setw(25) << "Email" << " | "
         << std::setw(10) << "Total" << endl;
    cout << string(80, '-') << endl;
    
    for (const auto& customer : customers) {
        customer.display();
    }
}

void addProduct() {
    string name;
    double price;
    int stock;
    
    cout << "Enter product details:" << endl;
    cout << "Name: ";
    getline(cin, name);
    cout << "Price: ";
    cin >> price;
    cout << "Initial stock: ";
    cin >> stock;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    Product product(nextProductId++, name, price, stock);
    products.push_back(product);
    
    cout << "\nProduct added successfully!" << endl;
}

void viewProducts() {
    if (products.empty()) {
        cout << "No products found!" << endl;
        return;
    }
    
    cout << "\nProduct List:" << endl;
    cout << std::setw(5) << "ID" << " | "
         << std::setw(20) << "Name" << " | "
         << std::setw(10) << "Price" << " | "
         << std::setw(6) << "Stock" << endl;
    cout << string(50, '-') << endl;
    
    for (const auto& product : products) {
        product.display();
    }
}

void createBill() {
    int customerId;
    cout << "Enter customer ID: ";
    cin >> customerId;
    
    // Find customer
    auto customerIt = find_if(customers.begin(), customers.end(),
                            [customerId](const Customer& c) { return c.getId() == customerId; });
    
    if (customerIt == customers.end()) {
        cout << "Customer not found!" << endl;
        return;
    }
    
    Bill bill(nextBillId++, customerId);
    
    while (true) {
        viewProducts();
        
        int productId, quantity;
        cout << "\nEnter product ID (0 to finish): ";
        cin >> productId;
        
        if (productId == 0) break;
        
        auto productIt = find_if(products.begin(), products.end(),
                               [productId](const Product& p) { return p.getId() == productId; });
        
        if (productIt == products.end()) {
            cout << "Product not found!" << endl;
            continue;
        }
        
        cout << "Enter quantity: ";
        cin >> quantity;
        
        if (quantity <= 0 || quantity > productIt->getStock()) {
            cout << "Invalid quantity!" << endl;
            continue;
        }
        
        // Update stock
        productIt->updateStock(-quantity);
        bill.addItem(*productIt, quantity);
    }
    
    double discount;
    cout << "\nEnter discount amount: ";
    cin >> discount;
    bill.setDiscount(discount);
    
    bill.generateInvoice();
    
    // Update customer's total purchases
    customerIt->addPurchase(bill.getTotal());
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void saveData() {
    // Save customers
    ofstream custFile("data/customers.txt");
    for (const auto& customer : customers) {
        custFile << customer.getId() << "|"
                << customer.getName() << "|"
                << customer.getPhone() << "|"
                << customer.getEmail() << "|"
                << customer.getTotalPurchases() << endl;
    }
    custFile.close();
    
    // Save products
    ofstream prodFile("data/products.txt");
    for (const auto& product : products) {
        prodFile << product.getId() << "|"
                << product.getName() << "|"
                << product.getPrice() << "|"
                << product.getStock() << endl;
    }
    prodFile.close();
}

void loadData() {
    // Create data directory if it doesn't exist
    system("mkdir data 2> nul");
    
    // Load customers
    ifstream custFile("data/customers.txt");
    if (custFile.is_open()) {
        string line;
        while (getline(custFile, line)) {
            size_t pos = 0;
            vector<string> tokens;
            string token;
            while ((pos = line.find("|")) != string::npos) {
                token = line.substr(0, pos);
                tokens.push_back(token);
                line.erase(0, pos + 1);
            }
            tokens.push_back(line);
            
            if (tokens.size() == 5) {
                int id = stoi(tokens[0]);
                Customer customer(id, tokens[1], tokens[2], tokens[3]);
                customer.addPurchase(stod(tokens[4]));
                customers.push_back(customer);
                nextCustomerId = max(nextCustomerId, id + 1);
            }
        }
        custFile.close();
    }
    
    // Load products
    ifstream prodFile("data/products.txt");
    if (prodFile.is_open()) {
        string line;
        while (getline(prodFile, line)) {
            size_t pos = 0;
            vector<string> tokens;
            string token;
            while ((pos = line.find("|")) != string::npos) {
                token = line.substr(0, pos);
                tokens.push_back(token);
                line.erase(0, pos + 1);
            }
            tokens.push_back(line);
            
            if (tokens.size() == 4) {
                int id = stoi(tokens[0]);
                Product product(id, tokens[1], stod(tokens[2]), stoi(tokens[3]));
                products.push_back(product);
                nextProductId = max(nextProductId, id + 1);
            }
        }
        prodFile.close();
    }
} 