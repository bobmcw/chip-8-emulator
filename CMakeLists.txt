cmake_minimum_required(VERSION 3.30)
project(chip8 C)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

set(CMAKE_C_STANDARD 11)

add_executable(chip8 src/main.c
                src/file_loader.c
        src/globals.c
        src/globals.c
        src/instruction.h
        src/instruction.c
        src/stack.h
        src/stack.c
        src/timer.h
        src/timer.c
        src/font.c
        src/keypad.h
        src/keypad.c
        src/sound.c
        src/sound.h)

target_link_libraries(chip8 PRIVATE SDL3::SDL3)
