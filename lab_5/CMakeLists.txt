cmake_minimum_required(VERSION 3.20)
project(FifthLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    else()
        message(FATAL_ERROR "Sanitizers require Clang or GCC")
    endif()
endif()

set(ROUTE_SOURCES
    route.cpp
    route_criterion.cpp
    route_selection.cpp
    route_tree.cpp
)

add_executable(main main.cpp interface.cpp ${ROUTE_SOURCES})
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

find_package(GTest CONFIG QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
    # Google Test 1.14: предупреждение о char8_t в gtest-printers.h на AppleClang 21.
    # Исключение относится только к сборке зависимости, не к коду лабораторной.
    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" AND
       CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 21)
        target_compile_options(gtest PRIVATE -Wno-character-conversion)
    endif()
endif()

add_executable(tests tests.cpp interface.cpp ${ROUTE_SOURCES})
target_link_libraries(tests PRIVATE GTest::gtest_main)
target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
include(GoogleTest)
gtest_discover_tests(tests)
