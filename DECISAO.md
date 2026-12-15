# DECISAO.md

## 1. Por que a base é abstrata?

Ninguém compra "um componente": não existe especificação técnica nem consumo de energia de uma peça
genérica. Isso só tem resposta quando se sabe se ela é um processador, uma memória ou uma placa-mãe.
Por isso `especificacao()` e `consumoWatts()` são puramente virtuais. Se tivessem corpo padrão (por
exemplo, consumo de 0 W), uma peça nova que esquecesse de sobrescrever entraria na configuração sem
consumir nada, e a fonte recomendada sairia subdimensionada sem nenhum aviso. Sendo puras, o compilador
obriga cada peça a responder e impede que se crie uma peça genérica.

## 2. Por que cada herança é da forma que é?

- **Pública** (`Processador`, `Memoria` e `PlacaMae` de `Componente`): cada uma *é* uma peça. Em
  qualquer lugar onde se espera um componente, como o estoque, a soma de consumo ou a impressão da
  ficha, qualquer uma delas serve no lugar.
- **Múltipla** (`Processador` de `Componente` e de `Overclockavel`): o processador é uma peça e, além
  disso, *cumpre* o contrato de aceitar overclock. Como a interface não tem estado, nada é duplicado.
  Quem só quer turbinar a peça a usa pelo contrato, sem precisar saber que é um processador.
- **Privada** (`Configuracao` de `std::vector<std::unique_ptr<Componente>>`): uma montagem é *feita
  com* uma lista de peças, mas não *é* uma lista. Com `using` reexpus apenas `size` e `empty` (saber
  quantas peças há). `begin` e `end` eu escrevi de novo, devolvendo iteradores `const`: de fora dá
  para percorrer e ler as peças, mas não para apagar ou substituir uma delas pelo iterador. Deixei de expor `push_back`, `insert` e `emplace`
  (peça só entra pelo `+=`, que recusa peça nula), `erase`, `pop_back` e `clear` (ninguém de fora tira
  peça do meio da montagem), `operator[]` e `at` (ninguém troca uma peça já instalada) e `resize` (que
  criaria posições vazias, sem peça, que quebrariam a soma do consumo).

## 3. Quem é dono de quê?

- No estoque da seção 1, o `std::vector<std::unique_ptr<Componente>>` é o dono das peças. Ao sair do
  escopo, ele destrói cada uma pelo ponteiro da base, e o destrutor virtual garante que o destrutor
  da peça concreta rode.
- Na `Configuracao`, o `operator+=` recebe um `std::unique_ptr<Componente>` por valor. O tipo diz que a
  posse é transferida: quem chama precisa de `std::move` e fica com um ponteiro vazio. A partir daí,
  quem destrói as peças é a configuração, quando ela mesma é destruída.
- A referência `Overclockavel&` do `main` não é dona de nada: só usa o processador enquanto ele vive.
- As peças da seção 3 estão na pilha, e o dono é o escopo.
- A última linha `vivos=0` prova que todas foram destruídas.

## 4. Por que cada operador é membro ou livre?

- `operator<<` é **livre** porque o lado esquerdo é o `std::ostream` (o `std::cout`), uma classe da
  biblioteca padrão que eu não posso alterar para acrescentar um membro.
- `operator+=` é **membro** porque o lado esquerdo é a própria `Configuracao`, que é alterada (ganha
  uma peça). Como é da família do `=`, devolve `Configuracao&`, uma referência à própria configuração,
  do mesmo jeito que o `+=` embutido devolve o próprio objeto da esquerda.

# Unidade III

## 5. Por que a sua classe virou um template?

A montagem completa e o banco de memória são o mesmo objeto do domínio: um conjunto de peças que é
dono delas, recebe peça pelo `+=` (recusando peça nula), deixa percorrer só para leitura e soma o
consumo. Sem o template, o `BancoDeMemoria` seria uma segunda cópia da `Configuracao`, com a mesma
herança privada de `vector`, os mesmos `begin`/`end` const, o mesmo `+=` e o mesmo `consumoTotalWatts`,
trocando só `Componente` por `Memoria`. Ele precisa ser só de `Memoria` porque soma a capacidade em GB,
que uma peça qualquer não tem. Com `ConfiguracaoDe<T>` as duas são uma classe só:
`Configuracao = ConfiguracaoDe<Componente>` e `BancoDeMemoria = ConfiguracaoDe<Memoria>`.

O contador do R13 é o mesmo caso. Ele estava escrito três vezes à mão (`Processador`, `Memoria` e
`PlacaMae`, cada uma com dois `static inline int`, duas funções, `++` no construtor e `--` no
destrutor), e a próxima peça, uma placa de vídeo por exemplo, seria a quarta cópia. Agora cada classe
só herda de `ContadorDeInstancias<ela mesma>`.

## 6. Qual a razão de domínio de cada restrição?

- `std::is_base_of_v<Componente, T>`: o conjunto existe para somar consumo e recomendar a fonte. Uma
  `ConfiguracaoDe<std::string>`, uma lista de nomes de peças, não teria `consumoWatts()`, e o erro só
  apareceria dentro de `consumoTotalWatts`, longe de quem instanciou.
- `!std::is_pointer_v<T>`: o conjunto é o dono das peças (resposta 3). Uma `ConfiguracaoDe<Memoria*>`
  guardaria `unique_ptr<Memoria*>`, que é dona só do ponteiro. O pente nunca seria destruído,
  `Memoria::vivos` não voltaria a zero e a última linha deixaria de ser `vivos=0`.

## 7. Por que cada operação de erro tem a forma que tem?

- **`std::optional`, em `carregarCatalogo`:** quem chama pergunta se há um catálogo naquele caminho.
  Se não houver, o recomendador segue com as peças informadas à mão. Basta testar se veio algo, e não
  há motivo a tratar.
- **`std::variant<std::unique_ptr<Memoria>, Recusa>`, em `interpretarMemoria`:** a linha existe, mas
  pode não servir, e quem importa o catálogo precisa do motivo para escolher o que fazer. Uma linha
  vazia pode ser pulada em silêncio. Uma capacidade ou um tipo errado precisa ser mostrado a quem mantém
  o catálogo, para que corrija aquela linha. `Recusa` é `enum class` para que o compilador cobre o
  tratamento de um motivo novo no `switch` de `descrever` (quebra 3).
- **Exceção, em `exigirMemoria` e `carregarCatalogoOuLancar`:** essas funções prometem devolver o
  módulo ou o texto. Se a linha não serve ou o arquivo não pode ser lido, não há o que devolver nem
  caminho a escolher ali, e a pilha desenrola até quem pode decidir. Quem trata separa pelo tipo:
  `PecaInvalida` é erro de conteúdo e guarda a `Recusa`; `CatalogoInacessivel` é erro de acesso e
  guarda o caminho e o `std::error_code`. A mesma linha `Kingston Fury Beast;16;DDR9` vira uma recusa
  em `interpretarMemoria` e uma exceção em `exigirMemoria`, porque a forma do erro segue a promessa da
  assinatura.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

`ContadorDeInstancias<T>` não é uma base polimórfica. Ninguém guarda um ponteiro para ela nem apaga
uma peça por ela, porque as peças são apagadas por `Componente`, que já tem destrutor virtual. Ela só
dá a cada classe os seus contadores. Por isso não tem função virtual nem destrutor virtual e não
acrescenta o ponteiro da vtable (8 bytes) a cada objeto, e a contagem é resolvida na compilação. O
construtor é protegido porque ela só faz sentido como base: não existe "um contador" solto, e
`ContadorDeInstancias<Memoria> c;` não compila. O destrutor também é protegido, o que impede apagar
uma peça por um ponteiro para o contador, algo que sem destrutor virtual não destruiria a peça inteira.

## O que o compilador disse

As três quebras foram feitas de propósito, compiladas com `make` e desfeitas em seguida. As mensagens
abaixo foram copiadas do terminal.

### Quebra 1: instanciar o template com um `T` proibido

No `main`, `ConfiguracaoDe<Memoria*> errada;`. Os **dois** `static_assert` dispararam, porque um
ponteiro não deriva de `Componente` e também é ponteiro:

```
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp: In instantiation of ‘class ConfiguracaoDe<Memoria*>’:
/home/eduardo/poo/mini_sigaa/atividade 2/src/main.cpp:101:30:   required from here
  101 |     ConfiguracaoDe<Memoria*> errada;
      |                              ^~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp:16:24: error: static assertion failed: ConfiguracaoDe<T> so monta pecas de hardware: T precisa derivar de Componente, senao nao ha consumoWatts() para somar nem fonte para recomendar
   16 |     static_assert(std::is_base_of_v<Componente, T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp:16:24: note: ‘std::is_base_of_v<Componente, Memoria*>’ evaluates to false
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp:19:25: error: static assertion failed: ConfiguracaoDe<T> ja guarda a peca por unique_ptr<T> e e dona dela: com T ponteiro ela seria dona so do ponteiro e a peca nunca seria destruida. Use ConfiguracaoDe<Memoria>, nao ConfiguracaoDe<Memoria*>
   19 |     static_assert(!std::is_pointer_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp:19:25: note: ‘!(bool)std::is_pointer_v<Memoria*>’ evaluates to false
```

### Quebra 2: trocar `if constexpr` por `if` comum em `resumo()`

O ramo do banco de memória deixou de valer para **`T = Componente`**: ele chama `getCapacidadeGB()`, que
só `Memoria` tem. O ramo `else` (fonte recomendada) vale para os dois `T` e não gerou erro.

```
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp: In instantiation of ‘std::string ConfiguracaoDe<T>::resumo() const [with T = Componente; std::string = std::__cxx11::basic_string<char>]’:
/home/eduardo/poo/mini_sigaa/atividade 2/src/main.cpp:113:67:   required from here
  113 |         std::cout << "  ConfiguracaoDe<Componente>: " << pc.resumo() << '\n';
      |                                                          ~~~~~~~~~^~
/home/eduardo/poo/mini_sigaa/atividade 2/include/montapc/configuracao.hpp:69:35: error: ‘class Componente’ has no member named ‘getCapacidadeGB’
   69 |                 totalGB += pente->getCapacidadeGB();
      |                            ~~~~~~~^~~~~~~~~~~~~~~
```

### Quebra 3: acrescentar um valor a `Recusa` sem tratá-lo no `switch`

Acrescentei `modeloDescontinuado` ao `enum class Recusa`. Por causa do `-Werror` do portão, o aviso
virou erro, e o nome dele aparece entre colchetes:

```
/home/eduardo/poo/mini_sigaa/atividade 2/src/erro.cpp: In function ‘std::string_view descrever(Recusa)’:
/home/eduardo/poo/mini_sigaa/atividade 2/src/erro.cpp:7:12: error: enumeration value ‘modeloDescontinuado’ not handled in switch [-Werror=switch]
    7 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

# Unidade III — o segundo front-end

## 9. O que mudou de lugar?

Nenhuma lógica de domínio precisou sair do `main` do terminal para o núcleo, pois o projeto já
mantinha a biblioteca estática `montapc_classes` separada desde o primeiro commit de build (`1389182`,
em 03/12/2026, na v1.0), à qual o executável `montapc` sempre se ligou. O que realmente mudou de lugar,
no commit `d8514a2`, foi o contrário: código de apresentação do terminal que estava dentro do núcleo
(`#include <ostream>` e o `operator<<` de `Componente`, antes em `componente.hpp` e `componente.cpp`)
foi movido para `terminal/impressao.hpp` e `terminal/impressao.cpp`, deixando no núcleo apenas
`Componente::ficha()`, que devolve `std::string`. Além disso, `src/main.cpp` foi movido para
`terminal/main.cpp`, onde permaneceram funções exclusivas da demonstração em console, como
`totalVivos()`. Já a interface `Painel` e o fluxo compartilhado de operações (`adicionarPente`,
`exigirPente` e `importarCatalogo`) foram escritos diretamente no núcleo no commit `e8e5524`,
permitindo ligar tanto o terminal quanto a GUI à mesma biblioteca sem duplicar regras.

## 10. Como ligar e desligar a janela, e o Qt é procurado?

A GUI é controlada no `CMakeLists.txt` pela opção `MONTAPC_GUI`, cujo valor padrão é `ON`. Para
configurar e compilar com a interface gráfica ligada, executa-se
`cmake -S . -B build-gui -DMONTAPC_GUI=ON` seguido de `cmake --build build-gui` (omitir a flag produz
o mesmo efeito por ser o padrão), enquanto para desligá-la usa-se
`cmake -S . -B build-cli -DMONTAPC_GUI=OFF` seguido de `cmake --build build-cli`. Quando `MONTAPC_GUI`
está em `OFF`, o CMake não entra no bloco `if(MONTAPC_GUI)` que contém o
`find_package(Qt6 REQUIRED COMPONENTS Widgets)`, o `CMAKE_AUTOMOC` e o executável `montapc_gui`; com
isso, o `find_package` não é executado e o Qt nem sequer é procurado no sistema. Isso foi confirmado
acrescentando `-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=TRUE`, que proíbe o CMake de encontrar o Qt, como numa
máquina sem ele: com `-DMONTAPC_GUI=OFF`, a configuração e a compilação passaram, só o `montapc` foi
gerado e o cache não ficou com nenhuma entrada `Qt6`; com `-DMONTAPC_GUI=ON` e a mesma proibição, o
CMake parou com `find_package for module Qt6 called with REQUIRED, but CMAKE_DISABLE_FIND_PACKAGE_Qt6
is enabled`.

## 11. Por que `new` sem `delete` não contradiz a posse?

Isso não contradiz o que foi aprendido sobre posse, porque a disciplina de posse não proíbe `new`, mas
exige que todo objeto alocado dinamicamente tenha um único dono responsável por destruí-lo de forma
garantida. Assim como `std::unique_ptr` é uma disciplina de posse baseada em RAII, a árvore de objetos
pai-filho do Qt (`QObject`) é outra, na qual o objeto pai assume a propriedade dos filhos e os destrói
automaticamente quando sai de cena. No projeto, a fronteira entre as duas disciplinas fica em
`JanelaMontador`, criada na pilha em `gui/main.cpp`. Do lado do Qt, `JanelaMontador` é dona dos sete
widgets filhos criados com `new ...(this)` (`campoLinha`, `botaoAdicionar`, `botaoExigir`,
`campoCatalogo`, `botaoCarregar`, `listaDePecas` e `rotuloStatus`) e do layout principal `coluna`, que
por sua vez assume a posse dos sublayouts `linhaPente` e `linhaCatalogo` ao recebê-los com
`addLayout`; os ponteiros guardados na classe servem apenas para acesso. Do lado do núcleo C++,
`JanelaMontador` é dona por valor do membro `BancoDeMemoria banco` (`ConfiguracaoDe<Memoria>`, baseado
em `std::vector<std::unique_ptr<Memoria>>`), que é o único dono de cada `Memoria` alocada via
`std::make_unique`, enquanto `listaDePecas` apenas exibe o texto das fichas sem possuir as peças.

## 12. Por que o Qt proíbe duas bases `QObject`?

A proibição existe por uma razão do modelo de objetos do Qt, e não da linguagem. A herança virtual
resolveria apenas o conflito técnico de memória, mas no Qt um `QObject` representa uma identidade
única e indivisível, carregando nome, meta-objeto, um único pai, uma lista de filhos, conexões de
sinais e slots e afinidade de thread. Ter duas bases `QObject` significaria duplicar toda essa
estrutura em um objeto que deveria ser um só, abrindo espaço para dois pais distintos (com risco de
destruição dupla), duas listas de filhos e ambiguidade na entrega de eventos e sinais. Foi o que a
quebra 3 mostrou: com `class RotuloDeStatus : public QWidget, public QLabel`, o próprio moc avisou
`Class RotuloDeStatus inherits from two QObject subclasses QWidget and QLabel. This is not supported!`
e o compilador acusou `'QObject' is an ambiguous base of 'RotuloDeStatus'`. No projeto, isso aparece
na declaração `class JanelaMontador final : public QWidget, public Painel`, em que apenas a primeira
base (`QWidget`, que o moc exige como primeira base, como mostrou a quebra 2) deriva de `QObject`,
enquanto `Painel` é uma interface pura de domínio sem `QObject`, e os demais componentes gráficos
entram por composição como filhos na árvore da janela. É o caso do rótulo de status: em vez de a
janela herdar também de `QLabel`, ela guarda um `QLabel* rotuloStatus` como filho.

## O que o compilador disse

As três quebras foram feitas de propósito, compiladas do zero com `rm -rf build && make GUI=ON` e
desfeitas em seguida com `git checkout`. As mensagens abaixo foram copiadas do terminal.

### Quebra 1: desligar o AUTOMOC

No `CMakeLists.txt`, comentei `set(CMAKE_AUTOMOC ON)` dentro do `if(MONTAPC_GUI)`. A compilação dos
`.cpp` passou: o erro só apareceu no link do `montapc_gui`. Sem o moc, ninguém gerou o código das
funções que a macro `Q_OBJECT` declara (`metaObject`, `qt_metacast`, `qt_metacall`). Essas funções
são virtuais, e por isso a tabela de virtuais (`vtable`) da `JanelaMontador` também nunca foi gerada.
O construtor e o destrutor precisam dela:

```
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/montapc_gui.dir/gui/janela_montador.cpp.o: warning: relocation against `_ZTV14JanelaMontador' in read-only section `.text'
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/montapc_gui.dir/gui/main.cpp.o: in function `JanelaMontador::~JanelaMontador()':
main.cpp:(.text._ZN14JanelaMontadorD2Ev[_ZN14JanelaMontadorD5Ev]+0x13): undefined reference to `vtable for JanelaMontador'
/usr/bin/x86_64-linux-gnu-ld.bfd: main.cpp:(.text._ZN14JanelaMontadorD2Ev[_ZN14JanelaMontadorD5Ev]+0x21): undefined reference to `vtable for JanelaMontador'
/usr/bin/x86_64-linux-gnu-ld.bfd: main.cpp:(.text._ZN14JanelaMontadorD2Ev[_ZN14JanelaMontadorD5Ev]+0x30): undefined reference to `vtable for JanelaMontador'
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/montapc_gui.dir/gui/janela_montador.cpp.o: in function `JanelaMontador::JanelaMontador(QWidget*)':
janela_montador.cpp:(.text+0x6b): undefined reference to `vtable for JanelaMontador'
/usr/bin/x86_64-linux-gnu-ld.bfd: janela_montador.cpp:(.text+0x79): undefined reference to `vtable for JanelaMontador'
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/montapc_gui.dir/gui/janela_montador.cpp.o:janela_montador.cpp:(.text+0x88): more undefined references to `vtable for JanelaMontador' follow
/usr/bin/x86_64-linux-gnu-ld.bfd: warning: creating DT_TEXTREL in a PIE
collect2: error: ld returned 1 exit status
```

### Quebra 2: inverter a ordem das bases

Em `gui/janela_montador.hpp`, troquei `public QWidget, public Painel` por
`public Painel, public QWidget`. O moc toma a **primeira** base como a base `QObject` da classe. O
código que ele gerou passou a procurar o meta-objeto e as funções de meta-chamada em `Painel`, que é
a interface pura do núcleo e não sabe nada de Qt. O erro aparece no arquivo gerado
`moc_janela_montador.cpp`, não no nosso:

```
In file included from /home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/mocs_compilation.cpp:2:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:64:42: error: ‘staticMetaObject’ is not a member of ‘Painel’
   64 |     QMetaObject::SuperData::link<Painel::staticMetaObject>(),
      |                                          ^~~~~~~~~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:64:59: error: no matching function for call to ‘QMetaObject::SuperData::link<<expression error> >()’
   64 |     QMetaObject::SuperData::link<Painel::staticMetaObject>(),
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In member function ‘virtual void* JanelaMontador::qt_metacast(const char*)’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:99:20: error: ‘qt_metacast’ is not a member of ‘Painel’
   99 |     return Painel::qt_metacast(_clname);
      |                    ^~~~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In member function ‘virtual int JanelaMontador::qt_metacall(QMetaObject::Call, int, void**)’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:104:19: error: ‘qt_metacall’ is not a member of ‘Painel’
  104 |     _id = Painel::qt_metacall(_c, _id, _a);
      |                   ^~~~~~~~~~~
```

### Quebra 3: herdar de duas classes `QObject`

No mesmo cabeçalho, acrescentei uma classe de teste
`class RotuloDeStatus : public QWidget, public QLabel { Q_OBJECT };`. Quem avisou primeiro foi o
próprio moc. Depois o compilador recusou, porque `QLabel` também deriva de `QWidget`. A classe fica
com dois subobjetos `QWidget` e dois `QObject`, e qualquer referência a eles é ambígua. Por causa do
`-Werror` do portão, até o aviso `inaccessible-base` virou erro:

```
AutoMoc: /home/eduardo/poo/mini_sigaa/atividade 2/gui/janela_montador.hpp:18:1: warning: Class RotuloDeStatus inherits from two QObject subclasses QWidget and QLabel. This is not supported!
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/../../../gui/janela_montador.hpp:16:7: error: direct base ‘QWidget’ inaccessible in ‘RotuloDeStatus’ due to ambiguity [-Werror=inaccessible-base]
   16 | class RotuloDeStatus : public QWidget, public QLabel {
      |       ^~~~~~~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In static member function ‘static void RotuloDeStatus::qt_static_metacall(QObject*, QMetaObject::Call, int, void**)’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:66:48: error: ‘QObject’ is an ambiguous base of ‘RotuloDeStatus’
   66 |     auto *_t = static_cast<RotuloDeStatus *>(_o);
      |                                                ^
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In member function ‘virtual const QMetaObject* RotuloDeStatus::metaObject() const’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:75:21: error: ‘QObject’ is an ambiguous base of ‘RotuloDeStatus’
   75 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                     ^~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In member function ‘virtual void* RotuloDeStatus::qt_metacast(const char*)’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:85:32: error: ‘QWidget’ is an ambiguous base of ‘RotuloDeStatus’
   85 |     return QWidget::qt_metacast(_clname);
      |            ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp: In member function ‘virtual int RotuloDeStatus::qt_metacall(QMetaObject::Call, int, void**)’:
/home/eduardo/poo/mini_sigaa/atividade 2/build/montapc_gui_autogen/DMHXEJ42XS/moc_janela_montador.cpp:90:31: error: ‘QWidget’ is an ambiguous base of ‘RotuloDeStatus’
   90 |     _id = QWidget::qt_metacall(_c, _id, _a);
      |           ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~
cc1plus: all warnings being treated as errors
```

## Uso de assistente de IA

### Unidade II

- **Assistente:** Claude (Claude Code, modelo Claude Opus 5.5).
- **Para quê:**
  CMakeLists/Makefile, código e rascunhar este documento.

- **O que ele errou:**
  - Na `Configuracao`, reexpôs `begin` e `end` com `using`. Isso trazia junto a versão não-const,
    que deixava alguém de fora apagar ou trocar uma peça instalada pelo iterador
    (`pc.begin()->reset()`), o que contradizia a resposta 2 deste documento. A correção foi manter
    o `using` só para `size` e `empty` e reescrever `begin` e `end` devolvendo iteradores `const`.
    Depois disso, `pc.begin()->reset()` não compila mais.
  - Na resposta 4, justificou o retorno `Configuracao&` do `+=` dizendo que "permite encadear
    instalações", mas o programa nunca encadeia. O motivo certo é que operadores da família do `=`
    devolvem referência ao próprio objeto, como o `+=` embutido. O texto foi corrigido.
  - No README, afirmou que o `contrato.hpp` tinha 19 `static_assert`; são 16. Corrigido.

### Unidade III

- **Assistente:** Claude (Claude Code, modelo Claude Opus 5.5).
- **Para quê:**
  CMakeLists/Makefile, código e rascunhar este documento.

- **O que ele errou:**
  Não houve erros, mesmo conferindo manualmente e com a ajuda de outros LLMs (Gemini Neon e
  GPT Luna).

### Unidade III — o segundo front-end

- **Assistente:** Claude (Claude Code, modelo Claude Opus 5.5).
- **Para quê:**
  CMakeLists/Makefile, código e rascunhar este documento.

- **O que ele errou:**
  Encontrei três erros na minha revisão (manual e com a ajuda de outros LLMs) e os corrigi:
  - No `Makefile`, `make verifica` e `make roda` sempre passavam `-DMONTAPC_GUI=ON` ao CMake.
    Depois de um `make sem-gui`, eles religavam a janela, e numa máquina sem Qt falhavam no
    `find_package`. Agora a opção só é passada quando pedida (`make GUI=OFF` ou `make GUI=ON`), e o
    valor guardado no cache do `build/` é respeitado pelos outros alvos.
  - Na importação do catálogo pela janela, cada linha recusada chamava `mostrarStatus`, mas o
    resumo final sobrescrevia o `QLabel`, e os motivos das recusas sumiam. Agora `importarCatalogo`
    junta a linha e o motivo de cada recusa (o mesmo texto de `descrever()`) no resumo final, e o
    rótulo de status quebra linha (`setWordWrap(true)`). O terminal mostra o mesmo resumo.
  - Uma pasta era aceita como arquivo de catálogo: `std::filesystem::exists` é verdadeiro para
    diretórios, e no Linux o `std::ifstream` abre uma pasta sem falhar. Por isso `importarCatalogo("catalogo")`
    terminava com "0 pente(s) instalado(s)" em vez de lançar exceção. Agora `carregarCatalogo` exige
    `is_regular_file` e devolve `std::nullopt`, e `carregarCatalogoOuLancar` lança
    `CatalogoInacessivel` com o código `is_a_directory`.
