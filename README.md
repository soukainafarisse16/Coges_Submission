# Coges Technical Assessment: Multi-Threaded IPC & Sensor Suite

This repository contains a full-lifecycle implementation of an embedded-style monitoring system, progressing from a functional prototype to a production-hardened, unit-tested architecture.

---

**##  Project Structure**

* **[Task1](./Task1/)** – Initial IPC system prototype using Unix Domain Sockets and Qt5.
* **[Task2](./Task2/)** – Refactored OOP architecture with GoogleTest validation.
* **[Task3](./Task3/)** – Security audit and patches for legacy sensor modules.

---

##  Task 1: Multi-threaded IPC System
A C++/Qt5 application demonstrating real-time data processing and fault-handling.

### Build & Run Instructions
To build the functional prototype:
```bash
cd Task1
g++ -fPIC ipc_app.cpp producer.cpp consumer.cpp \
-o ipc_app -lQt5Widgets -lQt5Core -lpthread \
-I/usr/include/x86_64-linux-gnu/qt5
./ipc_app


**## Coges Technical Assessment: Multi-Threaded IPC & Sensor Suite**



---

## 📂 Project Structure

* **[Task1](./Task1/)** – Initial IPC system prototype using Unix Domain Sockets and Qt5.
* **[Task2](./Task2/)** – Refactored OOP architecture with GoogleTest validation.
* **[Task3](./Task3/)** – Security audit and patches for legacy sensor modules.

---

**## 🛠 Task 1: Multi-threaded IPC System**
**A C++/Qt5 application demonstrating real-time data processing and fault-handling in a Linux environment.**

**### Build & Run Instructions**
To build the functional prototype:

```bash

cd Task1
g++ -fPIC ipc_app.cpp producer.cpp consumer.cpp \
-o ipc_app -lQt5Widgets -lQt5Core -lpthread \
-I/usr/include/x86_64-linux-gnu/qt5
./ipc_app


**##  Task 2: Testing & Quality (Failure Injection)**

Refactored from a procedural approach into a **Modular OOP framework** to enable Dependency Injection and Hardware-in-the-Loop (HIL) simulation.

### Architecture Evolution

* **Modular Design**: Transitioned from monolithic logic to decoupled `Producer` and `Consumer` classes.
* **Testability**: Extracted parsing logic into `process_input()` to allow for isolated unit testing.
* **Failure Injection**: Support for injecting corrupted strings and thermal fault triggers to verify system resilience.
* **Resource Safety**: Implemented `MSG_NOSIGNAL` and non-blocking I/O to handle socket disconnections without crashing.

### How to Run the Tests

To run the automated validation suite on your VMware machine:

**1. Navigate to the test directory:**

```bash

cd Task2

**2. Compile the Test Suite:**

```bash

g++ -std=c++17 tests/unit_tests.cpp src/ipc_module.cpp \
-I./include -I/usr/include/x86_64-linux-gnu/qt5 -lQt5Core \
-lgtest -lgtest_main -lpthread -o task2_tests

**3. Execute:**
./task2_tests