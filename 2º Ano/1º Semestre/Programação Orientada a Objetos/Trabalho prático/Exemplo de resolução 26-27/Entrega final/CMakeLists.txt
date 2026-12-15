cmake_minimum_required(VERSION 3.20)
project(TrabalhoPOO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TrabalhoPOO
    main.cpp
    Settings.h

    # Simulador e ecra
    Simulador.h Simulador.cpp
    Ecra.h Ecra.cpp

    # Fabrica e engenheiros
    Fabrica.h Fabrica.cpp
    Engenheiro.h Engenheiro.cpp

    # Terreno
    Terreno.h Terreno.cpp
    Solo.h Solo.cpp
    Cratera.h Cratera.cpp
    Deposito.h Deposito.cpp
    DepositoFerro.h DepositoFerro.cpp
    DepositoSilicio.h DepositoSilicio.cpp
    DepositoGelo.h DepositoGelo.cpp

    # Itens
    Item.h Item.cpp
    MateriaPrima.h MateriaPrima.cpp
    MinerioFerro.h MinerioFerro.cpp
    SilicioBruto.h SilicioBruto.cpp
    Gelo.h Gelo.cpp
    ProdutoRefinado.h ProdutoRefinado.cpp
    PlacaFerro.h PlacaFerro.cpp
    SilicioPuro.h SilicioPuro.cpp
    Agua.h Agua.cpp
    KitHabitat.h KitHabitat.cpp

    # Maquinas
    Maquina.h Maquina.cpp
    Perfuradora.h Perfuradora.cpp
    Transportador.h Transportador.cpp
    Refinaria.h Refinaria.cpp
    Oficina.h Oficina.cpp
    Silo.h Silo.cpp
    Lancador.h Lancador.cpp

    # Comandos
    Comando.h Comando.cpp
    ComandoFabrica.h ComandoFabrica.cpp
    ComandoCarrega.h ComandoCarrega.cpp
    ComandoAvanca.h ComandoAvanca.cpp
    ComandoCompra.h ComandoCompra.cpp
    ComandoVende.h ComandoVende.cpp
    ComandoRoda.h ComandoRoda.cpp
    ComandoMelhora.h ComandoMelhora.cpp
    ComandoContrata.h ComandoContrata.cpp
    ComandoAtribui.h ComandoAtribui.cpp
    ComandoDespede.h ComandoDespede.cpp
    ComandoEstado.h ComandoEstado.cpp
    ComandoLPosicao.h ComandoLPosicao.cpp
    ComandoGrava.h ComandoGrava.cpp
    ComandoRecupera.h ComandoRecupera.cpp
    ComandoExecuta.h ComandoExecuta.cpp
    ComandoAjuda.h ComandoAjuda.cpp
    ComandoFim.h ComandoFim.cpp
)

target_include_directories(TrabalhoPOO PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(TrabalhoPOO PRIVATE -Wall -Wextra -Wpedantic)
endif()
