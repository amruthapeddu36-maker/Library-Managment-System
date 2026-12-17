# Library Management System

A C++ console application for managing books, members, and book loans.

## Project Structure

- `main.cpp` — Entry point and menu/program flow
- `Library.h` / `Library.cpp` — Core library management logic and operations
- `Book.h` — Book entity definition
- `BookList.h` — Collection/list management for books
- `Member.h` — Library member entity definition
- `Loan.h` — Borrowing and return tracking entity definition

## Getting Started

### Prerequisites
- A C++ compiler supporting C++17 or later (such as `g++` or `clang++`)

### Build & Run
```bash
g++ -std=c++17 main.cpp Library.cpp -o library_system
./library_system
