cmake_minimum_required(VERSION 3.10)
project(lan_scanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src)
add_executable(lan-scanner src/main.cpp src/ip_utils.cpp)
