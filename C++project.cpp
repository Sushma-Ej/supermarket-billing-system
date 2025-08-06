#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <chrono>
#include <ctime>
#include <iomanip>

using namespace std;

class User
{
public:
    string username;
    string password;

    User(const string &u, const string &p) : username(u), password(p) {}
};

class Product
{
public:
    string name;
    int id;
    double price;
    int quantity;

    Product(string n, int i, double p, int q) : name(n), id(i), price(p), quantity(q) {}
};

class Supermarket
{
private:
    string uname;
    string currentDate;
    vector<Product> products;
    vector<pair<int, int>> cart; // Pair of product ID and quantity
    vector<User> users;

public:
    Supermarket()
    {
        // Add some sample users for demonstration purposes
        users.push_back(User("admin", "admin123"));
        users.push_back(User("user1", "pass1"));
        // You can add more users as needed
    }

    bool authenticateUser(const string &username, const string &password)
    {
        auto iter = find_if(users.begin(), users.end(),
                            [username, password](const User &u)
                            {
                                return u.username == username && u.password == password;
                            });

        return iter != users.end();
    }

    void addNewUser(const string &newUsername, const string &newPassword)
    {
        auto iter = find_if(users.begin(), users.end(),
                            [newUsername](const User &u)
                            {
                                return u.username == newUsername;
                            });

        if (iter == users.end())
        {
            // User not found, add a new one
            users.push_back(User(newUsername, newPassword));
            cout << "New user added successfully." << endl;
        }
        else
        {
            // User with the same username already exists
            cout << "User with username " << newUsername << " already exists. Cannot add a duplicate user." << endl;
        }
    }

    void setCustomerInfo(const string &name)
    {
        uname = name;
        auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
        currentDate = ctime(&now);
    }

    void loadProductsFromFile(const string &filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "Failed to open the product file." << endl;
            return;
        }

        string line;
        while (getline(file, line))
        {
            int id, quantity;
            double price;
            string name;

            istringstream iss(line);
            if (iss >> id >> name >> price >> quantity)
            {
                Product product(name, id, price, quantity);
                products.push_back(product);
            }
        }

        file.close();
    }

    void listProducts()
    {
        cout << "Available Products:\n";
        cout << "ID\tName\tPrice\tQuantity\n";
        for (const Product &product : products)
        {
            cout << product.id << "\t" << product.name << "\t" << product.price << "\t" << product.quantity << endl;
        }
    }

    void generateBill()
    {
        double totalBill = 0.0;
        cout << "Bill for Customer: " << uname << "\tDate: " << currentDate << "\n";
        cout << "ID\tName\tPrice\tQuantity\tSelected\tTotal\n";

        for (const pair<int, int> &cartItem : cart)
        {
            int cartItemId = cartItem.first;
            int cartItemQuantity = cartItem.second;

            for (Product &product : products)
            {
                if (product.id == cartItemId)
                {
                    int availableQuantity = product.quantity;

                    if (cartItemQuantity > availableQuantity)
                    {
                        cout << "Insufficient quantity for product " << product.id << ": " << product.name << endl;
                        break;
                    }

                    double itemTotal = product.price * cartItemQuantity;
                    totalBill += itemTotal;
                    cout << product.id << "\t" << product.name << "\t" << product.price << "\t" << product.quantity
                         << "\t\t" << cartItemQuantity << "\t\t" << itemTotal << endl;
                    break;
                }
            }
        }
        cout << "Total Bill: " << totalBill << endl;
    }

    void addToCart(int productId, int quantity)
    {
        auto iter = find_if(products.begin(), products.end(),
                            [productId](const Product &p)
                            { return p.id == productId; });

        if (iter != products.end())
        {
            iter->quantity -= quantity;
        }
        for (const Product &product : products)
        {
            if (product.id == productId)
            {
                cart.push_back(make_pair(productId, quantity));
                cout << "Added " << quantity << " of " << product.name << " to the cart." << endl;
                return;
            }
        }
        cout << "Product with ID " << productId << " not found." << endl;
    }

    void removeFromCart(int productId, int quantity)
    {

        auto iter = cart.begin();
        while (iter != cart.end())
        {
            if (iter->first == productId)
            {
                if (iter->second >= quantity)
                {
                    iter->second -= quantity;
                    cout << "Removed " << quantity << " of product with ID " << productId << " from the cart." << endl;
                    if (iter->second == 0)
                    {
                        cart.erase(iter);
                        cout << "Product with ID " << productId << " is no longer in the cart." << endl;
                    }
                    return;
                }
                else
                {
                    cout << "The cart does not contain enough quantity for product with ID " << productId << "." << endl;
                    return;
                }
            }
            ++iter;
        }
        cout << "Product with ID " << productId << " not found in the cart." << endl;
    }

    void changePrice(int productId, double newPrice)
    {
        auto iter = find_if(products.begin(), products.end(),
                            [productId](const Product &p)
                            { return p.id == productId; });

        if (iter != products.end())
        {
            iter->price = newPrice;
            cout << "Price of product with ID " << productId << " changed to " << newPrice << endl;
        }
        else
        {
            cout << "Product with ID " << productId << " not found." << endl;
        }
    }

    void changeQuantity(int productId, int newQuantity)
    {
        auto iter = find_if(products.begin(), products.end(),
                            [productId](const Product &p)
                            { return p.id == productId; });

        if (iter != products.end())
        {
            iter->quantity = newQuantity;
            cout << "Quantity of product with ID " << productId << " changed to " << newQuantity << endl;
        }
        else
        {
            cout << "Product with ID " << productId << " not found." << endl;
        }
    }

    void addNewItem(int id, const string &name, double price, int quantity)
    {
        // Check if the product with the given ID already exists
        auto iter = find_if(products.begin(), products.end(),
                            [id](const Product &p)
                            { return p.id == id; });

        if (iter == products.end())
        {
            // Product not found, add a new one
            // Product not found, add a new one
            Product newItem(name, id, price, quantity);
            products.push_back(newItem);
            cout << "New item added successfully." << endl;
        }
        else
        {
            // Product with the same ID already exists
            cout << "Product with ID " << id << " already exists. Cannot add a duplicate item." << endl;
        }
    }
};

int main()
{
    Supermarket supermarket;
    supermarket.loadProductsFromFile("products.txt");

    string username, password;
    double newPrice;
    int choice;
    int productId;
    int quantity, newQuantity;
    string productName = "teststring";
    // string customerName;
    char k;

    do
    {
        cout << "a.Authenticate User\n";
        cout << "b. Add New User\n";
        cout << "c.EXIT\n";
        cout << "Enter your choice: ";
        cin >> k;

        switch (k)
        {
        case 'a':
            cout << "Enter Username: ";
            cin >> username;
            cout << "Enter Password: ";
            cin >> password;
            if (supermarket.authenticateUser(username, password))
            {

                // cout << "Enter Customer Name: ";
                // getline(cin, customerName);

                supermarket.setCustomerInfo(username);
                do
                {
                    cout << "\nSupermarket Billing System:\n";
                    cout << "1. List Products\n";
                    cout << "2. Add Product to Cart\n";
                    cout << "3. Remove Product from Cart\n";
                    cout << "4. Change price of Product\n";
                    cout << "5. Change Quantity of Product\n";
                    cout << "6. Add New Item\n";
                    cout << "7. Generate Bill\n";
                    cout << "8. Exit\n";
                    cout << "Enter your choice: ";
                    cin >> choice;

                    switch (choice)
                    {
                    case 1:
                        supermarket.listProducts();
                        break;

                    case 2:
                        cout << "Enter the product ID to add to your cart: ";
                        cin >> productId;
                        cout << "Enter the quantity to add to your cart: ";
                        cin >> quantity;
                        supermarket.addToCart(productId, quantity);
                        break;

                    case 3:
                        cout << "Enter the product ID to remove from your cart: ";
                        cin >> productId;
                        cout << "Enter the quantity to remove from your cart: ";
                        cin >> quantity;
                        supermarket.removeFromCart(productId, quantity);
                        break;
                    case 4:
                        cout << "Enter the product ID to change the price: ";
                        cin >> productId;
                        cout << "Enter the new price: ";
                        cin >> newPrice;
                        supermarket.changePrice(productId, newPrice);
                        break;
                    case 5:
                        cout << "Enter the product ID to change the quantity: ";
                        cin >> productId;
                        cout << "Enter the new quantity: ";
                        cin >> newQuantity;
                        supermarket.changeQuantity(productId, newQuantity);
                        break;
                    case 6:
                        cout << "Enter the new product details:\n";
                        cout << "ID: ";
                        cin >> productId;
                        cout << "Name: ";
                        cin.ignore(); // Clear the newline character from the buffer
                        getline(cin, productName);
                        cout << "Price: ";
                        cin >> newPrice;
                        cout << "Quantity: ";
                        cin >> quantity;

                        supermarket.addNewItem(productId, productName, newPrice, quantity);
                        break;
                    case 7:
                        supermarket.generateBill();
                        break;

                    case 8:
                        cout << "Thank you for using the Supermarket Billing System. Goodbye!" << endl;
                        break;

                    default:
                        cout << "Invalid choice. Please try again." << endl;
                    }
                } while (choice != 8);
            }
            else
            {
                cout << "Authentication failed. Exiting the Supermarket Billing System." << endl;
            }
            break;
        case 'b':
        {
            string newUsername, newPassword;

            cout << "Enter New Username: ";
            cin >> newUsername;
            cout << "Enter New Password: ";
            cin >> newPassword;

            supermarket.addNewUser(newUsername, newPassword);
            break;
        }
        break;
        case 'c':
            break;
        default:
            cout << "Error";
        }
    } while (k != 'c');
    return 0;
}