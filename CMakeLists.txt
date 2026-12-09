# Copyright (c) 2023, King Abdullah University of Science and Technology
# All rights reserved. Distributed under GPL (>= 2).
cmake_minimum_required(VERSION 3.20)
project(Template VERSION 1.0.0 LANGUAGES CXX)

# CMake is the standalone developer build. R uses src/Makevars.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(TEMPLATE_BUILD_TESTS "Build the standalone Catch2 tests" OFF)

add_subdirectory(src)
if(TEMPLATE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests/cpp-tests)
endif()
