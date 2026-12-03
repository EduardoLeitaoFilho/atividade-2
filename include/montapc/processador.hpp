#pragma once

#include <string>

#include "montapc/componente.hpp"
#include "montapc/overclockavel.hpp"

// Processador (CPU): e um componente e cumpre o contrato de overclock.
class Processador final : public Componente, public Overclockavel {
public:
    // Cria um processador e atualiza os contadores de instancias.
    Processador(std::string nomeModelo, int qtdNucleos, double clockFabricaGHz, int tdpWatts);

    // Destroi o processador e decrementa o contador de vivos.
    ~Processador() override;

    // Descreve nucleos e frequencia atual do processador.
    std::string especificacao() const override;

    // Consumo: TDP de fabrica mais o gasto extra do overclock.
    int consumoWatts() const override;

    // Eleva o clock atual em ghzExtra.
    void aplicarOverclock(double ghzExtra) override;

    // Informa se o clock atual esta acima do de fabrica.
    bool emOverclock() const override;

    // Quantos processadores existem agora.
    static int vivos();
    // Quantos processadores ja foram criados no programa.
    static int criados();

private:
    int nucleos;
    double clockFabrica;
    double clockAtual;
    int tdp;

    static inline int totalVivos = 0;
    static inline int totalCriados = 0;
};
