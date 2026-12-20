cmake_minimum_required(VERSION 3.20)
project(cfr_poker_solver CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_compile_options($<$<CONFIG:Debug>:-fsanitize=address,undefined>)
add_link_options($<$<CONFIG:Debug>:-fsanitize=address,undefined>)

add_library(rps_core src/rps.cpp)
target_include_directories(rps_core PUBLIC src)
add_library(kuhn_core src/kuhn.cpp src/cfr.cpp)
target_include_directories(kuhn_core PUBLIC src)

add_executable(cfr src/main.cpp)
target_link_libraries(cfr PRIVATE rps_core)
target_link_libraries(cfr PRIVATE kuhn_core)

add_executable(rps_tests tests/test_rps.cpp)
target_link_libraries(rps_tests PRIVATE rps_core)
add_executable(kuhn_tests tests/test_kuhn.cpp)
target_link_libraries(kuhn_tests PRIVATE kuhn_core)
add_executable(cfr_tests tests/test_cfr.cpp)
target_link_libraries(cfr_tests PRIVATE kuhn_core)

enable_testing()
add_test(NAME rps_tests COMMAND rps_tests)
add_test(NAME kuhn_tests COMMAND kuhn_tests)
add_test(NAME cfr_tests COMMAND cfr_tests)
