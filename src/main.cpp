/* Montador de PC: prototipo de um sistema de recomendacao de configuracao
de computadores. Cada peca de hardware e um Componente; uma Configuracao
reune as pecas escolhidas e recomenda a fonte de alimentacao. */

#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "montapc/contrato.hpp"

#include "montapc/configuracao.hpp"
#include "montapc/memoria.hpp"
#include "montapc/overclockavel.hpp"
#include "montapc/placa_mae.hpp"
#include "montapc/processador.hpp"

// Soma os objetos vivos de todas as pecas concretas (um contador do CRTP por tipo).
static int totalVivos() {
    return Processador::vivos + Memoria::vivos + PlacaMae::vivos;
}

// Soma os objetos ja criados de todas as pecas concretas.
static int totalCriados() {
    return Processador::criados + Memoria::criados + PlacaMae::criados;
}

// Imprime os contadores de cada peca concreta e o total.
static void mostrarContadores(const char* momento) {
    std::cout << "  " << momento << ": Processador=" << Processador::vivos
              << " Memoria=" << Memoria::vivos << " PlacaMae=" << PlacaMae::vivos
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

    std::cout << "\n=== 2. os operadores ===\n";
    {
        auto cpu = std::make_unique<Processador>("Intel Core i7-13700K", 16, 3.4, 125);
        std::cout << "  operator<<, de fabrica: " << *cpu << '\n';

        Overclockavel& turbinavel = *cpu; // usa o processador pelo contrato de overclock
        turbinavel.aplicarOverclock(0.6);
        std::cout << "  operator<<, overclock : " << *cpu << '\n';

        Configuracao pc;
        pc += std::move(cpu);
        pc += std::make_unique<Memoria>("Corsair Vengeance", 16, "DDR5");
        pc += std::make_unique<Memoria>("Corsair Vengeance", 16, "DDR5");
        pc += std::make_unique<PlacaMae>("Asus ROG Strix Z790", "LGA1700", 4);

        std::cout << "  operator+=, configuracao com " << pc.size() << " pecas:\n";
        for (const auto& peca : pc) {
            std::cout << "    " << *peca << '\n';
        }
        std::cout << "  consumo total: " << pc.consumoTotalWatts()
                  << " W | fonte recomendada: " << pc.fonteRecomendadaWatts() << " W\n";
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

    std::cout << "\n=== 4. os templates ===\n";
    {
        // O mesmo template, instanciado com dois T: a montagem mista e o banco de memoria.
        Configuracao pc;
        pc += std::make_unique<Processador>("AMD Ryzen 5 7600", 6, 3.8, 65);
        pc += std::make_unique<PlacaMae>("Gigabyte B650M DS3H", "AM5", 4);
        pc += std::make_unique<Memoria>("Kingston Fury Beast", 16, "DDR5");

        BancoDeMemoria banco;
        banco += std::make_unique<Memoria>("Corsair Vengeance", 16, "DDR5");
        banco += std::make_unique<Memoria>("Corsair Vengeance", 16, "DDR5");

        std::cout << "  ConfiguracaoDe<Componente>: " << pc.resumo() << '\n';
        std::cout << "  ConfiguracaoDe<Memoria>   : " << banco.resumo() << '\n';
        std::cout << "  sao o mesmo tipo? "
                  << (std::is_same_v<ConfiguracaoDe<Componente>, ConfiguracaoDe<Memoria>> ? "sim" : "nao") << '\n';

        // Cada classe herda de ContadorDeInstancias<ela mesma>, logo cada uma tem o seu contador.
        std::cout << "  CRTP: Processador::vivos=" << Processador::vivos << " Memoria::vivos=" << Memoria::vivos
                  << " PlacaMae::vivos=" << PlacaMae::vivos << '\n';
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
