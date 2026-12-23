cmake_minimum_required(VERSION 3.20)
project(lab_03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

function(configure_lab03_target target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(ENABLE_ASAN)
            target_compile_options(${target} PRIVATE /fsanitize=address)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(ENABLE_ASAN)
            target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address)
        endif()
    endif()
endfunction()

add_library(lab03_lib
    src/geo_coordinate.cpp
    src/geo_coordinate.h
    src/geo_coordinate_set.cpp
    src/geo_coordinate_set.h
)
target_include_directories(lab03_lib PUBLIC src)
configure_lab03_target(lab03_lib)

add_executable(lab03_main main.cpp)
target_link_libraries(lab03_main PRIVATE lab03_lib)
configure_lab03_target(lab03_main)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab03_tests tests/test_geo_coordinate_set.cpp)
target_link_libraries(lab03_tests PRIVATE lab03_lib GTest::gtest_main)
configure_lab03_target(lab03_tests)

include(GoogleTest)
gtest_discover_tests(lab03_tests)
