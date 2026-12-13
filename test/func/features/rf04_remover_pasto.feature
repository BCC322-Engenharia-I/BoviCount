# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-04 Remover pasto/lote

  # teste_remover_pasto
  Cenário: Cenário 4 de 4.1: pasto com contagem salva não pode ser removido
    Dado o Pasto Fundo, com uma contagem salva, e o Pasto Brejo, sem contagens
    Quando o Gestor tenta remover o Pasto Fundo, o Pasto Brejo duas vezes e um id inexistente
    Então só a primeira remoção do Pasto Brejo é aceita e o Pasto Fundo continua cadastrado

  # teste_remover_pasto_sem_permissao_ou_de_outra_fazenda
  Cenário: A remoção é recusada para o Funcionário e para o Gestor de outra fazenda; o pasto continua cadastrado
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Funcionário da fazenda 1 e o Gestor da fazenda 2 tentam removê-lo
    Então as duas remoções são recusadas e o pasto continua cadastrado

  # teste_remover_pasto_administrador
  Cenário: O Administrador remove pastos como o Gestor
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Administrador 2 o remove e consulta os pastos
    Então a remoção é aceita e a fazenda fica sem pastos
