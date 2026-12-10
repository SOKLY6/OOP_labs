cmake_minimum_required(VERSION 3.20)
project(SixthLab LANGUAGES CXX)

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

file(GLOB LAB_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/models/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/service/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/repository/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/adapter/*.cpp"
)
add_library(cinema STATIC ${LAB_SOURCES})
target_include_directories(cinema PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(cinema PRIVATE -Wall -Wextra -Wpedantic)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE cinema)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

find_package(GTest CONFIG QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" AND
       CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 21)
        target_compile_options(gtest PRIVATE -Wno-character-conversion)
    endif()
endif()

add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE cinema GTest::gtest_main)
target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)
enable_testing()
include(GoogleTest)
gtest_discover_tests(tests)
