cmake_minimum_required(VERSION 3.20)
project(Muffin C)

set(CMAKE_C_STANDARD 11)
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_subdirectory(src)
target_link_libraries(Muffin ${CURSES_LIBRARIES})
