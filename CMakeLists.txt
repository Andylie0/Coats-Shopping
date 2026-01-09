cmake_minimum_required(VERSION 3.16)
project(a8_9_Andylie0)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


set(Qt6_DIR "C:/Qt/6.9.0/mingw_64/lib/cmake/Qt6")

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

add_executable(a8_9_Andylie0
        main.cpp
        Coats.cpp
        Coats.h
        CSVUserRepository.cpp
        CSVUserRepository.h
        Exceptions.cpp
        Exceptions.h
        HTMLUserRepository.cpp
        HTMLUserRepository.h
        Repository.cpp
        Repository.h
        Service.cpp
        Service.h
        Ui.cpp
        Ui.h
        userRepository.cpp
        userRepository.h
        GUI.cpp
        GUI.h
        Action.cpp
        Action.h
        shoppingTable.cpp
        shoppingTable.h
        ShoppingCartWindow.cpp
        ShoppingCartWindow.h
)

target_link_libraries(a8_9_Andylie0 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets shell32)
