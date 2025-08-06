# Supermarket Billing System

This is a C++ console application for managing a simple supermarket billing system. It allows users to authenticate, manage products, add items to a cart, and generate bills.

## Features
- User authentication (admin and regular users)
- Add new users
- List available products (loaded from `products.txt`)
- Add/remove products to/from a shopping cart
- Change product price and quantity
- Add new products
- Generate and display a bill for the customer

## Files
- **C++project.cpp**: Main source code for the application.
- **products.txt**: List of products (ID, Name, Price, Quantity) loaded at startup.


## How to Run
1. Make sure you have a C++ compiler (like g++, clang++) installed.
2. Compile the code:
   ```sh
   g++ -o C++project.exe C++project.cpp
   ```
3. Run the program:
   ```sh
   ./C++project.exe
   ```

## Usage
- On startup, you can authenticate as an existing user or add a new user.
- After login, you can:
  - List products
  - Add/remove products to/from your cart
  - Change product price/quantity (admin)
  - Add new products
  - Generate a bill
- Products are loaded from `products.txt` in the format:
  ```
  <ID> <Name> <Price> <Quantity>
  ```
  Example:
  ```
  1 Milk 80 50
  2 Bread 45 30
  ```

## Example Products (from products.txt)
| ID | Name     | Price | Quantity |
|----|----------|-------|----------|
| 1  | Milk     | 80    | 50       |
| 2  | Bread    | 45    | 30       |
| 3  | Eggs     | 110   | 40       |
| ...| ...      | ...   | ...      |

## Notes
- The program is for educational/demo purposes and does not persist user/product changes between runs (except for new users added during a session).

