<h1 align="center"> BoviCount </h1>

<p align="center">
  <i>Sistema de gestão de pastos e contagem de gado por foto.</i>
</p>

O **BoviCount** é o trabalho prático da disciplina de Engenharia de Software I. A proposta é ajudar o produtor rural a inventariar o rebanho a partir de fotos dos pastos, sem precisar levar os animais ao curral.

A especificação de requisitos descreve um sistema mais amplo, e a implementação é uma versão simplificada dele. Hoje o projeto é uma **aplicação em C++17** com **interface gráfica Qt** (ou menu no terminal), **dados persistidos em SQLite** e **motor de visão simulado**. O sistema é dividido em três bibliotecas dinâmicas e um executável, montados por fábricas.

## Estado atual

### O que já funciona

- **Acesso por papel:** Gestor, Funcionário ou Administrador, informando o id do usuário e o id da fazenda.
- **Pastos:** cadastro, consulta por nome, edição e remoção. Um pasto com contagens salvas não pode ser removido.
- **Contagem por foto:** validação de arquivos JPG, JPEG e PNG de até 4K UHD (3840 x 2160, em qualquer orientação).
- **Histórico:** a contagem é salva depois da confirmação do usuário, que pode corrigir o total calculado. A consulta filtra por período, pasto e funcionário.
- **Erro da contagem:** média da diferença percentual entre o total calculado e o confirmado.
- **Separação por fazenda:** cada usuário só acessa os pastos e registros da própria fazenda.
- **Persistência em disco:** pastos e histórico ficam num arquivo SQLite, criado com as tabelas na primeira execução. Fechar e reabrir o programa mantém os dados.
- **Interface gráfica Qt:** login, pastos, contagem e histórico em janelas e diálogos (Qt 6 Widgets). O mesmo programa também roda com o menu no terminal (`--console`).
- **Camadas separadas por interfaces:** a interface (views e controladores), a lógica de negócio (serviços) e o acesso a dados (repositórios) se comunicam só por interfaces, e as dependências são injetadas pelo construtor.
- **Componentes montados por fábricas:** `dataAccess`, `logicaNegocio` e `gui` são bibliotecas dinâmicas, cada uma com uma fábrica (Abstract Factory) criada por uma função de entrada `extern "C"`. O `main` só conhece as fábricas e escolhe a família de cada uma (repositórios SQLite, GUI Qt ou console).
- **Regras próprias (inversão de controle):** a interface `Regra<T>` permite acrescentar validações em C++ sem mudar as bibliotecas, registrando-as nos serviços por `add()`. Há quatro pontos de extensão: cadastro e edição de pasto (`Regra<DadosPasto>`), salvamento (`Regra<DadosSalvamento>`), resultado da contagem (`Regra<Contagem>`) e consulta do histórico (`Regra<FiltroHistorico>`). O `app` registra a `RegraTotalAteCapacidade`, que recusa o total confirmado acima da capacidade do pasto (igual à capacidade é aceito). A aplicação exemplo [Fazenda X](#aplicação-exemplo-fazenda-x) registra regras nos outros pontos.

### Permissões

| Operação | Gestor | Administrador | Funcionário |
|---|:---:|:---:|:---:|
| Cadastrar, editar e remover pastos | sim | sim | não |
| Consultar pastos | sim | sim | sim |
| Contar gado por foto | sim | sim | sim |
| Salvar contagem | sim | sim | sim |
| Consultar histórico e erro | sim | sim | não |

### Limitações

- **Não há reconhecimento de animais.** O motor é simulado: o usuário informa quantos animais ele deve "detectar".
- **Não há autenticação.** O login apenas escolhe o papel, sem senha.
- **A imagem com as marcações não é gerada.** O registro guarda o caminho da foto analisada.
- **Não há** gestão de funcionários, notificações nem exportação em CSV ou PDF.

## Como compilar e executar

Requisitos: `g++` com suporte a C++17, `make`, `pkg-config` e as bibliotecas de desenvolvimento do SQLite e do Qt 6 (Widgets e `moc`):

- **Ubuntu:** `sudo apt-get install build-essential pkg-config libsqlite3-dev qt6-base-dev`
- **Windows:** MSYS2 com MinGW-w64 (ambiente MINGW64): `pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-pkgconf mingw-w64-x86_64-sqlite3 mingw-w64-x86_64-qt6-base`. Para abrir as janelas fora do terminal do MSYS2, a pasta `bin` do ambiente (DLLs do Qt) precisa estar no `PATH`.

Na raiz do projeto:

```bash
make compile       # gera as bibliotecas (bin/*.dll no Windows, bin/*.so no Linux), bin/app e bin/fazendaX
make run           # abre o app com as janelas Qt
make run-console   # abre o app com o menu no terminal (bin/app --console)
```

### Componentes

| Componente | Conteúdo |
|---|---|
| `dataAccess` (`.dll`/`.so`) | repositórios em memória e SQLite (mapeadores, conexão) e fábricas de repositórios |
| `logicaNegocio` (`.dll`/`.so`) | `core`, entidades, serviços, regras e fábrica de serviços |
| `gui` (`.dll`/`.so`) | views de console e Qt, controladores e fábricas de GUI |
| `app` (executável) | composição: cria as três fábricas, registra as regras e atende um login por vez |

As dependências são `gui` → `logicaNegocio` ← `dataAccess`, e o `app` depende das três. As bibliotecas ficam em `bin/`, ao lado do `app`. `make componentes` gera só as bibliotecas.

### Banco de dados

O banco é o arquivo indicado pela variável de ambiente `BOVICOUNT_DB`. Sem ela, o programa usa `bovicount.db` na pasta de onde foi aberto. O arquivo e as tabelas são criados na primeira execução.

```bash
BOVICOUNT_DB=/caminho/fazenda.db ./bin/app
```

O comando `make` sem argumentos mostra a lista de comandos disponíveis.

### Menu da aplicação

Depois do login, as opções são:

| Opção | Ação |
|:---:|---|
| 1 | Trocar de usuário |
| 2 | Cadastrar pasto |
| 3 | Consultar pastos |
| 4 | Editar pasto |
| 5 | Remover pasto |
| 6 | Criar imagem de teste |
| 7 | Contar gado por foto |
| 8 | Salvar última contagem |
| 9 | Consultar histórico |
| 10 | Erro da contagem |
| 0 | Sair |

Para experimentar sem uma foto real, use a opção 6, que cria uma imagem PNG branca válida, e depois a opção 7. Ao salvar a contagem pela opção 8, o sistema grava uma cópia com as caixas desenhadas ao lado da foto original (`<nome>_marcada.png`). As janelas Qt oferecem as mesmas operações.

## Contagem compartilhada e imagem marcada

`Contagem` usa o idioma **Handle-Body** com **Counted Object**: o objeto público guarda um `Handle<CorpoContagem>`, e o corpo, imutável, guarda a foto, as caixas e o tempo de processamento. `ObjetoContado` e `Handle<T>` ficam no `core` e podem ser reutilizados por qualquer classe. Copiar uma `Contagem` só compartilha o corpo e incrementa o contador. Como a interface só tem getters e o corpo não muda, não há copy-on-write. A interface pública de `Contagem` não mudou.

O `GeradorImagemPng` cria PNGs brancos completos com `QImage`. Ao salvar no histórico, o `ControladorHistorico` usa o `IMarcadorImagem`; a implementação `MarcadorImagemQt` abre a foto, desenha um retângulo por caixa com `QPainter` e grava `<nome>_marcada.png` ao lado da original. O `Registro` passa a guardar o caminho da imagem marcada. A operação usa só o Qt Gui (sem `QApplication`), então também funciona no modo console. Se a marcação falhar, a view avisa e nada é salvo.

## Aplicação exemplo "Fazenda X"

A Fazenda X (`exemplos/fazendaX/`) é um segundo executável, ligado às mesmas bibliotecas do `app` sem recompilá-las. Ela mostra como uma aplicação cliente customiza o BoviCount em C++ só registrando regras próprias nos pontos de extensão:

| Regra | Ponto de extensão | O que faz |
|---|---|---|
| `RegraCapacidadeMaximaPasto` | `Regra<DadosPasto>` | recusa pasto com capacidade acima de 500 animais |
| `RegraContagemComAnimais` | `Regra<Contagem>` | recusa contagem com 0 animais |
| `RegraPeriodoMaximoConsulta` | `Regra<FiltroHistorico>` | recusa consulta do histórico com período acima de 90 dias |

A `RegraTotalAteCapacidade` do `app` continua registrada.

```bash
make compile-fazendax       # compila só a Fazenda X, ligada às bibliotecas já geradas
make run-fazendax           # abre com as janelas Qt
make run-fazendax-console   # abre com o menu no terminal
```

Ela aceita o mesmo argumento `--console` e a mesma variável `BOVICOUNT_DB` do `app`.

## Testes

```bash
make test-all
```

Compila e executa todos os testes. Se algum falhar, a execução é interrompida e a linha da falha é mostrada.

| Nível | O que cobre |
|---|---|
| Unitários | `core` (`Data`, `DataHora`, `Iterador`, `Colecao`, `Regra`, `ObjetoContado`, `Handle`), entidades (`Pasto`, `Registro`, `Retangulo`, `Imagem`, `Contagem`), regra de salvamento, repositórios em memória, mapeadores SQLite e fábrica de repositórios (com banco temporário), serviços com dependências injetadas, fábrica de serviços, controladores da GUI com serviços e views simulados, fábricas de GUI, telas Qt (sem monitor) e marcador de imagem (Qt Gui, sem `QApplication`) |
| Aceitação | pastos, histórico e contagem (um arquivo por serviço) |
| Funcionais | executam `bin/app --console` (e `bin/fazendaX --console`) pela entrada padrão, como um usuário faria, com um banco temporário por cenário. Incluem a persistência (cadastrar, fechar, reabrir e encontrar o pasto) e as regras da Fazenda X |

Também é possível rodar por partes:

```bash
# unitários
make compile-test-unitarios          && make run-test-unitarios          # todos os unitarios
make compile-test-unit-data          && make run-test-unit-data          # unitarios de data
make compile-test-unit-core          && make run-test-unit-core          # unitarios de core
make compile-test-unit-entidades     && make run-test-unit-entidades     # unitarios de entidades
make compile-test-unit-servicos      && make run-test-unit-servicos      # unitarios de servicos
make compile-test-unit-repositorios  && make run-test-unit-repositorios  # unitarios de repositorios
make compile-test-unit-controladores && make run-test-unit-controladores # unitarios de controladores

# aceitacao
make compile-test-aceitacao          && make run-test-aceitacao          # todos os de aceitacao
make compile-test-pasto              && make run-test-pasto              # aceitacao de pasto
make compile-test-historico          && make run-test-historico          # aceitacao de historico
make compile-test-contagem           && make run-test-contagem           # aceitacao de contagem

# funcional
make compile-test-funcional          && make run-test-funcional          # funcional

# telas Qt
make compile-gui-qt-demo             && make run-gui-qt-demo-fumaca      # percorre as telas sem monitor
```

A integração contínua (GitHub Actions) compila as bibliotecas, o `app` e a Fazenda X e roda esses testes a cada push e pull request, em dois jobs: Ubuntu (`.so`) e Windows com MSYS2 (`.dll`).

## Estrutura do projeto

```
core/           Data, DataHora e os modelos de coleção, iterador, consulta e regra
dataAccess/     interfaces, repositórios em memória, mapeadores SQLite (pastos, histórico) e fábricas de repositórios
logicaNegocio/  entidades, interfaces de serviço, serviços (usuário, pasto, contagem, histórico), regras e fábrica de serviços
gui/            interfaces de view e de controlador, controladores, views de console e Qt e fábricas de GUI
app/            main.cpp (monta os componentes pelas fábricas e inicia a GUI) e MotorSimulado
exemplos/
  fazendaX/     aplicação exemplo com regras próprias, ligada às mesmas bibliotecas
test/
  unit/         testes unitários por camada (core, dataAccess, logicaNegocio, gui)
  aceitacao/    testes por serviço
  func/         testes funcionais (caixa-preta sobre bin/app e bin/fazendaX)
  manual/       main de teste das telas Qt (gui_qt_demo)
```

Cada componente tem seus cabeçalhos em `<componente>/include` e a implementação em `<componente>/src`. Alguns módulos de `core/` existem só como cabeçalhos.

## Documentação

```bash
make docs
```

Gera a documentação Doxygen em HTML. Requer o [Doxygen](https://www.doxygen.nl/) e o [Graphviz](https://graphviz.org/) (usado nos diagramas). Abra `doc/html/index.html` no navegador.

## Próximos passos

- Testes de aceitação sobre a GUI, com evidência de persistência no arquivo SQLite.
- (Bônus) Composite com `RegraComposta`, agrupando várias regras.