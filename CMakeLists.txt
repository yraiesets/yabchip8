cmake_minimum_required(VERSION 3.28)
project(yabchip8 C)

set(CMAKE_C_STANDARD 11)

add_executable(yabchip8 main.c
        src/disassembler.c
        includes/disassembler.h)
