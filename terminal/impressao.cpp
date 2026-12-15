#include "impressao.hpp"

std::ostream& operator<<(std::ostream& saida, const Componente& peca) {
    return saida << peca.ficha();
}
