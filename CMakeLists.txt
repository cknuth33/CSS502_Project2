cmake_minimum_required(VERSION 4.0)
project(CSS502_Project2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories("Supporting Files")

add_executable(CSS502_Project2
        "Supporting Files/lab2.cpp"
        "Supporting Files/nodedata.cpp"
        "Supporting Files/nodedata.h"
        bintree.cpp
        bintree.h)
