cmake_minimum_required(VERSION 3.20)
project(ORBITA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)
find_package(CURL REQUIRED)
find_package(LibArchive REQUIRED)

add_executable(ORBITA
    src/main.cpp
    src/SplashScreen.cpp
    src/MainWindow.cpp
    src/OnlineFixFetcher.cpp
    src/resources.qrc
)

target_link_libraries(ORBITA PRIVATE
    Qt6::Widgets
    Qt6::Network
    CURL::libcurl
    LibArchive::LibArchive
)

if(WIN32)
    set_target_properties(ORBITA PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
