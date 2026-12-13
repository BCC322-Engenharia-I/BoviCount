# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-07 Consultar o histórico e o erro da contagem

  # teste_historico_e_erro_principal
  Cenário: Cenário 1 de 4.4: as contagens 185/185 e 180/200 resultam em erro médio de 5%
    Dado o Pasto Fundo com as contagens 185/185 e 180/200 salvas pelo Funcionário 5
    Quando o Gestor consulta o histórico e o erro da contagem
    Então o histórico mostra os dois registros e o erro médio é 5%

  # teste_historico_funcionario_nao_consulta
  Cenário: Cenário 2 de 4.4: o Funcionário não vê nenhuma informação
    Dado o Pasto Fundo com uma contagem salva pelo Funcionário 5
    Quando o próprio Funcionário consulta o histórico e o erro
    Então o histórico vem vazio e o erro não é calculado

  # teste_historico_periodo_sem_contagens
  Cenário: Cenário 3 de 4.4: sem contagens no período (ano de 2020), a lista vem vazia e o erro não é calculado
    Dado o Pasto Fundo com uma contagem salva hoje
    Quando o Gestor consulta o histórico e o erro do ano de 2020
    Então a lista vem vazia e o erro não é calculado

  # teste_historico_sem_nenhuma_contagem
  Cenário: Fazenda sem nenhuma contagem salva: histórico vazio e erro não calculado
    Dado a fazenda 1 sem nenhuma contagem salva e o Gestor 1 logado
    Quando ele consulta o histórico e o erro
    Então o histórico vem vazio e o erro não é calculado

  # teste_historico_administrador
  Cenário: O Administrador consulta o histórico e o erro como o Gestor (dois registros e erro de 5%)
    Dado o Pasto Fundo com as contagens 185/185 e 180/200 salvas pelo Gestor 1
    Quando o Administrador 2 consulta o histórico e o erro
    Então ele vê os dois registros e o erro médio de 5%

  # teste_historico_isolado_por_fazenda
  Cenário: Cada fazenda vê só o que é seu
    Dado uma contagem salva na fazenda 1 pelo Funcionário 5
    Quando o Gestor da fazenda 2 consulta o histórico e o erro
    Então ele não enxerga a contagem da fazenda 1 e o erro não é calculado

  # teste_historico_filtros_por_pasto_e_funcionario
  Cenário: Filtros do histórico por pasto e por funcionário
    Dado uma contagem do operador 5 no pasto 1 e uma do operador 1 no pasto 2
    Quando o Gestor consulta sem filtro, só o pasto 2, só o funcionário 5, os dois juntos e pasto 2 com funcionário 5
    Então cada filtro mostra só os registros que combinam, e a última consulta vem vazia

  # teste_erro_diferenca_absoluta
  Cenário: O erro conta a diferença nos dois sentidos: 220/200 e 180/200 dão 10% cada, então a média é 10%
    Dado as contagens 220/200 e 180/200 salvas no Pasto Fundo
    Quando o Gestor consulta o erro da contagem
    Então o erro médio é 10%, contando a diferença nos dois sentidos

  # teste_erro_ignora_confirmado_zero
  Cenário: Contagens com total confirmado 0 ficam fora do cálculo do erro, mas continuam aparecendo no histórico
    Dado as contagens 3/0 e 180/200 salvas no Pasto Fundo
    Quando o Gestor consulta o histórico e o erro
    Então as duas aparecem no histórico e o erro considera só a 180/200 (10%)

  # teste_erro_so_com_confirmado_zero
  Cenário: Se todas as contagens têm total confirmado 0, o erro não pode ser calculado
    Dado só a contagem 0/0 salva no Pasto Fundo
    Quando o Gestor consulta o erro
    Então o erro não pode ser calculado
