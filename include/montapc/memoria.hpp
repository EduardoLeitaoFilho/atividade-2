#pragma once

#include <string>

#include "montapc/componente.hpp"
#include "montapc/contador_de_instancias.hpp"

// Modulo de memoria RAM com capacidade e tipo (DDR4, DDR5...); conta as suas instancias.
class Memoria final : public Componente, public ContadorDeInstancias<Memoria> {
public:
    // Cria um modulo de memoria com capacidade e tipo.
    Memoria(std::string nomeModelo, int capacidadeEmGB, std::string tipoMemoria);

    // Descreve capacidade e tipo do modulo.
    std::string especificacao() const override;

    // Consumo: cresce com a capacidade do modulo.
    int consumoWatts() const override;

    // Retorna a capacidade do modulo, em GB.
    int getCapacidadeGB() const;

private:
    int capacidadeGB;
    std::string tipo;
};
