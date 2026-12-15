cmake_minimum_required(VERSION 3.29)
project(desafio4_novo C)

set(CMAKE_C_STANDARD 11)

include_directories(CodigoDesafio4)

add_executable(desafio4_novo
    CodigoDesafio4/main.c
    CodigoDesafio4/parque.c
    CodigoDesafio4/parque.h)
