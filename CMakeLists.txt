cmake_minimum_required(VERSION 3.16)
project(montapc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Portao de avisos da Unidade I: qualquer aviso vira erro.
set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

# O nucleo: as classes do dominio, numa biblioteca que nao conhece o terminal nem o Qt.
add_library(montapc_classes STATIC
    src/componente.cpp
    src/processador.cpp
    src/memoria.cpp
    src/placa_mae.cpp
    src/erro.cpp
    src/catalogo.cpp
)
target_include_directories(montapc_classes PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(montapc_classes PRIVATE ${PORTAO_DE_AVISOS})

# Front-end de terminal: o programa de demonstracao, que liga no nucleo.
add_executable(montapc
    terminal/main.cpp
    terminal/impressao.cpp
    terminal/painel_terminal.cpp
)
target_link_libraries(montapc PRIVATE montapc_classes)
target_compile_options(montapc PRIVATE ${PORTAO_DE_AVISOS})
