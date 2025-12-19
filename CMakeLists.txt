cmake_minimum_required(VERSION 3.16)
project(Qttymonitor LANGUAGES CXX)

# Set default build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build (Debug or Release)" FORCE)
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 COMPONENTS Core Quick SerialPort REQUIRED)
find_package(KF6Kirigami REQUIRED)

add_subdirectory(src)