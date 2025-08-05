cmake_minimum_required(VERSION 3.10)

project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

if(MSVC)
    set(CMAKE_C_FLAGS_RELEASE "/MT")
    set(CMAKE_CXX_FLAGS_RELEASE "/MT")
    set(CMAKE_C_FLAGS_DEBUG "/MTd")
    set(CMAKE_CXX_FLAGS_DEBUG "/MTd")
endif()

include_directories(headers)

add_executable(SnakeGame main.cpp empty_space.cpp game_functions.cpp Apple.cpp snake.cpp ui.cpp utility_functions.cpp)

if(WIN32)
    target_link_libraries(SnakeGame PRIVATE user32)
endif()