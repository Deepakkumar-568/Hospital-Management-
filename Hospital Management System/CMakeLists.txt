cmake_minimum_required(VERSION 3.16)
project(HospitalManagement LANGUAGES CXX)

# Require C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt MOC (Meta-Object Compiler), RCC, and UIC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# On macOS, automatically include common Homebrew Qt6 paths if CMAKE_PREFIX_PATH is unset
if(APPLE AND NOT CMAKE_PREFIX_PATH)
    list(APPEND CMAKE_PREFIX_PATH
        "/opt/homebrew/opt/qt"
        "/opt/homebrew/opt/qt6"
        "/opt/homebrew/opt/qt@6"
        "/usr/local/opt/qt"
        "/usr/local/opt/qt6"
    )
endif()

# Locate required Qt 6 packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

# Application sources and headers
set(SOURCES
    main.cpp
    Database.h
    Database.cpp
    Patient.h
    Patient.cpp
    Doctor.h
    Doctor.cpp
    Appointment.h
    Appointment.cpp
    MainWindow.h
    MainWindow.cpp
)

add_executable(HospitalManagement ${SOURCES})

# Link with Qt 6 Widgets and Qt 6 SQL (QMYSQL driver)
target_link_libraries(HospitalManagement PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# Set bundle properties for macOS
if(APPLE)
    set_target_properties(HospitalManagement PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.hospital.management"
        MACOSX_BUNDLE_BUNDLE_NAME "HospitalManagement"
    )
endif()
