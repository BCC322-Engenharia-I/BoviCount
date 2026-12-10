# BoviCount — checklist e plano

## Sprint 7 — fábricas e componentes

### Decisões do grupo

- **Banco:** SQLite. O app usa o arquivo indicado por `BOVICOUNT_DB`, com `bovicount.db` como padrão.
- **GUI:** Qt 6 Widgets por padrão. A opção `--console` abre o menu no terminal.
- **Componentes:** `gui`, `logicaNegocio` e `dataAccess` geram DLLs no Windows e bibliotecas `.so` no Linux.
- **Build:** o mesmo Makefile compila nos dois sistemas e localiza Qt e SQLite por `pkg-config`.

### Fechamento

- [x] Montar o app pelas fábricas de repositórios, serviços e GUI e registrar a regra de salvamento que limita o total à capacidade do pasto.
- [x] Remover o acesso por Singleton dos repositórios e dos testes.
- [x] Ligar a Fazenda X às mesmas bibliotecas do app e registrar regras próprias para cadastro de pasto, contagem e consulta do histórico.
- [x] Usar um banco temporário por cenário funcional. O teste de persistência reabre o app e consulta o pasto cadastrado na primeira execução.
- [x] Cobrir a recusa de um pasto acima de 500 animais na Fazenda X e a aceitação do mesmo cadastro no app.
- [x] Conferir a forma canônica das fábricas, da conexão SQLite, dos mapeadores e dos tipos usados nas regras.
- [x] Documentar no README os componentes, a persistência e a execução da Fazenda X.
