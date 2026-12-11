/**
 * @file test_unit_controlador_historico.cpp
 * @brief Teste unitário do ControladorHistorico com serviços e view simulados.
 *
 * Os dublês anotam as chamadas em um mesmo diário. O EstadoContagem é o real,
 * pois só guarda dados.
 * Compile com `make compile-test-unit-controlador-historico` e execute com
 * `make run-test-unit-controlador-historico`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "gui/ControladorHistorico.hpp"

/** @brief Sequência de chamadas feitas aos dublês. */
typedef std::vector<std::string> Diario;

/** @brief Registro de apoio devolvido pelo serviço simulado. */
static Registro registroDeApoio() {
    return Registro(9, DataHora(Data(2026, 10, 6), 8, 30, 0), 5, 2, 3, 4, "foto.png");
}

/** @brief Dublê de IServicoHistorico: devolve o que foi configurado e guarda o que recebeu. */
class ServicoHistoricoFalso : public IServicoHistorico {
public:
    Diario& diario;   ///< Onde as chamadas são anotadas.
    bool aceita;      ///< Resposta de save e errorRate.
    int total;        ///< Total da última contagem recebida.
    int idPasto;      ///< Último pasto recebido em save.
    int confirmado;   ///< Último total confirmado recebido.
    int pastoFiltro;  ///< Pasto do último filtro recebido.
    std::string caminhoImagem; ///< Caminho da foto recebida em save.
    double segundos;  ///< Tempo de processamento recebido em save.

    /** @brief Cria o dublê que aceita. */
    explicit ServicoHistoricoFalso(Diario& diario)
        : diario(diario), aceita(true), total(-1), idPasto(0), confirmado(-1), pastoFiltro(0),
          caminhoImagem(), segundos(-1.0) {}

    void add(const Regra<DadosSalvamento>&) override { diario.push_back("add"); }
    void add(const Regra<FiltroHistorico>&) override { diario.push_back("add"); }

    bool save(const Contagem& contagem, int pasto, int totalConfirmado,
              Registro& registro) override {
        diario.push_back("save");
        total = contagem.total();
        idPasto = pasto;
        confirmado = totalConfirmado;
        caminhoImagem = contagem.image().path();
        segundos = contagem.processingSeconds();
        if (aceita) registro = registroDeApoio();
        return aceita;
    }

    Colecao<Registro> query(const FiltroHistorico& filtro) override {
        diario.push_back("query");
        pastoFiltro = filtro.pastureId();
        Colecao<Registro> lista;
        lista.add(registroDeApoio());
        return lista;
    }

    bool errorRate(const FiltroHistorico& filtro, double& taxa) override {
        diario.push_back("errorRate");
        pastoFiltro = filtro.pastureId();
        if (aceita) taxa = 5.0;
        return aceita;
    }
};

/** @brief Dublê de IServicoPastos: só a consulta é usada por este controlador. */
class ServicoPastosFalso : public IServicoPastos {
public:
    Diario& diario;    ///< Onde as chamadas são anotadas.
    std::string busca; ///< Último texto de busca recebido.

    /** @brief Cria o dublê. */
    explicit ServicoPastosFalso(Diario& diario) : diario(diario), busca("?") {}

    Colecao<Pasto> query(const FiltroPasto& filtro) override {
        diario.push_back("queryPastos");
        busca = filtro.name();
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
    void add(const Regra<DadosPasto>&) override { diario.push_back("add"); }
};

/** @brief Dublê de IViewHistorico: responde com valores fixos e guarda o que foi exibido. */
class ViewHistoricoFalsa : public IViewHistorico {
public:
    Diario& diario;        ///< Onde as chamadas são anotadas.
    bool confirma;         ///< Resposta de confirmarSalvamento.
    bool resultado;        ///< Último resultado exibido.
    int totalCalculado;    ///< Último total calculado exibido.
    int pastos;            ///< Tamanho da última lista de pastos.
    int registros;         ///< Tamanho da última lista de registros.
    int idRegistro;        ///< Número do último registro salvo exibido.
    double taxa;           ///< Último erro exibido.
    bool falhaMarcacao;    ///< Indica se o aviso de falha da marcação foi exibido.

    /** @brief Cria a view simulada, que confirma o salvamento. */
    explicit ViewHistoricoFalsa(Diario& diario)
        : diario(diario), confirma(true), resultado(false), totalCalculado(-1),
          pastos(-1), registros(-1), idRegistro(0), taxa(-1.0), falhaMarcacao(false) {}

    void mostrarSemContagem() override { diario.push_back("mostrarSemContagem"); }
    void mostrarContagemCalculada(int total) override {
        diario.push_back("mostrarContagemCalculada");
        totalCalculado = total;
    }
    void mostrarPastos(const Colecao<Pasto>& lista) override {
        diario.push_back("mostrarPastos");
        pastos = lista.size();
    }
    int lerIdPasto() override {
        diario.push_back("lerIdPasto");
        return 2;
    }
    int lerTotalConfirmado() override {
        diario.push_back("lerTotalConfirmado");
        return 4;
    }
    bool confirmarSalvamento() override {
        diario.push_back("confirmarSalvamento");
        return confirma;
    }
    void mostrarCancelamento() override { diario.push_back("mostrarCancelamento"); }
    void mostrarFalhaMarcacao() override {
        diario.push_back("mostrarFalhaMarcacao");
        falhaMarcacao = true;
    }
    void mostrarResultado(bool ok) override {
        diario.push_back("mostrarResultado");
        resultado = ok;
    }
    void mostrarRegistroSalvo(const Registro& registro) override {
        diario.push_back("mostrarRegistroSalvo");
        idRegistro = registro.id();
    }
    FiltroHistorico lerFiltro() override {
        diario.push_back("lerFiltro");
        return FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 2, 5);
    }
    void mostrarRegistros(const Colecao<Registro>& lista) override {
        diario.push_back("mostrarRegistros");
        registros = lista.size();
    }
    void mostrarErro(double valor) override {
        diario.push_back("mostrarErro");
        taxa = valor;
    }
    void mostrarErroIndisponivel() override { diario.push_back("mostrarErroIndisponivel"); }
};

/** @brief Dublê de IMarcadorImagem: registra a tentativa e devolve um caminho configurável. */
class MarcadorImagemFalso : public IMarcadorImagem {
public:
    Diario& diario;              ///< Diário comum às dependências do cenário.
    bool aceita;                 ///< Resultado configurável da marcação.
    std::string caminhoOriginal; ///< Foto recebida do controlador.
    std::string caminhoSaida;    ///< Caminho que será devolvido ao controlador.

    explicit MarcadorImagemFalso(Diario& diario)
        : diario(diario), aceita(true), caminhoOriginal(), caminhoSaida("foto_marcada.png") {}

    bool marcar(const Contagem& contagem, std::string& caminhoMarcado) override {
        diario.push_back("marcar");
        caminhoOriginal = contagem.image().path();
        if (!aceita) {
            caminhoMarcado.clear();
            return false;
        }
        caminhoMarcado = caminhoSaida;
        return true;
    }
};

/** @brief Reúne o controlador e os seus dublês, para cada teste começar do zero. */
struct Cenario {
    Diario diario;                    ///< Chamadas anotadas.
    ServicoHistoricoFalso historico;  ///< Serviço de histórico simulado.
    ServicoPastosFalso pastos;        ///< Serviço de pastos simulado.
    ViewHistoricoFalsa view;          ///< View simulada.
    MarcadorImagemFalso marcador;     ///< Marcador simulado.
    EstadoContagem estado;            ///< Estado real.
    ControladorHistorico controlador; ///< Objeto testado.

    /** @brief Monta o controlador ligado aos dublês, sem nenhuma contagem. */
    Cenario()
        : diario(), historico(diario), pastos(diario), view(diario), marcador(diario), estado(),
          controlador(historico, pastos, view, estado, marcador) {}

    /** @brief Guarda no estado uma contagem com 3 animais. */
    void contar() {
        Colecao<Retangulo> caixas;
        for (int i = 0; i < 3; ++i) {
            caixas.add(Retangulo(i, i, 10, 10));
        }
        estado.guardar(Contagem(Imagem("foto.png"), caixas, 0.5));
    }
};

/** @brief Testes do ControladorHistorico (declarada @c friend em ControladorHistorico). */
class TesteControladorHistorico {
public:
    /** @brief O construtor guarda as dependências injetadas, sem chamá-las. */
    static void construtor() {
        Cenario c;
        assert(&c.controlador.servicoHistorico == &c.historico);
        assert(&c.controlador.servicoPastos == &c.pastos);
        assert(&c.controlador.view == &c.view);
        assert(&c.controlador.estado == &c.estado);
        assert(&c.controlador.marcador == &c.marcador);
        assert(c.diario.empty());
    }

    /** @brief Sem contagem, apenas avisa: nenhum serviço é chamado. */
    static void salvarSemContagem() {
        Cenario c;
        c.controlador.salvar();
        assert((c.diario == Diario{"mostrarSemContagem"}));
    }

    /** @brief Salvamento aceito: ordem das perguntas, dados enviados e registro exibido. */
    static void salvarAceito() {
        Cenario c;
        c.contar();
        c.controlador.salvar();

        assert((c.diario == Diario{"mostrarContagemCalculada", "queryPastos", "mostrarPastos",
                                   "lerIdPasto", "lerTotalConfirmado", "confirmarSalvamento",
                                   "marcar", "save", "mostrarResultado", "mostrarRegistroSalvo"}));
        assert(c.view.totalCalculado == 3 && c.view.pastos == 1);
        assert(c.pastos.busca.empty());
        assert(c.historico.total == 3 && c.historico.idPasto == 2 && c.historico.confirmado == 4);
        assert(c.marcador.caminhoOriginal == "foto.png");
        assert(c.historico.caminhoImagem == "foto_marcada.png");
        assert(c.historico.segundos == 0.5);
        assert(c.view.resultado && c.view.idRegistro == 9);
        assert(c.estado.existe());  // a contagem continua disponível, como antes da refatoração
    }

    /** @brief Cancelamento: o serviço não é chamado. */
    static void salvarCancelado() {
        Cenario c;
        c.contar();
        c.view.confirma = false;
        c.controlador.salvar();

        assert((c.diario == Diario{"mostrarContagemCalculada", "queryPastos", "mostrarPastos",
                                   "lerIdPasto", "lerTotalConfirmado", "confirmarSalvamento",
                                   "mostrarCancelamento"}));
        assert(c.diario.back() == "mostrarCancelamento");
        assert(c.marcador.caminhoOriginal.empty()); // cancelamento não marca nem grava arquivo
    }

    /** @brief Falha ao marcar: avisa a view e não chama o serviço de histórico. */
    static void salvarFalhaMarcacao() {
        Cenario c;
        c.contar();
        c.marcador.aceita = false;
        c.controlador.salvar();

        assert((c.diario == Diario{"mostrarContagemCalculada", "queryPastos", "mostrarPastos",
                                   "lerIdPasto", "lerTotalConfirmado", "confirmarSalvamento",
                                   "marcar", "mostrarFalhaMarcacao"}));
        assert(c.view.falhaMarcacao);
        assert(c.historico.total == -1); // save nunca foi chamado
    }

    /** @brief Recusa do serviço: mostra a recusa e nenhum registro. */
    static void salvarRecusado() {
        Cenario c;
        c.contar();
        c.historico.aceita = false;
        c.controlador.salvar();

        assert(c.diario.back() == "mostrarResultado");
        assert(!c.view.resultado);
        assert(c.view.idRegistro == 0);
    }

    /** @brief A consulta repassa o filtro lido e exibe a lista devolvida. */
    static void consultar() {
        Cenario c;
        c.controlador.consultar();

        assert((c.diario == Diario{"lerFiltro", "query", "mostrarRegistros"}));
        assert(c.historico.pastoFiltro == 2);
        assert(c.view.registros == 1);
    }

    /** @brief Com erro calculado, a taxa é exibida. */
    static void calcularErroAceito() {
        Cenario c;
        c.controlador.calcularErro();

        assert((c.diario == Diario{"lerFiltro", "errorRate", "mostrarErro"}));
        assert(c.historico.pastoFiltro == 2);
        assert(c.view.taxa == 5.0);
    }

    /** @brief Sem como calcular, a view é avisada e nenhuma taxa é exibida. */
    static void calcularErroIndisponivel() {
        Cenario c;
        c.historico.aceita = false;
        c.controlador.calcularErro();

        assert((c.diario == Diario{"lerFiltro", "errorRate", "mostrarErroIndisponivel"}));
        assert(c.view.taxa == -1.0);
    }
};

/**
 * @brief Executa o teste unitário de ControladorHistorico.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONTROLADOR HISTORICO =====" << std::endl;
    TesteControladorHistorico::construtor();
    TesteControladorHistorico::salvarSemContagem();
    TesteControladorHistorico::salvarAceito();
    TesteControladorHistorico::salvarCancelado();
    TesteControladorHistorico::salvarFalhaMarcacao();
    TesteControladorHistorico::salvarRecusado();
    TesteControladorHistorico::consultar();
    TesteControladorHistorico::calcularErroAceito();
    TesteControladorHistorico::calcularErroIndisponivel();
    std::cout << "  test_unit_controlador_historico: OK" << std::endl;
    std::cout << "=================================================" << std::endl;
    return 0;
}