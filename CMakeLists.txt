cmake_minimum_required(VERSION 4.4)
project(Muffin C)

set(CMAKE_C_STANDARD 11)
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_executable(Muffin main.c context.c stringview.c ui.c dynarray.c files.c)
target_link_libraries(Muffin ${CURSES_LIBRARIES})
