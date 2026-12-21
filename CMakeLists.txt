cmake_minimum_required(VERSION 4.5)
project(schedule_generator C)

set(CMAKE_C_STANDARD 11)

add_executable(schedule_generator main.c
        schedulegenerator.c
        schedulegenerator.h
        matchpredictor.c
        matchpredictor.h)

add_compile_options("$<$<CONFIG:Release>:-O3>")