# 🛒 Point of Sale (POS) System — Qt + C++

> A fully functional GUI-based Point of Sale system built with C++ and the Qt Framework, featuring real-time inventory management, order processing, and sales reporting.

![Platform](https://img.shields.io/badge/Platform-Qt%20Framework-brightgreen)
![Language](https://img.shields.io/badge/Language-C++-blue)
![Database](https://img.shields.io/badge/Database-Microsoft%20Access-orange)
![Course](https://img.shields.io/badge/Course-Object%20Oriented%20Programming-purple)
![University](https://img.shields.io/badge/University-NUST-red)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

---

## 📌 Overview

This project is a fully functional **Point of Sale (POS) system** developed as a semester project for the Object-Oriented Programming (CS212) course at NUST SEECS. Built using **C++** and the **Qt Framework** for the GUI, with **Microsoft Access** as the backend database, the system simulates a real-world retail management solution for small to medium-sized businesses.

---

## ✨ Features

- 🔍 **Product Search** — quickly locate items using keywords
- ➕ **Product Management** — add, update, and delete products from inventory
- 🧾 **Order Processing** — create and manage customer orders in real time
- 💳 **Payment Handling** — calculate totals, apply discounts, and finalize transactions
- 📦 **Inventory Tracking** — automatic stock updates after every transaction
- 📊 **Sales Reports** — generate detailed reports highlighting trends and inventory levels
- 🏪 **Supplier Management** — maintain supplier records linked to product entries

---

## 🛠️ Tools & Technologies

| Tool | Purpose |
|---|---|
| **C++** | Core programming language |
| **Qt Framework** | GUI design and event-driven programming |
| **Microsoft Access (.accdb)** | Backend database for products, orders, and transactions |
| **Qt Designer** | UI layout design for all windows |
| **OOP Principles** | Encapsulation, Inheritance, Polymorphism |

---

## 🏗️ System Architecture

```
┌─────────────────────────────┐
│        Qt GUI Layer         │
│  MainWindow / AddProduct /  │
│  AddSupplier / Receipt      │
└────────────┬────────────────┘
             │
             ▼
┌─────────────────────────────┐
│      Business Logic         │
│  Order Processing / Search  │
│  Payment / Inventory Update │
└────────────┬────────────────┘
             │
             ▼
┌─────────────────────────────┐
│    Microsoft Access DB      │
│  Products / Orders / Sales  │
└─────────────────────────────┘
```

---

## 📁 Repository Structure

```
POS-System-Qt-Cpp/
├── source/
│   ├── main.cpp                  # Application entry point
│   ├── mainwindow.cpp/.h/.ui     # Main POS window
│   ├── addproduct.cpp/.h/.ui     # Add/manage products
│   ├── addsupplier.cpp/.h/.ui    # Supplier management
│   ├── receipt.cpp/.h/.ui        # Receipt generation
│   └── HaschPOS.pro              # Qt project file
├── database/
│   └── pos_database.accdb        # Microsoft Access database
├── report/
│   └── project_report.docx       # Full project report
├── media/
│   └── (screenshots / demo video)
└── README.md
```

---

## 🚀 How to Run

1. Install **Qt Creator** from https://www.qt.io/download
2. Clone this repository
3. Open `HaschPOS.pro` in Qt Creator
4. Make sure Microsoft Access database driver is configured
5. Build and Run the project

---

## 👥 Team

| Name | Roll No |
|---|---|
| Ahmed Shabbir Choudhary | 465206 |
| Abdul Rafay Hashmi | 454144 |

---

## 🏫 Course Information

- **Course:** Object Oriented Programming (CS212)
- **Instructor:** Dr. Sadiq Amin Khan
- **Lab Instructor:** Syed Zain Ul Hassan
- **University:** NUST SEECS, Islamabad
- **Semester:** Fall 2024

---

## 🔮 Future Enhancements

- Add multi-store synchronization support
- Integrate online payment gateway
- Migrate database to MySQL or PostgreSQL for scalability
- Add user authentication and role-based access control
