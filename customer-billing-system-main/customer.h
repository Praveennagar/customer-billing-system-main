#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>
#include <iomanip>

class Customer {
private:
    int customerId;
    std::string name;
    std::string phone;
    std::string email;
    double totalPurchases;

public:
    // Constructors
    Customer() : customerId(0), totalPurchases(0.0) {}
    Customer(int id, const std::string& n, const std::string& p, const std::string& e)
        : customerId(id), name(n), phone(p), email(e), totalPurchases(0.0) {}

    // Getters
    int getId() const { return customerId; }
    std::string getName() const { return name; }
    std::string getPhone() const { return phone; }
    std::string getEmail() const { return email; }
    double getTotalPurchases() const { return totalPurchases; }

    // Setters
    void setId(int id) { customerId = id; }
    void setName(const std::string& n) { name = n; }
    void setPhone(const std::string& p) { phone = p; }
    void setEmail(const std::string& e) { email = e; }

    // Update total purchases
    void addPurchase(double amount) {
        totalPurchases += amount;
    }

    // Display customer details
    void display() const {
        std::cout << std::setw(5) << customerId << " | "
                  << std::setw(20) << name << " | "
                  << std::setw(15) << phone << " | "
                  << std::setw(25) << email << " | "
                  << std::setw(10) << std::fixed << std::setprecision(2) << totalPurchases << std::endl;
    }
};

#endif // CUSTOMER_H 