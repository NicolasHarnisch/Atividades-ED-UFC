![Language](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

# Surf Store Manager - Data Structures Project 🏄‍♂️

This repository showcases a complete management system for a surf shop, developed for the **Data Structures** course at the Federal University of Ceará (UFC). Using the C language, this project demonstrates how fundamental data structures can power real-world solutions, from tracking inventory to processing orders.

---

### 📖 The Project: Surf Store Manager

The **Surf Store Manager** is a console application designed to streamline the core operations of a local surf shop. The system manages a dynamic product catalog, tracks the stock of essential gear like wax and fins, and processes customer delivery orders.

The objective is to apply theoretical data structure concepts in a practical scenario, focusing on efficient data manipulation, memory management, and code modularity.

---

### 🚀 Core Features & Data Structures

Each feature of the shop was implemented with the most suitable data structure for the problem, optimizing performance and logic.

✅ **Product Catalog — Doubly Linked List**
* **Problem:** How to organize the product catalog (boards, apparel, etc.) so it's easy to add, remove, and browse items sorted by price?
* **Solution:** Like a digital surfboard rack, our product catalog is organized using a **Doubly Linked List**. This structure allows products to be kept sorted by price, making it efficient to add new gear, remove sold items, and quickly search the entire inventory.

✅ **Stock Management — Stacks**
* **Problem:** How to manage the inventory of items that arrive in boxes and are sold one by one, like wax and fins?
* **Solution:** Fresh boxes of wax, leashes, and fins are managed using four distinct **Stacks**. Following the LIFO (Last-In, First-Out) principle, this perfectly simulates a real-life stack of boxes: the last one placed on the pile is the first one sold.

✅ **Delivery Orders — Queue**
* **Problem:** How to ensure that online delivery orders are processed fairly, in the exact order they were received?
* **Solution:** To ensure every surfer gets their gear in the right order, delivery requests are handled by a **Queue**. Based on the FIFO (First-In, First-Out) principle, it guarantees that the first customer to place an order is the first to have it processed, just like a real-life line.

---

### 💻 Tech Stack & Key Concepts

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
    cd <project-folder-name>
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
