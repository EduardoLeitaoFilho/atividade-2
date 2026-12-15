#pragma once

#include <string>

#include "montapc/configuracao.hpp"

// Contrato de quem mostra ao usuario o banco de memoria: o nucleo avisa o que aconteceu,
// e cada front-end (terminal ou janela) apresenta a sua maneira, sem o nucleo saber qual e.
class Painel {
public:
    // Destrutor virtual: o painel e usado por referencia para a interface.
    virtual ~Painel() = default;

    // Mostra as pecas que estao no banco, uma ficha por peca.
    virtual void mostrarPecas(const BancoDeMemoria& bancoAtual) = 0;

    // Mostra uma linha de estado: o resumo do banco ou o motivo de uma recusa.
    virtual void mostrarStatus(const std::string& texto) = 0;
};
