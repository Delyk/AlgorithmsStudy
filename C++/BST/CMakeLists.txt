cmake_minimum_required(VERSION 3.20)
project(Trees CXX)

find_package(GTest REQUIRED)

enable_testing()

add_executable(main test.cpp)
target_link_libraries(main GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(main)