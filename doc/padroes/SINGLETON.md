# Padrão Singleton no BoviCount: `Configuracao`

## O problema que resolve

Duas informações da execução vêm de fora do programa e são únicas por processo:

| Informação | De onde vem | Padrão |
|---|---|---|
| Caminho do banco SQLite | variável de ambiente `BOVICOUNT_DB` | `bovicount.db` |
| Família da GUI | argumentos da linha de comando (`--console`) | `"qt"` |

Antes, o `main` do `app` e o da Fazenda X liam essas duas coisas cada um por conta própria,
com uma função `caminhoDoBanco()` e um `strcmp(argv[1], "--console")` repetidos nos dois
arquivos. Uma terceira composição teria de copiar o mesmo código, e nada garantia que o
ambiente fosse lido uma vez só nem que todos vissem o mesmo valor.

O Singleton resolve isso com **uma classe que tem uma única instância por processo**, lida
uma vez e acessada por um ponto conhecido:

- `Configuracao::instancia()` devolve sempre o mesmo objeto;
- `carregar(argc, argv)` lê o ambiente e os argumentos na primeira chamada e devolve
  `false` se os argumentos forem inválidos; as chamadas seguintes não leem de novo;
- o `app` e a Fazenda X passam a usar o mesmo código, com a mesma mensagem de uso e os
  mesmos códigos de saída de antes.

## Estrutura

| Papel no padrão | No BoviCount | O que faz |
|---|---|---|
| **Singleton** | `Configuracao` (`app/include/app/Configuracao.hpp`) | Guarda `banco` e `familia`. Construtor privado; cópia e movimentação `= delete`. |
| **Acesso global** | `static Configuracao& instancia()` | Singleton de Meyers: a instância é um `static` local, criado no primeiro uso. Desde o C++11 essa inicialização é segura entre threads. |
| **Cliente** | `app/src/main.cpp` e `exemplos/fazendaX/src/main_fazendaX.cpp` | Chamam `instancia().carregar(argc, argv)` e repassam `caminhoDoBanco()` e `familiaGui()` às funções de entrada dos componentes. |

Decisões da implementação:

- **Singleton de Meyers, não ponteiro global:** sem `new` nem `delete`, sem ordem de
  inicialização entre arquivos e sem vazamento. O destrutor é chamado no fim do programa,
  depois do `main`.
- **Forma canônica das classes não copiáveis do projeto:** construtor de cópia, atribuição,
  construtor de movimentação e atribuição por movimentação declarados `= delete`. Sem eles,
  `Configuracao copia = Configuracao::instancia();` criaria uma segunda instância.
- **Lida uma vez:** a primeira chamada de `carregar()` guarda o resultado. Mudar o ambiente
  depois não muda a configuração.
- **Teste sem expor nada na interface pública:** como a instância é global, o teste
  unitário precisa voltar ao estado inicial entre os casos. Isso é feito por
  `reiniciar()`, um método **privado**, acessado pela classe de teste declarada `friend`
  (`TesteConfiguracao`), no mesmo esquema dos outros testes unitários.

## Diagrama de classes

```mermaid
classDiagram
    direction LR
    class Configuracao {
        <<singleton>>
        -banco: string
        -familia: string
        -carregada: bool
        -valida: bool
        +BANCO_PADRAO: const char*$
        -Configuracao()
        -reiniciar() void
        +instancia() Configuracao&$
        +carregar(argc: int, argv: char**) bool
        +caminhoDoBanco() const string&
        +familiaGui() const string&
    }
    class main_app["main (app)"]
    class main_fazendaX["main (Fazenda X)"]
    class TesteConfiguracao {
        <<friend>>
    }

    main_app ..> Configuracao : instancia()
    main_fazendaX ..> Configuracao : instancia()
    TesteConfiguracao ..> Configuracao : reiniciar()
    Configuracao --> Configuracao : a única instância
```

## Onde aparece no BoviCount

- **`app/include/app/Configuracao.hpp` e `app/src/Configuracao.cpp`:** a classe, documentada em
  Doxygen. O `.cpp` é compilado no `app` e na Fazenda X, como o `MotorSimulado`.
- **Raiz de composição:** só os dois `main` chamam `instancia()`:

  ```cpp
  Configuracao& configuracao = Configuracao::instancia();
  if (!configuracao.carregar(argc, argv)) {
      mostrarUso(argv[0]);
      return 2;
  }
  const char* familia = configuracao.familiaGui().c_str();
  // ...
  const char* banco = configuracao.caminhoDoBanco().c_str();
  ```

  Os valores lidos são repassados às funções de entrada
  (`bovicount_dataaccess_criar_fabrica(banco)`, `bovicount_gui_criar_fabrica(familia)`).
- **`test/unit/app/test_unit_configuracao.cpp`:** o teste unitário (grupo `unit-app`,
  `make run-test-unit-configuracao`). Cobre:
  - `instancia()` devolve sempre o mesmo endereço;
  - sem argumentos dá `"qt"`, `--console` dá `"console"` e argumento inválido devolve `false`;
  - `BOVICOUNT_DB` definida e não definida (banco padrão);
  - a configuração é lida uma vez só.
- **`test/func/test_funcional.cpp`:** passou sem alteração, o que confirma que o comportamento
  externo (mensagem de uso, códigos de saída e escolha do banco por `BOVICOUNT_DB`) não mudou.

## Por que os repositórios não são Singleton

Os repositórios já foram Singleton e deixaram de ser na Sprint 7 (PR #48). Um repositório
global quebra a **injeção de dependência** que separa as camadas:

- o serviço que chama `RepositorioPastos::instancia()` fica preso àquela classe concreta e
  não pode receber o repositório em memória, o SQLite ou um dublê de teste;
- os testes compartilhariam o mesmo estado global e dependeriam da ordem em que rodam;
- a fábrica de repositórios deixaria de decidir a família (memória ou SQLite).

Por isso a regra do projeto é: **serviços, controladores, repositórios e fábricas não chamam
`Configuracao::instancia()`** e continuam recebendo tudo pelo construtor. A `Configuracao` é
diferente porque não é uma dependência de nenhum componente: ela só é lida pela raiz de
composição, que repassa os valores como parâmetros comuns.
