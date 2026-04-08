cmake_minimum_required(VERSION 3.14)
project(black_scholes_options LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(black_scholes STATIC
  src/black_scholes.cpp
)
target_include_directories(black_scholes PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(black_scholes_pricer src/main.cpp)
target_link_libraries(black_scholes_pricer PRIVATE black_scholes)
