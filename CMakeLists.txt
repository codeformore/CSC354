cmake_minimum_required(VERSION 3.22)

project(SIC-XE-Assembler LANGUAGES CXX C VERSION 0.1)

set(CMAKE_CXX_STANDARD 11)

#Test Programs
add_executable(bst_test src/data_structures/bst.cpp test/data_structures/bst_test.cpp)
