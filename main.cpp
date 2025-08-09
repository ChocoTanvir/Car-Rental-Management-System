//#include <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// ------------------ Template Function for Display ------------------
template <typename T>
void showList(const vector<T>& list) {
    for (const auto& item : list)
        item.display();
}

// ------------------------ Person Class (Abstract) ------------------
class Person {
protected:
    string name, phone;
public:
    Person(string n = "", string p = "") : name(n), phone(p) {}
    virtual void display() const = 0; // Pure virtual
    string getName() const { return name; }
    string getPhone() const { return phone; }
};

// ------------------------ Car Class ------------------------
class Car {
public:
    string id, brand, model;
    float rentPerDay;
    bool available;

    Car(string i, string b, string m, float r, bool a = true)
        : id(i), brand(b), model(m), rentPerDay(r), available(a) {}

    Car() = default;

    void display() const {
        cout << left << setw(10) << id
             << setw(15) << brand
             << setw(15) << model
             << setw(12) << rentPerDay
             << setw(10) << (available ? "Yes" : "No") << endl;
    }
};

// --------------------- Customer Class (Derived) ----------------------
class Customer : public Person {
public:
    vector<pair<string, int>> rentedCars; // carID + rental days

    Customer(string n = "", string p = "") : Person(n, p) {}

    void display() const override {
        cout << "Name: " << name << " | Phone: " << phone << endl;
        if (rentedCars.empty()) {
            cout << "No cars rented." << endl;
            return;
        }
        cout << left << setw(10) << "CarID" << setw(10) << "Days" << setw(15) << "Cost" << endl;
        for (auto& rc : rentedCars) {
            cout << setw(10) << rc.first
                 << setw(10) << rc.second
                 << setw(15) << "[Calculate on return]" << endl;
        }
    }
};

// ------------------ CarRentalSystem Class ------------------
class CarRentalSystem {
    vector<Car> cars;
    vector<Customer> customers;

public:
    void loadData();
    void saveData();

    void mainMenu();
    void adminPanel();
    void userPanel();

    void addCar();
    void removeCar();
    void displayCars();

    void registerCustomer();
    void rentCar();
    void returnCar();
    void listCustomers();

    float calculateCost(const string& carID, int days);
    void printReceipt(const Customer& customer, const string& carID, int days, float cost);
};

// --------------------- File Loading -------------------------
void CarRentalSystem::loadData() {
    cars.clear();
    ifstream fin("cars.csv");
    string line;
    getline(fin, line); // Skip header
    while (getline(fin, line)) {
        stringstream ss(line);
        string id, brand, model, rentStr, availStr;
        getline(ss, id, ','); getline(ss, brand, ','); getline(ss, model, ',');
        getline(ss, rentStr, ','); getline(ss, availStr, ',');
        if (id.empty()) continue;
        float rent = stof(rentStr);
        bool avail = (availStr == "1");
        cars.emplace_back(id, brand, model, rent, avail);
    }
    fin.close();

    customers.clear();
    ifstream cinfile("customers.csv");
    getline(cinfile, line); // Skip header
    while (getline(cinfile, line)) {
        stringstream ss(line);
        string name, phone, carEntry;
        getline(ss, name, ','); getline(ss, phone, ',');
        if (name.empty()) continue;
        Customer cust(name, phone);
        while (getline(ss, carEntry, ',')) {
            stringstream carSS(carEntry);
            string carID, daysStr;
            if (getline(carSS, carID, ':') && getline(carSS, daysStr, ':')) {
                int days = stoi(daysStr);
                cust.rentedCars.emplace_back(carID, days);
            }
        }
        customers.push_back(cust);
    }
    cinfile.close();
}

// --------------------- File Saving --------------------------
void CarRentalSystem::saveData() {
    ofstream fout("cars.csv");
    fout << "id,brand,model,rentPerDay,available\n";
    for (auto& car : cars) {
        fout << car.id << "," << car.brand << "," << car.model << ","
             << car.rentPerDay << "," << (car.available ? "1" : "0") << "\n";
    }
    fout.close();

    ofstream coutfile("customers.csv");
    coutfile << "name,phone,rentedCars\n";
    for (auto& cust : customers) {
        coutfile << cust.getName() << "," << cust.getPhone();
        for (auto& rc : cust.rentedCars) {
            coutfile << "," << rc.first << ":" << rc.second;
        }
        coutfile << "\n";
    }
    coutfile.close();
}

// ------------------- Receipt Function ------------------------
void CarRentalSystem::printReceipt(const Customer& customer, const string& carID, int days, float cost) {
    cout << "\n===== RENTAL RECEIPT =====\n";
    cout << "Customer Name: " << customer.getName() << endl;
    cout << "Phone Number : " << customer.getPhone() << endl;
    cout << "Car ID       : " << carID << endl;
    cout << "Days Rented  : " << days << endl;
    cout << "Total Cost   : $" << fixed << setprecision(2) << cost << endl;
    cout << "==========================\n";
}

// ---------------------- Rent Car ----------------------------
void CarRentalSystem::rentCar() {
    string name, phone;
    cout << "Enter Your Name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Phone: "; cin >> phone;
    Customer* cust = nullptr;
    for (auto& c : customers) {
        if (c.getName() == name && c.getPhone() == phone) {
            cust = &c;
            break;
        }
    }
    if (!cust) { cout << "Customer not registered.\n"; return; }
    displayCars();
    string cid; int days;
    cout << "Enter Car ID to Rent: "; cin >> cid;
    cout << "Enter number of rental days: "; cin >> days;
    if (days <= 0) { cout << "Invalid number of days.\n"; return; }
    for (auto& car : cars) {
        if (car.id == cid && car.available) {
            car.available = false;
            cust->rentedCars.emplace_back(cid, days);
            saveData();
            float cost = calculateCost(cid, days);
            cout << "Car rented successfully for " << days << " days.\n";
            cout << "Estimated Cost: " << cost << "\n";
            printReceipt(*cust, cid, days, cost);
            return;
        }
    }
    cout << "Car not available or not found.\n";
}

// -------------------- Return Car ----------------------------
void CarRentalSystem::returnCar() {
    string name, phone;
    cout << "Enter Your Name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Phone: "; cin >> phone;
    Customer* cust = nullptr;
    for (auto& c : customers) {
        if (c.getName() == name && c.getPhone() == phone) {
            cust = &c;
            break;
        }
    }
    if (!cust) {
        cout << "Customer not found.\n";
        return;
    }
    if (cust->rentedCars.empty()) {
        cout << "You have no rented cars.\n";
        return;
    }
    cout << "Your rented cars:\n";
    cout << left << setw(10) << "CarID" << setw(10) << "Days" << setw(15) << "Cost" << endl;
    for (auto& rc : cust->rentedCars) {
        cout << setw(10) << rc.first
             << setw(10) << rc.second
             << setw(15) << calculateCost(rc.first, rc.second) << endl;
    }
    cout << "Enter Car ID to Return: ";
    string cid;
    cin >> cid;
    for (auto& car : cars) {
        if (car.id == cid) {
            car.available = true;
            auto it = find_if(cust->rentedCars.begin(), cust->rentedCars.end(),
                              [&](const pair<string, int>& p) { return p.first == cid; });
            if (it != cust->rentedCars.end()) {
                cout << "Total rental cost: " << calculateCost(cid, it->second) << endl;
                cust->rentedCars.erase(it);
                saveData();
                cout << "Car returned.\n";
                return;
            }
        }
    }
    cout << "Invalid Car ID.\n";
}

// ------------------- View Customers -------------------------
void CarRentalSystem::listCustomers() {
    showList(customers);
}

// ---------------- Calculate rental cost ---------------------
float CarRentalSystem::calculateCost(const string& carID, int days) {
    for (auto& car : cars) {
        if (car.id == carID) {
            return car.rentPerDay * days;
        }
    }
    return 0.0f;
}

// -------------------- Display Cars --------------------------
void CarRentalSystem::displayCars() {
    cout << left << setw(10) << "ID"
         << setw(15) << "Brand"
         << setw(15) << "Model"
         << setw(12) << "Rate"
         << setw(10) << "Available" << endl;
    showList(cars);
}

// ------------------- Admin Panel ----------------------------
void CarRentalSystem::adminPanel() {
    string username, password;
    cout << "Enter Admin Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    if (username != "Tanvir" || password != "021107") {
        cout << "Access Denied!\n";
        return;
    }
    int choice;
    do {
        cout << "\n--- Admin Panel ---\n";
        cout << "1. Add Car\n2. Remove Car\n3. Display Cars\n4. View Customers\n0. Logout\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: addCar(); break;
            case 2: removeCar(); break;
            case 3: displayCars(); break;
            case 4: listCustomers(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

// ------------------- User Panel -----------------------------
void CarRentalSystem::userPanel() {
    int choice;
    do {
        cout << "\n--- User Panel ---\n";
        cout << "1. Register\n2. Rent Car\n3. Return Car\n4. Display Cars\n0. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: registerCustomer(); break;
            case 2: rentCar(); break;
            case 3: returnCar(); break;
            case 4: displayCars(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

// ----------------- Register Customer ------------------------
void CarRentalSystem::registerCustomer() {
    string name, phone;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Phone: ";
    cin >> phone;
    customers.emplace_back(name, phone);
    saveData();
    cout << "Customer registered.\n";
}

// -------------------- Add Car ------------------------------
void CarRentalSystem::addCar() {
    string id, brand, model;
    float rent;
    cout << "Enter Car ID: ";
    cin >> id;
    cout << "Enter Brand: ";
    cin >> brand;
    cout << "Enter Model: ";
    cin >> model;
    cout << "Enter Rent Per Day: ";
    cin >> rent;
    cars.emplace_back(id, brand, model, rent, true);
    saveData();
    cout << "Car added successfully.\n";
}

// -------------------- Remove Car ----------------------------
void CarRentalSystem::removeCar() {
    string id;
    cout << "Enter Car ID to remove: ";
    cin >> id;
    for (auto it = cars.begin(); it != cars.end(); ++it) {
        if (it->id == id) {
            cars.erase(it);
            saveData();
            cout << "Car removed.\n";
            return;
        }
    }
    cout << "Car not found.\n";
}

// -------------------- Main Menu -----------------------------
void CarRentalSystem::mainMenu() {
    loadData();
    int choice;
    do {
        cout << "\n====== Car Rental Management System ======\n";
        cout << "1. Admin Panel\n2. User Panel\n0. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: adminPanel(); break;
            case 2: userPanel(); break;
            case 0: cout << "Thank you for using the system.\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

// ------------------------ MAIN ------------------------------
int main() {
    CarRentalSystem crs;
    crs.mainMenu();
    return 0;
}
