#include "montapc/memoria.hpp"

#include <utility>

Memoria::Memoria(std::string nomeModelo, int capacidadeEmGB, std::string tipoMemoria)
    : Componente(std::move(nomeModelo)), capacidadeGB(capacidadeEmGB), tipo(std::move(tipoMemoria)) {
    ++totalVivos;
    ++totalCriados;
}

Memoria::~Memoria() {
    --totalVivos;
}

std::string Memoria::especificacao() const {
    return "RAM " + std::to_string(capacidadeGB) + " GB " + tipo;
}

int Memoria::consumoWatts() const {
    // Base de 3 W por modulo mais 1 W a cada 8 GB.
    return 3 + capacidadeGB / 8;
}

int Memoria::vivos() {
    return totalVivos;
}

int Memoria::criados() {
    return totalCriados;
}
