cmake_minimum_required(VERSION 3.28)
project(yabchip8 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL2 REQUIRED)

# Créer le lien symbolique pour compile_commands.json
if(CMAKE_EXPORT_COMPILE_COMMANDS)
  execute_process(
    COMMAND
    ${CMAKE_COMMAND} -E create_symlink
    ${CMAKE_BINARY_DIR}/compile_commands.json
    ${CMAKE_SOURCE_DIR}/compile_commands.json)
endif()

add_executable(yabchip8 main.c src/display.c src/cpu.c src/audio.c src/keypad.c
  src/disassembler.c src/text.c src/menu.c src/romlist.c
  src/disasm_view.c)

target_link_libraries(yabchip8 PRIVATE SDL2::SDL2 m)
