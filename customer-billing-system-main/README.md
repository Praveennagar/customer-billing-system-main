# Customer Billing System

A console-based Customer Billing System implemented in C++ that helps manage customer information, generate bills, and handle basic inventory.

## Features

- Customer Management
  - Add new customers
  - View customer details
  - Track purchase history
- Billing Operations
  - Create new bills
  - Calculate total with 18% GST
  - Apply discounts
  - Generate detailed invoice
- Inventory Management
  - Add/Update products
  - View available products
  - Automatic stock management
- Data Persistence
  - Save customer data
  - Save product data
  - Maintain transaction history

## How to Run

1. Make sure you have g++ compiler installed
2. Compile the program:
```bash
g++ main.cpp -o billing_system
```
3. Run the executable:
```bash
./billing_system
```

## Usage

1. Add Products (Option 3)
2. Add Customers (Option 1)
3. Create Bills (Option 5)
4. View Reports (Options 2 and 4)

## Technical Details

- Language: C++
- Data Structures: Vectors, Classes
- File Handling: Text-based storage
- OOP Concepts: Classes, Inheritance, Encapsulation 