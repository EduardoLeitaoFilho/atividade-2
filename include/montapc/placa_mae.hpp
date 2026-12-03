#pragma once

#include <string>

#include "montapc/componente.hpp"

// Placa-mae com soquete de processador e numero de slots de memoria.
class PlacaMae final : public Componente {
public:
    // Cria uma placa-mae e atualiza os contadores de instancias.
    PlacaMae(std::string nomeModelo, std::string soqueteCpu, int qtdSlots);

    // Destroi a placa-mae e decrementa o contador de vivos.
    ~PlacaMae() override;

    // Descreve soquete e slots de memoria da placa.
    std::string especificacao() const override;

    // Consumo: chipset mais um gasto por slot de memoria.
    int consumoWatts() const override;

    // Quantas placas-mae existem agora.
    static int vivos();
    // Quantas placas-mae ja foram criadas no programa.
    static int criados();

private:
    std::string soquete;
    int slotsMemoria;

    static inline int totalVivos = 0;
    static inline int totalCriados = 0;
};
