#include "montapc/placa_mae.hpp"

#include <utility>

PlacaMae::PlacaMae(std::string nomeModelo, std::string soqueteCpu, int qtdSlots)
    : Componente(std::move(nomeModelo)), soquete(std::move(soqueteCpu)), slotsMemoria(qtdSlots) {
    ++totalVivos;
    ++totalCriados;
}

PlacaMae::~PlacaMae() {
    --totalVivos;
}

std::string PlacaMae::especificacao() const {
    return "Placa-mae soquete " + soquete + ", " + std::to_string(slotsMemoria) + " slots de memoria";
}

int PlacaMae::consumoWatts() const {
    // Chipset em torno de 25 W mais 5 W por slot de memoria.
    return 25 + 5 * slotsMemoria;
}

int PlacaMae::vivos() {
    return totalVivos;
}

int PlacaMae::criados() {
    return totalCriados;
}
