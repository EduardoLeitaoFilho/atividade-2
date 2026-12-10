#pragma once

#include <string>

#include "montapc/componente.hpp"
#include "montapc/contador_de_instancias.hpp"

// Placa-mae com soquete de processador e numero de slots de memoria; conta as suas instancias.
class PlacaMae final : public Componente, public ContadorDeInstancias<PlacaMae> {
public:
    // Cria uma placa-mae com soquete e quantidade de slots.
    PlacaMae(std::string nomeModelo, std::string soqueteCpu, int qtdSlots);

    // Descreve soquete e slots de memoria da placa.
    std::string especificacao() const override;

    // Consumo: chipset mais um gasto por slot de memoria.
    int consumoWatts() const override;

private:
    std::string soquete;
    int slotsMemoria;
};
