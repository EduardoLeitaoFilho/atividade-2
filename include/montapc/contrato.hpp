#pragma once

// Contrato do projeto: se alguma afirmacao falhar, o projeto nao compila.

#include <memory>
#include <type_traits>
#include <vector>

#include "montapc/componente.hpp"
#include "montapc/configuracao.hpp"
#include "montapc/memoria.hpp"
#include "montapc/overclockavel.hpp"
#include "montapc/placa_mae.hpp"
#include "montapc/processador.hpp"

// (a) R5: a base e abstrata
static_assert(std::is_abstract_v<Componente>,
              "R5: Componente deve ser abstrata (ter funcoes puramente virtuais)");

// (b) R5: a base tem destrutor virtual
static_assert(std::has_virtual_destructor_v<Componente>,
              "R5: Componente deve ter destrutor virtual");

// (c) R5: a base nao e copiavel
static_assert(!std::is_copy_constructible_v<Componente>,
              "R5: Componente nao pode ter construtor de copia");
static_assert(!std::is_copy_assignable_v<Componente>,
              "R5: Componente nao pode ter operator= de copia");

// (d) R6: a interface pura nao tem dado algum (so o ponteiro da tabela virtual)
static_assert(sizeof(Overclockavel) == sizeof(void*),
              "R6: Overclockavel nao pode ter nenhum membro de dado");
static_assert(std::is_abstract_v<Overclockavel> && std::has_virtual_destructor_v<Overclockavel>,
              "R6: Overclockavel deve ser abstrata e ter destrutor virtual");

// (e) R7: as concretas nao sao abstratas e sao final
static_assert(!std::is_abstract_v<Processador> && std::is_final_v<Processador>,
              "R7: Processador deve ser concreta e final");
static_assert(!std::is_abstract_v<Memoria> && std::is_final_v<Memoria>,
              "R7: Memoria deve ser concreta e final");
static_assert(!std::is_abstract_v<PlacaMae> && std::is_final_v<PlacaMae>,
              "R7: PlacaMae deve ser concreta e final");

// (f) R7: as concretas convertem para a base (heranca publica)
static_assert(std::is_convertible_v<Processador*, Componente*>,
              "R7: Processador deve herdar publicamente de Componente");
static_assert(std::is_convertible_v<Memoria*, Componente*>,
              "R7: Memoria deve herdar publicamente de Componente");
static_assert(std::is_convertible_v<PlacaMae*, Componente*>,
              "R7: PlacaMae deve herdar publicamente de Componente");

// (g) R8: Processador deriva das duas bases
static_assert(std::is_base_of_v<Componente, Processador>,
              "R8: Processador deve derivar de Componente");
static_assert(std::is_base_of_v<Overclockavel, Processador>,
              "R8: Processador deve derivar de Overclockavel");

// (h) R9: Configuracao deriva do vector, mas nao converte para ele (heranca privada)
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<Componente>>, Configuracao>,
              "R9: Configuracao deve derivar de std::vector<std::unique_ptr<Componente>>");
static_assert(!std::is_convertible_v<Configuracao*, std::vector<std::unique_ptr<Componente>>*>,
              "R9: Configuracao nao pode converter para o vector (heranca deve ser privada)");
