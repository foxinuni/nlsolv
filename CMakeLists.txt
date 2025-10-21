cmake_minimum_required(VERSION 3.10.0)
project(nlsolv VERSION 0.1.0 LANGUAGES C CXX)

# emit compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add debug flags
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")

# Glob all source files at source
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")

# Create the executable
add_executable(nlsolv ${SOURCES})

# Add include directories
target_include_directories(nlsolv PRIVATE "${PROJECT_SOURCE_DIR}/src")