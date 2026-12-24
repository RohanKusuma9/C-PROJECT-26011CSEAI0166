# C-PROJECT-26011CSEAI0166
# Order & Line-Item Invoice System

## What the Project Does
This C program models a customer order using nested structures (`struct Order` containing `struct Date`, `struct Customer`, and an array of `struct LineItem`). It takes order details and line items as input, calculates line totals, subtotal, tax (10%), and grand total using structure pointers, prints the formatted invoice to the console, and exports it to a text file (`invoice.txt`).

## How to Compile and Run

### Compile
```bash
gcc -Wall -Wextra -o project project.c
```

### Run
* **Windows:**
  ```powershell
  .\project.exe
  ```
* **Linux / macOS:**
  ```bash
  ./project
  ```

## Sample Input and Output

### Sample Input
```text
=== Enter Order Details ===
Order ID: 1054
Order Date (DD MM YYYY): 24 12 2026
Customer Name: Rahul Sharma
Customer Phone: 9876543210
Customer Address: Hyderabad, Telangana
Number of line items (1-50): 2

--- Item 1 ---
Item Name: Mechanical Keyboard
Quantity: 1
Unit Price: 3500.00

--- Item 2 ---
Item Name: Wireless Mouse
Quantity: 2
Unit Price: 1200.00
```

### Sample Output (Console & `invoice.txt`)
```text
============================================================
                         INVOICE                            
============================================================
Order ID   : 1054
Order Date : 24/12/2026
------------------------------------------------------------
Customer   : Rahul Sharma
Phone      : 9876543210
Address    : Hyderabad, Telangana
------------------------------------------------------------
Item Name                      Qty   Unit Price   Line Total
------------------------------------------------------------
Mechanical Keyboard              1      3500.00      3500.00
Wireless Mouse                   2      1200.00      2400.00
------------------------------------------------------------
                                      Subtotal:      5900.00
                                     Tax (10%):       590.00
                                   Grand Total:      6490.00
============================================================

Invoice successfully exported to 'invoice.txt'.
```
