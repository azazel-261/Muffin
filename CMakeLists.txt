cmake_minimum_required(VERSION 3.10)
project(Muffin C)

set(CMAKE_C_STANDARD 11)
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_executable(Muffin main.c context.c stringview.c main_menu.c dynarray.c files.c path_menu.c)
target_link_libraries(Muffin ${CURSES_LIBRARIES})
