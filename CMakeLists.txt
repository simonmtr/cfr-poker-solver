cmake_minimum_required(VERSION 3.20)
project(cfr_poker_solver CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_executable(rps src/rps.cpp)
target_compile_options(rps PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
target_link_options(rps PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
