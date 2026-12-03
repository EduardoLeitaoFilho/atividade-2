#include "montapc/configuracao.hpp"

#include <utility>

std::vector<std::unique_ptr<Componente>>::const_iterator Configuracao::begin() const {
    return std::vector<std::unique_ptr<Componente>>::cbegin();
}

std::vector<std::unique_ptr<Componente>>::const_iterator Configuracao::end() const {
    return std::vector<std::unique_ptr<Componente>>::cend();
}

Configuracao& Configuracao::operator+=(std::unique_ptr<Componente> peca) {
    if (peca) {
        push_back(std::move(peca));
    }
    return *this;
}

int Configuracao::consumoTotalWatts() const {
    int total = 0;
    for (const auto& peca : *this) {
        total += peca->consumoWatts();
    }
    return total;
}

int Configuracao::fonteRecomendadaWatts() const {
    const int comFolga = consumoTotalWatts() * 3 / 2;
    return (comFolga + 49) / 50 * 50;
}
