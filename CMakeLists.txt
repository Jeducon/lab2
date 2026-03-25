cmake_minimum_required(VERSION 3.16)

project(lab2 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Знаходимо Qt (5 або 6) з модулем Widgets
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

message(STATUS "Using Qt${QT_VERSION_MAJOR}")
message(STATUS "Qt Widgets dir: ${Qt${QT_VERSION_MAJOR}Widgets_DIR}")

# Всі вихідні файли
add_executable(lab2
    main.cpp
    MainWindow.h MainWindow.cpp
    FindDialog.h FindDialog.cpp
)
target_link_libraries(lab2 PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)

include(GNUInstallDirs)
install(TARGETS lab2
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
