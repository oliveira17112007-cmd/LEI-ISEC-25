cmake_minimum_required(VERSION 3.29)
project(Ficha_10 C)

set(CMAKE_C_STANDARD 11)

include_directories(Aula10)

add_executable(Ficha_10
    Aula10/funcoes.c
    Aula10/funcoes.h
    Aula10/main.c)
