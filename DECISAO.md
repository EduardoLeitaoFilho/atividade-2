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

## Uso de assistente de IA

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
