/* Montador de PC: prototipo de um sistema de recomendacao de configuracao
de computadores. Cada peca de hardware e um Componente; uma Configuracao
reune as pecas escolhidas e recomenda a fonte de alimentacao. */

#include <iostream>
#include <memory>
#include <vector>

#include "montapc/memoria.hpp"
#include "montapc/placa_mae.hpp"
#include "montapc/processador.hpp"

// Soma os objetos vivos de todas as pecas concretas.
static int totalVivos() {
    return Processador::vivos() + Memoria::vivos() + PlacaMae::vivos();
}

// Soma os objetos ja criados de todas as pecas concretas.
static int totalCriados() {
    return Processador::criados() + Memoria::criados() + PlacaMae::criados();
}

// Imprime os contadores de cada peca concreta e o total.
static void mostrarContadores(const char* momento) {
    std::cout << "  " << momento << ": Processador=" << Processador::vivos()
              << " Memoria=" << Memoria::vivos() << " PlacaMae=" << PlacaMae::vivos()
              << " vivos=" << totalVivos() << " criados=" << totalCriados() << '\n';
}

int main() {
    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        std::vector<std::unique_ptr<Componente>> estoque;
        estoque.push_back(std::make_unique<Processador>("AMD Ryzen 7 7700X", 8, 4.5, 105));
        estoque.push_back(std::make_unique<Memoria>("Kingston Fury Beast", 16, "DDR5"));
        estoque.push_back(std::make_unique<PlacaMae>("Asus TUF B650-Plus", "AM5", 4));

        // Percorre pela base: cada peca responde a sua maneira, sem perguntar o tipo.
        for (const auto& peca : estoque) {
            std::cout << "  " << *peca << '\n';
        }
    }

    std::cout << "\n=== 3. os contadores ===\n";
    {
        Processador cpu("AMD Ryzen 5 7600", 6, 3.8, 65);
        Memoria pente1("Kingston Fury Beast", 8, "DDR5");
        Memoria pente2("Kingston Fury Beast", 8, "DDR5");
        PlacaMae placa("Gigabyte B650M DS3H", "AM5", 4);
        mostrarContadores("dentro do escopo");
    }
    mostrarContadores("depois do escopo");

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
