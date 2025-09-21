#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// =================== Клас Product ===================
class Product {
private:
    string name;
    double price;
    int quantity;
    string code;
    string manufacturer;

public:
    Product(string n, double p, int q, string c, string m)
        : name(n), price(p), quantity(q), code(c), manufacturer(m) {}

    string getCode() { return code; }
    double getPrice() { return price; } // <<< Додайте цей рядок
    void setPrice(double p) { price = p; }
    void reduceQuantity(int q) { quantity -= q; }
    void increaseQuantity(int q) { quantity += q; }
    void applyDiscount(double percent) { price *= (1 - percent / 100); }

    void getInfo() {
        cout << "Product: " << name << ", Price: " << price
             << ", Quantity: " << quantity << ", Code: " << code
             << ", Manufacturer: " << manufacturer << endl;
    }
};

// =================== Клас Category ===================
class Category {
private:
    string name;
    string description;
    vector<Product> products;
    string code;
    int popularity;

public:
    Category(string n, string d, string c)
        : name(n), description(d), code(c), popularity(0) {}

    void addProduct(Product p) { products.push_back(p); }
    void removeProduct(string code) {
        products.erase(
            remove_if(products.begin(), products.end(),
                      [code](Product &p) { return p.getCode() == code; }),
            products.end());
    }

    void getProducts() {
        for (auto &p : products) p.getInfo();
    }

    void getInfo() {
        cout << "Category: " << name << ", Description: " << description
             << ", Popularity: " << popularity << endl;
    }
};

// =================== Клас OrderItem ===================
class OrderItem {
private:
    Product product;
    int quantity;
    double discount;

public:
    OrderItem(Product p, int q) : product(p), quantity(q), discount(0) {}

    void applyDiscount(double percent) { discount = percent; }
    void increaseQuantity(int q) { quantity += q; }
    void reduceQuantity(int q) { quantity -= q; }

    double calculateTotal() {
        double total = product.getPrice() * quantity;
        return total * (1 - discount / 100);
    }

    void getInfo() {
        product.getInfo();
        cout << "Quantity: " << quantity << ", Discount: " << discount
             << "%, Total: " << calculateTotal() << endl;
    }
};

// =================== Клас Order ===================
class Order {
private:
    string orderNumber;
    string date;
    vector<OrderItem> items;
    string status;

public:
    Order(string num, string d) : orderNumber(num), date(d), status("Pending") {}

    void addItem(OrderItem item) { items.push_back(item); }
    void removeItem(int index) { if(index < items.size()) items.erase(items.begin() + index); }

    double calculateTotal() {
        double total = 0;
        for (auto &item : items) total += item.calculateTotal();
        return total;
    }

    void updateStatus(string s) { status = s; }

    void getInfo() {
        cout << "Order Number: " << orderNumber << ", Date: " << date
             << ", Status: " << status << ", Total: " << calculateTotal() << endl;
        for (auto &item : items) item.getInfo();
    }
};

// =================== Клас Customer ===================
class Customer {
private:
    string name;
    string email;
    string phone;
    string address;
    vector<Order> orderHistory;

public:
    Customer(string n, string e, string ph, string ad)
        : name(n), email(e), phone(ph), address(ad) {}

    void addOrder(Order o) { orderHistory.push_back(o); }
    void getOrderHistory() { for(auto &o : orderHistory) o.getInfo(); }

    void getInfo() {
        cout << "Customer: " << name << ", Email: " << email
             << ", Phone: " << phone << ", Address: " << address << endl;
    }
};

// =================== Клас Cart ===================
class Cart {
private:
    Customer customer;
    vector<OrderItem> items;

public:
    Cart(Customer c) : customer(c) {}

    void addProduct(OrderItem item) { items.push_back(item); }
    void removeProduct(int index) { if(index < items.size()) items.erase(items.begin() + index); }

    double calculateTotal() {
        double total = 0;
        for(auto &item : items) total += item.calculateTotal();
        return total;
    }

    void checkout() {
        cout << "Checkout for customer: "; customer.getInfo();
        cout << "Total Amount: " << calculateTotal() << endl;
    }
};

// =================== Клас Payment ===================
class Payment {
private:
    double amount;
    string date;
    string method;
    string status;
    string transactionNumber;

public:
    Payment(double a, string d, string m)
        : amount(a), date(d), method(m), status("Pending") {}

    void processPayment() { status = "Completed"; }
    void refund() { status = "Refunded"; }

    void getInfo() {
        cout << "Payment: " << amount << ", Date: " << date
             << ", Method: " << method << ", Status: " << status << endl;
    }
};

// =================== Клас Invoice ===================
class Invoice {
private:
    string number;
    Order order;
    string date;
    double amount;
    string paymentStatus;

public:
    Invoice(string n, Order o, string d)
        : number(n), order(o), date(d), amount(o.calculateTotal()), paymentStatus("Unpaid") {}

    void generate() { cout << "Invoice generated: " << number << endl; }
    void send() { cout << "Invoice sent to customer." << endl; }
    void updateStatus(string s) { paymentStatus = s; }

    void getInfo() {
        cout << "Invoice: " << number << ", Date: " << date
             << ", Amount: " << amount << ", Payment Status: " << paymentStatus << endl;
    }
};

// =================== Клас Discount ===================
class Discount {
private:
    string code;
    double percent;

public:
    Discount(string c, double p) : code(c), percent(p) {}

    void applyToProduct(Product &p) { p.applyDiscount(percent); }
    void applyToCart(Cart &c) { /* логіка */ }

    void getInfo() { cout << "Discount Code: " << code << ", Percent: " << percent << "%" << endl; }
};

// =================== Клас Employee ===================
class Employee {
private:
    string name;
    string position;
    string email;
    string phone;
    double salary;

public:
    Employee(string n, string pos, string e, string ph, double s)
        : name(n), position(pos), email(e), phone(ph), salary(s) {}

    void getInfo() {
        cout << "Employee: " << name << ", Position: " << position
             << ", Email: " << email << ", Phone: " << phone
             << ", Salary: " << salary << endl;
    }
};

// =================== Клас Supplier ===================
class Supplier {
private:
    string companyName;
    string contact;
    vector<Product> products;
    int rating;
    string country;

public:
    Supplier(string cn, string c, string co, int r)
        : companyName(cn), contact(c), country(co), rating(r) {}

    void getInfo() {
        cout << "Supplier: " << companyName << ", Contact: " << contact
             << ", Country: " << country << ", Rating: " << rating << endl;
    }
};

// =================== Клас Store ===================
class Store {
private:
    string name;
    string address;
    string contact;
    vector<Product> catalog;
    vector<Employee> employees;

public:
    Store(string n, string a, string c) : name(n), address(a), contact(c) {}

    void addEmployee(Employee e) { employees.push_back(e); }
    void addProduct(Product p) { catalog.push_back(p); }

    void getInfo() {
        cout << "Store: " << name << ", Address: " << address << ", Contact: " << contact << endl;
    }
};

// =================== Клас Inventory ===================
class Inventory {
private:
    vector<Product> products;

public:
    void addProduct(Product p) { products.push_back(p); }
    void updateQuantity(string code, int quantity) {
        for(auto &p : products) {
            if(p.getCode() == code) p.increaseQuantity(quantity);
        }
    }
};

// =================== Клас Report ===================
class Report {
private:
    string type;
    string date;

public:
    Report(string t, string d) : type(t), date(d) {}
    void generate() { cout << "Report generated: " << type << ", Date: " << date << endl; }
};

// =================== Головний клас SystemManager ===================
class SystemManager {
private:
    vector<Store> stores;
    vector<Customer> customers;

public:
    void addStore(Store s) { stores.push_back(s); }
    void addCustomer(Customer c) { customers.push_back(c); }

    void getInfo() {
        cout << "System Manager Info:" << endl;
        cout << "Stores: " << stores.size() << ", Customers: " << customers.size() << endl;
    }
};

// =================== Головна функція ===================
int main() {
    Product phone("iPhone 14", 1200, 10, "P001", "Apple");
    Product laptop("Dell XPS", 1500, 5, "P002", "Dell");

    Category electronics("Electronics", "Phones and laptops", "C001");
    electronics.addProduct(phone);
    electronics.addProduct(laptop);
    electronics.getProducts();

    Customer customer("Artem", "artem@example.com", "+380123456789", "Kyiv, Ukraine");
    Order order("O001", "20-09-2025");
    order.addItem(OrderItem(phone, 2));

    customer.addOrder(order);
    customer.getOrderHistory();

    Cart cart(customer);
    cart.addProduct(OrderItem(laptop, 1));
    cart.checkout();

    return 0;
}
