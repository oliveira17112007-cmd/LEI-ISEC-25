cmake_minimum_required(VERSION 3.20)
project(TrabalhoPOO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TrabalhoPOO
    main.cpp
    Comando.h
    Comandos.h
    Ecra.h
    Fabrica.h
    Maquina.h
    Posicao.h
    Settings.h
    Silo.h
    Simulador.h
    Terreno.h
    Perfuradora.h
    Transportador.h
    Refinaria.h
    Oficina.h
    Lancador.h
    Comandos.cpp
    Ecra.cpp
    Fabrica.cpp
    Maquina.cpp
    Posicao.cpp
    Silo.cpp
    Simulador.cpp
    Terreno.cpp
    Comando.cpp
    Perfuradora.cpp
    Transportador.cpp
    Refinaria.cpp
    Oficina.cpp
    Lancador.cpp
)

target_include_directories(TrabalhoPOO PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(TrabalhoPOO PRIVATE -Wall -Wextra -Wpedantic)
endif()
