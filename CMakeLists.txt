cmake_minimum_required(VERSION 3.16)
project(fih CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(fih INTERFACE)
add_library(fih::fih ALIAS fih)
target_include_directories(fih INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_features(fih INTERFACE cxx_std_17)

option(FIH_BUILD_TESTS "Build tests" OFF)
if (FIH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
