#include "painel_terminal.hpp"

#include <iostream>

#include "impressao.hpp"

void PainelDeTerminal::mostrarPecas(const BancoDeMemoria& bancoAtual) {
    std::cout << "  [pecas] " << bancoAtual.size() << " pente(s) no banco:\n";
    for (const auto& pente : bancoAtual) {
        std::cout << "    " << *pente << '\n';
    }
}

void PainelDeTerminal::mostrarStatus(const std::string& texto) {
    std::cout << "  [status] " << texto << '\n';
}
