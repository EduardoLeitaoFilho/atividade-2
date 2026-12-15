#pragma once

#include <string>

#include "montapc/painel.hpp"

// Painel do terminal: mostra as pecas e o estado do banco escrevendo no std::cout.
class PainelDeTerminal final : public Painel {
public:
    // Imprime a ficha de cada pente do banco.
    void mostrarPecas(const BancoDeMemoria& bancoAtual) override;

    // Imprime a linha de estado.
    void mostrarStatus(const std::string& texto) override;
};
