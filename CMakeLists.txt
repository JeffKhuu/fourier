cmake_minimum_required(VERSION 4.3)
project(fourier LANGUAGES CXX)

# Force standard C++ version if using C++
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

set(CORE_SOURCES
	src/main.cpp
	src/svg.cpp
	src/dft.cpp
)

# Enable FetchContent module
include(FetchContent)

# Declare raylib dependency and specify version
FetchContent_Declare(
				raylib
				GIT_REPOSITORY https://github.com/raysan5/raylib
				GIT_TAG        master # Alternatively, use a stable release tag like "5.0"
)

# Optional: Disable raylib tests and examples to speed up compile times
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Make raylib targets available to the project
FetchContent_MakeAvailable(raylib)

# Suppress specific warnings for raylib headers only
set_property(TARGET raylib PROPERTY COMPILE_FLAGS "-Wno-missing-field-initializers")

# Add include directory for headers
include_directories(include)

# Define your project's executable and source files
add_executable(${PROJECT_NAME} ${CORE_SOURCES})

# Link raylib to your executable
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Add Compilation Flags
target_compile_options(${PROJECT_NAME} PRIVATE )
