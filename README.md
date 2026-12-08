<h1 align="center"> BoviCount </h1>

<p align="center">
  <i>Sistema de gestão de pastos e contagem de gado por foto.</i>
</p>

O **BoviCount** é o trabalho prático da disciplina de Engenharia de Software I. A proposta é ajudar o produtor rural a inventariar o rebanho a partir de fotos dos pastos, sem precisar levar os animais ao curral.

A especificação de requisitos descreve um sistema mais amplo, e a implementação é uma versão simplificada dele. Hoje o projeto é uma **aplicação de console em C++17**, com **motor de visão simulado** e **dados mantidos apenas em memória**.

## Estado atual

### O que já funciona

- **Acesso por papel:** Gestor, Funcionário ou Administrador, informando o id do usuário e o id da fazenda.
- **Pastos:** cadastro, consulta por nome, edição e remoção. Um pasto com contagens salvas não pode ser removido.
- **Contagem por foto:** validação de arquivos JPG, JPEG e PNG de até 4K UHD (3840 x 2160, em qualquer orientação).
- **Histórico:** a contagem é salva depois da confirmação do usuário, que pode corrigir o total calculado. A consulta filtra por período, pasto e funcionário.
- **Erro da contagem:** média da diferença percentual entre o total calculado e o confirmado.
- **Separação por fazenda:** cada usuário só acessa os pastos e registros da própria fazenda.
- **Camadas separadas por interfaces:** a interface (views e controladores), a lógica de negócio (serviços) e o acesso a dados (repositórios) se comunicam só por interfaces, e as dependências são injetadas pelo construtor na montagem feita pelo `main`.
- **Regras próprias no cadastro de pastos:** a interface `Regra<DadosPasto>` permite acrescentar validações em C++. Ainda não é usada pela aplicação, só pelos testes.
- **Regra própria no salvamento da contagem:** a interface `Regra<DadosSalvamento>` permite acrescentar validações ao `ServicoHistorico::save()` por `add()`. O `main` registra a `RegraTotalAteCapacidade`, que recusa o total confirmado acima da capacidade do pasto (igual à capacidade é aceito).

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
- **Não há persistência em disco.** Pastos e histórico são perdidos ao fechar o programa.
- **Não há interface gráfica.** O uso é pelo menu no terminal.
- **Não há autenticação.** O login apenas escolhe o papel, sem senha.
- **A imagem com as marcações não é gerada.** O registro guarda o caminho da foto analisada.
- **Não há** gestão de funcionários, notificações nem exportação em CSV ou PDF.

## Como compilar e executar

Requisitos: `g++` com suporte a C++17, `make`, `pkg-config` e a biblioteca de desenvolvimento do SQLite (`libsqlite3-dev` no Ubuntu; `mingw-w64-x86_64-sqlite3` e `mingw-w64-x86_64-pkgconf` no MSYS2). No Windows, use o MSYS2 com MinGW-w64.

Na raiz do projeto:

```bash
make compile   # gera as bibliotecas (bin/*.dll no Windows, bin/*.so no Linux) e bin/app
make run       # executa bin/app
```

O sistema é dividido em três bibliotecas dinâmicas (`logicaNegocio`, `dataAccess` e `gui`, com o `core` dentro da `logicaNegocio`) e no executável `app`. As bibliotecas ficam em `bin/`, ao lado do `app`. `make componentes` gera só as bibliotecas.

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

Para experimentar sem uma foto real, use a opção 6, que cria um arquivo contendo apenas o cabeçalho de um PNG, e depois a opção 7.

## Testes

```bash
make test-all
```

Compila e executa todos os testes. Se algum falhar, a execução é interrompida e a linha da falha é mostrada.

| Nível | O que cobre |
|---|---|
| Unitários | `core` (`Data`, `DataHora`, `Iterador`, `Colecao`, `Regra`), entidades (`Pasto`, `Registro`, `Retangulo`, `Imagem`, `Contagem`), regra de salvamento, repositórios em memória, serviços com dependências injetadas e controladores da GUI com serviços e views simulados |
| Aceitação | pastos, histórico e contagem (um arquivo por serviço) |
| Funcionais | executam o `bin/app` pela entrada padrão, como um usuário faria |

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
```

A integração contínua (GitHub Actions) compila a aplicação e roda esses testes a cada push e pull request.

## Estrutura do projeto

```
core/           Data, DataHora e os modelos de coleção, iterador, consulta e regra
dataAccess/     interfaces, repositórios em memória, mapeadores SQLite (pastos, histórico) e fábricas de repositórios
logicaNegocio/  entidades, interfaces de serviço e serviços (usuário, pasto, contagem, histórico)
gui/            interfaces de view e de controlador, controladores e views de console
app/            main.cpp (monta os objetos e inicia o controlador principal) e MotorSimulado
test/
  unit/         testes unitários por camada (core, dataAccess, logicaNegocio, gui)
  aceitacao/    testes por serviço
  func/         testes funcionais (caixa-preta sobre bin/app)
```

Cada componente tem seus cabeçalhos em `<componente>/include` e a implementação em `<componente>/src`. Alguns módulos de `core/` existem só como cabeçalhos.

## Documentação

```bash
make docs
```

Gera a documentação Doxygen em HTML. Requer o [Doxygen](https://www.doxygen.nl/) e o [Graphviz](https://graphviz.org/) (usado nos diagramas). Abra `doc/html/index.html` no navegador.

## Próximos passos

- Criar fábricas para montar repositórios, serviços e controladores, e separar o sistema em quatro componentes (`app`, `gui`, `logicaNegocio`, `dataAccess`).
- Adicionar interface gráfica e persistência em disco.
- Aplicar novos padrões de projeto (Handle-Body, Counted Object e, como bônus, Composite).