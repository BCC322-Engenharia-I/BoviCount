# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-00 Acesso ao sistema e navegação

  # teste_acesso_login_e_troca_de_usuario
  Cenário: Login e troca de usuário pelo menu
    Dado o sistema aberto na tela de login
    Quando o usuário digita dois papéis inválidos, entra como Funcionário 5 e troca para Gestor 1
    Então o papel é perguntado de novo e o usuário logado aparece nos dois logins

  # teste_acesso_opcao_invalida_do_menu
  Cenário: Opção inexistente no menu (99): o sistema avisa que a opção é inválida e continua funcionando
    Dado o Gestor da fazenda 1 logado
    Quando ele escolhe a opção 99 no menu
    Então o sistema avisa que a opção é inválida e continua funcionando
