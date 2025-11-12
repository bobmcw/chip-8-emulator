cmake_minimum_required(VERSION 3.16)
project(chip8 C)

set(CMAKE_C_STANDARD 11)

# --- Find the pre-built DYNAMIC library ---
find_package(SDL3 REQUIRED)

add_executable(chip8
        src/main.c
        src/file_loader.c
        src/instruction.c
        src/stack.c
        src/timer.c
        src/font.c
        src/keypad.c
        src/sound.c
        src/chip8.c
        src/display.c
        src/clock.c
)
# define debug macro if building debug
target_compile_definitions(chip8 PRIVATE $<$<CONFIG:Debug>:DEBUG=1>)

# --- Link against the DYNAMIC library ---
# This automatically adds include paths and link flags
target_link_libraries(chip8 PRIVATE SDL3::SDL3)