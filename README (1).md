::: {align="center"}
# 📦 Inventory Management System

### A Menu-Driven Inventory Application in C

**Built with Data Structures & Algorithms**

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.cppreference.com/w/c)
[![Data
Structures](https://img.shields.io/badge/Data%20Structures-Linked%20List%20%7C%20BST-6f42c1.svg)](#-data-structures)
[![Sorting](https://img.shields.io/badge/Sorting-Bubble%20Sort-orange.svg)](#-sorting-logic)
[![Status](https://img.shields.io/badge/Project-Academic%20%7C%20Learning-success.svg)](#)

*A simple, structured inventory system for adding, viewing, searching,
and sorting product records.*
:::

------------------------------------------------------------------------

## 📌 Overview

The **Inventory Management System** is a console-based C application
that manages product records using a combination of data structures.

It stores product details in a **Singly Linked List** and maintains a
**Binary Search Tree (BST)** index for searching products by ID. It also
uses an array of pointers and **Bubble Sort** to display products in
ascending order of price without changing the original linked-list
order.

### At a glance

  Area                         Implementation
  ---------------------------- ------------------------------------
  Programming language         C
  Main storage structure       Singly Linked List
  ID-based search index        Binary Search Tree
  Price sorting                Bubble Sort
  Temporary sorting storage    Array of product pointers
  Memory management            Dynamic allocation with `malloc()`
  Interface                    Menu-driven console application
  Initial sample records       8
  Maximum configured records   50

------------------------------------------------------------------------

## ✨ Features

  -----------------------------------------------------------------------
  Feature                             What it does
  ----------------------------------- -----------------------------------
  ➕ Add Product                      Adds a product after checking the
                                      inventory limit, duplicate ID,
                                      quantity, and price

  📋 Display Products                 Displays all products by traversing
                                      the linked list

  🔎 Search by ID                     Uses the BST to locate a product by
                                      its unique ID

  🔤 Search by Name                   Traverses the linked list and
                                      compares names using `strcmp()`

  ↕️ Sort by Price                    Sorts product pointers by price in
                                      ascending order using Bubble Sort

  🌳 Display BST                      Prints product IDs using inorder
                                      traversal

  🚪 Exit                             Ends the menu loop
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 🧰 Technology & Concepts

-   **C language** --- structures, functions, pointers, loops,
    conditionals, and strings.
-   **Dynamic memory allocation** --- `malloc()` creates nodes at
    runtime.
-   **Linked List** --- connects product records through `next`
    pointers.
-   **Binary Search Tree** --- organizes product IDs using left/right
    child pointers.
-   **Recursion** --- used in BST insertion, searching, and traversal.
-   **Bubble Sort** --- orders an array of product pointers by price.
-   **String handling** --- `strcpy()` copies names and `strcmp()`
    compares names.

------------------------------------------------------------------------

## 🗂️ Project Structure

This repository can be kept minimal:

``` text
Inventory-Management-System/
│
├── inventory.c       # Main C source code
└── README.md         # Project documentation
```

> If your source file has a different name, replace `inventory.c` in the
> compile command below with your actual filename.

------------------------------------------------------------------------

## 🧱 Data Structures

### 1. Singly Linked List --- product records

Each product is represented by a `struct Product` node.

``` c
struct Product
{
    int id;
    char name[50];
    int quantity;
    float price;
    struct Product *next;
};
```

**Node fields**

  Field        Purpose
  ------------ ----------------------------------
  `id`         Product identifier
  `name`       Product name
  `quantity`   Available stock
  `price`      Product price
  `next`       Address of the next product node

The global pointer `head` stores the address of the first product node.
New products are appended to the end of the list.

``` text
head
  |
  v
[Product 101] -> [Product 102] -> [Product 103] -> NULL
```

**Why a linked list?** It supports runtime node allocation and allows
the program to maintain a collection of products without requiring a
fixed-size product array.

### 2. Binary Search Tree --- product ID index

The BST node is defined as:

``` c
struct Tree
{
    int id;
    struct Product *product;
    struct Tree *left;
    struct Tree *right;
};
```

Each tree node stores the product ID and a pointer to the corresponding
linked-list record.

**BST ordering rule**

-   Smaller ID → left subtree
-   Greater ID → right subtree
-   Equal ID → no duplicate node is inserted

``` text
             103
            /   \
          102   105
         /      / \
       101    104 106
```

*Illustrative BST only. The actual tree shape depends on insertion
order.*

**Why keep a product pointer in the tree?** The program avoids
duplicating the full product record. Once the BST finds an ID, it
returns the pointer to the matching `Product` node.

### 3. Array of pointers --- temporary sorting structure

The sorting function declares:

``` c
struct Product *arr[MAX];
```

It copies product **addresses** from the linked list into this array.
Bubble Sort rearranges those pointers by price. The linked list itself
is not reordered.

------------------------------------------------------------------------

## 🔄 How the Application Works

``` mermaid
flowchart TD
    A([Start]) --> B[main]
    B --> C[loadProducts]
    C --> D[Display menu]
    D --> E{User choice}
    E -->|1| F[Add product]
    E -->|2| G[Display linked list]
    E -->|3| H[Search by ID using BST]
    E -->|4| I[Search by name using linked list]
    E -->|5| J[Sort pointers by price]
    E -->|6| K[Inorder BST traversal]
    F --> L{Choice is 0?}
    G --> L
    H --> L
    I --> L
    J --> L
    K --> L
    L -->|No| D
    L -->|Yes| M([Exit])
```

### Product insertion flow

When a product is added through the menu:

1.  Check whether the inventory has reached `MAX`.
2.  Read the product ID.
3.  Search the BST to reject a duplicate ID.
4.  Read the name, quantity, and price.
5.  Reject negative quantity or price.
6.  Allocate a `Product` node using `malloc()`.
7.  Append the node to the linked list.
8.  Insert a corresponding ID node into the BST.
9.  Increment the product count.

The helper function `addProductData()` is also used by `loadProducts()`
to insert the initial sample records.

### Search flow

  Search type    Structure used   Method
  -------------- ---------------- -----------------------------------
  Product ID     BST              Compare ID and move left or right
  Product name   Linked List      Visit nodes and compare strings

### Sorting flow

1.  Traverse the linked list.
2.  Store each product pointer in an array.
3.  Compare adjacent product prices.
4.  Swap pointers when they are out of ascending order.
5.  Print the sorted array.

**Important:** Sorting changes only the temporary array order. The
original linked-list sequence remains unchanged.

------------------------------------------------------------------------

## 🧪 Initial Sample Inventory

The program automatically loads these eight records when it starts:

    Product ID Product        Quantity     Price
  ------------ ------------ ---------- ---------
           101 Laptop               10   ₹55,000
           102 Mouse                25      ₹500
           103 Keyboard             15    ₹1,200
           104 Monitor               8    ₹9,000
           105 Headphones           20    ₹1,500
           106 USB                  30      ₹400
           107 Printer               5   ₹12,000
           108 Webcam               12    ₹2,200

These records are hardcoded in `loadProducts()`. Products added during a
run are held in memory and are not saved between program executions.

------------------------------------------------------------------------

## ⚙️ Getting Started

### Prerequisites

Install a C compiler such as **GCC**.

Check whether GCC is available:

``` bash
gcc --version
```

### Compile

Open a terminal in the project folder and run:

``` bash
gcc inventory.c -o inventory
```

### Run

**Windows (PowerShell / Command Prompt)**

``` bash
.\inventory.exe
```

**macOS / Linux**

``` bash
./inventory
```

> If your source file is not named `inventory.c`, use its actual
> filename in the compile command.

------------------------------------------------------------------------

## 🖥️ Menu Options

When the program starts, it displays:

``` text
=================================
   INVENTORY MANAGEMENT SYSTEM
=================================
1. Add Product
2. Display Products
3. Search Product By ID
4. Search Product By Name
5. Sort Products By Price
6. Display BST
0. Exit
=================================
Enter Your Choice:
```

Choose an option by entering its number. The menu repeats until `0` is
selected.

------------------------------------------------------------------------

## ⏱️ Time Complexity

Let `n` be the number of products and `h` be the height of the BST.

  Operation                         Time complexity Reason
  ------------------------------- ----------------- --------------------------------
  Append product to linked list              `O(n)` Traverses to the last node
  Insert into BST                            `O(h)` Follows one path down the tree
  Search by ID                               `O(h)` Follows BST comparisons
  Search by name                             `O(n)` May inspect every product
  Display products                           `O(n)` Visits every linked-list node
  Sort by price                             `O(n²)` Bubble Sort uses nested loops
  Inorder traversal                          `O(n)` Visits each tree node once

### Important BST note

The initial IDs are loaded in increasing order (`101` through `108`).
This creates a **right-skewed BST**, not a balanced tree. In this case,
`h` can be `O(n)`, so ID insertion and search can take `O(n)` time.

A balanced BST would provide approximately `O(log n)` height, but
balancing is not implemented in this version.

------------------------------------------------------------------------

## ⚠️ Current Limitations

This version is a data-structures-focused learning project. The
following limitations are worth knowing:

-   **No persistent storage:** data is not saved to a file or database.
    Newly added records are lost when the application closes.
-   **No update/delete option:** products cannot currently be edited or
    removed through the menu.
-   **Single-word product names:** `%49s` stops reading at whitespace.
-   **Case-sensitive name search:** `Laptop` and `laptop` are treated as
    different names.
-   **Unbalanced BST:** sorted initial IDs produce a skewed tree.
-   **Input validation can be improved:** non-numeric input to `scanf()`
    is not handled robustly.
-   **Memory cleanup is missing:** allocated nodes are not freed before
    exit.
-   **Insertion error reporting can be improved:** the current helper
    function does not report allocation failure to its caller.

------------------------------------------------------------------------

## 🚀 Possible Future Enhancements

  -----------------------------------------------------------------------
  Enhancement                         Benefit
  ----------------------------------- -----------------------------------
  File handling (`fopen`, `fprintf`,  Save and reload inventory between
  `fscanf`)                           runs

  Update product                      Edit quantity, name, or price

  Delete product                      Remove discontinued products

  Balanced BST (AVL / Red-Black Tree) Improve worst-case ID search
                                      performance

  Input validation                    Handle invalid and unexpected user
                                      input safely

  Case-insensitive search             Make name search easier

  Low-stock alerts                    Identify products that need
                                      restocking

  Sorting by quantity or name         Add more ways to organize inventory

  Memory cleanup                      Release allocated memory before
                                      exit
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 🎓 Learning Outcomes

By building this project, the following concepts are practiced:

-   Defining and using structures in C.
-   Working with pointers and dynamically allocated memory.
-   Creating and traversing a singly linked list.
-   Implementing BST insertion, searching, and inorder traversal.
-   Applying recursion to tree operations.
-   Implementing Bubble Sort.
-   Connecting multiple data structures in one application.
-   Designing a menu-driven console program.

------------------------------------------------------------------------

## 👨‍💻 Project Information

  Detail             Information
  ------------------ ----------------------------------------------------
  Project            Inventory Management System
  Language           C
  Application type   Console-based
  Core concepts      Linked List, BST, Pointers, Recursion, Bubble Sort
  Project purpose    Academic / Data Structures and Algorithms practice

------------------------------------------------------------------------

## 📄 License

No license has been specified for this project. Add a license (for
example, MIT) only if you intend to make the project open source and are
authorized to do so.

------------------------------------------------------------------------

::: {align="center"}
**Made with C • Built to practice Data Structures & Algorithms**

*If you find this project useful, consider giving the repository a ⭐.*
:::
