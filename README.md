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
- **Configuração da execução (Singleton):** o caminho do banco (`BOVICOUNT_DB`) e a família da GUI (`--console`) são lidos uma vez pela [`Configuracao`](#configuração-da-execução-singleton), usada só pelo `main` do `app` e da Fazenda X.
- **Regras próprias (inversão de controle):** a interface `Regra<T>` permite acrescentar validações em C++ sem mudar as bibliotecas, registrando-as nos serviços por `add()`. Há quatro pontos de extensão: cadastro e edição de pasto (`Regra<DadosPasto>`), salvamento (`Regra<DadosSalvamento>`), resultado da contagem (`Regra<Contagem>`) e consulta do histórico (`Regra<FiltroHistorico>`). O `app` registra a `RegraTotalAteCapacidade`, que recusa o total confirmado acima da capacidade do pasto (igual à capacidade é aceito). A aplicação exemplo [Fazenda X](#aplicação-exemplo-fazenda-x) registra regras nos outros pontos. Várias regras do mesmo tipo podem ser agrupadas numa [`RegraComposta`](#regras-compostas-composite) e registradas com um único `add()`.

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
- **Não há** gestão de funcionários, notificações nem exportação em CSV ou PDF.

## Como compilar e executar

Requisitos: `g++` com suporte a C++17, `make`, `pkg-config` e as bibliotecas de desenvolvimento do SQLite e do Qt 6 (Widgets, Test e `moc`; o Qt Test vem nos mesmos pacotes abaixo):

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

`Contagem` usa o idioma **Handle-Body** com **Counted Object**: o objeto público guarda um `Handle<CorpoContagem>`, e o corpo, imutável, guarda a foto, as caixas e o tempo de processamento. O `CorpoContagem` é um cabeçalho interno (`logicaNegocio/src/contagem/`), fora dos cabeçalhos públicos, então o `app` e a Fazenda X só conhecem o handle. `ObjetoContado` e `Handle<T>` ficam no `core` e podem ser reutilizados por qualquer classe. Copiar uma `Contagem` só compartilha o corpo e incrementa o contador. Como a interface só tem getters e o corpo não muda, não há copy-on-write. A interface pública de `Contagem` não mudou.

O `GeradorImagemPng` cria PNGs brancos completos com `QImage`. Ao salvar no histórico, o `ControladorHistorico` usa o `IMarcadorImagem`; a implementação `MarcadorImagemQt` abre a foto, desenha um retângulo por caixa com `QPainter` e grava `<nome>_marcada.png` ao lado da original. O `Registro` passa a guardar o caminho da imagem marcada. A operação usa só o Qt Gui (sem `QApplication`), então também funciona no modo console. Se a marcação falhar, a view avisa e nada é salvo.

## Aplicação exemplo "Fazenda X"

A Fazenda X (`exemplos/fazendaX/`) é um segundo executável, ligado às mesmas bibliotecas do `app` sem recompilá-las. Ela mostra como uma aplicação cliente customiza o BoviCount em C++ só registrando regras próprias nos pontos de extensão:

| Regra | Ponto de extensão | O que faz |
|---|---|---|
| `RegraCapacidadeMaximaPasto` | `Regra<DadosPasto>` | recusa pasto com capacidade acima de 500 animais |
| `RegraNomeMinimoPasto` | `Regra<DadosPasto>` | recusa pasto cujo nome tem menos de 3 letras |
| `RegraContagemComAnimais` | `Regra<Contagem>` | recusa contagem com 0 animais |
| `RegraPeriodoMaximoConsulta` | `Regra<FiltroHistorico>` | recusa consulta do histórico com período acima de 90 dias |

As duas regras de pasto ficam agrupadas numa `RegraComposta<DadosPasto>`, registrada com um único `add()` (veja [Regras compostas](#regras-compostas-composite)). A `RegraTotalAteCapacidade` do `app` continua registrada.

```bash
make compile-fazendax       # compila só a Fazenda X, ligada às bibliotecas já geradas
make run-fazendax           # abre com as janelas Qt
make run-fazendax-console   # abre com o menu no terminal
```

Ela aceita o mesmo argumento `--console` e a mesma variável `BOVICOUNT_DB` do `app`.

## Regras compostas (Composite)

A `RegraComposta<T>` (`core/include/core/RegraComposta.hpp`) aplica o padrão **Composite** às regras: ela é uma `Regra<T>` e também guarda outras `Regra<T>`, que podem ser regras simples ou outros compostos. O `allows()` só aceita se todas as filhas aceitarem, e um composto vazio aceita tudo. Como o grupo também é uma regra, o serviço o recebe pelo mesmo `add()` e não precisa saber se recebeu uma regra simples ou um grupo.

```cpp
RegraCapacidadeMaximaPasto regraCapacidade;
RegraNomeMinimoPasto regraNome;
RegraComposta<DadosPasto> regrasPasto;
regrasPasto.add(regraCapacidade);
regrasPasto.add(regraNome);
servicoPastos->add(regrasPasto);  // o grupo entra como uma regra só
```

Assim como os serviços, o composto guarda só ponteiros: as regras filhas devem viver mais que ele. A explicação completa, com o problema que o padrão resolve, a estrutura (componente, folhas e composto), o diagrama de classes e onde ele aparece no projeto, está em [`doc/padroes/COMPOSITE.md`](doc/padroes/COMPOSITE.md).

## Configuração da execução (Singleton)

A `Configuracao` (`app/include/app/Configuracao.hpp`) aplica o padrão **Singleton** (de Meyers): `Configuracao::instancia()` devolve sempre o mesmo objeto, criado no primeiro uso, com construtor privado e cópia e movimentação proibidas. Ela guarda o que é único por processo, lido uma vez por `carregar(argc, argv)`: o caminho do banco (`BOVICOUNT_DB`, padrão `bovicount.db`) e a família da GUI (`"qt"`, ou `"console"` com `--console`). Argumentos inválidos fazem `carregar()` devolver `false`, e o `main` mostra a mesma mensagem de uso de antes, com o código de saída 2.

```cpp
Configuracao& configuracao = Configuracao::instancia();
if (!configuracao.carregar(argc, argv)) {
    mostrarUso(argv[0]);
    return 2;
}
```

Só a raiz de composição (o `main` do `app` e o da Fazenda X) chama `instancia()`. Serviços, controladores, repositórios e fábricas continuam recebendo tudo pelo construtor: os repositórios deixaram de ser Singleton na Sprint 7 justamente para não quebrar a injeção de dependência. A explicação completa, com o diagrama, está em [`doc/padroes/SINGLETON.md`](doc/padroes/SINGLETON.md).

### Padrões de projeto aplicados

| Padrão | Onde | Documentação |
|---|---|---|
| Abstract Factory | fábricas de repositórios, de serviços e de GUI, criadas pelas funções de entrada | [Componentes](#componentes) |
| Composite | `RegraComposta<T>` | [`doc/padroes/COMPOSITE.md`](doc/padroes/COMPOSITE.md) |
| Singleton | `Configuracao` | [`doc/padroes/SINGLETON.md`](doc/padroes/SINGLETON.md) |
| Handle-Body com Counted Object | `Contagem` (`Handle<CorpoContagem>`) | [Contagem compartilhada](#contagem-compartilhada-e-imagem-marcada) |

## Testes

```bash
make test-all
```

Compila e executa todos os testes. Se algum falhar, a execução é interrompida e a linha da falha é mostrada.

| Nível | O que cobre |
|---|---|
| Unitários | `core` (`Data`, `DataHora`, `Iterador`, `Colecao`, `Regra`, `RegraComposta`, `ObjetoContado`, `Handle`), `Configuracao` (Singleton), entidades (`Pasto`, `Registro`, `Retangulo`, `Imagem`, `Contagem`), regra de salvamento, repositórios em memória, mapeadores SQLite e fábrica de repositórios (com banco temporário), serviços com dependências injetadas, fábrica de serviços, controladores da GUI com serviços e views simulados, fábricas de GUI, telas Qt (sem monitor) e marcador de imagem (Qt Gui, sem `QApplication`) |
| Aceitação | pastos, histórico e contagem (um arquivo por serviço) e [aceitação sobre a GUI Qt](#aceitação-sobre-a-gui-e-evidências) com o Qt Test, que fecha e reabre o app e confere o arquivo SQLite |
| Funcionais | executam `bin/app --console` (e `bin/fazendaX --console`) pela entrada padrão, como um usuário faria, com um banco temporário por cenário. Incluem a persistência (cadastrar, fechar, reabrir e encontrar o pasto) e as regras da Fazenda X, inclusive a regra composta de pasto. Escritos em [estilo BDD](#testes-funcionais-em-estilo-bdd) |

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
make compile-test-unit-app           && make run-test-unit-app           # unitarios do app (Configuracao)

# aceitacao
make compile-test-aceitacao          && make run-test-aceitacao          # todos os de aceitacao
make compile-test-pasto              && make run-test-pasto              # aceitacao de pasto
make compile-test-historico          && make run-test-historico          # aceitacao de historico
make compile-test-contagem           && make run-test-contagem           # aceitacao de contagem
make compile-test-aceitacao-gui      && make run-test-aceitacao-gui      # aceitacao sobre a GUI Qt, sem monitor

# funcional
make compile-test-funcional          && make run-test-funcional          # funcional

# telas Qt
make compile-gui-qt-demo             && make run-gui-qt-demo-fumaca      # percorre as telas sem monitor
```

A integração contínua (GitHub Actions) compila as bibliotecas, o `app` e a Fazenda X e roda esses testes a cada push e pull request, em dois jobs: Ubuntu (`.so`) e Windows com MSYS2 (`.dll`).

### Aceitação sobre a GUI e evidências

O `test/aceitacao/gui/test_aceitacao_gui.cpp` monta o app como o `main`, pelas três funções de entrada, com a GUI Qt e um banco SQLite temporário em `bin/`. Ele dirige as telas sozinho, achando os campos dos diálogos pelos nomes, e roda sem monitor (`QT_QPA_PLATFORM=offscreen`).

O teste usa o **Qt Test** (`Qt6Test`, ligado só nesse alvo):

- **Ações de usuário:** o texto é digitado com `QTest::keyClicks`, os números são selecionados (Ctrl+A) e digitados por cima, as listas mudam de item pelas setas (`QTest::keyClick`) e os botões (OK dos formulários e dos `QInputDialog`, Sim e OK das caixas de mensagem, opções do menu) são clicados com `QTest::mouseClick`. Nenhum diálogo é fechado por `accept()` direto.
- **Cenários e verificações:** os sete cenários são slots privados da classe `TesteAceitacaoGui`, executados por `QTest::qExec`, com `QVERIFY`/`QCOMPARE` nas verificações pela GUI reaberta e pelo SQLite. Cada slot cria e destrói o seu `QApplication`. O relatório do Qt Test vai para `bin/test_aceitacao_gui.txt` e é repetido na saída, e o código de saída é diferente de zero se algum cenário falhar.
- **Diálogos modais:** um `QTimer` (o `Roteiro`) tenta o passo da vez a cada volta do laço de eventos, porque cada diálogo prende o fluxo no `exec()` até ser fechado. Uma falha dentro de um passo não pode voltar ao slot (o diálogo continuaria aberto), então é registrada por `QTest::qFail` e encerra o teste com código 1.

Cada cenário tem três fases:

1. **Execução:** a ação pela GUI, até sair pelo menu.
2. **Fechar e reabrir:** destrói tudo o que a montagem criou, inclusive o `QApplication`, e monta o app de novo sobre o mesmo arquivo.
3. **Verificação:** pela consulta na GUI reaberta e direto no arquivo `.db`, pela API do `sqlite3`, sem os mapeadores, nas tabelas `pasto` e `registro`.

| Cenário | Verifica depois de reabrir |
|---|---|
| 1. Cadastrar pasto | o pasto está na tela e na tabela `pasto` |
| 2. Editar pasto | os dados novos estão na tela e no banco, com o mesmo id |
| 3. Remover pasto | o pasto removido não está nem na tela nem no banco |
| 4. Cadastro recusado | nenhuma linha em `pasto` |
| 5. Contar e salvar | o registro está na consulta e em `registro`; o caminho gravado é o da `_marcada.png`, e o arquivo existe |
| 6. Salvamento recusado (`RegraTotalAteCapacidade`) | nenhuma linha em `registro` |
| 7. Consulta e taxa de erro | o histórico e a taxa mostrados na GUI batem com os calculados do banco |

```bash
make compile-test-aceitacao-gui && make run-test-aceitacao-gui
```

Os dois alvos também fazem parte de `compile-test-aceitacao` e `run-test-aceitacao`, então entram no `make test-all` e nos dois jobs do CI.

**Evidências:** cada execução regrava `doc/evidencias/sprint8/<cenario>/` com:

- `banco.txt`: o caminho do banco e o conteúdo das tabelas `pasto` e `registro` depois de reabrir;
- `antes.png` e `depois.png`: a mesma consulta, capturada antes de fechar e depois de reabrir o app;
- no cenário 5, a imagem marcada (`pasto_fundo_marcada.png`).

As evidências versionadas são as de uma execução local no Windows. No CI elas são geradas e descartadas.

### Testes funcionais em estilo BDD

Cada cenário de `test/func/test_funcional.cpp` é escrito em três blocos, marcados pelas macros `DADO(...)`, `QUANDO(...)` e `ENTAO(...)`, sem framework novo. As macros também imprimem os passos, então a saída de `make run-test-funcional` mostra cada cenário com o seu DADO, QUANDO e ENTÃO antes do `OK`:

```
  Cenario: teste_cadastrar_pasto_principal
    DADO o Gestor da fazenda 1 que cadastra o Pasto Fundo (Divisa Norte, 200)
    QUANDO ele consulta todos os pastos
    ENTAO o cadastro e aceito e o pasto aparece com id, nome, localizacao e capacidade
  teste_cadastrar_pasto_principal: OK
```

A especificação legível fica em `test/func/features/`, um arquivo Gherkin em português (`# language: pt`) por requisito: RF-00 a RF-07, fluxo e indicadores, persistência e Fazenda X. Cada `Cenário` traz num comentário o nome da função C++ que o executa. Os `.feature` são a especificação; o executor continua sendo o `test_funcional.cpp`.

## Estrutura do projeto

```
core/           Data, DataHora e os modelos de coleção, iterador, consulta, regra, regra composta e handle
dataAccess/     interfaces, repositórios em memória, mapeadores SQLite (pastos, histórico) e fábricas de repositórios
logicaNegocio/  entidades, interfaces de serviço, serviços (usuário, pasto, contagem, histórico), regras e fábrica de serviços
gui/            interfaces de view e de controlador, controladores, views de console e Qt e fábricas de GUI
app/            main.cpp (monta os componentes pelas fábricas e inicia a GUI), Configuracao (Singleton) e MotorSimulado
exemplos/
  fazendaX/     aplicação exemplo com regras próprias, ligada às mesmas bibliotecas
test/
  unit/         testes unitários por camada (core, dataAccess, logicaNegocio, gui, app)
  aceitacao/    testes por serviço
    gui/        aceitação sobre a GUI Qt, com fechar, reabrir e conferir o SQLite
  func/         testes funcionais (caixa-preta sobre bin/app e bin/fazendaX), em estilo BDD
    features/   especificação Gherkin (pt) dos cenários funcionais, um .feature por requisito
  manual/       main de teste das telas Qt (gui_qt_demo)
doc/
  evidencias/   evidências da aceitação sobre a GUI (sprint8/<cenario>/)
  padroes/      explicação dos padrões aplicados (COMPOSITE.md, SINGLETON.md)
```

Cada componente tem seus cabeçalhos em `<componente>/include` e a implementação em `<componente>/src`. Alguns módulos de `core/` existem só como cabeçalhos.

## Documentação

```bash
make docs
```

Gera a documentação Doxygen em HTML. Requer o [Doxygen](https://www.doxygen.nl/) e o [Graphviz](https://graphviz.org/) (usado nos diagramas). Abra `doc/html/index.html` no navegador. As explicações do Composite e do Singleton (`doc/padroes/`) entram como páginas da documentação.

## Próximos passos

- Motor de visão real (por exemplo, YOLO com OpenCV) no lugar do `MotorSimulado`, ligado pela mesma interface `MotorVisao`.
- Gerar a imagem marcada só depois de o salvamento ser aceito. Hoje ela é gravada antes do `save()`, então fica no disco mesmo quando a regra recusa o salvamento.
- Aplicar o Handle-Body também à `Imagem` quando ela passar a guardar os pixels, reaproveitando o `ObjetoContado` e o `Handle<T>` do `core`.
- Autenticação com senha, gestão de funcionários, notificações e exportação do histórico em CSV ou PDF, previstas na especificação.