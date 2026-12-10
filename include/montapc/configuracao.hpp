#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "montapc/componente.hpp"
#include "montapc/memoria.hpp"

// Conjunto de pecas do tipo T: e feito com uma lista de pecas, mas nao e uma lista.
// A definicao inteira fica no cabecalho, porque quem instancia o template precisa ve-la.
template <typename T>
class ConfiguracaoDe final : private std::vector<std::unique_ptr<T>> {
    static_assert(std::is_base_of_v<Componente, T>,
                  "ConfiguracaoDe<T> so monta pecas de hardware: T precisa derivar de Componente, "
                  "senao nao ha consumoWatts() para somar nem fonte para recomendar");
    static_assert(!std::is_pointer_v<T>,
                  "ConfiguracaoDe<T> ja guarda a peca por unique_ptr<T> e e dona dela: com T ponteiro "
                  "ela seria dona so do ponteiro e a peca nunca seria destruida. "
                  "Use ConfiguracaoDe<Memoria>, nao ConfiguracaoDe<Memoria*>");

public:
    // Reexpoe so o que faz sentido: saber quantas pecas o conjunto tem.
    using std::vector<std::unique_ptr<T>>::size;
    using std::vector<std::unique_ptr<T>>::empty;

    // Inicio das pecas, so para leitura: de fora ninguem troca nem apaga uma peca instalada.
    typename std::vector<std::unique_ptr<T>>::const_iterator begin() const {
        return this->cbegin();
    }

    // Fim das pecas, so para leitura.
    typename std::vector<std::unique_ptr<T>>::const_iterator end() const {
        return this->cend();
    }

    // Instala uma peca no conjunto; o conjunto passa a ser o dono dela.
    ConfiguracaoDe& operator+=(std::unique_ptr<T> peca) {
        if (peca) {
            this->push_back(std::move(peca));
        }
        return *this;
    }

    // Soma o consumo de todas as pecas instaladas, em watts.
    int consumoTotalWatts() const {
        int total = 0;
        for (const auto& peca : *this) {
            total += peca->consumoWatts();
        }
        return total;
    }

    // Fonte recomendada: consumo total com 50% de folga, arredondado para cima em 50 W.
    int fonteRecomendadaWatts() const {
        const int comFolga = consumoTotalWatts() * 3 / 2;
        return (comFolga + 49) / 50 * 50;
    }

    // Resumo do conjunto; o que entra nele depende do tipo de peca e e decidido na compilacao.
    std::string resumo() const {
        std::string texto = std::to_string(size()) + " peca(s), " + std::to_string(consumoTotalWatts()) + " W";
        if constexpr (std::is_same_v<T, Memoria>) {
            // Banco de memoria: o que interessa e a capacidade somada dos pentes.
            int totalGB = 0;
            for (const auto& pente : *this) {
                totalGB += pente->getCapacidadeGB();
            }
            texto += ", " + std::to_string(totalGB) + " GB de RAM";
        } else {
            // Montagem completa: o que interessa e a fonte que ela pede.
            texto += ", fonte recomendada " + std::to_string(fonteRecomendadaWatts()) + " W";
        }
        return texto;
    }
};

// A montagem de um computador, com pecas de tipos diferentes: o caso comum continua com nome curto.
using Configuracao = ConfiguracaoDe<Componente>;

// Os pentes de memoria de uma montagem, todos do mesmo tipo.
using BancoDeMemoria = ConfiguracaoDe<Memoria>;
