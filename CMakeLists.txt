cmake_minimum_required(VERSION 3.28)
project(RBTree)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(RBTree main.cpp
        include/RBNode.h
        include/RBTree.h
        src/RBTree.cpp
)
