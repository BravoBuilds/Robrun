cmake_minimum_required(VERSION 3.20)
project(Robrun VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(WIN32)
    add_executable(robrun WIN32
        src/main.cpp
        src/gui.cpp
        src/logger.cpp
        src/config.cpp
    )
    target_link_libraries(robrun PRIVATE comctl32 comdlg32 gdi32 user32)
else()
    add_executable(robrun
        src/main.cpp
        src/gui.cpp
        src/logger.cpp
        src/config.cpp
    )
endif()

target_include_directories(robrun PRIVATE include)

if(MSVC)
    target_compile_options(robrun PRIVATE /W4 /permissive-)
else()
    target_compile_options(robrun PRIVATE -Wall -Wextra -Wpedantic)
endif()
