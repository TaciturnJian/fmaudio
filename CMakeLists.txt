cmake_minimum_required(VERSION 3.28)

project(fmaudio)

aux_source_directory(src fmaudio_sources)
add_library(fmaudio ${fmaudio_sources})
target_include_directories(fmaudio PUBLIC include)

add_executable(simple_test test/simple_test.c)
target_link_libraries(simple_test fmaudio)
