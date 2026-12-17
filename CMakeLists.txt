cmake_minimum_required(VERSION 3.10)

project(My_ForwardList)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

add_executable(My_ForwardList My_ForwardList.cpp My_ForwardList.h)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(googletest-main)

enable_testing()

add_executable(forward_list_tests tests/test_forward_list.cpp My_ForwardList.h)
target_link_libraries(forward_list_tests GTest::gtest)

