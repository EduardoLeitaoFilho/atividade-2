#pragma once

// Contrato de peca que aceita overclock: pode operar acima da frequencia de fabrica.
class Overclockavel {
public:
    // Destrutor virtual: a interface pode ser usada por ponteiro/referencia.
    virtual ~Overclockavel() = default;

    // Eleva a frequencia de operacao em ghzExtra acima da atual.
    virtual void aplicarOverclock(double ghzExtra) = 0;

    // Informa se a peca esta operando acima da frequencia de fabrica.
    virtual bool emOverclock() const = 0;
};
