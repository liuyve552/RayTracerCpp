cmake_minimum_required(VERSION 3.20)
project(RayTracerCpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Source files
set(SOURCES
    src/main.cpp
    src/raytracer.cpp
)

# Create executable
add_executable(RayTracerCpp ${SOURCES})

# Include directories
target_include_directories(RayTracerCpp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Compiler warnings
if(MSVC)
    target_compile_options(RayTracerCpp PRIVATE /W4)
else()
    target_compile_options(RayTracerCpp PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Threading support
find_package(Threads REQUIRED)
target_link_libraries(RayTracerCpp PRIVATE Threads::Threads)

# Output directory
set_target_properties(RayTracerCpp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
