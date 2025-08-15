![Language](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

# Data Structures - UFC 🎓

This repository contains the practical assignments developed for the **Data Structures** course at the Federal University of Ceará (UFC), focused on the implementation and application of fundamental data structures using the C language.

---

### 📖 About the Project

The central project in this repository is a **Management System for a Surf Shop**, a console application developed to simulate a store's inventory and sales control. The objective is to apply theoretical concepts of data structures in a practical scenario, focusing on efficient data manipulation, memory management, and code modularity.

---

### 🚀 Implemented Structures

✅ **Doubly Linked List (Store Products)**
* Implementation of a doubly linked list to store the product catalog, sorted by price.
* Supports insertion, removal, search, and display operations for products.

✅ **Stacks (Stock Management)**
* Utilization of four distinct stacks to manage the stock of boxes for each product category (Wax, Leash, Fin, Deck).
* The logic follows the LIFO (Last-In, First-Out) principle for managing the boxes.

✅ **Queue (Delivery Orders)**
* Implementation of a queue to manage delivery orders for sold products, ensuring arrival order.
* The logic follows the FIFO (First-In, First-Out) principle for processing deliveries.

---

### 💻 Technologies and Concepts

* **Language:** C
* **Key Concepts:** Doubly Linked Lists, Stacks, Queues, Dynamic Memory Allocation (`malloc`, `free`), Pointers, `Structs`, and Code Modularization.
* **Compiler:** GCC (MinGW on Windows)

---

### ⚙️ How to Run

To compile and run the management system, follow the steps below.

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/NicolasHarnisch/Activities-ED-UFC.git
    ```

2.  **Navigate to the project folder:**
    ```bash
    cd project-folder-name
    ```

3.  **Compile the C files:**
    The command below links the main program with the modules for each data structure and creates an executable.
    ```bash
    gcc main.c list.c stack.c queue.c -o store_manager.exe
    ```
    *(Note: the names `list.c`, `stack.c`, `queue.c` are examples of the suggested modularization).*

4.  **Run the application:**
    ```bash
    ./store_manager.exe
    ```

---

### 📩 Contact

If you have any suggestions or questions, feel free to open an [*issue*](https://github.com/NicolasHarnisch/Atividades-ED-UFC/issues/new) or get in touch!
