cmake_minimum_required(VERSION 3.20)
project(huffman CXX)

find_package(gtest)

enable_testing()

add_executable(main huffman.cpp test.cpp)
target_link_libraries(main GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(main)