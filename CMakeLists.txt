cmake_minimum_required(VERSION 3.16)
project(VehicleRental VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(VehicleRental
    main.cpp
    vehicle.cpp
    car.cpp
    motorcycle.cpp
    vehiclemanager.cpp
    mainwindow.cpp
    mainwindow.h
    vehiclemanager.h
)

target_include_directories(VehicleRental PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(VehicleRental PRIVATE Qt6::Widgets)