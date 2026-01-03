cmake_minimum_required(VERSION 3.14)
project(TypeEnum VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# download CPM.cmake
file(
        DOWNLOAD
        https://github.com/cpm-cmake/CPM.cmake/releases/download/v0.42.0/CPM.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
        #EXPECTED_HASH SHA256=78ba32abdf798bc616bab7c73aac32a17bbd7b06ad9e26a6add69de8f3ae4791
)
include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)

CPMAddPackage(
        NAME fixed_string
        GITHUB_REPOSITORY unterumarmung/fixed_string
        GIT_TAG v0.1.1
)

# Define the TypeEnum library as a header-only library (INTERFACE)
add_library(TypeEnum INTERFACE)

# Specify include directories for the library
target_include_directories(TypeEnum INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Define the demo executable
add_executable(demo main.cpp)

# Link the demo executable with the TypeEnum library
target_link_libraries(demo PRIVATE TypeEnum fixed_string::fixed_string)

