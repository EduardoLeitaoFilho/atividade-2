#pragma once

#include <memory>
#include <vector>

#include "montapc/componente.hpp"

// Montagem de um computador: e feita com uma lista de pecas, mas nao e uma lista.
class Configuracao final : private std::vector<std::unique_ptr<Componente>> {
public:
    // Reexpoe so o que faz sentido: saber quantas pecas a montagem tem.
    using std::vector<std::unique_ptr<Componente>>::size;
    using std::vector<std::unique_ptr<Componente>>::empty;

    // Inicio das pecas, so para leitura: de fora ninguem troca nem apaga uma peca instalada.
    std::vector<std::unique_ptr<Componente>>::const_iterator begin() const;
    // Fim das pecas, so para leitura.
    std::vector<std::unique_ptr<Componente>>::const_iterator end() const;

    // Instala uma peca na montagem; a configuracao passa a ser a dona dela.
    Configuracao& operator+=(std::unique_ptr<Componente> peca);

    // Soma o consumo de todas as pecas instaladas, em watts.
    int consumoTotalWatts() const;

    // Fonte recomendada: consumo total com 50% de folga, arredondado para cima em 50 W.
    int fonteRecomendadaWatts() const;
};
