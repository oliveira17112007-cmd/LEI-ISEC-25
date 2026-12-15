cmake_minimum_required(VERSION 3.29)
project(codigo C)

set(CMAKE_C_STANDARD 23)

add_executable(codigo main.c  agenda.h
        agenda.c)
