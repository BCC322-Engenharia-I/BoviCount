# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-03 Editar pasto/lote

  # teste_editar_pasto
  Cenário: Cenário 3 de 4.1 e recusas de edição
    Dado o Pasto Fundo (200) e o Pasto Brejo cadastrados na fazenda 1
    Quando o Gestor muda a capacidade do Pasto Fundo para 250 e tenta edições inválidas
    Então a capacidade 250 é aceita, as cinco edições inválidas são recusadas e o pasto fica com 250

  # teste_editar_pasto_nome_e_localizacao
  Cenário: Edição do nome e da localização: o pasto 1 passa a ser Pasto Grande, em Divisa Sul, e o nome antigo some da consulta
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Gestor o edita para Pasto Grande, em Divisa Sul, com 300, e consulta os pastos
    Então o pasto 1 aparece com os dados novos e o nome antigo some

  # teste_editar_pasto_de_outra_fazenda_e_funcionario
  Cenário: A edição é recusada para o Gestor de outra fazenda e para o Funcionário (sem permissão)
    Dado o Pasto Fundo (200) cadastrado na fazenda 1
    Quando o Gestor da fazenda 2 e o Funcionário da fazenda 1 tentam editá-lo
    Então as duas edições são recusadas e o pasto continua com os dados originais
