# montapc — montador de PC

Trabalho prático da Unidade II de Programação Orientada a Objetos (UFPB, 2026.2), estendido pelo
exercício prático da Unidade III (templates e tratamento de erros, tag `v2.0`) e pelo exercício final
da Unidade III (um segundo front-end, em Qt 6 Widgets, sobre o mesmo núcleo, tag `v3.0`).

## O tema

O projeto continua o tema da Unidade I: um protótipo de sistema de recomendação de configuração de
computadores. Cada peça de hardware (processador, memória, placa-mãe) é um `Componente`, que sabe
descrever a própria especificação técnica e estimar quanto consome de energia. Algumas peças, como o
processador, também aceitam overclock, o que muda tanto a especificação quanto o consumo.

Uma `Configuracao` reúne as peças escolhidas para uma montagem, é dona delas e, a partir do consumo
somado de todas, recomenda a potência da fonte de alimentação (consumo total com 50% de folga,
arredondado para cima em múltiplos de 50 W).

## Estrutura

| Pasta | O que tem | Conhece |
|---|---|---|
| `include/montapc/`, `src/` | o núcleo: as classes do domínio, os erros, o catálogo e a interface `Painel`, compilados na biblioteca `montapc_classes` | só a biblioteca padrão; nada de terminal nem de Qt |
| `terminal/` | o front-end de terminal (`montapc`): a demonstração, o `operator<<` e o `PainelDeTerminal` | o núcleo e `<iostream>` |
| `gui/` | o front-end gráfico (`montapc_gui`): a `JanelaMontador` | o núcleo e o Qt 6 Widgets |
| `catalogo/` | `memorias.txt`, um catálogo de exemplo com três linhas válidas e duas recusadas | — |

Os dois front-ends se ligam à mesma biblioteca. O núcleo avisa o que aconteceu por um `Painel`, e cada
front-end mostra à sua maneira: o terminal escreve no `std::cout`, a janela preenche a lista e o
rótulo de status.

## Como compilar e rodar

Pré-requisitos: CMake 3.16 ou superior, g++ com C++17 e make. Para a janela, também o Qt 6 Widgets
(no Ubuntu, o pacote `qt6-base-dev`). Sem o Qt, o terminal compila normalmente com `make sem-gui`.

```sh
make            # configura e compila o terminal e, com a janela ligada (o padrão), a janela (pasta build/)
make sem-gui    # desliga a janela: só o núcleo e o terminal, e o Qt nem é procurado
make GUI=ON     # religa a janela (make GUI=OFF é o mesmo que make sem-gui)
make roda       # compila e executa a demonstração no terminal
make roda-gui   # liga a janela, compila e abre
make verifica   # compila sob o portão de avisos (-Werror), roda o terminal e confere que a última linha é vivos=0
make limpa      # apaga a pasta build/
```

A escolha fica guardada em `build/`: depois de um `make sem-gui`, `make`, `make roda` e `make verifica`
continuam sem a janela até um `make GUI=ON`. Sem o Makefile, a opção é `MONTAPC_GUI` do CMake:

```sh
cmake -S . -B build -DMONTAPC_GUI=OFF   # ou ON
cmake --build build
```

Rode os executáveis a partir desta pasta, porque o catálogo de exemplo é aberto pelo caminho relativo
`catalogo/memorias.txt`. No WSL, se as letras da janela ficarem pequenas, aumente a escala com
`QT_SCALE_FACTOR=1.5 ./build/montapc_gui`.

## A janela

| Controle | O que faz |
|---|---|
| campo da linha + **Adicionar** (ou Enter) | instala o pente digitado; se a linha for recusada, o motivo aparece no status |
| **Exigir** | instala o pente pela versão que lança exceção; se a linha for recusada, a `PecaInvalida` vira um diálogo "Peca invalida" com o motivo |
| campo do catálogo + **Carregar catalogo** | importa todos os pentes válidos do arquivo; o status mostra o resumo com a linha e o motivo de cada recusa. Se o arquivo não existir ou for uma pasta, a `CatalogoInacessivel` vira um diálogo "Catalogo inacessivel" |
| lista | as fichas dos pentes instalados no `BancoDeMemoria` |
| status | o resumo do banco (peças, consumo e GB de RAM) ou a última recusa |

## As classes

| Classe | Papel no domínio | Forma de herança |
|---|---|---|
| `Componente` | peça de hardware genérica; a moldura `ficha()` monta a ficha técnica com `especificacao()` e `consumoWatts()` | base abstrata (R5) |
| `Overclockavel` | contrato de peça que aceita overclock | interface pura, sem dados (R6) |
| `Processador` | CPU: núcleos, clock e TDP; aceita overclock | `final`, pública de `Componente` **e** de `Overclockavel` (R7, R8) |
| `Memoria` | módulo de RAM: capacidade e tipo | `final`, pública de `Componente` (R7) |
| `PlacaMae` | placa-mãe: soquete e slots de memória | `final`, pública de `Componente` (R7) |
| `ConfiguracaoDe<T>` | conjunto de peças do tipo `T`: guarda as peças, soma o consumo e recomenda a fonte | template; privada de `std::vector<std::unique_ptr<T>>` (R9, T1–T3) |
| `ContadorDeInstancias<T>` | contadores `vivos`/`criados` de cada classe concreta | base CRTP, não virtual (R13, T4) |

`Memoria` e `PlacaMae` são as duas concretas "simples". As duas existem porque o acervo polimórfico (R10)
pede três objetos de tipos diferentes, e são peças de verdade de qualquer montagem.

`ConfiguracaoDe<T>` é usada com dois `T`: `Configuracao = ConfiguracaoDe<Componente>` (a montagem
completa) e `BancoDeMemoria = ConfiguracaoDe<Memoria>` (os pentes de memória). Os contadores `vivos` e
`criados` (R13) vêm de `ContadorDeInstancias<T>`, do qual cada classe concreta herda passando a si
mesma. O `contrato.hpp` (R14) tem 16 `static_assert` e é incluído pelo `terminal/main.cpp`.

### Tratamento de erros (Unidade III)

| Arquivo | O que tem |
|---|---|
| `erro.hpp` | `enum class Recusa`, `descrever(Recusa)` e a hierarquia `ErroDeMontagem` (raiz, de `std::runtime_error`) → `PecaInvalida` (conteúdo) e `CatalogoInacessivel` (acesso) |
| `catalogo.hpp` | `interpretarMemoria` (`std::variant`), `exigirMemoria` (exceção), `carregarCatalogo` (`std::optional`) e `carregarCatalogoOuLancar` (exceção); e, para os front-ends, `adicionarPente`, `exigirPente` e `importarCatalogo`, que avisam um `Painel` |

Uma linha do catálogo descreve um módulo de memória no formato `modelo;capacidade;tipo`, por exemplo
`Kingston Fury Beast;16;DDR5`.

### Os front-ends (exercício final da Unidade III)

| Classe | Papel | Forma de herança |
|---|---|---|
| `Painel` (núcleo) | contrato de quem mostra o banco de memória ao usuário: `mostrarPecas` e `mostrarStatus` | interface pura, sem dados |
| `PainelDeTerminal` (`terminal/`) | escreve as peças e o status no `std::cout` | `final`, pública de `Painel` |
| `JanelaMontador` (`gui/`) | a janela: dona dos widgets pela árvore de objetos do Qt e do `BancoDeMemoria` por valor | `final`, pública de `QWidget` (primeiro, como o moc exige) **e** de `Painel` |

As ligações usam a forma moderna do `connect`, com ponteiro para membro, e o `CMAKE_AUTOMOC` gera o
código do `Q_OBJECT`. O texto do domínio (`std::string`) só vira `QString` dentro da `JanelaMontador`.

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

=== 4. os templates ===
  ConfiguracaoDe<Componente>: 3 peca(s), 115 W, fonte recomendada 200 W
  ConfiguracaoDe<Memoria>   : 2 peca(s), 10 W, 32 GB de RAM
  sao o mesmo tipo? nao
  CRTP: Processador::vivos=1 Memoria::vivos=3 PlacaMae::vivos=1

=== 5. os erros ===
  interpretarMemoria("Kingston Fury Beast;16;DDR5") -> ok, [Kingston Fury Beast] RAM 16 GB DDR5 | 5 W
  interpretarMemoria("") -> recusado: linha vazia
  interpretarMemoria("Kingston Fury Beast;16") -> recusado: a linha precisa de 3 campos: modelo;capacidade;tipo
  interpretarMemoria("Kingston Fury Beast;dezesseis;DDR5") -> recusado: capacidade nao e numero
  interpretarMemoria("Kingston Fury Beast;128;DDR5") -> recusado: capacidade fora de 4..64 GB
  carregarCatalogo("catalogo/nao_existe.txt") -> nullopt
  carregarCatalogoOuLancar("catalogo/nao_existe.txt") -> lancou: nao foi possivel ler o catalogo catalogo/nao_existe.txt: No such file or directory
  par de promessas, mesma entrada "Kingston Fury Beast;16;DDR9":
    interpretarMemoria -> respondeu: recusado, tipo de memoria desconhecido (use DDR4 ou DDR5)
    exigirMemoria      -> lancou: peca invalida "Kingston Fury Beast;16;DDR9": tipo de memoria desconhecido (use DDR4 ou DDR5)

=== 6. o painel (o mesmo nucleo que a janela usa) ===
  [pecas] 1 pente(s) no banco:
    [Kingston Fury Beast] RAM 16 GB DDR5 | 5 W
  [status] 1 peca(s), 5 W, 16 GB de RAM
  [status] recusado: tipo de memoria desconhecido (use DDR4 ou DDR5)
  [pecas] 4 pente(s) no banco:
    [Kingston Fury Beast] RAM 16 GB DDR5 | 5 W
    [Kingston Fury Beast] RAM 16 GB DDR5 | 5 W
    [Corsair Vengeance] RAM 32 GB DDR5 | 7 W
    [Crucial Ballistix] RAM 8 GB DDR4 | 4 W
  [status] catalogo catalogo/memorias.txt: 3 pente(s) instalado(s), 2 linha(s) recusada(s) - linha 4: capacidade fora de 4..64 GB; linha 5: tipo de memoria desconhecido (use DDR4 ou DDR5)
vivos=0
```
