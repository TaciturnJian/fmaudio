cmake_minimum_required(VERSION 3.28)

project(fmaudio)

add_library(fmaudio src/fmaudio.c)
target_include_directories(fmaudio PUBLIC include)

add_library(fmaudiopp src/fmaudio.cpp)
target_include_directories(fmaudiopp PUBLIC include)
target_link_libraries(fmaudiopp fmaudio)

add_executable(simple_test test/simple_test.c)
target_link_libraries(simple_test fmaudio)
