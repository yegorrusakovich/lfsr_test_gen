cmake_minimum_required(VERSION 3.29)

if (NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 23)
endif()

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(
  lfsr
  VERSION 0.0.1
  DESCRIPTION ""
  LANGUAGES CXX C)

find_package(GTest REQUIRED)

enable_testing()
add_subdirectory(src)
add_subdirectory(test)
