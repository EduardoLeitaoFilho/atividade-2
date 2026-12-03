#include "montapc/componente.hpp"

#include <utility>

Componente::Componente(std::string nomeModelo) : modelo(std::move(nomeModelo)) {}

const std::string& Componente::getModelo() const {
    return modelo;
}

std::string Componente::ficha() const {
    // A moldura e sempre a mesma; especificacao() e consumoWatts() mudam por peca.
    return "[" + modelo + "] " + especificacao() + " | " + std::to_string(consumoWatts()) + " W";
}

std::ostream& operator<<(std::ostream& saida, const Componente& peca) {
    return saida << peca.ficha();
}
