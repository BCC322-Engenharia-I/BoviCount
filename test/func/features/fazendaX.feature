# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: Aplicação exemplo Fazenda X: mesmas bibliotecas, regras próprias

  # teste_fazendax_regra_de_pasto_recusa_capacidade_acima_de_500
  Cenário: A regra de pasto da Fazenda X recusa capacidade acima de 500
    Dado a Fazenda X, com a regra de pasto de no máximo 500 animais
    Quando o Gestor tenta cadastrar o Pasto Grande (600) e o Pasto Limite (500) e consulta os pastos
    Então o Pasto Grande é recusado e só o Pasto Limite é cadastrado

  # teste_fazendax_app_aceita_o_mesmo_cadastro
  Cenário: O app, sem a regra da Fazenda X, aceita o mesmo cadastro
    Dado o app, sem a regra de pasto da Fazenda X
    Quando o Gestor faz o mesmo cadastro do Pasto Grande (600) e do Pasto Limite (500)
    Então os dois pastos são aceitos e aparecem na consulta

  # teste_fazendax_composto_recusa_nome_com_menos_de_3_letras
  Cenário: O composto de regras da Fazenda X recusa nome com menos de 3 letras
    Dado a Fazenda X, com as regras de pasto agrupadas num composto (capacidade e nome de ao menos 3 letras)
    Quando o Gestor tenta cadastrar o pasto P1 e o pasto Ipe, ambos com 100, e consulta os pastos
    Então o P1 é recusado e só o Ipe é cadastrado

  # teste_fazendax_app_aceita_nome_curto
  Cenário: O app, sem as regras da Fazenda X, aceita nome curto
    Dado o app, sem as regras de pasto da Fazenda X
    Quando o Gestor faz o mesmo cadastro do P1 e do Ipe
    Então os dois pastos são aceitos e aparecem na consulta
