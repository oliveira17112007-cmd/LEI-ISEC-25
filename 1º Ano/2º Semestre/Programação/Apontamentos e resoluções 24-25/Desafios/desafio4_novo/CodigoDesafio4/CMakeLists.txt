cmake_minimum_required(VERSION 3.29)
project(CodigoDesafio4 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(CodigoDesafio4
    main.c
    parque.c
    parque.h)
