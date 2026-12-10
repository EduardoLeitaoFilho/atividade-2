#pragma once

#include <string>

#include "montapc/componente.hpp"
#include "montapc/contador_de_instancias.hpp"
#include "montapc/overclockavel.hpp"

// Processador (CPU): e um componente, cumpre o contrato de overclock e conta as suas instancias.
class Processador final : public Componente,
                          public Overclockavel,
                          public ContadorDeInstancias<Processador> {
public:
    // Cria um processador com nucleos, clock de fabrica e TDP.
    Processador(std::string nomeModelo, int qtdNucleos, double clockFabricaGHz, int tdpWatts);

    // Descreve nucleos e frequencia atual do processador.
    std::string especificacao() const override;

    // Consumo: TDP de fabrica mais o gasto extra do overclock.
    int consumoWatts() const override;

    // Eleva o clock atual em ghzExtra.
    void aplicarOverclock(double ghzExtra) override;

    // Informa se o clock atual esta acima do de fabrica.
    bool emOverclock() const override;

private:
    int nucleos;
    double clockFabrica;
    double clockAtual;
    int tdp;
};
