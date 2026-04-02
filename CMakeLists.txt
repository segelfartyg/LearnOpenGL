cmake_minimum_required(VERSION 3.10)
project(CTest C)

set(CMAKE_C_STANDARD 11)

# Add executable
add_executable(main
    main.cpp
    glad.c
)

# Include current directory for headers
target_include_directories(main PRIVATE .)

# Link libraries
target_link_libraries(main
    glfw
    GL
    wayland-client
    wayland-cursor
    wayland-egl
    m
)

# Enable debug symbols (equivalent to -g)
set(CMAKE_BUILD_TYPE Debug)
