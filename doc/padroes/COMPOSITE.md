# Padrão Composite no BoviCount: `RegraComposta`

## O problema que resolve

Os serviços do BoviCount têm pontos de extensão: a aplicação cliente cria regras próprias,
herdando de `Regra<T>`, e as registra com o `add()` do serviço.

| Tipo            | Serviço             | Quando é consultada   |
|-----------------|---------------------|-----------------------|
| DadosPasto      | `IServicoPastos`    | `create()` e `update()` |
| DadosSalvamento | `IServicoHistorico` | `save()`              |
| FiltroHistorico | `IServicoHistorico` | `query()` e `errorRate()` |
| Contagem        | `IServicoContagem`  | `countByImage()`      |

Sem o Composite, uma fazenda com várias regras do mesmo tipo precisa:

- registrar uma por uma, com um `add()` para cada regra, em cada login;
- repetir essa lista em cada composição (o `app`, a Fazenda X ou outra aplicação) que
  quiser o mesmo conjunto.

Ela também não consegue montar um conjunto de regras com nome próprio, como "regras de
pasto da Fazenda X", que possa ser reaproveitado ou combinado com outro conjunto.

O Composite resolve isso tratando **um grupo de regras do mesmo jeito que uma regra só**. O
grupo também é uma `Regra<T>`, então:

- o serviço o recebe pelo mesmo `add()`;
- o serviço não precisa saber se recebeu uma regra simples ou um grupo, nem mudar o código;
- um grupo pode conter outros grupos.

## Estrutura

| Papel no padrão | Classe no BoviCount | O que faz |
|---|---|---|
| **Componente** | `Regra<T>` (`core/include/core/Regra.hpp`) | Interface comum: `bool allows(const T&) const`. É o que os serviços conhecem. |
| **Folha** | `RegraCapacidadeMaximaPasto`, `RegraNomeMinimoPasto`, `RegraTotalAteCapacidade`, `RegraContagemComAnimais`, `RegraPeriodoMaximoConsulta` | Regra simples: avalia uma condição. |
| **Composto** | `RegraComposta<T>` (`core/include/core/RegraComposta.hpp`) | Guarda ponteiros para as filhas (folhas ou outros compostos). `add(regra)` acrescenta uma filha. `allows()` só aceita se **todas** as filhas aceitarem e para na primeira que recusa. |
| **Cliente** | `ServicoPastos`, `ServicoHistorico`, `ServicoContagem` | Guardam as regras registradas como `Regra<T>*` e chamam `allows()` sem distinguir folha de composto. |

Decisões da implementação:

- **Template só de cabeçalho, no `core`:** vale para qualquer `T`, como a própria `Regra<T>`.
  Uma aplicação cliente reaproveita o composto sem recompilar as DLLs.
- **Sem posse:** o composto guarda ponteiros e não apaga as filhas, como os serviços já fazem
  com as regras. As filhas devem viver mais que o composto. A cópia é rasa: o composto
  copiado aponta para as mesmas filhas.
- **Composto vazio aceita tudo**, porque nenhuma filha recusa. É o elemento neutro do "e"
  lógico.
- **Proteção contra autoinclusão:** `add(*this)` é ignorado, porque `allows()` chamaria a si
  mesmo sem fim. Ciclos mais longos (A dentro de B e B dentro de A) não são detectados e
  não devem ser montados.

## Diagrama de classes

```mermaid
classDiagram
    direction TB
    class Regra~T~ {
        <<interface>>
        +allows(dados: const T&) bool
    }
    class RegraComposta~T~ {
        -filhas: ponteiros para Regra~T~
        +add(regra: const Regra~T~&) void
        +allows(dados: const T&) bool
    }
    class RegraCapacidadeMaximaPasto {
        +CAPACIDADE_MAXIMA: int = 500
        +allows(dados: const DadosPasto&) bool
    }
    class RegraNomeMinimoPasto {
        +MINIMO_LETRAS: int = 3
        +allows(dados: const DadosPasto&) bool
    }
    class ServicoPastos {
        -regras: ponteiros para Regra~DadosPasto~
        +add(regra: const Regra~DadosPasto~&) void
        +create(dados, pasto) bool
        +update(id, dados) bool
    }

    Regra~T~ <|.. RegraComposta~T~ : é uma regra
    RegraComposta~T~ o--> "0..*" Regra~T~ : filhas
    Regra~T~ <|.. RegraCapacidadeMaximaPasto : T = DadosPasto
    Regra~T~ <|.. RegraNomeMinimoPasto : T = DadosPasto
    ServicoPastos o--> "0..*" Regra~T~ : regras registradas
```

A agregação `RegraComposta o--> Regra` é o que caracteriza o Composite: o composto é uma
regra e contém regras, que podem ser compostos também.

## Onde aparece no BoviCount

- **`core/include/core/RegraComposta.hpp`:** o composto genérico, documentado em Doxygen.
- **`test/unit/core/test_unit_regra_composta.cpp`:** o teste unitário (grupo `unit-core`,
  `make run-test-unit-regra-composta`). Cobre:
  - composto vazio, todas as filhas aceitando e uma recusando (sem consultar as seguintes);
  - composto dentro de composto;
  - cópia e autoinclusão.
- **Aplicação exemplo Fazenda X (`exemplos/fazendaX/src/main_fazendaX.cpp`):** agrupa as duas
  regras de pasto num composto e o registra com um único `add()`:

  ```cpp
  RegraCapacidadeMaximaPasto regraCapacidade;  // pasto com no máximo 500 animais
  RegraNomeMinimoPasto regraNome;              // nome com ao menos 3 letras
  RegraComposta<DadosPasto> regrasPasto;
  regrasPasto.add(regraCapacidade);
  regrasPasto.add(regraNome);
  // ...
  servicoPastos->add(regrasPasto);             // o grupo entra como uma regra só
  ```

  O `ServicoPastos`, dentro da `logicaNegocio.dll`, não mudou: ele só vê uma `Regra<DadosPasto>`.
- **`test/func/test_funcional.cpp`:** dois cenários com o mesmo cadastro.
  - `teste_fazendax_composto_recusa_nome_com_menos_de_3_letras`: pela interface da
    `bin/fazendaX`, o pasto "P1" (uma letra) é recusado pela regra nova do composto e "Ipe" é
    aceito.
  - `teste_fazendax_app_aceita_nome_curto`: a `bin/app`, ligada nas mesmas bibliotecas, aceita
    os dois. A diferença vem só das regras que cada composição registra.

O mesmo composto serve aos outros pontos de extensão: `RegraComposta<DadosSalvamento>`,
`RegraComposta<FiltroHistorico>` e `RegraComposta<Contagem>` funcionam sem nenhum código novo.
