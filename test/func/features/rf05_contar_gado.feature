# language: pt
# Especificação legível dos testes funcionais (caixa-preta sobre o bin/app e o bin/fazendaX).
# O executor é test/func/test_funcional.cpp; o comentário de cada Cenário é o nome da função C++.

Funcionalidade: RF-05 Contar o gado por foto

  # teste_contar_foto_principal
  Cenário: Cenário 1 de 4.2 e indicador 2 de 1.1: o Funcionário envia a foto e o sistema marca 185 animais
    Dado o Funcionário 5 logado e uma foto PNG 1920x1080
    Quando ele envia a foto e o motor detecta 185 animais
    Então o sistema marca 185 animais, avisa que nada foi salvo e analisa em até 30 segundos

  # teste_contar_formatos_aceitos
  Cenário: Formatos aceitos: jpg, jpeg e png, sem diferenciar maiúsculas
    Dado fotos a.jpg, b.jpeg, c.JPG, d.png e e.PNG e o Funcionário 5 logado
    Quando ele conta cada uma das cinco fotos
    Então as cinco contagens são aceitas

  # teste_contar_formato_recusado
  Cenário: Cenário 2 de 4.2: formato não aceito
    Dado arquivos pdf, bmp, gif e sem extensão e o Funcionário 5 logado
    Quando ele tenta contar cada um deles
    Então os quatro são recusados e nenhuma contagem é mostrada

  # teste_contar_arquivo_inexistente_ou_invalido
  Cenário: Arquivos que não são uma imagem válida são recusados
    Dado um .png que não é imagem, um .png vazio, uma pasta pasta.png e o Funcionário 5 logado
    Quando ele tenta contar um arquivo inexistente, um caminho vazio e esses três arquivos
    Então as cinco tentativas são recusadas e nenhuma contagem é mostrada

  # teste_contar_limite_4k
  Cenário: Limite de 4K: aceita até 3840x2160 (inclusive 2160x3840, em retrato)
    Dado fotos 3840x2160, 2160x3840, 3841x2160, 3840x2161 e 7680x4320 e o Funcionário 5 logado
    Quando ele conta cada uma das cinco fotos
    Então só as duas fotos dentro do limite de 4K são contadas

  # teste_contar_foto_sem_animais
  Cenário: Cenário 3 de 4.2: pasto sem animais mostra total 0, um resultado válido
    Dado o Funcionário 5 logado e uma foto de um pasto vazio
    Quando ele conta a foto e o motor não detecta nenhum animal
    Então a contagem é aceita com total 0

  # teste_contar_todos_os_perfis
  Cenário: Funcionário, Gestor e Administrador podem contar o gado (40, 41 e 42 animais)
    Dado o Funcionário 5 logado e uma foto 800x600
    Quando o Funcionário, o Gestor e o Administrador contam a foto (40, 41 e 42 animais)
    Então as três contagens são aceitas com os totais de cada um

  # teste_contar_recusa_preserva_contagem_anterior
  Cenário: Uma contagem recusada não altera a última contagem válida
    Dado o Pasto Fundo cadastrado, uma foto válida e um pdf
    Quando o Gestor conta a foto (185), tenta contar o pdf e salva a contagem
    Então o pdf é recusado e o registro salvo continua com 185 calculados
