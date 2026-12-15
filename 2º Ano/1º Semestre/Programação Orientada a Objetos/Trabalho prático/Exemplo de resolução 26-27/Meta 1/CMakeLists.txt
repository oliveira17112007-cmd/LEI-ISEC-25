cmake_minimum_required(VERSION 3.20)
project(TrabalhoPOO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TrabalhoPOO
    main.cpp
    Comando.h
    ComandoFabrica.h
    ComandoFim.h
    ComandoLPosicao.h
    Ecra.h
    Fabrica.h
    Posicao.h
    Settings.h
    Simulador.h
    Terreno.h
    Ecra.cpp
    Terreno.cpp
    Posicao.cpp
    Fabrica.cpp
    Simulador.cpp
    ComandoFabrica.cpp
    ComandoLPosicao.cpp
    ComandoFim.cpp
)

target_include_directories(TrabalhoPOO PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(TrabalhoPOO PRIVATE -Wall -Wextra -Wpedantic)
endif()
