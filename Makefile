# Pastas de Include
INCLUDES = -Iapp/include -Icore/include -IdataAccess/include -IlogicaNegocio/include -Igui/include

# --- core ---
CORE_SRC = core/src/Data.cpp \
           core/src/DataHora.cpp

# --- logicaNegocio ---
USUARIO_SRC = logicaNegocio/src/usuario/Usuario.cpp \
              logicaNegocio/src/usuario/Sessao.cpp

PASTO_SRC = logicaNegocio/src/pasto/DadosPasto.cpp \
            logicaNegocio/src/pasto/Pasto.cpp

SERVICO_PASTOS_SRC = logicaNegocio/src/pasto/ServicoPastos.cpp

CONTAGEM_SRC = logicaNegocio/src/contagem/Imagem.cpp \
               logicaNegocio/src/contagem/Retangulo.cpp \
               logicaNegocio/src/contagem/Contagem.cpp

SERVICO_CONTAGEM_SRC = logicaNegocio/src/contagem_gado/servico_contagem_gado.cpp

HISTORICO_SRC = logicaNegocio/src/historico/Registro.cpp \
                logicaNegocio/src/historico/FiltroHistorico.cpp \
                logicaNegocio/src/historico/DadosSalvamento.cpp \
                logicaNegocio/src/historico/RegraTotalAteCapacidade.cpp

SERVICO_HISTORICO_SRC = logicaNegocio/src/historico/ServicoHistorico.cpp

LOGICA_NEGOCIO_SRC = $(USUARIO_SRC) \
                     $(PASTO_SRC) $(SERVICO_PASTOS_SRC) \
                     $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
                     $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC)

# --- dataAccess ---
REPOSITORIO_PASTOS_SRC    = dataAccess/src/pasto/RepositorioPastos.cpp
REPOSITORIO_HISTORICO_SRC = dataAccess/src/historico/RepositorioHistorico.cpp

DATA_ACCESS_SRC = $(REPOSITORIO_PASTOS_SRC) \
                  $(REPOSITORIO_HISTORICO_SRC)

# --- gui ---
CONTROLADORES_SRC = gui/src/ControladorPastos.cpp \
                    gui/src/EstadoContagem.cpp \
                    gui/src/ControladorContagem.cpp \
                    gui/src/ControladorHistorico.cpp \
                    gui/src/ControladorPrincipal.cpp

VIEWS_SRC = gui/src/ConsoleIO.cpp \
            gui/src/ViewPastosConsole.cpp \
            gui/src/ViewContagemConsole.cpp \
            gui/src/ViewHistoricoConsole.cpp \
            gui/src/ViewMenuConsole.cpp \
            gui/src/GeradorImagemPng.cpp

GUI_SRC = $(CONTROLADORES_SRC) \
          $(VIEWS_SRC)

# --- app ---
APP_SRC = app/src/main.cpp \
          app/src/MotorSimulado.cpp


#  Ajuda
help:
	@echo "Aplicacao:"
	@echo "  make compile                          compila a aplicacao (bin/app)"
	@echo "  make run                              executa a aplicacao"
	@echo ""
	@echo "Testes:"
	@echo "  make test-all                         compila e executa todos os testes"
	@echo "  make compile-test-unitarios           compila todos os testes unitarios"
	@echo "  make run-test-unitarios               executa todos os testes unitarios"
	@echo "  make compile-test-aceitacao           compila os testes de aceitacao"
	@echo "  make run-test-aceitacao               executa os testes de aceitacao"
	@echo "  make compile-test-funcional           compila a aplicacao e os testes funcionais"
	@echo "  make run-test-funcional               executa os testes funcionais"
	@echo ""
	@echo "Testes unitarios por grupo (compile-test-<teste-unitario> / run-test-<teste-unitario>):"
	@echo "  unit-core          data, datahora, iterador, colecao, regra"
	@echo "  unit-entidades     pasto, registro, retangulo, imagem, contagem, regra-total"
	@echo "  unit-servicos      servico-pastos, servico-historico, servico-contagem"
	@echo "  unit-repositorios  repositorio-pastos, repositorio-historico"
	@echo "  unit-controladores controlador-pastos, estado-contagem, controlador-contagem,"
	@echo "                     controlador-historico, controlador-principal"
	@echo ""
	@echo "Teste individual:"
	@echo "  make compile-test-unit-<nome>         ex.: make compile-test-unit-pasto"
	@echo "  make run-test-unit-<nome>             ex.: make run-test-unit-pasto"
	@echo "  make compile-test-<servico>           aceitacao: pasto, historico, contagem"
	@echo "  make run-test-<servico>"
	@echo ""
	@echo "Outros:"
	@echo "  make docs                             gera a documentacao Doxygen em doc/"
	@echo "  make clean                            apaga os executaveis de bin/"


#  Aplicacao

compile:
	g++ -std=c++17 $(INCLUDES) $(APP_SRC) $(CORE_SRC) $(LOGICA_NEGOCIO_SRC) $(DATA_ACCESS_SRC) $(GUI_SRC) -o bin/app

run:
	./bin/app


#  Testes unitarios: core
compile-test-unit-data:
	g++ -std=c++17 $(INCLUDES) core/src/Data.cpp test/unit/core/test_unit_data.cpp -o bin/test_unit_data

run-test-unit-data:
	./bin/test_unit_data

compile-test-unit-datahora:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) test/unit/core/test_unit_datahora.cpp -o bin/test_unit_datahora

run-test-unit-datahora:
	./bin/test_unit_datahora

compile-test-unit-iterador:
	g++ -std=c++17 $(INCLUDES) test/unit/core/test_unit_iterador.cpp -o bin/test_unit_iterador

run-test-unit-iterador:
	./bin/test_unit_iterador

compile-test-unit-colecao:
	g++ -std=c++17 $(INCLUDES) test/unit/core/test_unit_colecao.cpp -o bin/test_unit_colecao

run-test-unit-colecao:
	./bin/test_unit_colecao

compile-test-unit-regra:
	g++ -std=c++17 $(INCLUDES) test/unit/core/test_unit_regra.cpp -o bin/test_unit_regra

run-test-unit-regra:
	./bin/test_unit_regra

compile-test-unit-core: compile-test-unit-data compile-test-unit-datahora compile-test-unit-iterador \
                        compile-test-unit-colecao compile-test-unit-regra

run-test-unit-core: run-test-unit-data run-test-unit-datahora run-test-unit-iterador \
                    run-test-unit-colecao run-test-unit-regra


#  Testes unitarios: logicaNegocio (entidades)
compile-test-unit-pasto:
	g++ -std=c++17 $(INCLUDES) $(PASTO_SRC) test/unit/logicaNegocio/test_unit_pasto.cpp -o bin/test_unit_pasto

run-test-unit-pasto:
	./bin/test_unit_pasto

compile-test-unit-registro:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) logicaNegocio/src/historico/Registro.cpp test/unit/logicaNegocio/test_unit_registro.cpp -o bin/test_unit_registro

run-test-unit-registro:
	./bin/test_unit_registro

compile-test-unit-retangulo:
	g++ -std=c++17 $(INCLUDES) logicaNegocio/src/contagem/Retangulo.cpp test/unit/logicaNegocio/test_unit_retangulo.cpp -o bin/test_unit_retangulo

run-test-unit-retangulo:
	./bin/test_unit_retangulo

compile-test-unit-imagem:
	g++ -std=c++17 $(INCLUDES) logicaNegocio/src/contagem/Imagem.cpp test/unit/logicaNegocio/test_unit_imagem.cpp -o bin/test_unit_imagem

run-test-unit-imagem:
	./bin/test_unit_imagem

compile-test-unit-contagem:
	g++ -std=c++17 $(INCLUDES) $(CONTAGEM_SRC) test/unit/logicaNegocio/test_unit_contagem.cpp -o bin/test_unit_contagem

run-test-unit-contagem:
	./bin/test_unit_contagem

compile-test-unit-regra-total:
	g++ -std=c++17 $(INCLUDES) logicaNegocio/src/historico/DadosSalvamento.cpp logicaNegocio/src/historico/RegraTotalAteCapacidade.cpp \
		test/unit/logicaNegocio/test_unit_regra_total.cpp -o bin/test_unit_regra_total

run-test-unit-regra-total:
	./bin/test_unit_regra_total

compile-test-unit-entidades: compile-test-unit-pasto compile-test-unit-registro compile-test-unit-retangulo \
                             compile-test-unit-imagem compile-test-unit-contagem compile-test-unit-regra-total

run-test-unit-entidades: run-test-unit-pasto run-test-unit-registro run-test-unit-retangulo \
                         run-test-unit-imagem run-test-unit-contagem run-test-unit-regra-total


#  Testes unitarios: logicaNegocio (servicos com dependencias injetadas)
compile-test-unit-servico-pastos:
	g++ -std=c++17 $(INCLUDES) $(USUARIO_SRC) $(PASTO_SRC) $(SERVICO_PASTOS_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/unit/logicaNegocio/test_unit_servico_pastos.cpp -o bin/test_unit_servico_pastos

run-test-unit-servico-pastos:
	./bin/test_unit_servico_pastos

compile-test-unit-servico-historico:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) $(USUARIO_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC) $(DATA_ACCESS_SRC) \
		test/unit/logicaNegocio/test_unit_servico_historico.cpp -o bin/test_unit_servico_historico

run-test-unit-servico-historico:
	./bin/test_unit_servico_historico

compile-test-unit-servico-contagem:
	g++ -std=c++17 $(INCLUDES) $(USUARIO_SRC) $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
		test/unit/logicaNegocio/test_unit_servico_contagem.cpp -o bin/test_unit_servico_contagem

run-test-unit-servico-contagem:
	./bin/test_unit_servico_contagem

compile-test-unit-servicos: compile-test-unit-servico-pastos compile-test-unit-servico-historico \
                            compile-test-unit-servico-contagem

run-test-unit-servicos: run-test-unit-servico-pastos run-test-unit-servico-historico \
                        run-test-unit-servico-contagem


#  Testes unitarios: dataAccess
compile-test-unit-repositorio-pastos:
	g++ -std=c++17 $(INCLUDES) $(PASTO_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/unit/dataAccess/test_unit_repositorio_pastos.cpp -o bin/test_unit_repositorio_pastos

run-test-unit-repositorio-pastos:
	./bin/test_unit_repositorio_pastos

compile-test-unit-repositorio-historico:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) logicaNegocio/src/historico/Registro.cpp $(REPOSITORIO_HISTORICO_SRC) \
		test/unit/dataAccess/test_unit_repositorio_historico.cpp -o bin/test_unit_repositorio_historico

run-test-unit-repositorio-historico:
	./bin/test_unit_repositorio_historico

compile-test-unit-repositorios: compile-test-unit-repositorio-pastos compile-test-unit-repositorio-historico

run-test-unit-repositorios: run-test-unit-repositorio-pastos run-test-unit-repositorio-historico


#  Testes unitarios: gui
compile-test-unit-controlador-pastos:
	g++ -std=c++17 $(INCLUDES) $(PASTO_SRC) gui/src/ControladorPastos.cpp \
		test/unit/gui/test_unit_controlador_pastos.cpp -o bin/test_unit_controlador_pastos

run-test-unit-controlador-pastos:
	./bin/test_unit_controlador_pastos

compile-test-unit-estado-contagem:
	g++ -std=c++17 $(INCLUDES) $(CONTAGEM_SRC) gui/src/EstadoContagem.cpp \
		test/unit/gui/test_unit_estado_contagem.cpp -o bin/test_unit_estado_contagem

run-test-unit-estado-contagem:
	./bin/test_unit_estado_contagem

compile-test-unit-controlador-contagem:
	g++ -std=c++17 $(INCLUDES) $(CONTAGEM_SRC) gui/src/EstadoContagem.cpp gui/src/ControladorContagem.cpp \
		test/unit/gui/test_unit_controlador_contagem.cpp -o bin/test_unit_controlador_contagem

run-test-unit-controlador-contagem:
	./bin/test_unit_controlador_contagem

compile-test-unit-controlador-historico:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) \
		gui/src/EstadoContagem.cpp gui/src/ControladorHistorico.cpp \
		test/unit/gui/test_unit_controlador_historico.cpp -o bin/test_unit_controlador_historico

run-test-unit-controlador-historico:
	./bin/test_unit_controlador_historico

compile-test-unit-controlador-principal:
	g++ -std=c++17 $(INCLUDES) logicaNegocio/src/usuario/Usuario.cpp gui/src/ControladorPrincipal.cpp \
		test/unit/gui/test_unit_controlador_principal.cpp -o bin/test_unit_controlador_principal

run-test-unit-controlador-principal:
	./bin/test_unit_controlador_principal

compile-test-unit-controladores: compile-test-unit-controlador-pastos compile-test-unit-estado-contagem \
                                 compile-test-unit-controlador-contagem compile-test-unit-controlador-historico \
                                 compile-test-unit-controlador-principal

run-test-unit-controladores: run-test-unit-controlador-pastos run-test-unit-estado-contagem \
                             run-test-unit-controlador-contagem run-test-unit-controlador-historico \
                             run-test-unit-controlador-principal


#  Todos os testes unitarios
compile-test-unitarios: compile-test-unit-core compile-test-unit-entidades compile-test-unit-servicos \
                        compile-test-unit-repositorios compile-test-unit-controladores

run-test-unitarios: run-test-unit-core run-test-unit-entidades run-test-unit-servicos \
                    run-test-unit-repositorios run-test-unit-controladores


#  Testes de aceitacao (um por servico)
compile-test-pasto:
	g++ -std=c++17 $(INCLUDES) $(USUARIO_SRC) $(PASTO_SRC) $(SERVICO_PASTOS_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/aceitacao/test_pasto.cpp -o bin/test_pasto

run-test-pasto:
	./bin/test_pasto

compile-test-historico:
	g++ -std=c++17 $(INCLUDES) $(CORE_SRC) $(USUARIO_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC) $(DATA_ACCESS_SRC) \
		test/aceitacao/test_historico.cpp -o bin/test_historico

run-test-historico:
	./bin/test_historico

compile-test-contagem:
	g++ -std=c++17 $(INCLUDES) $(USUARIO_SRC) $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
		test/aceitacao/test_contagem.cpp -o bin/test_contagem

run-test-contagem:
	./bin/test_contagem

compile-test-aceitacao: compile-test-pasto compile-test-historico compile-test-contagem

run-test-aceitacao: run-test-pasto run-test-historico run-test-contagem


#  Testes funcionais (caixa-preta sobre bin/app)
compile-test-funcional: compile
	g++ -std=c++17 $(INCLUDES) test/func/test_funcional.cpp -o bin/test_funcional

run-test-funcional:
	./bin/test_funcional

#  Todos os testes
test-all: compile-test-unitarios compile-test-aceitacao compile-test-funcional \
          run-test-unitarios run-test-aceitacao run-test-funcional

#  Documentacao e limpeza
docs:
	doxygen Doxyfile

clean:
	rm -f bin/app bin/test_*