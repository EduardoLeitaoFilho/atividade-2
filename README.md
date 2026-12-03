# montapc — montador de PC

Trabalho prático da Unidade II de Programação Orientada a Objetos (UFPB, 2026.2).

## O tema

O projeto continua o tema da Unidade I: um protótipo de sistema de recomendação de configuração de
computadores. Cada peça de hardware (processador, memória, placa-mãe) é um `Componente`, que sabe
descrever a própria especificação técnica e estimar quanto consome de energia. Algumas peças, como o
processador, também aceitam overclock, o que muda tanto a especificação quanto o consumo.

Uma `Configuracao` reúne as peças escolhidas para uma montagem, é dona delas e, a partir do consumo
somado de todas, recomenda a potência da fonte de alimentação (consumo total com 50% de folga,
arredondado para cima em múltiplos de 50 W).

## Como compilar e rodar

Pré-requisitos: CMake 3.16 ou superior, g++ com C++17 e make.

```sh
make            # configura e compila (pasta build/)
make roda       # compila e executa a demonstração
make verifica   # compila sob o portão de avisos (-Werror), roda e confere que a última linha é vivos=0
make limpa      # apaga a pasta build/
```

## As classes

| Classe | Papel no domínio | Forma de herança |
|---|---|---|
| `Componente` | peça de hardware genérica; a moldura `ficha()` monta a ficha técnica com `especificacao()` e `consumoWatts()` | base abstrata (R5) |
| `Overclockavel` | contrato de peça que aceita overclock | interface pura, sem dados (R6) |
| `Processador` | CPU: núcleos, clock e TDP; aceita overclock | `final`, pública de `Componente` **e** de `Overclockavel` (R7, R8) |
| `Memoria` | módulo de RAM: capacidade e tipo | `final`, pública de `Componente` (R7) |
| `PlacaMae` | placa-mãe: soquete e slots de memória | `final`, pública de `Componente` (R7) |
| `Configuracao` | a montagem: guarda as peças e recomenda a fonte | privada de `std::vector<std::unique_ptr<Componente>>` (R9) |

`Memoria` e `PlacaMae` são as duas concretas "simples". As duas existem porque o acervo polimórfico (R10)
pede três objetos de tipos diferentes, e são peças de verdade de qualquer montagem.

Os contadores `vivos`/`criados` (R13) ficam nas três classes concretas. O `contrato.hpp` (R14) tem 16
`static_assert` e é incluído pelo `main.cpp`.

## Saída de `make roda`

```
=== 1. o acervo polimorfico ===
  [AMD Ryzen 7 7700X] CPU 8 nucleos @ 4.5 GHz | 105 W
  [Kingston Fury Beast] RAM 16 GB DDR5 | 5 W
  [Asus TUF B650-Plus] Placa-mae soquete AM5, 4 slots de memoria | 45 W

=== 2. os operadores ===
  operator<<, de fabrica: [Intel Core i7-13700K] CPU 16 nucleos @ 3.4 GHz | 125 W
  operator<<, overclock : [Intel Core i7-13700K] CPU 16 nucleos @ 4.0 GHz (overclock) | 149 W
  operator+=, configuracao com 4 pecas:
    [Intel Core i7-13700K] CPU 16 nucleos @ 4.0 GHz (overclock) | 149 W
    [Corsair Vengeance] RAM 16 GB DDR5 | 5 W
    [Corsair Vengeance] RAM 16 GB DDR5 | 5 W
    [Asus ROG Strix Z790] Placa-mae soquete LGA1700, 4 slots de memoria | 45 W
  consumo total: 204 W | fonte recomendada: 350 W

=== 3. os contadores ===
  dentro do escopo: Processador=1 Memoria=2 PlacaMae=1 vivos=4 criados=11
  depois do escopo: Processador=0 Memoria=0 PlacaMae=0 vivos=0 criados=11
vivos=0
```
