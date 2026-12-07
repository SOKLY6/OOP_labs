cmake_minimum_required(VERSION 3.16)
project(SecondLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(main
    main.cpp
    interface.cpp
    polynomial.cpp
)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

include(FetchContent)

FetchContent_Declare(
googletest
GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(tests
    tests.cpp
    polynomial.cpp
)
target_link_libraries(tests PRIVATE GTest::gtest_main)
