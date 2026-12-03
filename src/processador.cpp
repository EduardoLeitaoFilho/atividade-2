#include "montapc/processador.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

Processador::Processador(std::string nomeModelo, int qtdNucleos, double clockFabricaGHz, int tdpWatts)
    : Componente(std::move(nomeModelo)),
      nucleos(qtdNucleos),
      clockFabrica(clockFabricaGHz),
      clockAtual(clockFabricaGHz),
      tdp(tdpWatts) {
    ++totalVivos;
    ++totalCriados;
}

Processador::~Processador() {
    --totalVivos;
}

std::string Processador::especificacao() const {
    std::ostringstream texto;
    texto << "CPU " << nucleos << " nucleos @ " << std::fixed << std::setprecision(1) << clockAtual << " GHz";
    if (emOverclock()) {
        texto << " (overclock)";
    }
    return texto.str();
}

int Processador::consumoWatts() const {
    // Cada GHz acima do de fabrica custa cerca de 40 W a mais.
    return tdp + static_cast<int>(std::lround((clockAtual - clockFabrica) * 40.0));
}

void Processador::aplicarOverclock(double ghzExtra) {
    if (ghzExtra > 0.0) {
        clockAtual += ghzExtra;
    }
}

bool Processador::emOverclock() const {
    return clockAtual > clockFabrica;
}

int Processador::vivos() {
    return totalVivos;
}

int Processador::criados() {
    return totalCriados;
}
