cmake_minimum_required(VERSION 3.23)
project(UniquePtrProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(libraries/unique_ptr)
add_subdirectory(application)
