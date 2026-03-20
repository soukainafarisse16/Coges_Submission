# Task 2: Testing & Quality (Failure Injection)



Refactored from a procedural approach into a **Modular OOP framework** to enable Dependency Injection and Hardware-in-the-Loop (HIL) simulation.## 🛠 How to Run the Tests**1. Navigate to the Task2 directory:**```bash

cd Task2



g++ -std=c++17 tests/unit_tests.cpp src/ipc_module.cpp \

-I./include -I/usr/include/x86_64-linux-gnu/qt5 -lQt5Core \

-lgtest -lgtest_main -lpthread -o task2_tests



./task2_tests