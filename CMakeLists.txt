cmake_minimum_required(VERSION 4.0)
project(LAB7OS)

set(CMAKE_CXX_STANDARD 20)

add_executable(LAB7OS main.cpp)

enable_testing()

add_test(
        NAME TestGeneratedNumbers
        COMMAND lab7OS
)

set_tests_properties(
        TestGeneratedNumbers
        PROPERTIES
        PASS_REGULAR_EXPRESSION "Generated numbers:"
)

add_test(
        NAME TestTotalPermutations
        COMMAND lab7OS
)

set_tests_properties(
        TestTotalPermutations
        PROPERTIES
        PASS_REGULAR_EXPRESSION "Total permutations:"
)