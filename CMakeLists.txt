
cmake_minimum_required(VERSION 3.21)

project(ORBITA VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ORBITA
    src/main.cpp
)

target_link_libraries(ORBITA PRIVATE
    Qt6::Widgets
)

if(WIN32)
    set_target_properties(ORBITA PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
