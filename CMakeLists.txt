cmake_minimum_required(VERSION 3.15)

project(CKKS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB NTL_SOURCES
    "${CMAKE_SOURCE_DIR}/NTL/src/*.cpp"
)

add_library(ntl STATIC ${NTL_SOURCES})

target_include_directories(ntl PUBLIC
    "${CMAKE_SOURCE_DIR}/NTL/include"
)

target_link_libraries(ntl PUBLIC
    gmp
)

file(GLOB CKKS_SOURCES "${CMAKE_SOURCE_DIR}/src/ckks/*.cpp")
add_library(ckks STATIC ${CKKS_SOURCES})
target_include_directories(ckks PUBLIC "${CMAKE_SOURCE_DIR}/src/ckks")
target_link_libraries(ckks PUBLIC ntl)

add_executable(main src/main.cpp src/tests/power_2_test.hpp
        src/tests/exp_test.hpp
        src/tests/utils.hpp)

target_link_libraries(main PRIVATE ckks)

add_compile_options(
    $<$<CONFIG:Release>:-march=native>
)