# Pastas de Include
INCLUDES = -Iapp/include -Icore/include -IdataAccess/include -IlogicaNegocio/include -Igui/include

# --- Plataforma ---
# O Windows (MSYS2 + MinGW-w64) e o Linux usam os mesmos comandos, porque o MinGW tambem e o g++.
# Muda so a extensao dos arquivos e o jeito de ligar as bibliotecas.
ifeq ($(OS),Windows_NT)
    EXE := .exe
    DLL := .dll
    PIC :=
    QT_TEST_PIC :=
    # lib<nome>.dll.a: biblioteca de importacao, gerada junto com a DLL. As DLLs ficam ao lado do
    # app.exe (bin/), porque o Windows nao tem rpath e procura as DLLs na pasta do executavel.
    LIBREF = bin/lib$(1).dll.a
    LINK_DLL = -shared -Wl,--out-implib,bin/lib$(1).dll.a
    LINK_RPATH :=
else
    EXE :=
    DLL := .so
    # -fvisibility=hidden: so o que leva a macro BOVICOUNT_<X>_API fica exportado, como no Windows
    PIC := -fPIC -fvisibility=hidden
    # o Qt do Linux exige codigo com -fPIC tambem nos executaveis que o incluem (testes da gui)
    QT_TEST_PIC := -fPIC
    LIBREF = bin/$(1).so
    LINK_DLL = -shared -Wl,-soname,$(1).so
    LINK_RPATH := -Wl,-rpath,'$$ORIGIN'
endif

CXX_STD = -std=c++17
# Gera os arquivos .d com as dependencias de cabecalho dos objetos
DEPFLAGS = -MMD -MP

# Os testes unitarios, de aceitacao e funcional compilam os fontes direto, sem as bibliotecas;
# BOVICOUNT_STATIC deixa vazias as macros de exportacao (core/Exportacao.hpp).
TEST_CXX = $(CXX) $(CXX_STD) $(INCLUDES) -DBOVICOUNT_STATIC

# --- SQLite (pkg-config) ---
SQLITE_CFLAGS := $(shell pkg-config --cflags sqlite3)
SQLITE_LIBS   := $(shell pkg-config --libs sqlite3)

# --- Qt 6 Widgets (pkg-config) ---
# As flags valem so para o componente gui; o app e os testes nao incluem cabecalhos do Qt.
QT_CFLAGS := $(shell pkg-config --cflags Qt6Widgets)
QT_LIBS   := $(shell pkg-config --libs Qt6Widgets)

# moc do Qt 6: fica em libexec (Linux: /usr/lib/qt6/libexec, MSYS2: share/qt6/bin).
# Se nao for encontrado, informe o caminho: make MOC=/caminho/do/moc
QT_LIBEXECDIR := $(shell pkg-config --variable=libexecdir Qt6Core)
ifeq ($(QT_LIBEXECDIR),)
    # versoes antigas do Qt6Core.pc nao definem libexecdir; este e o caminho do Debian/Ubuntu
    QT_LIBEXECDIR := /usr/lib/qt6/libexec
endif
MOC ?= $(QT_LIBEXECDIR)/moc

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

FABRICA_SERVICOS_SRC = logicaNegocio/src/fabrica/FabricaServicos.cpp \
                       logicaNegocio/src/fabrica/EntradaLogicaNegocio.cpp

LOGICA_NEGOCIO_SRC = $(FABRICA_SERVICOS_SRC) $(USUARIO_SRC) \
                     $(PASTO_SRC) $(SERVICO_PASTOS_SRC) \
                     $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
                     $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC)

# --- dataAccess ---
REPOSITORIO_PASTOS_SRC    = dataAccess/src/pasto/RepositorioPastos.cpp
REPOSITORIO_HISTORICO_SRC = dataAccess/src/historico/RepositorioHistorico.cpp

# repositorios em memoria (os testes de servico e de aceitacao usam estes fontes direto)
DATA_ACCESS_MEMORIA_SRC = $(REPOSITORIO_PASTOS_SRC) \
                          $(REPOSITORIO_HISTORICO_SRC)

CONEXAO_SQLITE_SRC = dataAccess/src/sqlite/ConexaoSQLite.cpp \
                     dataAccess/src/sqlite/ComandoSQLite.cpp

MAPEADOR_PASTO_SRC    = dataAccess/src/pasto/MapeadorPasto.cpp
MAPEADOR_REGISTRO_SRC = dataAccess/src/historico/MapeadorRegistro.cpp

FABRICA_REPOSITORIOS_SRC = dataAccess/src/fabrica/FabricaRepositoriosMemoria.cpp \
                           dataAccess/src/fabrica/FabricaRepositoriosSQLite.cpp \
                           dataAccess/src/fabrica/EntradaDataAccess.cpp

# tudo o que entra no componente dataAccess
DATA_ACCESS_SRC = $(DATA_ACCESS_MEMORIA_SRC) \
                  $(CONEXAO_SQLITE_SRC) \
                  $(MAPEADOR_PASTO_SRC) $(MAPEADOR_REGISTRO_SRC) \
                  $(FABRICA_REPOSITORIOS_SRC)

# entidades que os repositorios guardam (vem de logicaNegocio quando se compila sem a biblioteca)
DATA_ACCESS_ENTIDADES_SRC = $(CORE_SRC) $(PASTO_SRC) logicaNegocio/src/historico/Registro.cpp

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
            gui/src/GeradorImagemPng.cpp \
            gui/src/MarcadorImagemQt.cpp

# cabecalhos com Q_OBJECT: o moc gera bin/moc/moc_<nome>.cpp para cada um, compilado na gui
GUI_MOC_HDR = gui/include/gui/JanelaMenuQt.hpp

GUI_MOC_SRC = $(patsubst gui/include/gui/%.hpp,bin/moc/moc_%.cpp,$(GUI_MOC_HDR))

# fabricas de GUI: montagem dos controladores por login, comum as familias de views
FABRICA_GUI_SRC = gui/src/ControladorSessao.cpp \
                  gui/src/FabricaGuiBase.cpp \
                  gui/src/FabricaGuiConsole.cpp \
                  gui/src/EntradaGui.cpp

# familia Qt (Widgets): fabrica e telas. Os cabecalhos com Q_OBJECT entram em GUI_MOC_HDR.
QT_VIEWS_SRC = gui/src/JanelaMenuQt.cpp \
               gui/src/ViewMenuQt.cpp \
               gui/src/ViewPastosQt.cpp \
               gui/src/ViewContagemQt.cpp \
               gui/src/ViewHistoricoQt.cpp

QT_GUI_SRC = gui/src/FabricaGuiQt.cpp \
             $(QT_VIEWS_SRC)

GUI_SRC = $(CONTROLADORES_SRC) \
          $(VIEWS_SRC) \
          $(FABRICA_GUI_SRC) \
          $(QT_GUI_SRC)

# --- app ---
APP_SRC = app/src/main.cpp \
          app/src/Configuracao.cpp \
          app/src/MotorSimulado.cpp

# --- aplicacao exemplo "Fazenda X" (exemplos/fazendaX) ---
# Liga nas mesmas bibliotecas do app, sem recompila-las: so os fontes abaixo sao compilados.
FAZENDAX_INCLUDES = -Iexemplos/fazendaX/include

FAZENDAX_SRC = exemplos/fazendaX/src/main_fazendaX.cpp \
               exemplos/fazendaX/src/RegraCapacidadeMaximaPasto.cpp \
               exemplos/fazendaX/src/RegraNomeMinimoPasto.cpp \
               exemplos/fazendaX/src/RegraContagemComAnimais.cpp \
               exemplos/fazendaX/src/RegraPeriodoMaximoConsulta.cpp \
               app/src/Configuracao.cpp \
               app/src/MotorSimulado.cpp


#  Ajuda
help:
	@echo "Aplicacao:"
	@echo "  make compile                          compila as bibliotecas (bin/*.dll ou bin/*.so), a aplicacao (bin/app)"
	@echo "                                        e a aplicacao exemplo Fazenda X (bin/fazendaX)"
	@echo "  make componentes                      compila so as bibliotecas logicaNegocio, dataAccess e gui"
	@echo "  make run                              executa a aplicacao com as janelas Qt"
	@echo "  make run-console                      executa a aplicacao com o menu no terminal (--console)"
	@echo "  make compile-fazendax                 compila so a Fazenda X, ligada as bibliotecas ja geradas"
	@echo "  make run-fazendax                     executa a Fazenda X com as janelas Qt"
	@echo "  make run-fazendax-console             executa a Fazenda X com o menu no terminal (--console)"
	@echo "  make compile-gui-qt-demo              compila o teste manual das telas Qt (bin/gui_qt_demo)"
	@echo "  make run-gui-qt-demo                  abre as telas Qt (entre na fazenda 1 para ver os pastos de exemplo)"
	@echo "  make run-gui-qt-demo-fumaca           percorre as telas Qt sozinho, sem tela (QT_QPA_PLATFORM=offscreen)"
	@echo ""
	@echo "Testes:"
	@echo "  make test-all                         compila e executa todos os testes"
	@echo "  make compile-test-unitarios           compila todos os testes unitarios"
	@echo "  make run-test-unitarios               executa todos os testes unitarios"
	@echo "  make compile-test-aceitacao           compila os testes de aceitacao"
	@echo "  make run-test-aceitacao               executa os testes de aceitacao"
	@echo "  make compile-test-aceitacao-gui       compila a aceitacao sobre a GUI Qt com o Qt Test (fecha, reabre e"
	@echo "                                        confere o SQLite)"
	@echo "  make run-test-aceitacao-gui           executa a aceitacao sobre a GUI Qt, sem tela"
	@echo "  make compile-test-funcional           compila a aplicacao e os testes funcionais"
	@echo "  make run-test-funcional               executa os testes funcionais"
	@echo ""
	@echo "Testes unitarios por grupo (compile-test-<teste-unitario> / run-test-<teste-unitario>):"
	@echo "  unit-core          data, datahora, iterador, colecao, regra, objeto-contado, handle, regra-composta"
	@echo "  unit-entidades     pasto, registro, retangulo, imagem, contagem, regra-total"
	@echo "  unit-servicos      servico-pastos, servico-historico, servico-contagem, fabrica-servicos"
	@echo "  unit-repositorios  repositorio-pastos, repositorio-historico, mapeador-pasto, mapeador-registro,"
	@echo "                     fabrica-repositorios"
	@echo "  unit-controladores controlador-pastos, estado-contagem, controlador-contagem,"
	@echo "                     controlador-historico, controlador-principal, fabrica-gui, views-qt, marcador-imagem"
	@echo "  unit-app           configuracao"
	@echo ""
	@echo "Teste individual:"
	@echo "  make compile-test-unit-<nome>         ex.: make compile-test-unit-pasto"
	@echo "  make run-test-unit-<nome>             ex.: make run-test-unit-pasto"
	@echo "  make compile-test-<servico>           aceitacao: pasto, historico, contagem"
	@echo "  make run-test-<servico>"
	@echo ""
	@echo "Outros:"
	@echo "  make print-moc                        mostra o caminho do moc do Qt (sobrescreva com MOC=...)"
	@echo "  make docs                             gera a documentacao Doxygen em doc/"
	@echo "  make clean                            apaga os executaveis, as bibliotecas e os objetos de bin/"


#  Aplicacao

compile: componentes bin/app$(EXE) bin/fazendaX$(EXE)

# bin/logicaNegocio, bin/dataAccess e bin/gui (.dll no Windows, .so no Linux)
componentes: bin/logicaNegocio$(DLL) bin/dataAccess$(DLL) bin/gui$(DLL)

run:
	./bin/app

run-console:
	./bin/app --console

compile-fazendax: bin/fazendaX$(EXE)

run-fazendax:
	./bin/fazendaX

run-fazendax-console:
	./bin/fazendaX --console

# Objetos por componente. Cada componente e compilado com o seu proprio -DBOVICOUNT_<X>_EXPORTS,
# entao o mesmo fonte nunca e compartilhado entre dois componentes. O core faz parte da logicaNegocio.
OBJ = bin/obj

LOGICA_OBJ = $(patsubst %.cpp,$(OBJ)/logicaNegocio/%.o,$(CORE_SRC) $(LOGICA_NEGOCIO_SRC))
DATA_OBJ   = $(patsubst %.cpp,$(OBJ)/dataAccess/%.o,$(DATA_ACCESS_SRC))
GUI_OBJ    = $(patsubst %.cpp,$(OBJ)/gui/%.o,$(GUI_SRC) $(GUI_MOC_SRC))
APP_OBJ    = $(patsubst %.cpp,$(OBJ)/app/%.o,$(APP_SRC))
FAZENDAX_OBJ = $(patsubst %.cpp,$(OBJ)/fazendaX/%.o,$(FAZENDAX_SRC))

$(OBJ)/logicaNegocio/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_STD) $(INCLUDES) $(PIC) $(DEPFLAGS) -DBOVICOUNT_LOGICA_EXPORTS -c $< -o $@

$(OBJ)/dataAccess/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_STD) $(INCLUDES) $(SQLITE_CFLAGS) $(PIC) $(DEPFLAGS) -DBOVICOUNT_DATAACCESS_EXPORTS -c $< -o $@

$(OBJ)/gui/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_STD) $(INCLUDES) $(QT_CFLAGS) $(PIC) $(DEPFLAGS) -DBOVICOUNT_GUI_EXPORTS -c $< -o $@

# Fontes gerados pelo moc a partir dos cabecalhos de GUI_MOC_HDR. PRECIOUS: o make nao os apaga
# depois de compilar, entao o moc so roda de novo quando o cabecalho muda.
.PRECIOUS: bin/moc/moc_%.cpp
bin/moc/moc_%.cpp: gui/include/gui/%.hpp
	@mkdir -p $(dir $@)
	$(MOC) $(INCLUDES) $< -o $@

$(OBJ)/app/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_STD) $(INCLUDES) $(DEPFLAGS) -c $< -o $@

$(OBJ)/fazendaX/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_STD) $(INCLUDES) $(FAZENDAX_INCLUDES) $(DEPFLAGS) -c $< -o $@

# Bibliotecas. dataAccess e gui dependem so da logicaNegocio; o app depende das tres.
bin/logicaNegocio$(DLL): $(LOGICA_OBJ)
	$(CXX) $(call LINK_DLL,logicaNegocio) $(LINK_RPATH) $^ -o $@

bin/dataAccess$(DLL): $(DATA_OBJ) bin/logicaNegocio$(DLL)
	$(CXX) $(call LINK_DLL,dataAccess) $(LINK_RPATH) $(DATA_OBJ) $(call LIBREF,logicaNegocio) $(SQLITE_LIBS) -o $@

bin/gui$(DLL): $(GUI_OBJ) bin/logicaNegocio$(DLL)
	$(CXX) $(call LINK_DLL,gui) $(LINK_RPATH) $(GUI_OBJ) $(call LIBREF,logicaNegocio) $(QT_LIBS) -o $@

bin/app$(EXE): $(APP_OBJ) bin/logicaNegocio$(DLL) bin/dataAccess$(DLL) bin/gui$(DLL)
	$(CXX) $(APP_OBJ) $(call LIBREF,gui) $(call LIBREF,dataAccess) $(call LIBREF,logicaNegocio) $(LINK_RPATH) -o $@

# Fazenda X: compila so os proprios fontes e liga nas bibliotecas ja geradas, como o app
bin/fazendaX$(EXE): $(FAZENDAX_OBJ) bin/logicaNegocio$(DLL) bin/dataAccess$(DLL) bin/gui$(DLL)
	$(CXX) $(FAZENDAX_OBJ) $(call LIBREF,gui) $(call LIBREF,dataAccess) $(call LIBREF,logicaNegocio) $(LINK_RPATH) -o $@

-include $(LOGICA_OBJ:.o=.d) $(DATA_OBJ:.o=.d) $(GUI_OBJ:.o=.d) $(APP_OBJ:.o=.d) $(FAZENDAX_OBJ:.o=.d)


#  Teste manual das telas Qt: liga nas mesmas bibliotecas do app e monta tudo pelas funcoes de entrada
GUI_QT_DEMO_SRC = test/manual/main_gui_qt.cpp \
                  app/src/MotorSimulado.cpp

compile-gui-qt-demo: componentes
	$(CXX) $(CXX_STD) $(INCLUDES) $(QT_TEST_PIC) $(QT_CFLAGS) $(GUI_QT_DEMO_SRC) \
		$(call LIBREF,gui) $(call LIBREF,dataAccess) $(call LIBREF,logicaNegocio) $(QT_LIBS) $(LINK_RPATH) \
		-o bin/gui_qt_demo$(EXE)

run-gui-qt-demo:
	./bin/gui_qt_demo

run-gui-qt-demo-fumaca:
	QT_QPA_PLATFORM=offscreen ./bin/gui_qt_demo --fumaca


#  Testes unitarios: core
compile-test-unit-data:
	$(TEST_CXX) core/src/Data.cpp test/unit/core/test_unit_data.cpp -o bin/test_unit_data

run-test-unit-data:
	./bin/test_unit_data

compile-test-unit-datahora:
	$(TEST_CXX) $(CORE_SRC) test/unit/core/test_unit_datahora.cpp -o bin/test_unit_datahora

run-test-unit-datahora:
	./bin/test_unit_datahora

compile-test-unit-iterador:
	$(TEST_CXX) test/unit/core/test_unit_iterador.cpp -o bin/test_unit_iterador

run-test-unit-iterador:
	./bin/test_unit_iterador

compile-test-unit-colecao:
	$(TEST_CXX) test/unit/core/test_unit_colecao.cpp -o bin/test_unit_colecao

run-test-unit-colecao:
	./bin/test_unit_colecao

compile-test-unit-regra:
	$(TEST_CXX) test/unit/core/test_unit_regra.cpp -o bin/test_unit_regra

run-test-unit-regra:
	./bin/test_unit_regra

compile-test-unit-objeto-contado:
	$(TEST_CXX) test/unit/core/test_unit_objeto_contado.cpp -o bin/test_unit_objeto_contado

run-test-unit-objeto-contado:
	./bin/test_unit_objeto_contado

compile-test-unit-handle:
	$(TEST_CXX) test/unit/core/test_unit_handle.cpp -o bin/test_unit_handle

run-test-unit-handle:
	./bin/test_unit_handle

compile-test-unit-regra-composta:
	$(TEST_CXX) test/unit/core/test_unit_regra_composta.cpp -o bin/test_unit_regra_composta

run-test-unit-regra-composta:
	./bin/test_unit_regra_composta

compile-test-unit-core: compile-test-unit-data compile-test-unit-datahora compile-test-unit-iterador \
                        compile-test-unit-colecao compile-test-unit-regra \
                        compile-test-unit-objeto-contado compile-test-unit-handle \
                        compile-test-unit-regra-composta

run-test-unit-core: run-test-unit-data run-test-unit-datahora run-test-unit-iterador \
                    run-test-unit-colecao run-test-unit-regra \
                    run-test-unit-objeto-contado run-test-unit-handle \
                    run-test-unit-regra-composta


#  Testes unitarios: logicaNegocio (entidades)
compile-test-unit-pasto:
	$(TEST_CXX) $(PASTO_SRC) test/unit/logicaNegocio/test_unit_pasto.cpp -o bin/test_unit_pasto

run-test-unit-pasto:
	./bin/test_unit_pasto

compile-test-unit-registro:
	$(TEST_CXX) $(CORE_SRC) logicaNegocio/src/historico/Registro.cpp test/unit/logicaNegocio/test_unit_registro.cpp -o bin/test_unit_registro

run-test-unit-registro:
	./bin/test_unit_registro

compile-test-unit-retangulo:
	$(TEST_CXX) logicaNegocio/src/contagem/Retangulo.cpp test/unit/logicaNegocio/test_unit_retangulo.cpp -o bin/test_unit_retangulo

run-test-unit-retangulo:
	./bin/test_unit_retangulo

compile-test-unit-imagem:
	$(TEST_CXX) logicaNegocio/src/contagem/Imagem.cpp test/unit/logicaNegocio/test_unit_imagem.cpp -o bin/test_unit_imagem

run-test-unit-imagem:
	./bin/test_unit_imagem

# -IlogicaNegocio/src: o teste inspeciona o CorpoContagem, cabecalho interno (fora de include/)
compile-test-unit-contagem:
	$(TEST_CXX) -IlogicaNegocio/src $(CONTAGEM_SRC) test/unit/logicaNegocio/test_unit_contagem.cpp -o bin/test_unit_contagem

run-test-unit-contagem:
	./bin/test_unit_contagem

compile-test-unit-regra-total:
	$(TEST_CXX) logicaNegocio/src/historico/DadosSalvamento.cpp logicaNegocio/src/historico/RegraTotalAteCapacidade.cpp \
		test/unit/logicaNegocio/test_unit_regra_total.cpp -o bin/test_unit_regra_total

run-test-unit-regra-total:
	./bin/test_unit_regra_total

compile-test-unit-entidades: compile-test-unit-pasto compile-test-unit-registro compile-test-unit-retangulo \
                             compile-test-unit-imagem compile-test-unit-contagem compile-test-unit-regra-total

run-test-unit-entidades: run-test-unit-pasto run-test-unit-registro run-test-unit-retangulo \
                         run-test-unit-imagem run-test-unit-contagem run-test-unit-regra-total


#  Testes unitarios: logicaNegocio (servicos com dependencias injetadas)
compile-test-unit-servico-pastos:
	$(TEST_CXX) $(USUARIO_SRC) $(PASTO_SRC) $(SERVICO_PASTOS_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/unit/logicaNegocio/test_unit_servico_pastos.cpp -o bin/test_unit_servico_pastos

run-test-unit-servico-pastos:
	./bin/test_unit_servico_pastos

compile-test-unit-servico-historico:
	$(TEST_CXX) $(CORE_SRC) $(USUARIO_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC) $(DATA_ACCESS_MEMORIA_SRC) \
		test/unit/logicaNegocio/test_unit_servico_historico.cpp -o bin/test_unit_servico_historico

run-test-unit-servico-historico:
	./bin/test_unit_servico_historico

compile-test-unit-servico-contagem:
	$(TEST_CXX) $(USUARIO_SRC) $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
		test/unit/logicaNegocio/test_unit_servico_contagem.cpp -o bin/test_unit_servico_contagem

run-test-unit-servico-contagem:
	./bin/test_unit_servico_contagem

compile-test-unit-fabrica-servicos:
	$(TEST_CXX) $(CORE_SRC) $(LOGICA_NEGOCIO_SRC) $(DATA_ACCESS_MEMORIA_SRC) \
		test/unit/logicaNegocio/test_unit_fabrica_servicos.cpp -o bin/test_unit_fabrica_servicos

run-test-unit-fabrica-servicos:
	./bin/test_unit_fabrica_servicos

compile-test-unit-servicos: compile-test-unit-fabrica-servicos compile-test-unit-servico-pastos compile-test-unit-servico-historico \
                            compile-test-unit-servico-contagem

run-test-unit-servicos: run-test-unit-fabrica-servicos run-test-unit-servico-pastos run-test-unit-servico-historico \
                        run-test-unit-servico-contagem


#  Testes unitarios: dataAccess
compile-test-unit-repositorio-pastos:
	$(TEST_CXX) $(PASTO_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/unit/dataAccess/test_unit_repositorio_pastos.cpp -o bin/test_unit_repositorio_pastos

run-test-unit-repositorio-pastos:
	./bin/test_unit_repositorio_pastos

compile-test-unit-repositorio-historico:
	$(TEST_CXX) $(CORE_SRC) logicaNegocio/src/historico/Registro.cpp $(REPOSITORIO_HISTORICO_SRC) \
		test/unit/dataAccess/test_unit_repositorio_historico.cpp -o bin/test_unit_repositorio_historico

run-test-unit-repositorio-historico:
	./bin/test_unit_repositorio_historico

compile-test-unit-mapeador-pasto:
	$(TEST_CXX) $(SQLITE_CFLAGS) $(DATA_ACCESS_ENTIDADES_SRC) $(CONEXAO_SQLITE_SRC) $(MAPEADOR_PASTO_SRC) \
		test/unit/dataAccess/test_unit_mapeador_pasto.cpp $(SQLITE_LIBS) -o bin/test_unit_mapeador_pasto

run-test-unit-mapeador-pasto:
	./bin/test_unit_mapeador_pasto

compile-test-unit-mapeador-registro:
	$(TEST_CXX) $(SQLITE_CFLAGS) $(DATA_ACCESS_ENTIDADES_SRC) $(CONEXAO_SQLITE_SRC) $(MAPEADOR_REGISTRO_SRC) \
		test/unit/dataAccess/test_unit_mapeador_registro.cpp $(SQLITE_LIBS) -o bin/test_unit_mapeador_registro

run-test-unit-mapeador-registro:
	./bin/test_unit_mapeador_registro

compile-test-unit-fabrica-repositorios:
	$(TEST_CXX) $(SQLITE_CFLAGS) $(DATA_ACCESS_ENTIDADES_SRC) $(DATA_ACCESS_SRC) \
		test/unit/dataAccess/test_unit_fabrica_repositorios.cpp $(SQLITE_LIBS) -o bin/test_unit_fabrica_repositorios

run-test-unit-fabrica-repositorios:
	./bin/test_unit_fabrica_repositorios

compile-test-unit-repositorios: compile-test-unit-repositorio-pastos compile-test-unit-repositorio-historico \
                                compile-test-unit-mapeador-pasto compile-test-unit-mapeador-registro \
                                compile-test-unit-fabrica-repositorios

run-test-unit-repositorios: run-test-unit-repositorio-pastos run-test-unit-repositorio-historico \
                            run-test-unit-mapeador-pasto run-test-unit-mapeador-registro \
                            run-test-unit-fabrica-repositorios


#  Testes unitarios: gui
compile-test-unit-controlador-pastos:
	$(TEST_CXX) $(PASTO_SRC) gui/src/ControladorPastos.cpp \
		test/unit/gui/test_unit_controlador_pastos.cpp -o bin/test_unit_controlador_pastos

run-test-unit-controlador-pastos:
	./bin/test_unit_controlador_pastos

compile-test-unit-estado-contagem:
	$(TEST_CXX) $(CONTAGEM_SRC) gui/src/EstadoContagem.cpp \
		test/unit/gui/test_unit_estado_contagem.cpp -o bin/test_unit_estado_contagem

run-test-unit-estado-contagem:
	./bin/test_unit_estado_contagem

compile-test-unit-controlador-contagem:
	$(TEST_CXX) $(CONTAGEM_SRC) gui/src/EstadoContagem.cpp gui/src/ControladorContagem.cpp \
		test/unit/gui/test_unit_controlador_contagem.cpp -o bin/test_unit_controlador_contagem

run-test-unit-controlador-contagem:
	./bin/test_unit_controlador_contagem

compile-test-unit-controlador-historico:
	$(TEST_CXX) $(CORE_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) \
		gui/src/EstadoContagem.cpp gui/src/ControladorHistorico.cpp \
		test/unit/gui/test_unit_controlador_historico.cpp -o bin/test_unit_controlador_historico

run-test-unit-controlador-historico:
	./bin/test_unit_controlador_historico

compile-test-unit-controlador-principal:
	$(TEST_CXX) logicaNegocio/src/usuario/Usuario.cpp gui/src/ControladorPrincipal.cpp \
		test/unit/gui/test_unit_controlador_principal.cpp -o bin/test_unit_controlador_principal

run-test-unit-controlador-principal:
	./bin/test_unit_controlador_principal

# GeradorImagemPng e MarcadorImagemQt: so Qt Gui (QImage/QPainter), sem QApplication
compile-test-unit-marcador-imagem:
	$(TEST_CXX) $(QT_TEST_PIC) $(QT_CFLAGS) $(CORE_SRC) $(CONTAGEM_SRC) \
		gui/src/GeradorImagemPng.cpp gui/src/MarcadorImagemQt.cpp \
		test/unit/gui/test_unit_marcador_imagem.cpp $(QT_LIBS) -o bin/test_unit_marcador_imagem

run-test-unit-marcador-imagem:
	./bin/test_unit_marcador_imagem

# fabricas de GUI (console e Qt), com as views reais e servicos simulados no proprio teste.
# Liga o Qt porque a funcao de entrada da gui tambem cria a FabricaGuiQt.
compile-test-unit-fabrica-gui: $(GUI_MOC_SRC)
	$(TEST_CXX) $(QT_TEST_PIC) $(QT_CFLAGS) \
		$(CORE_SRC) logicaNegocio/src/usuario/Usuario.cpp $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) \
		$(GUI_SRC) $(GUI_MOC_SRC) \
		test/unit/gui/test_unit_fabrica_gui.cpp $(QT_LIBS) -o bin/test_unit_fabrica_gui

run-test-unit-fabrica-gui:
	./bin/test_unit_fabrica_gui

# telas Qt dirigidas por temporizadores, sem tela (QT_QPA_PLATFORM=offscreen, definido no teste)
compile-test-unit-views-qt: $(GUI_MOC_SRC)
	$(TEST_CXX) $(QT_TEST_PIC) $(QT_CFLAGS) \
		$(CORE_SRC) logicaNegocio/src/usuario/Usuario.cpp $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) \
		$(QT_VIEWS_SRC) $(GUI_MOC_SRC) \
		test/unit/gui/test_unit_views_qt.cpp $(QT_LIBS) -o bin/test_unit_views_qt

run-test-unit-views-qt:
	./bin/test_unit_views_qt

compile-test-unit-controladores: compile-test-unit-controlador-pastos compile-test-unit-estado-contagem \
                                 compile-test-unit-controlador-contagem compile-test-unit-controlador-historico \
                                 compile-test-unit-controlador-principal compile-test-unit-fabrica-gui \
                                 compile-test-unit-views-qt compile-test-unit-marcador-imagem

run-test-unit-controladores: run-test-unit-controlador-pastos run-test-unit-estado-contagem \
                             run-test-unit-controlador-contagem run-test-unit-controlador-historico \
                             run-test-unit-controlador-principal run-test-unit-fabrica-gui \
                             run-test-unit-views-qt run-test-unit-marcador-imagem


#  Testes unitarios: app (raiz de composicao)
compile-test-unit-configuracao:
	$(TEST_CXX) app/src/Configuracao.cpp test/unit/app/test_unit_configuracao.cpp -o bin/test_unit_configuracao

run-test-unit-configuracao:
	./bin/test_unit_configuracao

compile-test-unit-app: compile-test-unit-configuracao

run-test-unit-app: run-test-unit-configuracao


#  Todos os testes unitarios
compile-test-unitarios: compile-test-unit-core compile-test-unit-entidades compile-test-unit-servicos \
                        compile-test-unit-repositorios compile-test-unit-controladores compile-test-unit-app

run-test-unitarios: run-test-unit-core run-test-unit-entidades run-test-unit-servicos \
                    run-test-unit-repositorios run-test-unit-controladores run-test-unit-app


#  Testes de aceitacao (um por servico)
compile-test-pasto:
	$(TEST_CXX) $(USUARIO_SRC) $(PASTO_SRC) $(SERVICO_PASTOS_SRC) $(REPOSITORIO_PASTOS_SRC) \
		test/aceitacao/test_pasto.cpp -o bin/test_pasto

run-test-pasto:
	./bin/test_pasto

compile-test-historico:
	$(TEST_CXX) $(CORE_SRC) $(USUARIO_SRC) $(PASTO_SRC) $(CONTAGEM_SRC) $(HISTORICO_SRC) $(SERVICO_HISTORICO_SRC) $(DATA_ACCESS_MEMORIA_SRC) \
		test/aceitacao/test_historico.cpp -o bin/test_historico

run-test-historico:
	./bin/test_historico

compile-test-contagem:
	$(TEST_CXX) $(USUARIO_SRC) $(CONTAGEM_SRC) $(SERVICO_CONTAGEM_SRC) \
		test/aceitacao/test_contagem.cpp -o bin/test_contagem

run-test-contagem:
	./bin/test_contagem

# Aceitacao sobre a GUI Qt: monta o app pelas funcoes de entrada, como o compile-gui-qt-demo, liga
# nas mesmas bibliotecas e confere o arquivo SQLite direto pelo sqlite3 (sem os mapeadores).
# As acoes de usuario e as verificacoes sao do Qt Test (Qt6Test), ligado so neste alvo.
QTTEST_CFLAGS := $(shell pkg-config --cflags Qt6Test)
QTTEST_LIBS   := $(shell pkg-config --libs Qt6Test)

GUI_ACEITACAO_SRC = test/aceitacao/gui/test_aceitacao_gui.cpp \
                    app/src/MotorSimulado.cpp

# a classe de teste (Q_OBJECT) fica no proprio .cpp, que inclui o test_aceitacao_gui.moc gerado aqui
bin/moc/test_aceitacao_gui.moc: test/aceitacao/gui/test_aceitacao_gui.cpp
	@mkdir -p $(dir $@)
	$(MOC) $(INCLUDES) $< -o $@

compile-test-aceitacao-gui: componentes bin/moc/test_aceitacao_gui.moc
	$(CXX) $(CXX_STD) $(INCLUDES) -Ibin/moc $(QT_TEST_PIC) $(QT_CFLAGS) $(QTTEST_CFLAGS) $(SQLITE_CFLAGS) \
		$(GUI_ACEITACAO_SRC) \
		$(call LIBREF,gui) $(call LIBREF,dataAccess) $(call LIBREF,logicaNegocio) $(QTTEST_LIBS) $(QT_LIBS) \
		$(SQLITE_LIBS) $(LINK_RPATH) -o bin/test_aceitacao_gui$(EXE)

# sem tela: o proprio teste define QT_QPA_PLATFORM=offscreen
run-test-aceitacao-gui:
	./bin/test_aceitacao_gui

compile-test-aceitacao: compile-test-pasto compile-test-historico compile-test-contagem compile-test-aceitacao-gui

run-test-aceitacao: run-test-pasto run-test-historico run-test-contagem run-test-aceitacao-gui


#  Testes funcionais (caixa-preta sobre bin/app)
compile-test-funcional: compile
	$(TEST_CXX) test/func/test_funcional.cpp -o bin/test_funcional

run-test-funcional:
	./bin/test_funcional

#  Todos os testes
test-all: compile-test-unitarios compile-test-aceitacao compile-test-funcional \
          run-test-unitarios run-test-aceitacao run-test-funcional

#  Caminho do moc em uso (o CI confere se ele existe antes de compilar)
print-moc:
	@echo $(MOC)

#  Documentacao e limpeza
docs:
	doxygen Doxyfile

clean:
	rm -rf bin/obj bin/moc
	rm -f bin/app bin/app.exe bin/fazendaX bin/fazendaX.exe bin/gui_qt_demo bin/gui_qt_demo.exe bin/test_* bin/*.dll bin/*.dll.a bin/*.so