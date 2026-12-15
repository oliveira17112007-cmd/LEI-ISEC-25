cmake_minimum_required(VERSION 3.29)
project(CodigoAula13)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(CodigoAula13
        banco.c
        banco.h
        ex2.c)
