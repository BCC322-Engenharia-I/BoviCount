# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-06 Salvar a contagem

  # teste_salvar_contagem_principal
  Cenário: Cenário 1 de 4.3: o Funcionário João salva 185 contados e 185 confirmados
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Funcionário 5 conta 185 animais, salva com 185 confirmados e o Gestor consulta o histórico
    Então o registro 1 é salvo, a foto marcada existe e o histórico mostra operador, pasto, totais e foto

  # teste_salvar_contagem_com_correcao
  Cenário: Cenário 2 de 4.3: o usuário corrige o total
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Gestor conta 180 animais e salva corrigindo para 200
    Então o registro guarda os dois valores: 180 calculados e 200 confirmados

  # teste_salvar_contagem_recusas
  Cenário: Cenário 3 de 4.3 e demais recusas: nada é salvo
    Dado o Pasto Fundo na fazenda 1, o Pasto Alheio na fazenda 2 e uma contagem de 185 do Funcionário 5
    Quando ele tenta salvar num pasto inexistente, num pasto de outra fazenda e com total negativo
    Então os três salvamentos são recusados, o histórico fica vazio e o pasto ainda pode ser removido

  # teste_salvar_contagem_acima_da_capacidade
  Cenário: Total confirmado acima da capacidade do pasto é recusado
    Dado o Pasto Fundo (capacidade 200) e uma contagem de 180 animais do Funcionário 5
    Quando ele confirma 201 animais (acima da capacidade)
    Então o salvamento é recusado, o histórico fica vazio e o pasto pode ser removido

  # teste_salvar_contagem_igual_a_capacidade
  Cenário: Total confirmado igual à capacidade do pasto é aceito
    Dado o Pasto Fundo (capacidade 200) e uma contagem de 180 animais do Funcionário 5
    Quando ele confirma 201 (recusado) e depois 200, e o Gestor consulta o histórico
    Então o total igual à capacidade é aceito e o histórico mostra um único registro 180/200

  # teste_salvar_contagem_cancelada
  Cenário: Salvamento cancelado pelo usuário na confirmação: nada é salvo e o histórico fica vazio
    Dado o Pasto Fundo cadastrado e uma contagem de 185 animais
    Quando o Gestor responde não na confirmação do salvamento e consulta o histórico
    Então o sistema avisa que nada foi salvo e o histórico fica vazio

  # teste_salvar_sem_ter_contado
  Cenário: Salvar sem ter contado antes: o sistema avisa que não há contagem para salvar e não pergunta mais nada
    Dado o Pasto Fundo cadastrado e nenhuma contagem feita
    Quando o Gestor escolhe salvar a contagem
    Então o sistema avisa que não há contagem para salvar e não pergunta mais nada

  # teste_salvar_contagem_zero
  Cenário: Foto sem animais: o total 0 é válido e pode ser salvo (calculado 0 e confirmado 0)
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Gestor conta uma foto sem animais e salva com 0 confirmados
    Então o registro é salvo com calculado 0 e confirmado 0

  # teste_salvar_gestor_e_administrador
  Cenário: Gestor e Administrador também salvam contagens
    Dado o Pasto Fundo cadastrado na fazenda 1
    Quando o Gestor 1 salva 10/10, o Administrador 2 salva 20/20 e consulta o histórico
    Então os dois registros aparecem, cada um com o operador que estava logado
