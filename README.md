# Cinema Ticketing Desk Management System

CS212 - Data Structures Course Project
Faculty of Information Technology
Group: 26

---

## Project Overview
This project is a console-based cinema reservation desk management system implemented in pure C++ without using any STL containers. 

The system manages movies, ticket waitlists, confirmed bookings, and refund tracking through 4 interconnected manual data structures:
1. Singly Linked List: Stores movie screenings (supports add, delete, update, search, and sorting).
2. FIFO Queue: Manages customer ticket requests on a first-come, first-served basis.
3. Binary Search Tree (BST): Stores confirmed bookings indexed by unique booking codes for fast search and removal.
4. LIFO Stack: Keeps track of refunded bookings to support an Undo Refund feature.

---

## Requirements
* C++ compiler (MinGW, GCC, Clang, or MSVC)
* IDE / Editor: Visual Studio, Code::Blocks, or VS Code
* Libraries used: `<iostream>` and `<string>` only (No STL data structures)

---

## How to Compile and Run

### Option 1: Using Terminal / Command Prompt (g++)
1. Place `main.cpp` in a folder.
2. Open terminal in that folder.
3. Compile the code:
   g++ -o cinema_system main.cpp
4. Run the program:
   * On Windows:
     cinema_system.exe
   * On Linux/Mac:
     ./cinema_system

### Option 2: Using Visual Studio or Code::Blocks
1. Create a new empty C++ Console Project.
2. Add `main.cpp` into the project source files.
3. Build the project (Ctrl + Shift + B).
4. Run without debugging (Ctrl + F5).

---

## System Menu Options (18 Operations)

### Screening Management (Linked List)
* Option 1 - Add screening: Adds a new movie session with positive ID, seats, and price validation.
* Option 2 - Display screenings: Lists all existing movie screenings.
* Option 3 - Update screening: Edits movie name, time, and seats. (Blocked if there are active bookings or queue requests).
* Option 4 - Delete screening: Removes a screening node. (Blocked if there are active bookings or queue requests).
* Option 5 - Search screening: Finds and prints screening info by ID.
* Option 6 - Sort screenings by ID: Sorts the linked list ascendingly using manual Insertion Sort.

### Ticket Requests (Queue)
* Option 7 - Add ticket request: Enqueues a customer request to the rear of the queue.
* Option 8 - Display pending requests: Shows the list of waiting customers.
* Option 9 - Show front request: Peeks at the next request to be served.
* Option 10 - Process next request: Dequeues the front customer, verifies available seats in the screening, deducts seats, and creates a confirmed booking in the BST.

### Confirmed Bookings (Binary Search Tree)
* Option 11 - Search booking: Searches for a booking by its unique code.
* Option 12 - Display bookings (Inorder): Traverses the tree (Left-Root-Right) to print bookings sorted ascendingly by code.
* Option 13 - Display bookings (Preorder): Traverses the tree (Root-Left-Right) showing the root and tree structure.

### Refunds & Undo (Stack)
* Option 14 - Refund booking: Deletes booking from BST, returns seats to the screening, and pushes the refund onto the stack.
* Option 15 - Display refund history: Shows all refunded tickets from most recent to oldest.
* Option 16 - Peek latest refund: Shows the top refund on the stack without popping.
* Option 17 - Undo latest refund: Pops the latest refund from the stack, checks if seats are still available, and restores the booking into the BST.

### Status & Exit
* Option 18 - Show sizes: Prints current element counts and empty/not empty status for all 4 structures.
* Option 0 - Exit: Terminates the program cleanly.

---

## Project Highlights (Nontrivial Scenarios)
1. Undo Refund (Option 17): Connects the Stack back to the Linked List and BST by popping the last refund, verifying seat capacity, and restoring the ticket into the BST.
2. Data Integrity Protection (Options 3 & 4): The system prevents deleting or updating any screening that has active confirmed tickets in the BST or waiting requests in the Queue.
3. Safe Input (`readInt`): Protects the console from entering infinite loops when users type non-numeric characters in numeric fields.