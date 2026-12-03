# compartilhado por todas as funcionalidades
SRC_BASE = src/usuario/Usuario.cpp src/usuario/Sessao.cpp

# modelo da contagem (Imagem, Retangulo, Contagem): usado por historico e contagem_gado
SRC_MODELO_CONTAGEM = src/contagem/Imagem.cpp src/contagem/Retangulo.cpp src/contagem/Contagem.cpp

# modelo dos pastos (sem o servico): usado por historico, que so precisa do repositorio
SRC_MODELO_PASTO = src/pasto/DadosPasto.cpp src/pasto/Pasto.cpp src/pasto/RepositorioPastos.cpp

# gestao de pastos
SRC_PASTO = $(SRC_MODELO_PASTO) src/pasto/ServicoPastos.cpp

# historico de contagens
SRC_HISTORICO = src/core/Data.cpp src/core/DataHora.cpp \
                $(SRC_MODELO_CONTAGEM) \
                src/historico/Registro.cpp src/historico/FiltroHistorico.cpp \
                src/historico/RepositorioHistorico.cpp src/historico/ServicoHistorico.cpp

# contagem de gado (servico + motor)
SRC_CONTAGEM = src/contagem_gado/servico_contagem_gado.cpp

# camada de GUI (controladores e views de console)
SRC_GUI = src/gui/ControladorPastos.cpp src/gui/EstadoContagem.cpp \
          src/gui/ControladorContagem.cpp src/gui/ControladorHistorico.cpp \
          src/gui/ControladorPrincipal.cpp src/gui/ConsoleIO.cpp \
          src/gui/ViewPastosConsole.cpp src/gui/ViewContagemConsole.cpp \
          src/gui/GeradorImagemPng.cpp src/gui/ViewHistoricoConsole.cpp \
          src/gui/ViewMenuConsole.cpp

# fontes minimas de cada teste unitario (cada um so linka a propria classe e o que ela contem)
SRC_UNIT_PASTO = src/pasto/DadosPasto.cpp src/pasto/Pasto.cpp
SRC_UNIT_REPOSITORIO_PASTOS = src/pasto/DadosPasto.cpp src/pasto/Pasto.cpp src/pasto/RepositorioPastos.cpp
SRC_UNIT_REPOSITORIO_HISTORICO = src/core/Data.cpp src/core/DataHora.cpp src/historico/Registro.cpp src/historico/RepositorioHistorico.cpp
SRC_UNIT_REGISTRO = src/core/Data.cpp src/core/DataHora.cpp src/historico/Registro.cpp
SRC_UNIT_RETANGULO = src/contagem/Retangulo.cpp
SRC_UNIT_IMAGEM = src/contagem/Imagem.cpp
SRC_UNIT_CONTAGEM = $(SRC_MODELO_CONTAGEM)
SRC_UNIT_DATA = src/core/Data.cpp
SRC_UNIT_DATAHORA = src/core/Data.cpp src/core/DataHora.cpp

# flags de compilacao
FLAGS = -Iinclude -std=c++17

# mostra os comandos disponiveis
help:
	@echo "Comandos disponiveis:"
	@echo "  make compile                      - compila a aplicacao"
	@echo "  make run                          - executa a aplicacao"
	@echo "  make compile-test-pasto           - compila os testes do servico de pastos"
	@echo "  make run-test-pasto               - executa os testes do servico de pastos"
	@echo "  make compile-test-historico       - compila os testes do servico de historico"
	@echo "  make run-test-historico           - executa os testes do servico de historico"
	@echo "  make compile-test-contagem        - compila os testes do servico de contagem"
	@echo "  make run-test-contagem            - executa os testes do servico de contagem"
	@echo "  make compile-test-unitarios       - compila todos os testes unitarios"
	@echo "  make run-test-unitarios           - executa todos os testes unitarios"
	@echo "  make compile-test-unit-<classe>   - compila o teste unitario de uma classe"
	@echo "  make run-test-unit-<classe>       - executa o teste unitario de uma classe"
	@echo "    <classe>: pasto, registro, retangulo, imagem, contagem,"
	@echo "              data, datahora, iterador, colecao, regra"
	@echo "  make compile-test-funcional       - compila a aplicacao e os testes funcionais"
	@echo "  make run-test-funcional           - executa os testes funcionais"
	@echo "  make compile-test-unit-controladores - compila os testes dos controladores"
	@echo "  make run-test-unit-controladores     - executa os testes dos controladores"
	@echo "  make test-all                     - compila e executa todos os testes"
	@echo "  make docs                         - gera a documentacao doxygen"

# compila a aplicacao
compile:
	g++ $(FLAGS) src/main.cpp $(SRC_BASE) $(SRC_PASTO) $(SRC_HISTORICO) $(SRC_CONTAGEM) $(SRC_GUI) -o bin/app

# roda a aplicacao
run:
	./bin/app

# compila os testes do pasto
compile-test-pasto:
	g++ $(FLAGS) $(SRC_BASE) $(SRC_PASTO) test/test_pasto.cpp -o bin/test_pasto

# roda os testes do pasto
run-test-pasto:
	./bin/test_pasto

# compila os testes do historico
compile-test-historico:
	g++ $(FLAGS) $(SRC_BASE) $(SRC_MODELO_PASTO) $(SRC_HISTORICO) test/test_historico.cpp -o bin/test_historico

# roda os testes do historico
run-test-historico:
	./bin/test_historico

# compila os testes da contagem de gado
compile-test-contagem:
	g++ $(FLAGS) $(SRC_BASE) $(SRC_MODELO_CONTAGEM) $(SRC_CONTAGEM) test/test_contagem.cpp -o bin/test_contagem

# roda os testes da contagem de gado
run-test-contagem:
	./bin/test_contagem

# compila o teste unitario de Pasto
compile-test-unit-pasto:
	g++ $(FLAGS) $(SRC_UNIT_PASTO) test/test_unit_pasto.cpp -o bin/test_unit_pasto

# roda o teste unitario de Pasto
run-test-unit-pasto:
	./bin/test_unit_pasto

# compila o teste unitario de Registro
compile-test-unit-registro:
	g++ $(FLAGS) $(SRC_UNIT_REGISTRO) test/test_unit_registro.cpp -o bin/test_unit_registro

# roda o teste unitario de Registro
run-test-unit-registro:
	./bin/test_unit_registro

# compila o teste unitario de Retangulo
compile-test-unit-retangulo:
	g++ $(FLAGS) $(SRC_UNIT_RETANGULO) test/test_unit_retangulo.cpp -o bin/test_unit_retangulo

# roda o teste unitario de Retangulo
run-test-unit-retangulo:
	./bin/test_unit_retangulo

# compila o teste unitario de Imagem
compile-test-unit-imagem:
	g++ $(FLAGS) $(SRC_UNIT_IMAGEM) test/test_unit_imagem.cpp -o bin/test_unit_imagem

# roda o teste unitario de Imagem
run-test-unit-imagem:
	./bin/test_unit_imagem

# compila o teste unitario de Contagem
compile-test-unit-contagem:
	g++ $(FLAGS) $(SRC_UNIT_CONTAGEM) test/test_unit_contagem.cpp -o bin/test_unit_contagem

# roda o teste unitario de Contagem
run-test-unit-contagem:
	./bin/test_unit_contagem

# compila o teste unitario de Data
compile-test-unit-data:
	g++ $(FLAGS) $(SRC_UNIT_DATA) test/test_unit_data.cpp -o bin/test_unit_data

# roda o teste unitario de Data
run-test-unit-data:
	./bin/test_unit_data

# compila o teste unitario de DataHora
compile-test-unit-datahora:
	g++ $(FLAGS) $(SRC_UNIT_DATAHORA) test/test_unit_datahora.cpp -o bin/test_unit_datahora

# roda o teste unitario de DataHora
run-test-unit-datahora:
	./bin/test_unit_datahora

# compila o teste unitario de Iterador
compile-test-unit-iterador:
	g++ $(FLAGS) test/test_unit_iterador.cpp -o bin/test_unit_iterador

# roda o teste unitario de Iterador
run-test-unit-iterador:
	./bin/test_unit_iterador

# compila o teste unitario de Colecao
compile-test-unit-colecao:
	g++ $(FLAGS) test/test_unit_colecao.cpp -o bin/test_unit_colecao

# roda o teste unitario de Colecao
run-test-unit-colecao:
	./bin/test_unit_colecao

# compila o teste unitario de Regra
compile-test-unit-regra:
	g++ $(FLAGS) test/test_unit_regra.cpp -o bin/test_unit_regra

# roda o teste unitario de Regra
run-test-unit-regra:
	./bin/test_unit_regra

# compila o teste unitario de RepositorioPastos
compile-test-unit-repositorio-pastos:
	g++ $(FLAGS) $(SRC_UNIT_REPOSITORIO_PASTOS) test/test_unit_repositorio_pastos.cpp -o bin/test_unit_repositorio_pastos

# roda o teste unitario de RepositorioPastos
run-test-unit-repositorio-pastos:
	./bin/test_unit_repositorio_pastos

# compila o teste unitario de RepositorioHistorico
compile-test-unit-repositorio-historico:
	g++ $(FLAGS) $(SRC_UNIT_REPOSITORIO_HISTORICO) test/test_unit_repositorio_historico.cpp -o bin/test_unit_repositorio_historico

# roda o teste unitario de RepositorioHistorico
run-test-unit-repositorio-historico:
	./bin/test_unit_repositorio_historico

# compila todos os testes unitarios
compile-test-unitarios: compile-test-unit-pasto compile-test-unit-registro compile-test-unit-retangulo \
						compile-test-unit-imagem compile-test-unit-contagem \
						compile-test-unit-data compile-test-unit-datahora compile-test-unit-iterador \
						compile-test-unit-colecao compile-test-unit-regra

# roda todos os testes unitarios
run-test-unitarios: run-test-unit-pasto run-test-unit-registro run-test-unit-retangulo \
					run-test-unit-imagem run-test-unit-contagem \
					run-test-unit-data run-test-unit-datahora run-test-unit-iterador \
					run-test-unit-colecao run-test-unit-regra

# compila os testes funcionais (precisam do bin/app)
compile-test-funcional: compile
	g++ $(FLAGS) test/test_funcional.cpp -o bin/test_funcional

# roda os testes funcionais
run-test-funcional:
	./bin/test_funcional

# compila e roda todos os testes
test-all: compile-test-unitarios compile-test-pasto compile-test-historico compile-test-contagem compile-test-funcional \
		  run-test-unitarios run-test-pasto run-test-historico run-test-contagem run-test-funcional

# inclui os testes unitarios dos repositorios no test-all
test-all: compile-test-unit-repositorio-pastos compile-test-unit-repositorio-historico \
		  run-test-unit-repositorio-pastos run-test-unit-repositorio-historico

# gera a documentacao Doxygen (precisa do doxygen instalado)
docs:
	doxygen Doxyfile
# --- Sprint 6: testes unitarios dos servicos (dependencias injetadas) ---
SRC_UNIT_SERVICO_PASTOS = $(SRC_BASE) $(SRC_PASTO)
SRC_UNIT_SERVICO_HISTORICO = $(SRC_BASE) $(SRC_MODELO_PASTO) $(SRC_HISTORICO)
SRC_UNIT_SERVICO_CONTAGEM = $(SRC_BASE) $(SRC_MODELO_CONTAGEM) $(SRC_CONTAGEM)

# compila o teste unitario de ServicoPastos
compile-test-unit-servico-pastos:
	g++ $(FLAGS) $(SRC_UNIT_SERVICO_PASTOS) test/test_unit_servico_pastos.cpp -o bin/test_unit_servico_pastos

# roda o teste unitario de ServicoPastos
run-test-unit-servico-pastos:
	./bin/test_unit_servico_pastos

# compila o teste unitario de ServicoHistorico
compile-test-unit-servico-historico:
	g++ $(FLAGS) $(SRC_UNIT_SERVICO_HISTORICO) test/test_unit_servico_historico.cpp -o bin/test_unit_servico_historico

# roda o teste unitario de ServicoHistorico
run-test-unit-servico-historico:
	./bin/test_unit_servico_historico

# compila o teste unitario de ServicoContagem
compile-test-unit-servico-contagem:
	g++ $(FLAGS) $(SRC_UNIT_SERVICO_CONTAGEM) test/test_unit_servico_contagem.cpp -o bin/test_unit_servico_contagem

# roda o teste unitario de ServicoContagem
run-test-unit-servico-contagem:
	./bin/test_unit_servico_contagem

# compila e roda todos os testes unitarios dos servicos
compile-test-unit-servicos: compile-test-unit-servico-pastos compile-test-unit-servico-historico compile-test-unit-servico-contagem

run-test-unit-servicos: run-test-unit-servico-pastos run-test-unit-servico-historico run-test-unit-servico-contagem

# inclui os testes unitarios dos servicos no test-all
test-all: compile-test-unit-servicos run-test-unit-servicos


# --- Sprint 6: testes unitarios dos controladores ---
SRC_UNIT_CONTROLADOR_PASTOS = src/pasto/DadosPasto.cpp src/pasto/Pasto.cpp src/gui/ControladorPastos.cpp

# compila o teste unitario de ControladorPastos
compile-test-unit-controlador-pastos:
	g++ $(FLAGS) $(SRC_UNIT_CONTROLADOR_PASTOS) test/test_unit_controlador_pastos.cpp -o bin/test_unit_controlador_pastos

# roda o teste unitario de ControladorPastos
run-test-unit-controlador-pastos:
	./bin/test_unit_controlador_pastos

SRC_UNIT_ESTADO_CONTAGEM = $(SRC_MODELO_CONTAGEM) src/gui/EstadoContagem.cpp

# compila o teste unitario de EstadoContagem
compile-test-unit-estado-contagem:
	g++ $(FLAGS) $(SRC_UNIT_ESTADO_CONTAGEM) test/test_unit_estado_contagem.cpp -o bin/test_unit_estado_contagem

# roda o teste unitario de EstadoContagem
run-test-unit-estado-contagem:
	./bin/test_unit_estado_contagem

SRC_UNIT_CONTROLADOR_CONTAGEM = $(SRC_MODELO_CONTAGEM) src/gui/EstadoContagem.cpp src/gui/ControladorContagem.cpp

# compila o teste unitario de ControladorContagem
compile-test-unit-controlador-contagem:
	g++ $(FLAGS) $(SRC_UNIT_CONTROLADOR_CONTAGEM) test/test_unit_controlador_contagem.cpp -o bin/test_unit_controlador_contagem

# roda o teste unitario de ControladorContagem
run-test-unit-controlador-contagem:
	./bin/test_unit_controlador_contagem

SRC_UNIT_CONTROLADOR_HISTORICO = $(SRC_MODELO_CONTAGEM) src/core/Data.cpp src/core/DataHora.cpp \
                                 src/historico/Registro.cpp src/historico/FiltroHistorico.cpp \
                                 src/pasto/DadosPasto.cpp src/pasto/Pasto.cpp \
                                 src/gui/EstadoContagem.cpp src/gui/ControladorHistorico.cpp

# compila o teste unitario de ControladorHistorico
compile-test-unit-controlador-historico:
	g++ $(FLAGS) $(SRC_UNIT_CONTROLADOR_HISTORICO) test/test_unit_controlador_historico.cpp -o bin/test_unit_controlador_historico

# roda o teste unitario de ControladorHistorico
run-test-unit-controlador-historico:
	./bin/test_unit_controlador_historico

SRC_UNIT_CONTROLADOR_PRINCIPAL = src/usuario/Usuario.cpp src/gui/ControladorPrincipal.cpp

# compila o teste unitario de ControladorPrincipal
compile-test-unit-controlador-principal:
	g++ $(FLAGS) $(SRC_UNIT_CONTROLADOR_PRINCIPAL) test/test_unit_controlador_principal.cpp -o bin/test_unit_controlador_principal

# roda o teste unitario de ControladorPrincipal
run-test-unit-controlador-principal:
	./bin/test_unit_controlador_principal

# compila e roda todos os testes unitarios dos controladores
compile-test-unit-controladores: compile-test-unit-controlador-pastos compile-test-unit-estado-contagem \
								 compile-test-unit-controlador-contagem compile-test-unit-controlador-historico \
								 compile-test-unit-controlador-principal

run-test-unit-controladores: run-test-unit-controlador-pastos run-test-unit-estado-contagem \
							 run-test-unit-controlador-contagem run-test-unit-controlador-historico \
							 run-test-unit-controlador-principal

# inclui os testes unitarios dos controladores no test-all
test-all: compile-test-unit-controladores run-test-unit-controladores
