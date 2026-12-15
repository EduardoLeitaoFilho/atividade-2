cmake_minimum_required(VERSION 3.16)
project(montapc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Liga ou desliga o front-end grafico. Desligado (-DMONTAPC_GUI=OFF), o Qt nem e procurado.
option(MONTAPC_GUI "Constroi o front-end grafico em Qt 6 (montapc_gui)" ON)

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

# Front-end grafico: tudo o que e do Qt fica dentro deste bloco.
if(MONTAPC_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    # O moc gera o codigo que a macro Q_OBJECT promete.
    set(CMAKE_AUTOMOC ON)

    add_executable(montapc_gui
        gui/main.cpp
        gui/janela_montador.hpp
        gui/janela_montador.cpp
    )
    # Ligando pelo alvo importado, os cabecalhos do Qt entram como de sistema e o portao vale so para o nosso codigo.
    target_link_libraries(montapc_gui PRIVATE montapc_classes Qt6::Widgets)
    target_compile_options(montapc_gui PRIVATE ${PORTAO_DE_AVISOS})
endif()
