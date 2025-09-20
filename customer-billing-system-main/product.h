#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>
#include <iomanip>

class Product {
private:
    int productId;
    std::string name;
    double price;
    int stock;

public:
    // Constructors
    Product() : productId(0), price(0.0), stock(0) {}
    Product(int id, const std::string& n, double p, int s)
        : productId(id), name(n), price(p), stock(s) {}

    // Getters
    int getId() const { return productId; }
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    // Setters
    void setId(int id) { productId = id; }
    void setName(const std::string& n) { name = n; }
    void setPrice(double p) { price = p; }
    void setStock(int s) { stock = s; }

    // Update stock
    bool updateStock(int quantity) {
        if (stock + quantity >= 0) {
            stock += quantity;
            return true;
        }
        return false;
    }

    // Display product details
    void display() const {
        std::cout << std::setw(5) << productId << " | "
                  << std::setw(20) << name << " | "
                  << std::setw(10) << std::fixed << std::setprecision(2) << price << " | "
                  << std::setw(6) << stock << std::endl;
    }
};

#endif // PRODUCT_H 