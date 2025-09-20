#ifndef BILL_H
#define BILL_H

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <ctime>
#include "product.h"

struct BillItem {
    Product product;
    int quantity;
    double totalPrice;

    BillItem(const Product& p, int q) : product(p), quantity(q) {
        totalPrice = product.getPrice() * quantity;
    }
};

class Bill {
private:
    int billId;
    int customerId;
    std::vector<BillItem> items;
    double subtotal;
    double tax;
    double discount;
    double total;
    std::string date;

    void calculateTotals() {
        subtotal = 0;
        for (const auto& item : items) {
            subtotal += item.totalPrice;
        }
        tax = subtotal * 0.18; // 18% GST
        total = subtotal + tax - discount;
    }

public:
    Bill(int bid, int cid) : billId(bid), customerId(cid), subtotal(0), tax(0), discount(0), total(0) {
        // Get current date
        time_t now = time(0);
        date = ctime(&now);
        date = date.substr(0, date.length() - 1); // Remove newline
    }

    void addItem(const Product& product, int quantity) {
        items.emplace_back(product, quantity);
        calculateTotals();
    }

    void setDiscount(double d) {
        discount = d;
        calculateTotals();
    }

    double getTotal() const { return total; }

    void generateInvoice() const {
        std::cout << "\n=================== INVOICE ===================" << std::endl;
        std::cout << "Bill ID: " << billId << std::endl;
        std::cout << "Customer ID: " << customerId << std::endl;
        std::cout << "Date: " << date << std::endl;
        std::cout << "\nItems:" << std::endl;
        std::cout << std::setw(5) << "ID" << " | "
                  << std::setw(20) << "Product" << " | "
                  << std::setw(10) << "Price" << " | "
                  << std::setw(8) << "Qty" << " | "
                  << std::setw(10) << "Total" << std::endl;
        std::cout << std::string(60, '-') << std::endl;

        for (const auto& item : items) {
            std::cout << std::setw(5) << item.product.getId() << " | "
                      << std::setw(20) << item.product.getName() << " | "
                      << std::setw(10) << std::fixed << std::setprecision(2) << item.product.getPrice() << " | "
                      << std::setw(8) << item.quantity << " | "
                      << std::setw(10) << item.totalPrice << std::endl;
        }

        std::cout << std::string(60, '-') << std::endl;
        std::cout << std::setw(45) << "Subtotal: " << std::setw(10) << subtotal << std::endl;
        std::cout << std::setw(45) << "Tax (18%): " << std::setw(10) << tax << std::endl;
        std::cout << std::setw(45) << "Discount: " << std::setw(10) << discount << std::endl;
        std::cout << std::setw(45) << "Total: " << std::setw(10) << total << std::endl;
        std::cout << "=============================================" << std::endl;
    }
};

#endif // BILL_H 