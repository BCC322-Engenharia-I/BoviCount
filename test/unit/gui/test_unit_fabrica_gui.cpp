/**
 * @file test_unit_fabrica_gui.cpp
 * @brief Teste unitário da FabricaGuiConsole (e da FabricaGuiBase e ControladorSessao),
 *        com serviços e motor simulados.
 *
 * A entrada do console é simulada por um @c std::istringstream injetado na fábrica,
 * e a saída é capturada por um @c std::ostringstream. As views de console são as
 * reais. Os dublês anotam as chamadas em um mesmo diário.
 *
 * Os casos da FabricaGuiQt rodam com @c QT_QPA_PLATFORM=offscreen (definido no
 * início do main), então não precisam de tela.
 *
 * Compile com `make compile-test-unit-fabrica-gui` e execute com
 * `make run-test-unit-fabrica-gui`.
 */
#include <cassert>
#include <filesystem>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <QApplication>
#include <QPushButton>
#include <QTimer>
#include "gui/ControladorSessao.hpp"
#include "gui/EntradaGui.hpp"
#include "gui/FabricaGuiConsole.hpp"
#include "gui/FabricaGuiQt.hpp"
#include "gui/GeradorImagemPng.hpp"
#include "gui/ViewContagemQt.hpp"
#include "gui/ViewHistoricoQt.hpp"
#include "gui/ViewMenuQt.hpp"
#include "gui/ViewPastosQt.hpp"

/** @brief Sequência de chamadas feitas aos dublês. */
typedef std::vector<std::string> Diario;

/** @brief Dublê de IServicoPastos: a consulta devolve um pasto fixo. */
class ServicoPastosFalso : public IServicoPastos {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.

    /** @brief Cria o dublê. */
    explicit ServicoPastosFalso(Diario& diario) : diario(diario) {}

    Colecao<Pasto> query(const FiltroPasto&) override {
        diario.push_back("queryPastos");
        Colecao<Pasto> lista;
        lista.add(Pasto(2, DadosPasto("Pasto Fundo", "Norte", 200), 1));
        return lista;
    }
    bool create(const DadosPasto&, Pasto&) override {
        diario.push_back("create");
        return false;
    }
    bool update(int, const DadosPasto&) override {
        diario.push_back("update");
        return false;
    }
    bool remove(int) override {
        diario.push_back("remove");
        return false;
    }
    void add(const Regra<DadosPasto>&) override { diario.push_back("addPastos"); }
};

/** @brief Dublê de IServicoHistorico: recusa o salvamento e guarda o total recebido. */
class ServicoHistoricoFalso : public IServicoHistorico {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.
    int total;      ///< Total da última contagem recebida em save.
    std::string caminhoImagem; ///< Caminho da foto da última contagem recebida em save.

    /** @brief Cria o dublê. */
    explicit ServicoHistoricoFalso(Diario& diario) : diario(diario), total(-1), caminhoImagem() {}

    bool save(const Contagem& contagem, int, int, Registro&) override {
        diario.push_back("save");
        total = contagem.total();
        caminhoImagem = contagem.image().path();
        return false;
    }
    Colecao<Registro> query(const FiltroHistorico&) override {
        diario.push_back("queryHistorico");
        return Colecao<Registro>();
    }
    bool errorRate(const FiltroHistorico&, double&) override {
        diario.push_back("errorRate");
        return false;
    }
    void add(const Regra<DadosSalvamento>&) override { diario.push_back("addSalvamento"); }
    void add(const Regra<FiltroHistorico>&) override { diario.push_back("addFiltro"); }
};

/** @brief Dublê de IServicoContagem: aceita e devolve uma contagem de 3 animais. */
class ServicoContagemFalso : public contagem_gado::IServicoContagem {
public:
    Diario& diario;      ///< Onde as chamadas são anotadas.
    std::string caminho; ///< Caminho da última imagem recebida.

    /** @brief Cria o dublê. */
    explicit ServicoContagemFalso(Diario& diario) : diario(diario) {}

    bool countByImage(const Imagem& imagem, Contagem& contagem) override {
        diario.push_back("countByImage");
        caminho = imagem.path();
        Colecao<Retangulo> caixas;
        caixas.add(Retangulo(0, 0, 10, 10));
        caixas.add(Retangulo(20, 0, 10, 10));
        caixas.add(Retangulo(40, 0, 10, 10));
        contagem = Contagem(imagem, caixas, 0.5);
        return true;
    }
    void add(const Regra<Contagem>&) override { diario.push_back("addContagem"); }
};

/** @brief Dublê de IMotorConfiguravel: guarda a quantidade pedida. */
class MotorFalso : public contagem_gado::IMotorConfiguravel {
public:
    int quantidade; ///< Última quantidade definida.

    /** @brief Cria o dublê sem quantidade definida. */
    MotorFalso() : quantidade(-1) {}

    void definirQuantidade(int animais) override { quantidade = animais; }
};

/** @brief Reúne a fábrica, os fluxos e os dublês, para cada teste começar do zero. */
struct Cenario {
    std::istringstream entrada;      ///< Roteiro digitado pelo "usuário".
    std::ostringstream saida;        ///< Tudo o que as views escreveram.
    Diario diario;                   ///< Chamadas anotadas.
    ServicoPastosFalso pastos;       ///< Serviço de pastos simulado.
    ServicoHistoricoFalso historico; ///< Serviço de histórico simulado.
    ServicoContagemFalso contagem;   ///< Serviço de contagem simulado.
    MotorFalso motor;                ///< Motor simulado.
    FabricaGuiConsole fabrica;       ///< Objeto testado.

    /** @brief Monta a fábrica lendo do roteiro. */
    explicit Cenario(const std::string& roteiro)
        : entrada(roteiro), saida(), diario(), pastos(diario), historico(diario),
          contagem(diario), motor(), fabrica(entrada, saida) {}

    /**
     * @brief Cria um controlador para o usuário pelos serviços simulados.
     * @param usuario Usuário logado.
     * @return Controlador criado pela fábrica.
     */
    std::unique_ptr<IControladorPrincipal> criar(const Usuario& usuario) {
        return fabrica.criarControladorPrincipal(usuario, pastos, historico, contagem, motor);
    }

    /**
     * @brief Informa se a saída contém um texto.
     * @param texto Trecho procurado.
     * @return @c true se o trecho aparece na saída.
     */
    bool mostrou(const std::string& texto) const {
        return saida.str().find(texto) != std::string::npos;
    }
};

/** @brief Testes das fábricas de GUI (declarada @c friend nas classes testadas). */
class TesteFabricaGui {
public:
    /** @brief A fábrica entrega as suas próprias views de console. */
    static void construtor() {
        Cenario c("");
        FabricaGuiConsole& f = c.fabrica;
        assert(&f.viewMenu() == &f.menu);
        assert(&f.viewPastos() == &f.pastos);
        assert(&f.viewContagem() == &f.contagem);
        assert(&f.viewHistorico() == &f.historico);
        assert(!f.estado.existe());
        assert(c.saida.str().empty());  // criar a fábrica não escreve nada
    }

    /** @brief A opção 0 encerra: o controlador devolve Encerrar e se despede. */
    static void executarEncerra() {
        Cenario c("3\n\n0\n");  // consultar pastos (todos) e sair
        std::unique_ptr<IControladorPrincipal> controlador = c.criar(Usuario(7, "Gestor", 1));
        assert(controlador->executar() == IControladorPrincipal::Saida::Encerrar);
        assert((c.diario == Diario{"queryPastos"}));
        assert(c.mostrou("Usuario: Gestor (id 7, fazenda 1)"));
        assert(c.mostrou("  [2] Pasto Fundo | Norte | capacidade 200"));
        assert(c.mostrou("Ate logo!"));
    }

    /** @brief A opção 1 devolve TrocarUsuario, sem despedida. */
    static void executarTrocaUsuario() {
        Cenario c("1\n");
        std::unique_ptr<IControladorPrincipal> controlador = c.criar(Usuario(7, "Gestor", 1));
        assert(controlador->executar() == IControladorPrincipal::Saida::TrocarUsuario);
        assert(c.diario.empty());
        assert(!c.mostrou("Ate logo!"));
    }

    /** @brief O controlador liga a contagem ao serviço, ao motor e ao estado da fábrica. */
    static void executarContagem() {
        Cenario c("7\nfoto.png\n3\n0\n");  // contar com 3 animais e sair
        std::unique_ptr<IControladorPrincipal> controlador = c.criar(Usuario(7, "Gestor", 1));
        assert(controlador->executar() == IControladorPrincipal::Saida::Encerrar);
        assert(c.motor.quantidade == 3);
        assert(c.contagem.caminho == "foto.png");
        assert(c.fabrica.estado.existe());
        assert(c.fabrica.estado.ultima().total() == 3);
        assert(c.mostrou(">> OK: operacao realizada."));
    }

    /** @brief Cada login gera um controlador novo, ligado ao usuário daquele login. */
    static void cadaLoginNovoControlador() {
        Cenario c("1\n0\n");  // primeiro troca de usuário, depois sai
        std::unique_ptr<IControladorPrincipal> primeiro = c.criar(Usuario(7, "Gestor", 1));
        std::unique_ptr<IControladorPrincipal> segundo = c.criar(Usuario(8, "Funcionário", 1));
        assert(primeiro && segundo);
        assert(primeiro.get() != segundo.get());

        // o objeto devolvido é dono dos filhos: cada um tem os seus
        ControladorSessao* s1 = dynamic_cast<ControladorSessao*>(primeiro.get());
        ControladorSessao* s2 = dynamic_cast<ControladorSessao*>(segundo.get());
        assert(s1 != nullptr && s2 != nullptr);
        assert(&s1->pastos != &s2->pastos);
        assert(&s1->contagem != &s2->contagem);
        assert(&s1->historico != &s2->historico);

        assert(primeiro->executar() == IControladorPrincipal::Saida::TrocarUsuario);
        assert(segundo->executar() == IControladorPrincipal::Saida::Encerrar);
        assert(c.mostrou("Usuario: Gestor (id 7, fazenda 1)"));
        assert(c.mostrou("Usuario: Funcionário (id 8, fazenda 1)"));
    }

    /**
     * @brief As views e o estado são os mesmos entre logins: a contagem de um vale no seguinte.
     *
     * Como o histórico marca a foto ao salvar, a foto precisa existir de verdade: o teste a cria
     * com o GeradorImagemPng e confere que o serviço recebeu o caminho da cópia marcada.
     */
    static void viewsReaproveitadas() {
        const std::filesystem::path pasta =
            std::filesystem::temp_directory_path() / "bovicount_test_fabrica_gui";
        std::error_code erro;
        std::filesystem::remove_all(pasta, erro);
        std::filesystem::create_directories(pasta);
        const std::string foto = (pasta / "foto.png").u8string();
        const std::string fotoMarcada = (pasta / "foto_marcada.png").generic_u8string();  // o marcador devolve só "/"
        assert(GeradorImagemPng().gerar(foto, 120, 90));

        // 1º login: conta 3 animais e troca; 2º login: salva (pasto 2, total 3, confirma) e sai
        Cenario c("7\n" + foto + "\n3\n1\n8\n2\n3\ns\n0\n");
        IViewMenu* menu = &c.fabrica.viewMenu();
        IViewPastos* pastos = &c.fabrica.viewPastos();
        IViewContagem* contagem = &c.fabrica.viewContagem();
        IViewHistorico* historico = &c.fabrica.viewHistorico();

        assert(c.criar(Usuario(7, "Gestor", 1))->executar() ==
               IControladorPrincipal::Saida::TrocarUsuario);
        assert(c.criar(Usuario(8, "Funcionário", 1))->executar() ==
               IControladorPrincipal::Saida::Encerrar);

        assert(&c.fabrica.viewMenu() == menu);
        assert(&c.fabrica.viewPastos() == pastos);
        assert(&c.fabrica.viewContagem() == contagem);
        assert(&c.fabrica.viewHistorico() == historico);
        assert((c.diario == Diario{"countByImage", "queryPastos", "save"}));
        assert(c.historico.total == 3);  // a contagem do 1º login chegou ao 2º
        assert(c.historico.caminhoImagem == fotoMarcada);  // o marcador da fábrica chegou ao histórico
        assert(std::filesystem::exists(fotoMarcada));
        assert(c.mostrou(">> RECUSADO"));
        std::filesystem::remove_all(pasta, erro);
    }

    /** @brief Sem aplicação Qt, a fábrica Qt cria um QApplication, é dona dele e o destrói. */
    static void fabricaQtCriaAplicacao() {
        assert(QCoreApplication::instance() == nullptr);
        {
            FabricaGuiQt fabrica;
            assert(fabrica.aplicacao != nullptr);
            assert(QCoreApplication::instance() == fabrica.aplicacao.get());
            assert(&fabrica.viewMenu() == &fabrica.viewMenu());  // a mesma view em toda chamada
            // telas já em Qt
            assert(dynamic_cast<ViewMenuQt*>(&fabrica.viewMenu()) != nullptr);
            assert(dynamic_cast<ViewPastosQt*>(&fabrica.viewPastos()) != nullptr);
            assert(dynamic_cast<ViewContagemQt*>(&fabrica.viewContagem()) != nullptr);
            assert(dynamic_cast<ViewHistoricoQt*>(&fabrica.viewHistorico()) != nullptr);
        }
        assert(QCoreApplication::instance() == nullptr);

        // depois de destruída, uma nova fábrica cria outro QApplication
        FabricaGuiQt outra;
        assert(outra.aplicacao != nullptr);
    }

    /** @brief O controlador da fábrica Qt usa a janela do menu Qt: o clique em "Trocar" encerra a sessão. */
    static void fabricaQtExecuta() {
        Cenario c("");
        FabricaGuiQt fabrica;
        fabrica.viewMenu().mostrarBoasVindas();
        std::unique_ptr<IControladorPrincipal> controlador =
            fabrica.criarControladorPrincipal(Usuario(7, "Gestor", 1), c.pastos, c.historico,
                                              c.contagem, c.motor);

        QTimer::singleShot(0, []() {
            for (QWidget* janela : QApplication::topLevelWidgets()) {
                if (janela->objectName() == QStringLiteral("janelaMenu") && janela->isVisible()) {
                    janela->findChild<QPushButton*>(QStringLiteral("opcao1"))->click();
                }
            }
        });
        assert(controlador->executar() == IControladorPrincipal::Saida::TrocarUsuario);
        assert(c.diario.empty());
    }

    /** @brief Com um QApplication já criado, a fábrica Qt usa o existente e não o destrói. */
    static void fabricaQtUsaAplicacaoExistente() {
        int argc = 1;
        char nome[] = "teste";
        char* argv[] = {nome, nullptr};
        QApplication existente(argc, argv);
        {
            FabricaGuiQt fabrica;
            assert(fabrica.aplicacao == nullptr);
            assert(QCoreApplication::instance() == &existente);
        }
        assert(QCoreApplication::instance() == &existente);
    }

    /** @brief As funções de entrada criam só as famílias conhecidas e aceitam nullptr. */
    static void funcoesDeEntrada() {
        IFabricaGui* fabrica = bovicount_gui_criar_fabrica("console");
        assert(fabrica != nullptr);
        assert(dynamic_cast<FabricaGuiConsole*>(fabrica) != nullptr);
        bovicount_gui_destruir_fabrica(fabrica);

        fabrica = bovicount_gui_criar_fabrica("qt");
        assert(fabrica != nullptr);
        assert(dynamic_cast<FabricaGuiQt*>(fabrica) != nullptr);
        assert(QCoreApplication::instance() != nullptr);
        bovicount_gui_destruir_fabrica(fabrica);
        assert(QCoreApplication::instance() == nullptr);

        assert(bovicount_gui_criar_fabrica("desconhecida") == nullptr);
        assert(bovicount_gui_criar_fabrica("") == nullptr);
        assert(bovicount_gui_criar_fabrica(nullptr) == nullptr);
        bovicount_gui_destruir_fabrica(nullptr);  // não faz nada
    }
};

/**
 * @brief Executa o teste unitário das fábricas de GUI.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    qputenv("QT_QPA_PLATFORM", "offscreen");  // a fábrica Qt não precisa de tela no teste

    std::cout << "===== TESTE UNITARIO: FABRICA GUI =====" << std::endl;
    TesteFabricaGui::construtor();
    TesteFabricaGui::executarEncerra();
    TesteFabricaGui::executarTrocaUsuario();
    TesteFabricaGui::executarContagem();
    TesteFabricaGui::cadaLoginNovoControlador();
    TesteFabricaGui::viewsReaproveitadas();
    TesteFabricaGui::fabricaQtCriaAplicacao();
    TesteFabricaGui::fabricaQtExecuta();
    TesteFabricaGui::fabricaQtUsaAplicacaoExistente();
    TesteFabricaGui::funcoesDeEntrada();
    std::cout << "  test_unit_fabrica_gui: OK" << std::endl;
    std::cout << "=======================================" << std::endl;
    return 0;
}
