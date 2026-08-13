cmake_minimum_required(VERSION 3.28)
project(QtLoginApp)

set(CMAKE_CXX_STANDARD 20)

# Enable automatic generation systems required by Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 1. LOCATE SYSTEM DEPENDENCIES AND COMPONENTS
find_package(Qt6 COMPONENTS Core Widgets Multimedia Charts Sql REQUIRED)

# 2. DEFINE EXECUTABLE TARGET AND SOURCE FILES LIST
# (This MUST come before target_link_libraries!)
add_executable(QtLoginApp
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        logindialog.cpp
        logindialog.h
        logindialog.ui
        admindialog.cpp
        admindialog.h
        admindialog.ui
        resources.qrc
        machineservice.h
        machine1.cpp
        machine2.cpp
        machine3.cpp
        machine4.cpp
        machine5.cpp
)

# 3. LINK MODULE LIBRARIES TO THE FINISHED TARGET
# (Includes bluetooth library dependencies linked cleanly at the end)
target_link_libraries(QtLoginApp PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Multimedia
        Qt6::Charts
        Qt6::Sql
        bluetooth
)
