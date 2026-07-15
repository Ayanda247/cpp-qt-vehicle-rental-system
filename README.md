# Vehicle Rental Manager

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2B%2B&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6%20Widgets-41CD52?logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

A desktop **Vehicle Rental Management System** built with **C++17** and **Qt 6 Widgets**. Designed around object-oriented principles, the application enables users to manage a fleet of cars and motorcycles, process rentals and returns with polymorphic pricing rules, filter available inventory, and automatically persist fleet data between sessions.

---

## Table of Contents
- [Features](#features)
- [Screenshots](#screenshots)
- [Pricing Rules](#pricing-rules)
- [Architecture & OOP Design](#architecture--oop-design)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [Usage Guide](#usage-guide)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Features
- **Fleet Management:** Add **Cars** (number of doors) and **Motorcycles** (engine capacity in cc) with input validation and duplicate-ID protection.
- **Dynamic Form Fields:** The input label and placeholder automatically adapt when switching between `Car` (`Doors:`) and `Motorcycle` (`Engine cc:`).
- **Rental & Return Workflow:** Rent vehicles for 1–365 days via an interactive prompt, return rented units, and remove vehicles (with safety checks preventing removal of currently rented vehicles).
- **Search & Availability Filtering:** Search directly by vehicle ID, reset to view the full fleet, or filter to display only available vehicles.
- **Live Summary Dashboard:** Real-time footer metrics tracking **Total**, **Available**, **Rented**, and **Active Revenue** (formatted in ZAR `R`).
- **Automatic Persistence:** Loads saved vehicle records on startup (`loadFromFile()`) and writes all changes back to disk on exit (`saveToFile()`).
- **Code-First Qt UI:** All layouts, widgets, signals, and slots are constructed programmatically in C++ without relying on `.ui` designer files.

---

## Screenshots

| Main Window | Add Vehicle | Available Only Filter |
| :---: | :---: | :---: |
| ![Main Window](assets/main_window.png) | ![Add Vehicle](assets/add_vehicle.png) | ![Available Filter](assets/filter_available.png) |

---

## Pricing Rules
Rental fees are computed polymorphically via `calculateRentalFee(int days)` overridden in each derived class:

| Vehicle Type | Base Calculation | Adjustment / Rule |
| :--- | :--- | :--- |
| **Car** | `pricePerDay * days` | **10% discount** applied when `days >= 7` |
| **Motorcycle** | `pricePerDay * days` | **+R15.00/day surcharge** when `engineCapacityCC > 600` |

---

## Architecture & OOP Design
The codebase separates business logic, domain models, and presentation into clean modules:

- **`Vehicle` (`vehicle.h` / `vehicle.cpp`)**  
  Abstract/base class holding common properties (`id`, `brand`, `model`, `pricePerDay`, `isRented`) and declaring virtual methods (`getVehicleType()`, `displayDetails()`, `calculateRentalFee()`).
- **`Car` (`car.h` / `car.cpp`)**  
  Inherits from `Vehicle`, adds `numberOfDoors`, appends door count to `displayDetails()`, and applies the 7-day discount in `calculateRentalFee()`.
- **`Motorcycle` (`motorcycle.h` / `motorcycle.cpp`)**  
  Inherits from `Vehicle`, adds `engineCapacityCC`, appends engine size to `displayDetails()`, and applies the >600 cc surcharge in `calculateRentalFee()`.
- **`VehicleManager` (`vehiclemanager.h` / `vehiclemanager.cpp`)**  
  Manages the in-memory `QList<Vehicle*>` collection, handles ID lookups, rent/return/remove operations, active revenue and availability counts, and file I/O.
- **`MainWindow` (`mainwindow.h` / `mainwindow.cpp`)**  
  Builds the Qt 6 interface (`QGridLayout` form, action bar, `QTableWidget`, and summary status bar), connects signals/slots, and handles user validation and dialogs.

---

## Project Structure
```text
vehicle-rental-manager-qt/
├── assets/
│   ├── main_window.png
│   ├── add_vehicle.png
│   └── filter_available.png
├── CMakeLists.txt
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── vehicle.h
├── vehicle.cpp
├── car.h
├── car.cpp
├── motorcycle.h
├── motorcycle.cpp
├── vehiclemanager.h
├── vehiclemanager.cpp
├── .gitignore
└── README.md
