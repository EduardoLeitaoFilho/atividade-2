#pragma once

// Apresentacao no terminal: so o front-end de terminal conhece fluxos de saida.

#include <ostream>

#include "montapc/componente.hpp"

// Escreve a ficha tecnica do componente no fluxo de saida.
std::ostream& operator<<(std::ostream& saida, const Componente& peca);
