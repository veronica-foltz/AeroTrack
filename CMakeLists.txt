
cmake_minimum_required(VERSION 3.20)

project(AeroTrack VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Eigen3 REQUIRED)
find_package(GTest REQUIRED)

# Core simulation library
add_library(aerotrack_core
    src/Aircraft.cpp
    src/Simulator.cpp
)

target_include_directories(aerotrack_core PUBLIC include)

target_link_libraries(aerotrack_core PUBLIC Eigen3::Eigen)

target_compile_options(aerotrack_core PRIVATE
    -Wall -Wextra -Wpedantic
)

# Main executable
add_executable(aerotrack src/main.cpp)

target_link_libraries(aerotrack PRIVATE aerotrack_core)

# Automated tests
enable_testing()

add_executable(aerotrack_tests
    tests/test_aircraft.cpp
    tests/test_simulator.cpp
)

target_link_libraries(aerotrack_tests PRIVATE
    aerotrack_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(aerotrack_tests)