# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: Fluxo completo (3.3) e indicadores (1.1)

  # teste_fluxo_completo
  Cenário: Fluxo completo da seção 3.3 do projeto da API
    Dado um banco novo e o Gestor 1 da fazenda 1
    Quando o Gestor cadastra o pasto, o Funcionário conta uma foto 4K e salva, e o Gestor consulta, mede o erro e tenta remover o pasto
    Então cada passo mostra o resultado esperado, o erro é 0% e o pasto com contagem não é removido

  # teste_indicador_pastos_cadastrados_corretamente
  Cenário: Indicador 1 de 1.1: nenhum pasto repetido e todos com capacidade informada
    Dado um banco novo e o Gestor 1 da fazenda 1
    Quando ele cadastra o Pasto A e tenta um repetido, um sem capacidade e um incompleto
    Então só o Pasto A é aceito e ele é o único pasto

  # teste_indicador_contagem_registrada_por_completo
  Cenário: Indicador 3 de 1.1: toda contagem salva traz quem contou, data e hora, pasto, totais e foto
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Funcionário 5 salva uma contagem 180/200 e o Gestor consulta o histórico
    Então o registro traz id, data e hora, operador, pasto, totais e a foto marcada, que existe em disco
