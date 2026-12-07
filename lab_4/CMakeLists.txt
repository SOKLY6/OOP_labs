cmake_minimum_required(VERSION 3.20)
project(FourthLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

set(PRODUCT_SOURCES
    bank_product.cpp
    deposit.cpp
    credit.cpp
    card.cpp
    bank_product_collection.cpp
)

add_executable(main main.cpp interface.cpp ${PRODUCT_SOURCES})
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(tests tests.cpp ${PRODUCT_SOURCES})
target_link_libraries(tests PRIVATE GTest::gtest_main)
target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
include(GoogleTest)
gtest_discover_tests(tests)
