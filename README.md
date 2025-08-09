# 🚗 Car Rental Management System – C++ Console Project

A **console-based Car Rental Management System** built in C++ using Object-Oriented Programming principles and CSV file storage. The system allows an admin to manage cars and customers, while users can register, rent, and return cars.

---

## 📋 Features

### 🔐 Admin Panel (Login Required)
- Add new cars to inventory
- Remove cars from inventory
- View full car list
- View all customer data

**Admin Credentials:**
- Username: `Tanvir`
- Password: `021107`

### 👤 User Panel
- Register as a new customer
- View available cars
- Rent a car (specify number of days)
- Return a rented car and view cost

---

## 🛠️ Technical Details

- Language: **C++**
- UI: **Console-based (menu-driven)**
- File Storage: **CSV format** (`cars.csv`, `customers.csv`)
- Data Structures: `vector`, `pair`, `fstream`, `string`

---

## 🧾 CSV Files Required

### 📁 `cars.csv`

Contains all car inventory.

**Header:**
```csv
id,brand,model,rentPerDay,available
