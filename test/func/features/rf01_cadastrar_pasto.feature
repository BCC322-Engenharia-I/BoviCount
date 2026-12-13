# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-01 Cadastrar pasto/lote

  # teste_cadastrar_pasto_principal
  Cenário: Cenário 1 de 4.1: o Gestor cadastra o Pasto Fundo
    Dado o Gestor da fazenda 1 que cadastra o Pasto Fundo (Divisa Norte, 200)
    Quando ele consulta todos os pastos
    Então o cadastro é aceito e o pasto aparece com id, nome, localização e capacidade

  # teste_cadastrar_pasto_recusas
  Cenário: Cenário 2 de 4.1: cadastros inválidos são recusados
    Dado o Gestor da fazenda 1 com o Pasto Fundo cadastrado
    Quando ele tenta cadastrar nome repetido, capacidade 0, negativa ou não numérica, nome só com espaços e localização vazia
    Então os seis cadastros são recusados e só o Pasto Fundo existe

  # teste_cadastrar_pasto_nome_em_outra_fazenda
  Cenário: O nome do pasto só precisa ser único dentro da fazenda
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Gestor da fazenda 2 cadastra outro Pasto Fundo e consulta os pastos
    Então o cadastro é aceito e a consulta mostra só o pasto da fazenda 2

  # teste_cadastrar_pasto_funcionario_recusado
  Cenário: Cenário 5 de 4.1: o Funcionário não cadastra pasto, mas consulta normalmente
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Funcionário 5 tenta cadastrar o Pasto Novo e consulta os pastos
    Então o cadastro é recusado e a consulta mostra só o Pasto Fundo

  # teste_cadastrar_pasto_administrador
  Cenário: O Administrador cadastra pastos como o Gestor
    Dado o Administrador 2 da fazenda 1 logado
    Quando ele cadastra o Pasto A e consulta os pastos
    Então o cadastro é aceito e o Pasto A aparece na consulta
