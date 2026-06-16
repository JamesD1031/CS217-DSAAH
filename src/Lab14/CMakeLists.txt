cmake_minimum_required(VERSION 3.15)
project(CS217_DSAAH)

# 开启 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 每个可执行程序一个 target，这里先给你配 Q14_1
add_executable(Q14_1
        src/Lab14/Q14_1.cpp
)
