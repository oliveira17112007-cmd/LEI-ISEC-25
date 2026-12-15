cmake_minimum_required(VERSION 3.29)
project(codigo C)

set(CMAKE_C_STANDARD 23)

add_executable(codigo main.c ponto.c
        retangulo.c
        retangulo.h)
