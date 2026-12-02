cmake_minimum_required(VERSION 3.10)
project(lan_scanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
include_directories(src)

add_executable(lan-scanner
    src/main.cpp
    src/ip_utils.cpp
    src/scanner.cpp
    src/exporter.cpp
)
target_link_libraries(lan-scanner PRIVATE Threads::Threads)

enable_testing()
add_executable(run-tests tests/test_runner.cpp src/ip_utils.cpp)
add_test(NAME UnitTests COMMAND run-tests)
