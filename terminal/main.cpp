/* Montador de PC: prototipo de um sistema de recomendacao de configuracao
de computadores. Cada peca de hardware e um Componente; uma Configuracao
reune as pecas escolhidas e recomenda a fonte de alimentacao. */

#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "montapc/contrato.hpp"

#include "montapc/catalogo.hpp"
#include "montapc/configuracao.hpp"
#include "montapc/erro.hpp"
#include "montapc/memoria.hpp"
#include "montapc/overclockavel.hpp"
#include "montapc/placa_mae.hpp"
#include "montapc/processador.hpp"

#include "impressao.hpp"
#include "painel_terminal.hpp"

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

// Mostra a resposta de interpretarMemoria para uma linha: o modulo lido ou o motivo da recusa.
static void mostrarInterpretacao(std::string_view linha) {
    const ResultadoDeMemoria resultado = interpretarMemoria(linha);
    std::cout << "  interpretarMemoria(\"" << linha << "\") -> ";
    if (const Recusa* motivo = std::get_if<Recusa>(&resultado)) {
        std::cout << "recusado: " << descrever(*motivo) << '\n';
    } else {
        std::cout << "ok, " << *std::get<std::unique_ptr<Memoria>>(resultado) << '\n';
    }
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

    std::cout << "\n=== 5. os erros ===\n";
    {
        // variant: uma linha boa e quatro recusadas, cada uma com o seu motivo.
        mostrarInterpretacao("Kingston Fury Beast;16;DDR5");
        mostrarInterpretacao("");
        mostrarInterpretacao("Kingston Fury Beast;16");
        mostrarInterpretacao("Kingston Fury Beast;dezesseis;DDR5");
        mostrarInterpretacao("Kingston Fury Beast;128;DDR5");

        // optional: o arquivo ausente e ausencia de resultado, nao erro.
        const std::filesystem::path semCatalogo = "catalogo/nao_existe.txt";
        const std::optional<std::string> catalogo = carregarCatalogo(semCatalogo);
        std::cout << "  carregarCatalogo(\"" << semCatalogo.string() << "\") -> "
                  << (catalogo ? "catalogo carregado" : "nullopt") << '\n';
        try {
            const std::string texto = carregarCatalogoOuLancar(semCatalogo);
            std::cout << "  carregarCatalogoOuLancar -> " << texto.size() << " bytes\n";
        } catch (const ErroDeMontagem& erro) {
            std::cout << "  carregarCatalogoOuLancar(\"" << semCatalogo.string() << "\") -> lancou: " << erro.what()
                      << '\n';
        }

        // O par de promessas, com a MESMA entrada ruim: uma responde, a outra lanca.
        const std::string_view linhaRuim = "Kingston Fury Beast;16;DDR9";
        std::cout << "  par de promessas, mesma entrada \"" << linhaRuim << "\":\n";
        const ResultadoDeMemoria resposta = interpretarMemoria(linhaRuim);
        if (const Recusa* motivo = std::get_if<Recusa>(&resposta)) {
            std::cout << "    interpretarMemoria -> respondeu: recusado, " << descrever(*motivo) << '\n';
        }
        try {
            const std::unique_ptr<Memoria> pente = exigirMemoria(linhaRuim);
            std::cout << "    exigirMemoria      -> devolveu " << *pente << '\n';
        } catch (const PecaInvalida& erro) {
            std::cout << "    exigirMemoria      -> lancou: " << erro.what() << '\n';
        }
    }

    std::cout << "\n=== 6. o painel (o mesmo nucleo que a janela usa) ===\n";
    {
        // O nucleo avisa o Painel; aqui quem esta na frente e o terminal.
        PainelDeTerminal painel;
        BancoDeMemoria banco;
        adicionarPente(banco, "Kingston Fury Beast;16;DDR5", painel);
        adicionarPente(banco, "Kingston Fury Beast;16;DDR9", painel);
        try {
            importarCatalogo(banco, "catalogo/memorias.txt", painel);
        } catch (const CatalogoInacessivel& erro) {
            std::cout << "  [erro] " << erro.what() << '\n';
        }
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
