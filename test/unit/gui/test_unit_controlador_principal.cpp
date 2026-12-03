/**
 * @file test_unit_controlador_principal.cpp
 * @brief Teste unitário do ControladorPrincipal com view e controladores simulados.
 *
 * Compile com `make compile-test-unit-controlador-principal` e execute com
 * `make run-test-unit-controlador-principal`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "gui/ControladorPrincipal.hpp"

/** @brief Sequência de chamadas feitas aos dublês. */
typedef std::vector<std::string> Diario;

/** @brief Dublê de IViewMenu: devolve as opções de um roteiro. */
class ViewMenuFalsa : public IViewMenu {
public:
    Diario& diario;          ///< Onde as chamadas são anotadas.
    std::vector<int> opcoes; ///< Opções a devolver, em ordem.
    std::size_t proxima;     ///< Posição da próxima opção.
    int idMostrado;          ///< Id do usuário exibido no menu.

    /** @brief Cria a view com o roteiro de opções. */
    ViewMenuFalsa(Diario& diario, const std::vector<int>& opcoes)
        : diario(diario), opcoes(opcoes), proxima(0), idMostrado(0) {}

    void mostrarBoasVindas() override { diario.push_back("boasVindas"); }
    Usuario lerLogin() override {
        diario.push_back("login");
        return Usuario();
    }
    void mostrarMenu(const Usuario& usuario) override { idMostrado = usuario.id(); }
    int lerOpcao() override {
        assert(proxima < opcoes.size());  // o menu não pode pedir mais que o roteiro
        return opcoes[proxima++];
    }
    void mostrarOpcaoInvalida() override { diario.push_back("opcaoInvalida"); }
    void mostrarDespedida() override { diario.push_back("despedida"); }
};

/** @brief Dublê de IControladorPastos. */
class ControladorPastosFalso : public IControladorPastos {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.

    /** @brief Cria o dublê. */
    explicit ControladorPastosFalso(Diario& diario) : diario(diario) {}

    void cadastrar() override { diario.push_back("cadastrar"); }
    void consultar() override { diario.push_back("consultarPastos"); }
    void editar() override { diario.push_back("editar"); }
    void remover() override { diario.push_back("remover"); }
};

/** @brief Dublê de IControladorContagem. */
class ControladorContagemFalso : public IControladorContagem {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.

    /** @brief Cria o dublê. */
    explicit ControladorContagemFalso(Diario& diario) : diario(diario) {}

    void contar() override { diario.push_back("contar"); }
    void criarImagem() override { diario.push_back("criarImagem"); }
};

/** @brief Dublê de IControladorHistorico. */
class ControladorHistoricoFalso : public IControladorHistorico {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.

    /** @brief Cria o dublê. */
    explicit ControladorHistoricoFalso(Diario& diario) : diario(diario) {}

    void salvar() override { diario.push_back("salvar"); }
    void consultar() override { diario.push_back("consultarHistorico"); }
    void calcularErro() override { diario.push_back("calcularErro"); }
};

/** @brief Reúne o controlador e os seus dublês, para cada teste começar do zero. */
struct Cenario {
    Diario diario;                       ///< Chamadas anotadas.
    ViewMenuFalsa view;                  ///< View simulada.
    ControladorPastosFalso pastos;       ///< Pastos simulado.
    ControladorContagemFalso contagem;   ///< Contagem simulada.
    ControladorHistoricoFalso historico; ///< Histórico simulado.
    ControladorPrincipal controlador;    ///< Objeto testado.

    /** @brief Monta o controlador com o roteiro de opções. */
    explicit Cenario(const std::vector<int>& opcoes)
        : diario(), view(diario, opcoes), pastos(diario), contagem(diario), historico(diario),
          controlador(Usuario(42, "Gestor", 1), view, pastos, contagem, historico) {}
};

/** @brief Testes do ControladorPrincipal (declarada @c friend em ControladorPrincipal). */
class TesteControladorPrincipal {
public:
    /** @brief O construtor copia o usuário e guarda as dependências, sem chamá-las. */
    static void construtor() {
        Cenario c({});
        assert(c.controlador.usuario.id() == 42);
        assert(&c.controlador.view == &c.view);
        assert(&c.controlador.pastos == &c.pastos);
        assert(&c.controlador.contagem == &c.contagem);
        assert(&c.controlador.historico == &c.historico);
        assert(c.diario.empty());
    }

    /** @brief Cada opção de 2 a 10 chama a ação correspondente, e 0 encerra. */
    static void encaminhaOpcoes() {
        Cenario c({2, 3, 4, 5, 6, 7, 8, 9, 10, 0});
        assert(c.controlador.executar() == ControladorPrincipal::Saida::Encerrar);
        assert((c.diario == Diario{"cadastrar", "consultarPastos", "editar", "remover",
                                   "criarImagem", "contar", "salvar", "consultarHistorico",
                                   "calcularErro", "despedida"}));
        assert(c.view.idMostrado == 42);
    }

    /** @brief A opção 1 devolve o controle para um novo login, sem despedida. */
    static void trocarUsuario() {
        Cenario c({1});
        assert(c.controlador.executar() == ControladorPrincipal::Saida::TrocarUsuario);
        assert(c.diario.empty());
    }

    /** @brief Uma opção inexistente é avisada e o menu continua. */
    static void opcaoInvalida() {
        Cenario c({11, -1, 0});
        assert(c.controlador.executar() == ControladorPrincipal::Saida::Encerrar);
        assert((c.diario == Diario{"opcaoInvalida", "opcaoInvalida", "despedida"}));
    }
};

/**
 * @brief Executa o teste unitário de ControladorPrincipal.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONTROLADOR PRINCIPAL =====" << std::endl;
    TesteControladorPrincipal::construtor();
    TesteControladorPrincipal::encaminhaOpcoes();
    TesteControladorPrincipal::trocarUsuario();
    TesteControladorPrincipal::opcaoInvalida();
    std::cout << "  test_unit_controlador_principal: OK" << std::endl;
    std::cout << "=================================================" << std::endl;
    return 0;
}