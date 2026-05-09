# MediCore HMS 3.0

**Author:**   Muhammad Khubaib  
**Roll Number:**  25L-2577

## 🏥 About The Project:

MediCore is a comprehensive Hospital Management System (HMS) built entirely in C++ with a custom graphical user interface powered by SFML 3.0. It features a complete dark-theme UI with CSS-style hover animations and a robust backend database system utilizing file handling.

## ✨ Key Features:

* **Role-Based Access Control:** Secure login portals for Patients, Doctors, and Administrators with lockout mechanics for failed attempts.
* **Live Booking System:** Patients can search for doctors by specialization, check balances, and book appointments with real-time time-slot conflict resolution.
* **Financial Engine:** Automated bill generation and digital wallet top-ups.
* **Security Auditing:** Live security log dashboard for Administrators to track failed login attempts.
* **Persistent Storage:** Custom `FileHandler` class that manages all CRUD operations via `.txt` files (`patients.txt`, `doctors.txt`, `appointments.txt`, etc.).

## 💻 OOP Concepts Utilized:

* **Inheritance & Polymorphism:** Base `Person` class extended by `Patient`, `Doctor`, and `Admin`.
* **Operator Overloading:** Overloaded `+=` and `-=` for wallet transactions, and `==` for checking appointment slot conflicts.
* **Exception Handling:** Custom exception classes (e.g., `InsufficientFundsException`) to gracefully catch errors without crashing the UI.
* **Templates:** Custom dynamic array `Storage<T>` template class to handle memory management efficiently without relying on standard vectors.

## 🚀 How to Run:

1. Ensure SFML 3.0 is configured in your Visual Studio environment.
2. Compile and run `main.cpp`.
3. Default Admin Login: ID `1`, Password `admin123`.