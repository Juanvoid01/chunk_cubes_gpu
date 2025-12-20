cmake_minimum_required(VERSION 3.28.3)
project(chunk_cubes_gpu VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_COMPILER "clang++")

set(SOURCES 
    src/main.cpp
    src/app/app.cpp
    src/renderer/renderer.cpp
    src/logic/logic.cpp
    src/logic/camera.cpp

)

set(DEBUG_FLAGS 
    "-Wall"                 # Common warnings
    "-Wextra"                # Extra warnings
    "-Wpedantic"             # Enforce strict ISO C++
    "-Wshadow"               # Warn when a variable shadows another
    "-Wnon-virtual-dtor"     # Warn if a class with virtual functions has a non-virtual destructor
    "-Wunused"               # Warn on anything unused
    "-Woverloaded-virtual"   # Warn if you accidentally hide a virtual function
    "-g"                     # Debug symbols
    "-O0"                    # Disable optimizations for clean stepping
    "-fno-omit-frame-pointer" # Better stack traces

    "-Wconversion"              # Warns about implicit type conversions (crucial for math)
    "-Wdouble-promotion"        # Warns if float is accidentally promoted to double
    "-Wnull-dereference"        # Static analysis for null pointers
    "-Wformat=2"                # Strict checking for printf/format strings
    "-Wcast-align"              # Warns on pointer casts that increase alignment
    "-Wmissing-noreturn"        # Suggests '[[noreturn]]' for better optimization
    
    # Sanitizers (The "Safety Net")
    #"-fsanitize=address"        # Memory errors
    #"-fsanitize=undefined"      # Undefined behavior
    #"-fsanitize=integer"        # Finds overflows/signed issues
    #"-fstack-protector-all"     # Adds buffer overflow guards
)

set(RELEASE_FLAGS 
    "-O3"                    # Maximum optimization
    "-DNDEBUG"               # Disable asserts
    #"-march=native"          # Optimize for YOUR specific CPU (AVX, etc.)
    "-flto"                  # Link Time Optimization (optimizes across .cpp files)
    "-fstrict-aliasing"      # Assume pointers to different types don't overlap
    "-fomit-frame-pointer"   # Free up a register for performance
    #"-ffast-math"            # Breaks some IEEE rules for huge speed gains in math
)

set(RELEASE_FLAGS "-O3" "-DNDEBUG")

find_package(SDL3 REQUIRED)

add_executable(${PROJECT_NAME} ${SOURCES})

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE ${DEBUG_FLAGS})
    message(STATUS "Configuring for Debug build...")
else()
    target_compile_options(${PROJECT_NAME} PRIVATE ${RELEASE_FLAGS})
    message(STATUS "Configuring for Release build...")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)


target_include_directories(${PROJECT_NAME} PRIVATE 
    external
    include/app
    include/renderer
    include/logic
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)