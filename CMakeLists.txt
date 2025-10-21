cmake_minimum_required(VERSION 3.10.0)
project(nlsolv VERSION 0.1.0 LANGUAGES C CXX)

# Glob all source files at source
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")

# Create the executable
add_executable(nlsolv ${SOURCES})

# Add include directories
target_include_directories(nlsolv PRIVATE "${PROJECT_SOURCE_DIR}/src")