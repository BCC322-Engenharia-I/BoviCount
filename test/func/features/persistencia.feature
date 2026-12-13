# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: Persistência no banco SQLite (BOVICOUNT_DB)

  # teste_persistencia_pasto_entre_execucoes
  Cenário: O pasto cadastrado continua no banco depois de fechar e reabrir o app
    Dado um banco temporário vazio e o Gestor 1 que cadastra o Pasto Fundo e sai do app
    Quando o app é aberto de novo com o mesmo banco e o Gestor consulta os pastos
    Então a consulta mostra o Pasto Fundo, único e com o id 1
