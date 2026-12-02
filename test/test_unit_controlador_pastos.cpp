/**
 * @file test_unit_controlador_pastos.cpp
 * @brief Teste unitário do ControladorPastos com serviço e view simulados.
 *
 * Nenhum serviço ou repositório real participa. Os dois dublês anotam as
 * chamadas em um mesmo diário, o que permite conferir a ordem em que o
 * controlador conversa com a view e com o serviço.
 * Compile com `make compile-test-unit-controlador-pastos` e execute com
 * `make run-test-unit-controlador-pastos`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "gui/ControladorPastos.hpp"

/** @brief Sequência de chamadas feitas aos dublês. */
typedef std::vector<std::string> Diario;

/** @brief Dublê de IServicoPastos: devolve o que foi configurado e guarda o que recebeu. */
class ServicoPastosFalso : public IServicoPastos {
public:
    Diario& diario;     ///< Onde as chamadas são anotadas.
    bool aceita;        ///< Resposta de create, update e remove.
    DadosPasto dados;   ///< Últimos dados recebidos.
    std::string busca;  ///< Último texto de busca recebido.
    int id;             ///< Último número de pasto recebido.

    /** @brief Cria o dublê que aceita tudo. */
    explicit ServicoPastosFalso(Diario& diario)
        : diario(diario), aceita(true), dados(), busca("?"), id(0) {}

    bool create(const DadosPasto& d, Pasto& pasto) override {
        diario.push_back("create");
        dados = d;
        if (aceita) pasto = Pasto(7, d, 1);
        return aceita;
    }

    Colecao<Pasto> query(const FiltroPasto& filtro) override {
        diario.push_back("query");
        busca = filtro.name();
        Colecao<Pasto> lista;
        lista.add(Pasto(1, DadosPasto("Pasto Fundo", "Norte", 200), 1));
        return lista;
    }

    bool update(int idPasto, const DadosPasto& d) override {
        diario.push_back("update");
        id = idPasto;
        dados = d;
        return aceita;
    }

    bool remove(int idPasto) override {
        diario.push_back("remove");
        id = idPasto;
        return aceita;
    }

    void add(const Regra<DadosPasto>&) override { diario.push_back("add"); }
};

/** @brief Dublê de IViewPastos: responde com valores fixos e guarda o que foi exibido. */
class ViewPastosFalsa : public IViewPastos {
public:
    Diario& diario;   ///< Onde as chamadas são anotadas.
    bool resultado;   ///< Último resultado exibido.
    int quantidade;   ///< Tamanho da última lista exibida.
    int idMostrado;   ///< Número do último pasto exibido.

    /** @brief Cria a view simulada. */
    explicit ViewPastosFalsa(Diario& diario)
        : diario(diario), resultado(false), quantidade(-1), idMostrado(0) {}

    std::string lerBusca() override {
        diario.push_back("lerBusca");
        return "fundo";
    }
    DadosPasto lerNovoPasto() override {
        diario.push_back("lerNovoPasto");
        return DadosPasto("Novo", "Sede", 50);
    }
    int lerIdParaEdicao() override {
        diario.push_back("lerIdParaEdicao");
        return 3;
    }
    DadosPasto lerDadosEdicao() override {
        diario.push_back("lerDadosEdicao");
        return DadosPasto("Editado", "Sul", 80);
    }
    int lerIdParaRemocao() override {
        diario.push_back("lerIdParaRemocao");
        return 4;
    }
    void mostrarPastos(const Colecao<Pasto>& pastos) override {
        diario.push_back("mostrarPastos");
        quantidade = pastos.size();
    }
    void mostrarPasto(const Pasto& pasto) override {
        diario.push_back("mostrarPasto");
        idMostrado = pasto.id();
    }
    void mostrarResultado(bool ok) override {
        diario.push_back("mostrarResultado");
        resultado = ok;
    }
};

/** @brief Testes do ControladorPastos (declarada @c friend em ControladorPastos). */
class TesteControladorPastos {
public:
    /** @brief O construtor guarda as dependências injetadas, sem chamá-las. */
    static void construtor() {
        Diario diario;
        ServicoPastosFalso servico(diario);
        ViewPastosFalsa view(diario);
        ControladorPastos c(servico, view);

        assert(&c.servico == &servico);
        assert(&c.view == &view);
        assert(diario.empty());
    }

    /** @brief Cadastro aceito: envia os dados lidos e mostra o resultado e o pasto criado. */
    static void cadastrarAceito() {
        Diario diario;
        ServicoPastosFalso servico(diario);
        ViewPastosFalsa view(diario);
        ControladorPastos c(servico, view);

        c.cadastrar();

        assert((diario == Diario{"lerNovoPasto", "create", "mostrarResultado", "mostrarPasto"}));
        assert(servico.dados.name() == "Novo" && servico.dados.location() == "Sede");
        assert(servico.dados.capacity() == 50);
        assert(view.resultado);
        assert(view.idMostrado == 7);
    }

    /** @brief Cadastro recusado: mostra a recusa e nenhum pasto. */
    static void cadastrarRecusado() {
        Diario diario;
        ServicoPastosFalso servico(diario);
        servico.aceita = false;
        ViewPastosFalsa view(diario);
        ControladorPastos c(servico, view);

        c.cadastrar();

        assert((diario == Diario{"lerNovoPasto", "create", "mostrarResultado"}));
        assert(!view.resultado);
    }

    /** @brief A consulta usa o texto lido como filtro e exibe a lista devolvida. */
    static void consultar() {
        Diario diario;
        ServicoPastosFalso servico(diario);
        ViewPastosFalsa view(diario);
        ControladorPastos c(servico, view);

        c.consultar();

        assert((diario == Diario{"lerBusca", "query", "mostrarPastos"}));
        assert(servico.busca == "fundo");
        assert(view.quantidade == 1);
    }

    /** @brief A edição lista todos antes de perguntar e repassa a resposta do serviço. */
    static void editar() {
        for (bool aceita : {true, false}) {
            Diario diario;
            ServicoPastosFalso servico(diario);
            servico.aceita = aceita;
            ViewPastosFalsa view(diario);
            ControladorPastos c(servico, view);

            c.editar();

            assert((diario == Diario{"query", "mostrarPastos", "lerIdParaEdicao",
                                     "lerDadosEdicao", "update", "mostrarResultado"}));
            assert(servico.busca.empty());
            assert(servico.id == 3);
            assert(servico.dados.name() == "Editado" && servico.dados.capacity() == 80);
            assert(view.resultado == aceita);
        }
    }

    /** @brief A remoção lista todos antes de perguntar e repassa a resposta do serviço. */
    static void remover() {
        for (bool aceita : {true, false}) {
            Diario diario;
            ServicoPastosFalso servico(diario);
            servico.aceita = aceita;
            ViewPastosFalsa view(diario);
            ControladorPastos c(servico, view);

            c.remover();

            assert((diario == Diario{"query", "mostrarPastos", "lerIdParaRemocao",
                                     "remove", "mostrarResultado"}));
            assert(servico.busca.empty());
            assert(servico.id == 4);
            assert(view.resultado == aceita);
        }
    }
};

/**
 * @brief Executa o teste unitário de ControladorPastos.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONTROLADOR PASTOS =====" << std::endl;
    TesteControladorPastos::construtor();
    TesteControladorPastos::cadastrarAceito();
    TesteControladorPastos::cadastrarRecusado();
    TesteControladorPastos::consultar();
    TesteControladorPastos::editar();
    TesteControladorPastos::remover();
    std::cout << "  test_unit_controlador_pastos: OK" << std::endl;
    std::cout << "==============================================" << std::endl;
    return 0;
}