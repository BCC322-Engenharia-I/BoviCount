# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-02 Consultar pastos/lotes

  # teste_consultar_pastos_busca_por_nome
  Cenário: Busca de pastos pelo nome
    Dado o Pasto Fundo e o Pasto Brejo cadastrados na fazenda 1
    Quando o Gestor busca por vazio, pelo nome exato, por 'brejo' e por um nome inexistente
    Então vem a lista completa, o pasto exato, o parcial sem diferenciar maiúsculas e o aviso de nenhum pasto

  # teste_consultar_pastos_so_da_propria_fazenda
  Cenário: Cada usuário vê apenas os pastos da própria fazenda
    Dado o Pasto Fundo na fazenda 1 e o Pasto Alheio cadastrado pelo Gestor da fazenda 2
    Quando o Gestor da fazenda 2 e depois o Funcionário da fazenda 1 consultam os pastos
    Então cada um vê só o pasto da própria fazenda

  # teste_consultar_pastos_fazenda_sem_pastos
  Cenário: Fazenda sem pastos: a consulta mostra a mensagem de nenhum pasto encontrado
    Dado a fazenda 1 sem pastos e o Funcionário 5 logado
    Quando ele consulta os pastos
    Então aparece a mensagem de nenhum pasto encontrado
