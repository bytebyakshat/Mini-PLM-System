# Mini Product Lifecycle Management (PLM) System

## Overview
The Mini PLM System is a lightweight, multithreaded C++ application designed to simulate the core functionalities of a Product Lifecycle Management system. It demonstrates key concepts such as product state transitions, engineering change request (ECR) management, concurrent processing, and persistent data storage.

This project is an excellent example of object-oriented programming, synchronization primitives (mutex/critical sections) in C++, and basic file I/O operations.

## Features
- **Product Management:** Create products and track their lifecycle states (`CREATED`, `IN_DESIGN`, `IN_REVIEW`, `RELEASED`, `OBSOLETE`).
- **Version Control:** Automatically bump minor versions when a product undergoes an approved engineering change.
- **Engineering Change Requests (ECRs):** Raise, track, and approve ECRs linked to specific products.
- **Concurrent Processing:** Process multiple ECR approvals in parallel using multithreading (Windows API `CreateThread` and `Critical Sections`), ensuring thread-safe data modification.
- **Data Persistence:** Save the current state of products to a text file (`plm_data.txt`) and load them upon system restart.

## Architecture & Technologies
- **Language:** C++ (Standard C++11 or later recommended)
- **Concurrency:** Windows API (`<windows.h>`) for threads and critical sections.
- **Data Structures:** `std::unordered_map` for fast O(1) average time complexity lookups of products and ECRs.
- **Design Patterns:** Singleton pattern used for the `PLMSystem` class to ensure a single, globally accessible instance.

## How It Works

### Lifecycle States
A product starts in the `CREATED` state. It can be promoted through various states until it is `OBSOLETE`.

### Concurrency
To simulate a real-world system where multiple approvals happen simultaneously, the system uses Windows threads to process ECRs in parallel. A `CRITICAL_SECTION` is used to prevent data races when multiple threads try to modify the shared `products` and `ecrs` maps simultaneously.

## Getting Started

### Prerequisites
- A C++ compiler that supports C++11 or higher (e.g., GCC, Clang, MSVC).
- **Windows OS:** This project currently uses the Windows API (`<windows.h>`) for multithreading.

### Compilation
Using a standard C++ compiler on Windows (like MinGW or MSVC):
```bash
g++ plm_system.cpp -o plm_system.exe
```

### Execution
```bash
./plm_system.exe
```

## Sample Output
```
--- PLM SYSTEM STATE ---
1000 | Engine | v1.1 | IN_REVIEW
1001 | Gearbox | v1.0 | CREATED
```
*(Note: Output may vary based on thread execution order, but the final data state is consistent due to thread synchronization).*

## Future Enhancements
- Cross-platform support using `std::thread` and `std::mutex` instead of Windows API.
- Command-line interface (CLI) for interactive product and ECR management.
- Database integration (e.g., SQLite) for robust data persistence.
