cmake_minimum_required(VERSION 3.20)
project(ThirdLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(main
    main.cpp
    interface.cpp
    geo_coordinate.cpp
    set_geo_coordinate.cpp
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
    geo_coordinate.cpp
    set_geo_coordinate.cpp
)
target_link_libraries(tests PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(tests)
