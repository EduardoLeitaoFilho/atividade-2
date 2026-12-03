#pragma once

#include <string>

#include "montapc/componente.hpp"

// Modulo de memoria RAM com capacidade e tipo (DDR4, DDR5...).
class Memoria final : public Componente {
public:
    // Cria um modulo de memoria e atualiza os contadores de instancias.
    Memoria(std::string nomeModelo, int capacidadeEmGB, std::string tipoMemoria);

    // Destroi o modulo e decrementa o contador de vivos.
    ~Memoria() override;

    // Descreve capacidade e tipo do modulo.
    std::string especificacao() const override;

    // Consumo: cresce com a capacidade do modulo.
    int consumoWatts() const override;

    // Quantos modulos de memoria existem agora.
    static int vivos();
    // Quantos modulos de memoria ja foram criados no programa.
    static int criados();

private:
    int capacidadeGB;
    std::string tipo;

    static inline int totalVivos = 0;
    static inline int totalCriados = 0;
};
